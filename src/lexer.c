#include "lexer.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

pToken init_new_token_list() {
    pToken token = malloc(sizeof(Token));
    if(!token) {
        printf("Error: No fue posible reservar memoria para en la cadena de tokens");
        return NULL; //ERROR HANDLING
    }
    token->type             = null_token;
    token->content          = NULL;
    token->msgs             = NULL;
    token->msgs_quantity    = 0;
    token->next             = NULL;
    return token;
}

pToken new_token_list(Token token) {
    pToken token_pointer = init_new_token_list();
    if(!token_pointer) return NULL; //ERROR HANDLING
    token_pointer->content          = malloc(strlen(token.content));
    token_pointer->type             = token.type;
    token_pointer->msgs_quantity    = token.msgs_quantity;
    strcpy(token_pointer->content, token.content);
    if(token.msgs_quantity > 0) {
        token_pointer->msgs = malloc(sizeof(tokenStatusMsg));
        memcpy(token_pointer->msgs, token.msgs, token.msgs_quantity * sizeof(tokenStatusMsg));
    }
    token_pointer->next = NULL;
    return token_pointer;
}

int add_token(pToken * Head, pToken token) {
    pToken pointer;
    if(!(*Head)) {
        *Head = new_token_list(*token);
        if(!(*Head)) return 1; //ERROR HANDLING
        return 0;
    }
    pointer = *Head;
    while(pointer->next)
        pointer = pointer->next;
    pointer->next = new_token_list(*token);
    if(!pointer->next) return 1; //ERROR HANDLING
    return 0;
}

int cpy_token(Token * Dest, Token Src) {
    Dest->type          = Src.type;
    Dest->msgs_quantity = Src.msgs_quantity;
    if(Src.msgs_quantity > 0) {
        size_t size = Src.msgs_quantity * sizeof(tokenStatusMsg);
        Dest->msgs = malloc(size);
        if(!Dest->msgs) return 1; //ERROR HANDLING
        memcpy(Dest->msgs, Src.msgs, size);
    }
    if(Src.content) {
        Dest->content = malloc(strlen(Src.content));
        if(!Dest->content) return 1; //ERROR HANDLING
        strcpy(Dest->content, Src.content);
    }
    return 0;
}

void destroy_list_token(pToken to_delete) {
    if(!to_delete) return;
    while (to_delete) {
        pToken temp = to_delete->next;
        free_token_mem(to_delete);
        to_delete = temp;
    }
}

void free_token_mem(pToken token) {
    if(token->msgs_quantity > 0)
        free(token->msgs);
    if(token->content)
        free(token->content);
    free(token);
}

int add_token_status(pToken token, tokenStatusMsg status) {
    if(token->msgs_quantity == 0) {
        token->msgs = malloc(sizeof(tokenStatusMsg));
        if(!token->msgs) return 1; //ERROR HANDLING
        *(token->msgs) = status;
        token->msgs_quantity ++;
    } else {
        tokenStatusMsg * ptr;
        int old_quantity = token->msgs_quantity++;
        ptr = realloc(token->msgs, token->msgs_quantity * sizeof(tokenStatusMsg));
        if(!ptr) return 1; // ERROR HANDLING
        token->msgs = ptr;
        token->msgs[old_quantity] = status;
    }
    return 0;
}

bool is_tokenStatusMsg_in_token(Token token, tokenStatusMsg status) {
    int msg_i = 0;
    while (msg_i < token.msgs_quantity) {
        if(token.msgs[msg_i] == status)
            return true;
        msg_i++;
    }
    return false;
}

char * tokenType_to_string(tokenType type) {
    char * strtype = malloc(20);
    if(!strtype) return NULL; // ERROR HANDLING
    switch(type) {
        case mult:
            strcpy(strtype, "mult");
            break;
        case divs:
            strcpy(strtype, "divs");
            break;
        case sum:
            strcpy(strtype, "sum");
            break;
        case res:
            strcpy(strtype, "res");
            break;
        case neg:
            strcpy(strtype, "neg");
            break;
        case var:
            strcpy(strtype, "var");
            break;
        case num:
            strcpy(strtype, "num");
            break;
        case powr:
            strcpy(strtype, "powr");
            break;
        case sin_:
            strcpy(strtype, "sin_");
            break;
        case cos_:
            strcpy(strtype, "cos_");
            break;
        case tan_:
            strcpy(strtype, "tan_");
            break;
        case lPar:
            strcpy(strtype, "lPar");
            break;
        case rPar:
            strcpy(strtype, "rPar");
            break;
        case constant_PI:
            strcpy(strtype, "constant_PI");
            break;
        case constant_e:
            strcpy(strtype, "constant_e");
            break;
        case eof_:
            strcpy(strtype, "eof_");
            break;
        case error_:
            strcpy(strtype, "error_");
            break;
        case null_token:
            strcpy(strtype, "null_token");
            break;
        default:
            strcpy(strtype, "unknown");
            break;
    }
    return strtype;
}

