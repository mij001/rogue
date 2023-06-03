#pragma once

#include <string>
#include <vector>

enum tok_kind {
    TOK_INT,
    TOK_NAME,
    TOK_PUNCT,
    TOK_NEWLINE,
    TOK_INDENT,
    TOK_DEDENT,
    TOK_EOF,
};

struct token {
    tok_kind kind;
    std::string text;
    long value;
    int line;
};

std::vector<token> lex(const std::string &src);
