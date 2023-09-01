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
