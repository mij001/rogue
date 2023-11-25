#include "gen.hpp"
#include <iostream>

static std::string O;
static int label_id;
static int depth;
static std::string ret_label;
static std::vector<node *> deferred;

static void emit(const std::string &s) { O += "\t" + s + "\n"; }
static void label(const std::string &s) { O += s + ":\n"; }
static void push() { emit("push %rax"); depth++; }
static void pop(const char *r) { emit(std::string("pop ") + r); depth--; }

static const char *argregs[6] = {"%rdi", "%rsi", "%rdx", "%rcx", "%r8", "%r9"};

static void gen_expr(node *n);
static void gen_stmt(node *n);

static void gen_cmp(node *n, const char *setcc)
{
    gen_expr(n->lhs);
    gen_expr(n->rhs);
    pop("%rdi");
    pop("%rax");
    emit("cmp %rdi, %rax");
    emit(std::string(setcc) + " %al");
    emit("movzb %al, %rax");
    push();
}

static void gen_logic(node *n, bool is_and)
{
    int l = label_id++;
    const char *jmp = is_and ? "je" : "jne";
    std::string out = (is_and ? ".Lfalse" : ".Ltrue") + std::to_string(l);

    gen_expr(n->lhs);
    pop("%rax");
    emit("cmp $0, %rax");
    emit(std::string(jmp) + " " + out);
    gen_expr(n->rhs);
    pop("%rax");
    emit("cmp $0, %rax");
    emit(std::string(jmp) + " " + out);
    emit(is_and ? "mov $1, %rax" : "mov $0, %rax");
    emit("jmp .Lend" + std::to_string(l));
    label(out);
    emit(is_and ? "mov $0, %rax" : "mov $1, %rax");
    label(".Lend" + std::to_string(l));
    push();
}

static void gen_call(node *n)
{
    for (node *a : n->args) {
        gen_expr(a);
    }
    for (size_t i = n->args.size(); i-- > 0;) {
        pop(argregs[i]);
    }
    if (depth % 2 == 1) {
        emit("sub $8, %rsp");
        emit("call " + n->name);
        emit("add $8, %rsp");
    } else {
        emit("call " + n->name);
    }
    push();
}

static void gen_expr(node *n)
{
    switch (n->kind) {
    case ND_INT:
    case ND_BOOL:
        emit("mov $" + std::to_string(n->value) + ", %rax");
        push();
        return;
    case ND_NAME:
        emit("mov " + std::to_string(n->offset) + "(%rbp), %rax");
        push();
        return;
    case ND_NEG:
        gen_expr(n->lhs);
        pop("%rax");
        emit("neg %rax");
        push();
        return;
    case ND_NOT:
        gen_expr(n->lhs);
        pop("%rax");
        emit("cmp $0, %rax");
        emit("sete %al");
        emit("movzb %al, %rax");
        push();
        return;
    case ND_INDEX:
        gen_expr(n->lhs);
        gen_expr(n->rhs);
        pop("%rdi");
        pop("%rax");
        emit("mov (%rax,%rdi,8), %rax");
        push();
        return;
    case ND_EQ: gen_cmp(n, "sete"); return;
    case ND_NE: gen_cmp(n, "setne"); return;
    case ND_LT: gen_cmp(n, "setl"); return;
    case ND_LE: gen_cmp(n, "setle"); return;
    case ND_GT: gen_cmp(n, "setg"); return;
    case ND_GE: gen_cmp(n, "setge"); return;
    case ND_AND: gen_logic(n, true); return;
    case ND_OR: gen_logic(n, false); return;
    case ND_CALL: gen_call(n); return;
    case ND_ALLOC:
        /* mmap(0, n*8, rw, private|anon, -1, 0) */
        gen_expr(n->args[0]);
        pop("%rsi");
        emit("shl $3, %rsi");
        emit("mov $0, %rdi");
        emit("mov $3, %rdx");
        emit("mov $34, %r10");
        emit("mov $-1, %r8");
        emit("mov $0, %r9");
        emit("mov $9, %rax");
        emit("syscall");
        push();
        return;
    case ND_FREE:
        /* munmap(p, n*8) */
        gen_expr(n->args[0]);
        gen_expr(n->args[1]);
        pop("%rsi");
        pop("%rdi");
        emit("shl $3, %rsi");
        emit("mov $11, %rax");
        emit("syscall");
        push();
        return;
    default: break;
    }

    gen_expr(n->lhs);
    gen_expr(n->rhs);
    pop("%rdi");
    pop("%rax");
    switch (n->kind) {
    case ND_ADD: emit("add %rdi, %rax"); break;
    case ND_SUB: emit("sub %rdi, %rax"); break;
    case ND_MUL: emit("imul %rdi, %rax"); break;
    case ND_DIV: emit("cqo"); emit("idiv %rdi"); break;
    case ND_MOD: emit("cqo"); emit("idiv %rdi"); emit("mov %rdx, %rax"); break;
    default: std::cerr << "rogue: cannot emit node\n"; exit(1);
    }
    push();
}

