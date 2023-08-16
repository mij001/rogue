#include "parse.hpp"
#include <iostream>

static const std::vector<token> *T;
static size_t P;
static func *CUR;

static const token &cur() { return (*T)[P]; }
static bool is_p(const char *s) { return cur().kind == TOK_PUNCT && cur().text == s; }
static bool is_kw(const char *s) { return cur().kind == TOK_NAME && cur().text == s; }

static void die(const std::string &msg)
{
    std::cerr << "rogue: " << msg << " on line " << cur().line << "\n";
    exit(1);
}

static void want(const char *s)
{
    if (!is_p(s)) {
        die(std::string("expected '") + s + "'");
    }
    P++;
}

static void skip_newlines()
{
    while (cur().kind == TOK_NEWLINE) {
        P++;
    }
}

static node *mk(node_kind k) { node *n = new node(); n->kind = k; return n; }

static type_kind type_name()
{
    if (cur().kind != TOK_NAME) {
        die("expected a type");
    }
    std::string t = (*T)[P++].text;
    if (t == "int") {
        return TY_INT;
    }
    if (t == "bool") {
        return TY_BOOL;
    }
    if (t == "ptr") {
        return TY_PTR;
    }
    die("unknown type '" + t + "'");
    return TY_NONE;
}

static local *find_local(const std::string &name)
{
    for (local &l : CUR->locals) {
        if (l.name == name) {
            return &l;
        }
    }
    return nullptr;
}

static local *add_local(const std::string &name, type_kind t, bool mut)
{
    CUR->locals.push_back({name, t, mut, -8 * (int)(CUR->locals.size() + 1)});
    return &CUR->locals.back();
}

static node *expr();

static node *primary()
{
    if (is_p("(")) {
        P++;
        node *n = expr();
        want(")");
        return n;
    }
    if (cur().kind == TOK_INT) {
        node *n = mk(ND_INT);
        n->value = (*T)[P++].value;
        return n;
    }
    if (is_kw("yes") || is_kw("no")) {
        node *n = mk(ND_BOOL);
        n->value = (*T)[P++].text == "yes" ? 1 : 0;
        return n;
    }
    if (cur().kind != TOK_NAME) {
        die("expected a value");
    }
    std::string name = (*T)[P++].text;
    if (is_p("(")) {
        P++;
        node *n = mk(ND_CALL);
        n->name = name;
        while (!is_p(")")) {
            n->args.push_back(expr());
            if (is_p(",")) {
                P++;
            }
        }
        want(")");
        return n;
    }
    node *n = mk(ND_NAME);
    n->name = name;
    return n;
}

static node *postfix()
{
    node *n = primary();
    while (is_p("[")) {
        P++;
        node *ix = mk(ND_INDEX);
        ix->lhs = n;
        ix->rhs = expr();
        want("]");
        n = ix;
    }
    return n;
}

static node *unary()
{
    if (is_p("-")) {
        P++;
        node *n = mk(ND_NEG);
        n->lhs = unary();
        return n;
    }
    return postfix();
}

static node *bin(node_kind k, node *l, node *r)
{
    node *n = mk(k);
    n->lhs = l;
    n->rhs = r;
    return n;
}

static node *mul()
{
    node *n = unary();
    while (is_p("*") || is_p("/") || is_p("%")) {
        node_kind k = cur().text == "*" ? ND_MUL : (cur().text == "/" ? ND_DIV : ND_MOD);
        P++;
        n = bin(k, n, unary());
    }
    return n;
}

static node *add()
{
    node *n = mul();
    while (is_p("+") || is_p("-")) {
        node_kind k = cur().text == "+" ? ND_ADD : ND_SUB;
        P++;
        n = bin(k, n, mul());
    }
    return n;
}

static node *cmp()
{
    node *n = add();
    while (is_p("==") || is_p("!=") || is_p("<") || is_p("<=") || is_p(">") || is_p(">=")) {
        std::string o = cur().text;
        P++;
        node_kind k = o == "==" ? ND_EQ : o == "!=" ? ND_NE : o == "<" ? ND_LT
                    : o == "<=" ? ND_LE : o == ">" ? ND_GT : ND_GE;
        n = bin(k, n, add());
    }
    return n;
}

static node *not_expr()
{
    if (is_kw("not")) {
        P++;
        node *n = mk(ND_NOT);
        n->lhs = not_expr();
        return n;
    }
    return cmp();
}

static node *expr()
{
    node *n = not_expr();
    while (is_kw("and") || is_kw("or")) {
        node_kind k = cur().text == "and" ? ND_AND : ND_OR;
        P++;
        n = bin(k, n, not_expr());
    }
    return n;
}

static node *block();

