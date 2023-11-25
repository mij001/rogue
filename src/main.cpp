#include "check.hpp"
#include "gen.hpp"
#include "parse.hpp"
#include "tok.hpp"
#include <fstream>
#include <iostream>
#include <sstream>

static std::string read_file(const std::string &path)
{
    std::ifstream in(path);
    if (!in) {
        std::cerr << "rogue: cannot open " << path << "\n";
        exit(1);
    }
    std::stringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

int main(int argc, char **argv)
{
    if (argc < 2) {
        std::cerr << "usage: rogue <file.rg>\n";
        return 1;
    }
    std::vector<func *> funcs = parse(lex(read_file(argv[1])));
    check(funcs);

    std::string stem = argv[1];
    size_t dot = stem.rfind('.');
    if (dot != std::string::npos) {
        stem = stem.substr(0, dot);
    }
    std::ofstream out(stem + ".s");
    out << gen(funcs);
    out.close();

    std::string cmd = "as " + stem + ".s -o " + stem + ".o && ld " + stem + ".o -o " + stem;
    return system(cmd.c_str()) == 0 ? 0 : 1;
}
