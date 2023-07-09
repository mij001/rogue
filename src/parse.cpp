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
