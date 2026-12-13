#include "lexer.h"
#include "base24.h"
#include <cctype>
#include <cstdlib>

// Vérifie si un caractère est un chiffre valide en base 24
bool est_chiffre_base24(char c)
{
    return (c >= '0' && c <= '9') ||
        (c >= 'A' && c <= 'N');
}

// Ajoute un token dans le tableau
bool ajouter_token(token** tokens, size_t* count,
    size_t* capacite, token_type type,
    long long value, size_t pos)
{
    if (*count >= *capacite)
    {
        size_t nouvelle_capacite =
            (*capacite == 0) ? 8 : (*capacite * 2);

        token* nouveau = (token*)realloc(
            *tokens, nouvelle_capacite * sizeof(token));

        if (nouveau == NULL)
            return false;

        *tokens = nouveau;
        *capacite = nouvelle_capacite;
    }

    (*tokens)[*count].type = type;
    (*tokens)[*count].value = value;
    (*tokens)[*count].pos = pos;

    (*count)++;

    return true;
}

// Découpe l'expression en tokens
size_t lexer_tokenize(const char* input, token** tokens, size_t* count)
{
    if (tokens == NULL || count == NULL)
        return 1;

    *tokens = NULL;
    *count = 0;

    if (input == NULL)
        return 1;

    size_t capacite = 0;
    size_t i = 0;

    while (input[i] != '\0')
    {
        // Ignorer les espaces
        if (std::isspace((unsigned char)input[i]))
        {
            i++;
            continue;
        }

        size_t position = i;

        // Reconnaître un nombre
        if (est_chiffre_base24(input[i]))
        {
            size_t debut = i;

            while (est_chiffre_base24(input[i]))
                i++;

            size_t longueur = i - debut;

            char* texte = (char*)malloc(longueur + 1);

            if (texte == NULL)
            {
                lexer_free(*tokens);
                *tokens = NULL;
                *count = 0;
                return debut + 1;
            }

            for (size_t j = 0; j < longueur; j++)
                texte[j] = input[debut + j];

            texte[longueur] = '\0';

            long long valeur;

            b24_status statut = b24_to_ll(texte, &valeur);

            free(texte);

            if (statut != B24_OK)
            {
                lexer_free(*tokens);
                *tokens = NULL;
                *count = 0;
                return i;
            }

            if (!ajouter_token(tokens, count, &capacite,
                TOK_NUMBER, valeur, debut))
            {
                lexer_free(*tokens);
                *tokens = NULL;
                *count = 0;
                return debut + 1;
            }

            continue;
        }

        // Reconnaître les opérateurs et parenthèses
        token_type type;

        switch (input[i])
        {
        case '+':
            type = TOK_PLUS;
            break;

        case '-':
            type = TOK_MINUS;
            break;

        case '*':
            type = TOK_STAR;
            break;

        case '/':
            type = TOK_SLASH;
            break;

        case '(':
            type = TOK_LPAREN;
            break;

        case ')':
            type = TOK_RPAREN;
            break;

        default:
            lexer_free(*tokens);
            *tokens = NULL;
            *count = 0;
            return i + 1;
        }

        if (!ajouter_token(tokens, count, &capacite,
            type, 0, position))
        {
            lexer_free(*tokens);
            *tokens = NULL;
            *count = 0;
            return i + 1;
        }

        i++;
    }

    // Ajouter le token de fin
    if (!ajouter_token(tokens, count, &capacite,
        TOK_END, 0, i))
    {
        lexer_free(*tokens);
        *tokens = NULL;
        *count = 0;
        return i + 1;
    }

    return 0;
}

// Libérer la mémoire utilisée par les tokens
void lexer_free(token* tokens)
{
    free(tokens);
}