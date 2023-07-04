#pragma once

#include "ast.hpp"
#include "tok.hpp"

std::vector<func *> parse(const std::vector<token> &toks);
