#ifndef PARSER_H
#define PARSER_H

#include <stddef.h>
#include "lexer.h"

// Les différents résultats possibles du calcul
typedef enum {
    EVAL_OK = 0,
    EVAL_ERR_SYNTAX,
    EVAL_ERR_PAREN,
    EVAL_ERR_DIV_ZERO,
    EVAL_ERR_OVERFLOW
} eval_status;

// Analyse les tokens et calcule le résultat
eval_status parser_evaluate(
    const token* tokens,
    size_t count,
    long long* result
);

#endif