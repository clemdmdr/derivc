/*
 * Analyse par descente récursive. Grammaire :
 *   expr    := terme (('+' | '-') terme)*
 *   terme   := unaire (('*' | '/') unaire)*
 *   unaire  := '-' unaire | puiss
 *   puiss   := primaire ('^' unaire)?        (associatif à droite)
 *   primaire:= nombre | 'x' | '(' expr ')'
 */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include "expr.h"

#define MAX_DEPTH 200

typedef struct {
    const char *start;
    const char *pos;
    const char *error;   /* premier message d'erreur rencontré */
    int depth;
} Parser;

static Node *parse_expr(Parser *p);
static Node *parse_unary(Parser *p);

static char peek(Parser *p)
{
    while (isspace((unsigned char)*p->pos))
        p->pos++;
    return *p->pos;
}

static Node *fail(Parser *p, const char *message)
{
    if (p->error == NULL)
        p->error = message;
    return NULL;
}

static Node *parse_primary(Parser *p)
{
    char c = peek(p);

    if (isdigit((unsigned char)c) || c == '.') {
        const char *s = p->pos;
        int digits = 0, dots = 0;
        while (isdigit((unsigned char)*p->pos) || *p->pos == '.') {
            if (*p->pos == '.')
                dots++;
            else
                digits++;
            p->pos++;
        }
        if (digits == 0 || dots > 1)
            return fail(p, "nombre invalide");
        return node_num(strtod(s, NULL));
    }
    if (c == 'x') {
        p->pos++;
        return node_new(N_VAR, NULL, NULL);
    }
    if (c == '(') {
        p->pos++;
        Node *inside = parse_expr(p);
        if (inside == NULL)
            return NULL;
        if (peek(p) != ')') {
            expr_free(inside);
            return fail(p, "parenthèse fermante attendue");
        }
        p->pos++;
        return inside;
    }
    return fail(p, "nombre, x ou parenthèse attendu");
}

static Node *parse_power(Parser *p)
{
    Node *base = parse_primary(p);
    if (base == NULL || peek(p) != '^')
        return base;
    p->pos++;
    Node *exponent = parse_unary(p);
    if (exponent == NULL) {
        expr_free(base);
        return NULL;
    }
    return node_new(N_POW, base, exponent);
}

/* Toute récursion passe ici : on y borne la profondeur. */
static Node *parse_unary(Parser *p)
{
    if (++p->depth > MAX_DEPTH)
        return fail(p, "expression trop imbriquée");

    Node *result;
    if (peek(p) == '-') {
        p->pos++;
        Node *child = parse_unary(p);
        result = child ? node_new(N_NEG, child, NULL) : NULL;
    } else {
        result = parse_power(p);
    }
    p->depth--;
    return result;
}

static Node *parse_term(Parser *p)
{
    Node *left = parse_unary(p);
    while (left != NULL && (peek(p) == '*' || peek(p) == '/')) {
        NodeType type = (*p->pos++ == '*') ? N_MUL : N_DIV;
        Node *right = parse_unary(p);
        if (right == NULL) {
            expr_free(left);
            return NULL;
        }
        left = node_new(type, left, right);
    }
    return left;
}

static Node *parse_expr(Parser *p)
{
    Node *left = parse_term(p);
    while (left != NULL && (peek(p) == '+' || peek(p) == '-')) {
        NodeType type = (*p->pos++ == '+') ? N_ADD : N_SUB;
        Node *right = parse_term(p);
        if (right == NULL) {
            expr_free(left);
            return NULL;
        }
        left = node_new(type, left, right);
    }
    return left;
}

Node *expr_parse(const char *text, char *err, size_t err_size)
{
    Parser p = { text, text, NULL, 0 };
    Node *root = NULL;

    /* Limite la longueur, donc la hauteur de l'arbre. */
    size_t len = 0;
    while (len <= 1000 && text[len] != '\0')
        len++;

    if (len > 1000)
        fail(&p, "expression trop longue");
    else
        root = parse_expr(&p);

    if (root != NULL && peek(&p) != '\0') {
        expr_free(root);
        root = NULL;
        fail(&p, "caractère inattendu");
    }
    if (root == NULL)
        snprintf(err, err_size, "%s (position %d)",
                 p.error, (int)(p.pos - p.start) + 1);
    return root;
}
