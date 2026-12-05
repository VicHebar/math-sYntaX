#pragma once
#include <stdio.h>
#include <stdbool.h>

struct Arbol;

typedef enum {
    expr,
    def_func,
    assign
} node_type;

typedef enum {
    expr_num,
    expr_var,
    expr_binop,
    expr_uniop,
    expr_call
} expr_type;

typedef struct {
    char op;
    struct Arbol *left, *right;
} BinOp;
typedef struct {
    char op;
    struct Arbol * operand;
} UniOp;
typedef struct {
    char * identifier;
    struct Arbol **args;
    int arg_q;
} FunCall;

typedef union {
    double num;
    char * var;
    BinOp binOp;
    UniOp uniOp;
    FunCall call;
} NodeContent;

typedef struct {
    expr_type type;
    NodeContent content;
} Expr;

typedef struct {
    char * var;
    struct Arbol * expr;
} VarAssign;

typedef struct {
    char * identifier;
    char ** parameters;
    int parameters_q;
    struct Arbol * definition;
} FuncDef;

typedef union {
    Expr expr;
    VarAssign va;
    FuncDef fd;
} Data;

struct Arbol {
    node_type type;
    Data content;
    struct Arbol * next;
};

typedef struct Arbol * pArbol;

pArbol new_list_call();