static node *let_stmt(bool mut)
{
    P++;
    if (cur().kind != TOK_NAME) {
        die("expected a name");
    }
    std::string name = (*T)[P++].text;
    want(":");
    type_kind t = type_name();
    want("=");

    node *n = mk(ND_LET);
    n->name = name;
    n->type = t;
    n->mutable_ = mut;
    n->lhs = expr();
    if (find_local(name)) {
        die("'" + name + "' already exists");
    }
    n->offset = add_local(name, t, mut)->offset;
    return n;
}

static node *stmt()
{
    if (is_kw("let")) {
        return let_stmt(false);
    }
    if (is_kw("var")) {
        return let_stmt(true);
    }
    if (is_kw("give")) {
        P++;
        node *n = mk(ND_GIVE);
        if (cur().kind != TOK_NEWLINE) {
            n->lhs = expr();
        }
        return n;
    }
    if (is_kw("say")) {
        P++;
        want("(");
        node *n = mk(ND_SAY);
        n->lhs = expr();
        want(")");
        return n;
    }
    if (is_kw("defer")) {
        P++;
        node *n = mk(ND_DEFER);
        n->lhs = stmt();
        return n;
    }
    if (is_kw("when") || is_kw("orwhen")) {
        P++;
        node *n = mk(ND_WHEN);
        n->cond = expr();
        want(":");
        n->body = block();
        if (is_kw("orwhen")) {
            n->els = stmt();
        } else if (is_kw("otherwise")) {
            P++;
            want(":");
            n->els = block();
        }
        return n;
    }
    if (is_kw("loop")) {
        P++;
        node *n = mk(ND_LOOP);
        n->cond = expr();
        want(":");
        n->body = block();
        return n;
    }
    if (is_kw("walk")) {
        P++;
        if (cur().kind != TOK_NAME) {
            die("expected a walk variable");
        }
        node *n = mk(ND_WALK);
        n->name = (*T)[P++].text;
        if (!is_kw("over")) {
            die("expected 'over'");
        }
        P++;
        want("(");
        n->lhs = expr();
        if (is_p(",")) {
            P++;
            n->rhs = expr();
        }
        want(")");
        want(":");
        local *l = find_local(n->name);
        n->offset = l ? l->offset : add_local(n->name, TY_INT, true)->offset;
        n->body = block();
        return n;
    }

    if (cur().kind == TOK_NAME && (*T)[P + 1].kind == TOK_PUNCT && (*T)[P + 1].text == "=") {
        node *n = mk(ND_SET);
        n->name = (*T)[P].text;
        P += 2;
        n->lhs = expr();
        return n;
    }

    node *lhs = expr();
    if (lhs->kind == ND_INDEX && is_p("=")) {
        P++;
        node *n = mk(ND_SETIDX);
        n->lhs = lhs;
        n->rhs = expr();
        return n;
    }
    node *n = mk(ND_EXPR);
    n->lhs = lhs;
    return n;
}

static node *block()
{
    if (cur().kind != TOK_NEWLINE) {
        die("expected a newline before the block");
    }
    skip_newlines();
    if (cur().kind != TOK_INDENT) {
        die("expected an indented block");
    }
    P++;

    node *n = mk(ND_BLOCK);
    while (cur().kind != TOK_DEDENT && cur().kind != TOK_EOF) {
        n->stmts.push_back(stmt());
        skip_newlines();
    }
    if (cur().kind == TOK_DEDENT) {
        P++;
    }
    return n;
}

static func *fn_decl()
{
    P++;
    func *f = new func();
    f->name = (*T)[P++].text;
    func *save = CUR;
    CUR = f;

    want("(");
    while (!is_p(")")) {
        std::string pname = (*T)[P++].text;
        want(":");
        type_kind t = type_name();
        f->ptypes.push_back(t);
        add_local(pname, t, false);
        if (is_p(",")) {
            P++;
        }
    }
    want(")");
    if (is_p("->")) {
        P++;
        f->ret = type_name();
    }
    want(":");
    f->body = block();
    f->frame = (int)f->locals.size() * 8;
    CUR = save;
    return f;
}

std::vector<func *> parse(const std::vector<token> &toks)
{
    T = &toks;
    P = 0;

    std::vector<func *> funcs;
    func *top = new func();
    top->name = "main";
    top->ret = TY_INT;
    top->body = mk(ND_BLOCK);

    skip_newlines();
    while (cur().kind != TOK_EOF) {
        if (is_kw("fn")) {
            funcs.push_back(fn_decl());
        } else {
            CUR = top;
            top->body->stmts.push_back(stmt());
        }
        skip_newlines();
    }
    top->frame = (int)top->locals.size() * 8;
    funcs.push_back(top);
    return funcs;
}
