#include "lexer.h"
#include <stdlib.h>
#include <string.h>

pToken init_new_token_list() {
    pToken token = malloc(sizeof(Token));
    token->type             = null_token;
    token->content          = NULL;
    token->msgs             = NULL;
    token->msgs_quantity    = 0;
    token->next             = NULL;
    return token;
}

pToken new_token_list(Token token) {
    pToken token_pointer            = init_new_token_list();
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
        
    }
    return 0;
}