char * tokenStatusMsg_to_string(tokenStatusMsg status) {
    char * msg = malloc(50);
    switch (status) {
        case too_many_points:
            strcpy(msg, "too_many_points");
            break;
        case no_number:
            strcpy(msg, "no_number");
            break;
        case missing_infix_operator:
            strcpy(msg, "missing_infix_operator");
            break;
        case missing_left_operand:
            strcpy(msg, "missing_left_operand");
            break;
        case missing_right_operand:
            strcpy(msg, "missing_right_operand");
            break;
        case missing_left_parenthesis:
            strcpy(msg, "missing_left_parenthesis");
            break;
        case missing_right_parenthesis:
            strcpy(msg, "missing_right_parenthesis");
            break;
        case empty_expression:
            strcpy(msg, "empty_expression");
            break;
        case left_parenthesis_found:
            strcpy(msg, "left_parenthesis_found");
            break;
        case right_parenthesis_found:
            strcpy(msg, "right_parenthesis_found");
            break;
        case no_error:
            strcpy(msg, "no_error");
            break;
        case null_token_error:
            strcpy(msg, "null_token_error");
            break;
        default:
            strcpy(msg, "unknown");
    }
    return msg;
}

tokenType get_tokenType_no_context(char c) {
    tokenType token = null_token;
    if(c >= 48 && c <= 57)
        token = num;
    else if(c == '.')
        token = num;
    else if((c >= 97 && c <= 122) || (c >= 65 && c <= 90) || c == 95) 
        token = var;
    else if(c == '*')
        token = mult;
    else if(c == '/')
        token = divs;
    else if(c == '+')
        token = sum;
    else if(c == '-')
        token = res;
    else if(c == '^')
        token = powr;
    else if(c == '(')
        token = lPar;
    else if(c == ')')
        token = rPar;
    else if(c == '=')
        token = assign;
    else if(c == '\0')
        token = eof_;
    else
        token = error_;
    return token;
}

pToken token_string(char * string) {
    tokenType initial_token = null_token;
    pToken list_token = NULL;
    char * p = string;
    while(*p) {
        initial_token = get_tokenType_no_context(*p);
        if(initial_token == error_) {
            printf("Error al parsear la expresion %s, "
                "en el caracter: %c", string, *p);
            if(list_token != NULL)
                destroy_list_token(list_token);
            return NULL;
        }
        pToken temp;
        char * q = p;
        size_t size;
        size_t i = 0;
        if(initial_token == num || initial_token == var) {
            while(get_tokenType_no_context(*q) == initial_token) {
                size++;
                q++;
            }
            temp->content = malloc(size + 1);
            q = p;
            while(i < size) {
                temp->content[i] = *q;
                i++;
                q++;
            }
            temp->content[i] = '\0';
            tokenType func_call = catch_funCall_funDef_var_num(temp->content, string, *p);
            initial_token = func_call != null_token ? 
                func_call : initial_token;
            q = p;
            
        } else {
            temp->content = malloc(2);
            temp->content[0] = *q;
            temp->content[1] = '\0';
            p++;
        }
        temp->type = initial_token;
        if(add_token(&list_token, temp) == 0){
            printf("Error agregando nuevo token");
            if(list_token != NULL)
                destroy_list_token(list_token);
            return NULL;
        }
    }
    return list_token;
}

tokenType catch_funCall_funDef_var_num(char * func_var, char * full_string, char start_point) {
    tokenType token = null_token;
    bool is_there_num = false;
    if(strcmp(func_var, "Sin") == 0 || 
        strcmp(func_var, "sin") == 0 ||
        strcmp(func_var, "Sen") == 0 || 
        strcmp(func_var, "sen") == 0)
        token = sin_;
    if(strcmp(func_var, "Cos") == 0 || 
        strcmp(func_var, "cos") == 0)
        token = cos_;
    if(strcmp(func_var, "Tan") == 0 || 
        strcmp(func_var, "tan") == 0)
        token = tan_;
    if(strcmp(func_var, "Asin") == 0 || 
        strcmp(func_var, "asin") == 0 ||
        strcmp(func_var, "Asen") == 0 || 
        strcmp(func_var, "asen") == 0)
        token = asin_;
    if(strcmp(func_var, "Acos") == 0 || 
        strcmp(func_var, "acos") == 0)
        token = acos_;
    if(strcmp(func_var, "Atan") == 0 || 
        strcmp(func_var, "atan") == 0)
        token = atan_;
    if(strcmp(func_var, "pi") == 0 ||
        strcmp(func_var, "Pi") == 0 ||
        strcmp(func_var, "PI") == 0)
        token = constant_PI;
    if(strcmp(func_var, "e") == 0)
        token = constant_e;
    return token;
}
