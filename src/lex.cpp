#include "tok.hpp"
#include <cctype>
#include <cstdlib>
#include <iostream>

std::vector<token> lex(const std::string &src)
{
    std::vector<token> out;
    size_t i = 0;
    int line = 1;

    while (i < src.size()) {
        char c = src[i];
        if (c == '\n') {
            out.push_back({TOK_NEWLINE, "\n", 0, line++});
            i++;
        } else if (isspace((unsigned char)c)) {
            i++;
        } else if (isdigit((unsigned char)c)) {
            size_t j = i;
            while (j < src.size() && isdigit((unsigned char)src[j])) {
                j++;
            }
            out.push_back({TOK_INT, src.substr(i, j - i), atol(src.c_str() + i), line});
            i = j;
        } else if (isalpha((unsigned char)c) || c == '_') {
            size_t j = i;
            while (j < src.size() && (isalnum((unsigned char)src[j]) || src[j] == '_')) {
                j++;
            }
            out.push_back({TOK_NAME, src.substr(i, j - i), 0, line});
            i = j;
        } else {
            out.push_back({TOK_PUNCT, std::string(1, c), 0, line});
            i++;
        }
    }
    out.push_back({TOK_EOF, "", 0, line});
    return out;
}
