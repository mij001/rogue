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
    std::vector<int> indents{0};
    size_t i = 0;
    int line = 1;
    bool line_start = true;

    while (i < src.size()) {
        if (line_start) {
            int col = 0;
            while (i < src.size() && (src[i] == ' ' || src[i] == '\t')) {
                col += (src[i] == '\t') ? 4 : 1;
                i++;
            }
            if (i < src.size() && (src[i] == '\n' || src[i] == '#')) {
                while (i < src.size() && src[i] != '\n') {
                    i++;
                }
                if (i < src.size()) {
                    i++;
                    line++;
                }
                continue;
            }
            line_start = false;
            if (col > indents.back()) {
                indents.push_back(col);
                out.push_back({TOK_INDENT, "", 0, line});
            }
            while (col < indents.back()) {
                indents.pop_back();
                out.push_back({TOK_DEDENT, "", 0, line});
            }
            continue;
        }

        char c = src[i];
        if (c == '\n') {
            out.push_back({TOK_NEWLINE, "\n", 0, line++});
            i++;
            line_start = true;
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
    if (!out.empty() && out.back().kind != TOK_NEWLINE) {
        out.push_back({TOK_NEWLINE, "\n", 0, line});
    }
    while (indents.size() > 1) {
        indents.pop_back();
        out.push_back({TOK_DEDENT, "", 0, line});
    }
    out.push_back({TOK_EOF, "", 0, line});
    return out;
}
