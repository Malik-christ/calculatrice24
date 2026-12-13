#include "parser.h"
#include <limits>

// Structure qui mémorise l'état de l'analyse
struct Parser
{
	const token* tokens; // Pointeur vers le tableau de tokens
	size_t count;// Nombre total de tokens
	size_t index;// Index du token courant
	eval_status status;// Statut de l'analyse (OK ou erreur)
};

// Déclarations des fonctions d'analyse
static bool parse_expression(Parser* p, long long* result);// Analyse les additions et les soustractions
static bool parse_term(Parser* p, long long* result);// Analyse les multiplications et les divisions
static bool parse_factor(Parser* p, long long* result);// Analyse les nombres, les signes et les parenthèses

// Vérifie si une addition dépasse les limites de long long
static bool safe_add(long long a, long long b, long long* result)
{
    if (b > 0 && a > std::numeric_limits<long long>::max() - b)//
        return false;

    if (b < 0 && a < std::numeric_limits<long long>::min() - b)
        return false;

    *result = a + b;
    return true;
}

// Vérifie si une soustraction dépasse les limites de long long
static bool safe_sub(long long a, long long b, long long* result)
{
    if (b < 0 && a > std::numeric_limits<long long>::max() + b)
        return false;

    if (b > 0 && a < std::numeric_limits<long long>::min() + b)
        return false;

    *result = a - b;
    return true;
}

// Vérifie si une multiplication dépasse les limites de long long
static bool safe_mul(long long a, long long b, long long* result)
{
    long long max = std::numeric_limits<long long>::max();
    long long min = std::numeric_limits<long long>::min();

    if (a > 0)
    {
        if (b > 0 && a > max / b) return false;
        if (b < 0 && b < min / a) return false;
    }
    else if (a < 0)
    {
        if (b > 0 && a < min / b) return false;
        if (b < 0 && a < max / b) return false;
    }

    *result = a * b;
    return true;
}

// Analyse les nombres, les signes et les parenthèses
static bool parse_factor(Parser* p, long long* result)
{
    if (p->index >= p->count)
    {
        p->status = EVAL_ERR_SYNTAX;
        return false;
    }

    token current = p->tokens[p->index];

    // Gestion du signe positif
    if (current.type == TOK_PLUS)
    {
        p->index++;
        return parse_factor(p, result);
    }

    // Gestion du signe négatif
    if (current.type == TOK_MINUS)
    {
        p->index++;

        if (!parse_factor(p, result))
            return false;

        if (*result == std::numeric_limits<long long>::min())
        {
            p->status = EVAL_ERR_OVERFLOW;
            return false;
        }

        *result = -*result;
        return true;
    }

    // Gestion des parenthèses
    if (current.type == TOK_LPAREN)
    {
        p->index++;

        if (!parse_expression(p, result))
            return false;

        if (p->index >= p->count ||
            p->tokens[p->index].type != TOK_RPAREN)
        {
            p->status = EVAL_ERR_PAREN;
            return false;
        }

        p->index++;
        return true;
    }

    // Gestion d'un nombre
    if (current.type == TOK_NUMBER)
    {
        *result = current.value;
        p->index++;
        return true;
    }

    p->status = EVAL_ERR_SYNTAX;
    return false;
}

// Analyse les multiplications et les divisions
static bool parse_term(Parser* p, long long* result)
{
    if (!parse_factor(p, result))
        return false;

    while (p->index < p->count)
    {
        token_type operation = p->tokens[p->index].type;

        if (operation != TOK_STAR && operation != TOK_SLASH)
            break;

        p->index++;

        long long right;

        if (!parse_factor(p, &right))
            return false;

        if (operation == TOK_STAR)
        {
            if (!safe_mul(*result, right, result))
            {
                p->status = EVAL_ERR_OVERFLOW;
                return false;
            }
        }
        else
        {
            if (right == 0)
            {
                p->status = EVAL_ERR_DIV_ZERO;
                return false;
            }

            if (*result == std::numeric_limits<long long>::min()
                && right == -1)
            {
                p->status = EVAL_ERR_OVERFLOW;
                return false;
            }

            *result = *result / right;
        }
    }

    return true;
}

// Analyse les additions et les soustractions
static bool parse_expression(Parser* p, long long* result)
{
    if (!parse_term(p, result))
        return false;

    while (p->index < p->count)
    {
        token_type operation = p->tokens[p->index].type;

        if (operation != TOK_PLUS && operation != TOK_MINUS)
            break;

        p->index++;

        long long right;

        if (!parse_term(p, &right))
            return false;

        bool success;

        if (operation == TOK_PLUS)
            success = safe_add(*result, right, result);
        else
            success = safe_sub(*result, right, result);

        if (!success)
        {
            p->status = EVAL_ERR_OVERFLOW;
            return false;
        }
    }

    return true;
}

// Fonction principale du parser
eval_status parser_evaluate(
    const token* tokens,
    size_t count,
    long long* result)
{
    if (tokens == NULL || result == NULL || count == 0)
        return EVAL_ERR_SYNTAX;

    Parser p;

    p.tokens = tokens;
    p.count = count;
    p.index = 0;
    p.status = EVAL_OK;

    if (!parse_expression(&p, result))
        return p.status;

    // Vérifie qu'il ne reste aucun token inattendu
    if (p.index >= p.count ||
        p.tokens[p.index].type != TOK_END)
    {
        if (p.index < p.count &&
            p.tokens[p.index].type == TOK_RPAREN)
            return EVAL_ERR_PAREN;

        return EVAL_ERR_SYNTAX;
    }

    return EVAL_OK;
}