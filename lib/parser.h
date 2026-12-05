#pragma once
#include <stdio.h>
#include <stdbool.h>

typedef enum {
    expr,
    def_func,
    assign
} node_type;

enum token_kind {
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
    var,
    num,
    constant_PI,
    constant_e,
    eof_,
    error_,
    null_token
};

enum token_status {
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
};

typedef struct Variable{
    char * name;
    double val;
} Variable;

typedef struct Token {
    enum token_kind kind;
    int msgs_quantity;
    enum token_status * msgs;
    char * content;
    struct Token * next;
} Token;

typedef struct Arbol {
    Token token;
    struct Arbol * left;
    struct Arbol * right;
} Arbol;

typedef Arbol * pArbol;
typedef Token* pToken;

pArbol new_node(Token, pArbol, pArbol);

pToken tokener_string(char *);
pToken new_void_list_token(); //Crea un nodo nuevo pero vacío
pToken new_list_token(Token); //Crea un nodo con los valores de Token
int add_node_token_list(pToken *, pToken); //Agrega un nuevo nodo previamente creado al final de la lista
void copy_token(Token *,Token);
bool set_token_status(pToken, enum token_status);
void destroy_list_token(pToken);
void free_pToken(pToken);
char * token_kind_to_string(enum token_kind);
char * token_status_to_string(enum token_status);
char * token_status_to_status_msg(enum token_status);
void print_list_token(pToken);
void print_list_status_msgs(pToken);
void remove_spaces(char *);
bool find_token_status(Token, enum token_status);
void syntax_checker(pToken);
char * error_msg_generator(pToken);

char * token_kind_to_string(enum token_kind);

pArbol parse_exp(pToken *);
pArbol parse_power(pToken *);
pArbol parse_term(pToken *);
pArbol parse_fact(pToken *);

double eval_parse_tree(pArbol,Variable[],int);
double eval_parse_tree_vars(pArbol, Variable[], int);

void print_parse_tree(pArbol);
