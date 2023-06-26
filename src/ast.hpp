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

struct node {
    node_kind kind = ND_INT;
    type_kind type = TY_NONE;
    long value = 0;
    std::string name;
    node *lhs = nullptr;
    node *rhs = nullptr;
    node *cond = nullptr;
    node *body = nullptr;
    node *els = nullptr;
    std::vector<node *> stmts;
    std::vector<node *> args;
    int offset = 0;
    bool mutable_ = false;
};

struct local {
    std::string name;
    type_kind type;
    bool mutable_;
    int offset;
};

struct func {
    std::string name;
    std::vector<type_kind> ptypes;
    type_kind ret = TY_NONE;
    node *body = nullptr;
    std::vector<local> locals;
    int frame = 0;
};
