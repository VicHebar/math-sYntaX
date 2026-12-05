#pragma once

typedef enum {
    mult,
    divs,
    sum,
    res,
    powr,
    neg,
    lPar,
    rPar,
    sin_,
    cos_,
    tan_,
    asin_,
    acos_,
    atan_,
    var,
    num,
    constant_PI,
    constant_e,
    funcID,
    assign,
    eof_,
    error_,
    null_token
} tokenType;

typedef enum {
    too_many_points,
    no_number,
    missing_infix_operator,
    missing_left_operand,
    missing_right_operand,
    missing_left_parenthesis,
    missing_right_parenthesis,
    empty_expression,
    left_parenthesis_found,
    right_parenthesis_found,
    no_error,
    null_token_error
} tokenStatusMsg;

typedef struct Token {
    tokenType type;
    int msgs_quantity;
    tokenStatusMsg * msgs;
    char * content;
    struct Token * next;
} Token;

typedef Token * pToken;

pToken init_new_token_list();
pToken new_token_list(Token);
int add_token(pToken *, pToken);