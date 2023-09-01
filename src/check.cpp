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
}
