#ifndef LEXER_H
#define LEXER_H

#include <stddef.h>

// Les différents types de tokens
typedef enum {
    TOK_NUMBER,
    TOK_PLUS,
    TOK_MINUS,
    TOK_STAR,
    TOK_SLASH,
    TOK_LPAREN,
    TOK_RPAREN,
    TOK_END
} token_type;

// Informations contenues dans chaque token
typedef struct {
    token_type type;
    long long value;
    size_t pos;
} token;

// Découpage de l'expression en tokens
// Retourne 0 si OK, sinon la position du caractère invalide
size_t lexer_tokenize(const char* input, token** tokens, size_t* count);

// Libération de la mémoire des tokens
void lexer_free(token* tokens);

#endif