#include "tok.hpp"
#include <cctype>
#include <cstdlib>
#include <iostream>
#include <cstring>

static const char *puncts[] = {"==", "!=", "<=", ">=", "->", "(", ")", "[", "]",
                               ",", ":", "+", "-", "*", "/", "%", "<", ">", "="};

static size_t punct_len(const std::string &s, size_t i)
{
    for (const char *p : puncts) {
        if (s.compare(i, strlen(p), p) == 0) {
            return strlen(p);
        }
    }
    return 0;
}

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
        } else if (c == '#') {
            while (i < src.size() && src[i] != '\n') {
                i++;
            }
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
            size_t n = punct_len(src, i);
            if (n == 0) {
                std::cerr << "rogue: stray '" << c << "' on line " << line << "\n";
                exit(1);
            }
            out.push_back({TOK_PUNCT, src.substr(i, n), 0, line});
            i += n;
        }
    }
    out.push_back({TOK_EOF, "", 0, line});
    return out;
}