static void gen_stmt(node *n)
{
    switch (n->kind) {
    case ND_BLOCK:
        for (node *s : n->stmts) {
            gen_stmt(s);
        }
        return;
    case ND_LET:
    case ND_SET:
        gen_expr(n->lhs);
        pop("%rax");
        emit("mov %rax, " + std::to_string(n->offset) + "(%rbp)");
        return;
    case ND_SETIDX:
        gen_expr(n->lhs->lhs);
        gen_expr(n->lhs->rhs);
        gen_expr(n->rhs);
        pop("%rax");
        pop("%rdi");
        pop("%rsi");
        emit("mov %rax, (%rsi,%rdi,8)");
        return;
    case ND_SAY:
        gen_expr(n->lhs);
        pop("%rax");
        emit("call __say");
        return;
    case ND_EXPR:
        gen_expr(n->lhs);
        pop("%rax");
        return;
    case ND_DEFER:
        deferred.push_back(n->lhs);
        return;
    case ND_GIVE:
        if (n->lhs) {
            gen_expr(n->lhs);
            pop("%rax");
        } else {
            emit("mov $0, %rax");
        }
        emit("jmp " + ret_label);
        return;
    case ND_WHEN: {
        int l = label_id++;
        gen_expr(n->cond);
        pop("%rax");
        emit("cmp $0, %rax");
        emit("je .Lelse" + std::to_string(l));
        gen_stmt(n->body);
        emit("jmp .Lfi" + std::to_string(l));
        label(".Lelse" + std::to_string(l));
        if (n->els) {
            gen_stmt(n->els);
        }
        label(".Lfi" + std::to_string(l));
        return;
    }
    case ND_LOOP: {
        int l = label_id++;
        label(".Ltop" + std::to_string(l));
        gen_expr(n->cond);
        pop("%rax");
        emit("cmp $0, %rax");
        emit("je .Lout" + std::to_string(l));
        gen_stmt(n->body);
        emit("jmp .Ltop" + std::to_string(l));
        label(".Lout" + std::to_string(l));
        return;
    }
    case ND_WALK: {
        int l = label_id++;
        node *from = n->rhs ? n->lhs : nullptr;
        node *to = n->rhs ? n->rhs : n->lhs;
        if (from) {
            gen_expr(from);
            pop("%rax");
        } else {
            emit("mov $0, %rax");
        }
        emit("mov %rax, " + std::to_string(n->offset) + "(%rbp)");
        label(".Ltop" + std::to_string(l));
        gen_expr(to);
        pop("%rdi");
        emit("mov " + std::to_string(n->offset) + "(%rbp), %rax");
        emit("cmp %rdi, %rax");
        emit("jge .Lout" + std::to_string(l));
        gen_stmt(n->body);
        emit("mov " + std::to_string(n->offset) + "(%rbp), %rax");
        emit("add $1, %rax");
        emit("mov %rax, " + std::to_string(n->offset) + "(%rbp)");
        emit("jmp .Ltop" + std::to_string(l));
        label(".Lout" + std::to_string(l));
        return;
    }
    default:
        break;
    }
}

/* no libc. say is a write, leaving is an exit. */
static const char *runtime =
    "__say:\n"
    "\tpush %rbp\n\tmov %rsp, %rbp\n\tsub $32, %rsp\n"
    "\tmov %rax, %r8\n\txor %r9, %r9\n"
    "\tcmp $0, %r8\n\tjge 1f\n\tneg %r8\n\tmov $1, %r9\n"
    "1:\n\tlea -1(%rbp), %rsi\n\tmovb $10, (%rsi)\n"
    "\tmov $1, %r10\n\tmov $10, %r11\n"
    "2:\n\tmov %r8, %rax\n\txor %rdx, %rdx\n\tdiv %r11\n"
    "\tadd $48, %dl\n\tdec %rsi\n\tmov %dl, (%rsi)\n\tinc %r10\n"
    "\tmov %rax, %r8\n\ttest %r8, %r8\n\tjnz 2b\n"
    "\ttest %r9, %r9\n\tjz 3f\n\tdec %rsi\n\tmovb $45, (%rsi)\n\tinc %r10\n"
    "3:\n\tmov $1, %rax\n\tmov $1, %rdi\n\tmov %r10, %rdx\n\tsyscall\n"
    "\tleave\n\tret\n"
    "\t.globl _start\n"
    "_start:\n\tcall main\n\tmov %rax, %rdi\n\tmov $60, %rax\n\tsyscall\n";

std::string gen(const std::vector<func *> &funcs)
{
    O = "\t.text\n";
    label_id = 0;

    for (func *f : funcs) {
        depth = 0;
        deferred.clear();
        ret_label = ".Lret_" + f->name;
        int frame = (f->frame + 15) / 16 * 16;

        O += "\t.globl " + f->name + "\n";
        label(f->name);
        emit("push %rbp");
        emit("mov %rsp, %rbp");
        if (frame) {
            emit("sub $" + std::to_string(frame) + ", %rsp");
        }
        for (size_t i = 0; i < f->ptypes.size() && i < 6; i++) {
            emit(std::string("mov ") + argregs[i] + ", " +
                 std::to_string(-8 * (int)(i + 1)) + "(%rbp)");
        }

        gen_stmt(f->body);
        emit("mov $0, %rax");
        label(ret_label);
        /* deferred statements run on the way out, last one first */
        emit("push %rax");
        for (size_t i = deferred.size(); i-- > 0;) {
            gen_stmt(deferred[i]);
        }
        emit("pop %rax");
        emit("leave");
        emit("ret");
    }
    O += runtime;
    return O;
}
