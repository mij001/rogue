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
    std::cout << funcs.size() << " functions\n";
    return 0;
}
