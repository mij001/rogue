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
