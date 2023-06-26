#pragma once

#include <string>
#include <vector>

enum type_kind {
    TY_NONE,
    TY_INT,
    TY_BOOL,
    TY_PTR,
};

enum node_kind {
    ND_INT, ND_BOOL, ND_NAME, ND_CALL,
    ND_ADD, ND_SUB, ND_MUL, ND_DIV, ND_MOD, ND_NEG,
    ND_EQ, ND_NE, ND_LT, ND_LE, ND_GT, ND_GE,
    ND_AND, ND_OR, ND_NOT,
    ND_INDEX, ND_ALLOC, ND_FREE,
    ND_LET, ND_SET, ND_SETIDX, ND_SAY, ND_GIVE, ND_DEFER, ND_EXPR,
    ND_WHEN, ND_LOOP, ND_WALK, ND_BLOCK,
};
