#include "check.hpp"
#include <iostream>

static func *CUR;
static std::vector<func *> *FUNCS;

static void die(const std::string &msg)
{
    std::cerr << "rogue: " << msg << "\n";
    exit(1);
}

static const char *type_str(type_kind t)
{
    switch (t) {
    case TY_INT: return "int";
    case TY_BOOL: return "bool";
    case TY_PTR: return "ptr";
    default: return "nothing";
    }
}

static local *lookup(const std::string &name)
{
    for (local &l : CUR->locals) {
        if (l.name == name) {
            return &l;
        }
    }
    return nullptr;
}

static func *find_func(const std::string &name)
{
    for (func *f : *FUNCS) {
        if (f->name == name) {
            return f;
        }
    }
    return nullptr;
}

static type_kind walk_expr(node *n);

static void want_type(node *n, type_kind t, const char *what)
{
    type_kind got = walk_expr(n);
    if (got != t) {
        die(std::string(what) + " wants " + type_str(t) + ", got " + type_str(got));
    }
}

static type_kind check_call(node *n)
{
    if (n->name == "alloc") {
        if (n->args.size() != 1) {
            die("alloc takes one count");
        }
        want_type(n->args[0], TY_INT, "alloc");
        n->kind = ND_ALLOC;
        return TY_PTR;
    }
    if (n->name == "free") {
        if (n->args.size() != 2) {
            die("free takes a pointer and the same count");
        }
        want_type(n->args[0], TY_PTR, "free");
        want_type(n->args[1], TY_INT, "free");
        n->kind = ND_FREE;
        return TY_NONE;
    }

    func *f = find_func(n->name);
    if (!f) {
        die("no function called '" + n->name + "'");
    }
    if (f->ptypes.size() != n->args.size()) {
        die("'" + n->name + "' wants " + std::to_string(f->ptypes.size()) + " arguments");
    }
    for (size_t i = 0; i < n->args.size(); i++) {
        want_type(n->args[i], f->ptypes[i], "argument");
    }
    return f->ret;
}

static type_kind walk_expr(node *n)
{
    switch (n->kind) {
    case ND_INT:
        return n->type = TY_INT;
    case ND_BOOL:
        return n->type = TY_BOOL;
    case ND_NAME: {
        local *l = lookup(n->name);
        if (!l) {
            die("'" + n->name + "' is not declared");
        }
        n->offset = l->offset;
        return n->type = l->type;
    }
    case ND_CALL:
        return n->type = check_call(n);
    case ND_NEG:
        want_type(n->lhs, TY_INT, "negate");
        return n->type = TY_INT;
    case ND_NOT:
        want_type(n->lhs, TY_BOOL, "not");
        return n->type = TY_BOOL;
    case ND_AND:
    case ND_OR:
        want_type(n->lhs, TY_BOOL, "and/or");
        want_type(n->rhs, TY_BOOL, "and/or");
        return n->type = TY_BOOL;
    case ND_INDEX:
        want_type(n->lhs, TY_PTR, "index");
        want_type(n->rhs, TY_INT, "index");
        return n->type = TY_INT;
    default:
        break;
    }

    if (n->kind >= ND_EQ && n->kind <= ND_GE) {
        type_kind l = walk_expr(n->lhs);
        type_kind r = walk_expr(n->rhs);
        if (l != r) {
            die(std::string("cannot compare ") + type_str(l) + " with " + type_str(r));
        }
        return n->type = TY_BOOL;
    }
    want_type(n->lhs, TY_INT, "arithmetic");
    want_type(n->rhs, TY_INT, "arithmetic");
    return n->type = TY_INT;
}

static void walk_rest(node *n);

static void walk_stmt(node *n)
{
    switch (n->kind) {
    case ND_BLOCK:
        for (node *s : n->stmts) {
            walk_stmt(s);
        }
        return;
    case ND_LET:
        want_type(n->lhs, n->type, "declaration");
        return;
    case ND_SET: {
        local *l = lookup(n->name);
        if (!l) {
            die("'" + n->name + "' is not declared");
        }
        if (!l->mutable_) {
            die("'" + n->name + "' was declared with let, use var to move it");
        }
        n->offset = l->offset;
        want_type(n->lhs, l->type, "assignment");
        return;
    }
    case ND_SETIDX:
        walk_expr(n->lhs);
        want_type(n->rhs, TY_INT, "store");
        return;
    case ND_SAY:
        want_type(n->lhs, TY_INT, "say");
        return;
    case ND_GIVE:
        if (n->lhs) {
            want_type(n->lhs, CUR->ret, "give");
        }
        return;
    default:
        walk_rest(n);
        return;
    }
}

static void walk_rest(node *n)
{
    switch (n->kind) {
    case ND_WHEN:
        want_type(n->cond, TY_BOOL, "when");
        walk_stmt(n->body);
        if (n->els) {
            walk_stmt(n->els);
        }
        return;
    case ND_LOOP:
        want_type(n->cond, TY_BOOL, "loop");
        walk_stmt(n->body);
        return;
    case ND_WALK: {
        want_type(n->lhs, TY_INT, "walk");
        if (n->rhs) {
            want_type(n->rhs, TY_INT, "walk");
        }
        walk_stmt(n->body);
        return;
    }
    case ND_DEFER:
        walk_stmt(n->lhs);
        return;
    case ND_EXPR:
        walk_expr(n->lhs);
        return;
    default:
        return;
    }
}

void check(std::vector<func *> &funcs)
{
    FUNCS = &funcs;
    for (func *f : funcs) {
        CUR = f;
        walk_stmt(f->body);
    }
}
