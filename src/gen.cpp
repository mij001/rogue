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
