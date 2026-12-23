#include <math.h>
#include <stdbool.h>
#include "expr.h"

double expr_eval(const Node *n, double x)
{
    switch (n->type) {
    case N_NUM: return n->value;
    case N_VAR: return x;
    case N_ADD: return expr_eval(n->left, x) + expr_eval(n->right, x);
    case N_SUB: return expr_eval(n->left, x) - expr_eval(n->right, x);
    case N_MUL: return expr_eval(n->left, x) * expr_eval(n->right, x);
    case N_DIV: return expr_eval(n->left, x) / expr_eval(n->right, x);
    case N_POW: return pow(expr_eval(n->left, x), expr_eval(n->right, x));
    case N_NEG: return -expr_eval(n->left, x);
    }
    return NAN;
}

static bool has_var(const Node *n)
{
    if (n == NULL)
        return false;
    return n->type == N_VAR || has_var(n->left) || has_var(n->right);
}

Node *expr_derive(const Node *n)
{
    Node *u = n->left, *v = n->right;
    Node *du, *dv;

    /* Sans x, la dérivée est nulle. */
    if (!has_var(n))
        return node_num(0);

    switch (n->type) {
    case N_VAR:
        return node_num(1);

    case N_NEG:
        du = expr_derive(u);
        return du ? node_new(N_NEG, du, NULL) : NULL;

    case N_POW:
        /* Seul cas géré : exposant constant (pas de logarithme ici). */
        if (has_var(v))
            return NULL;
        du = expr_derive(u);
        if (du == NULL)
            return NULL;
        /* (u^c)' = c * u^(c-1) * u' */
        return node_new(N_MUL,
            node_new(N_MUL, node_copy(v),
                node_new(N_POW, node_copy(u),
                    node_new(N_SUB, node_copy(v), node_num(1)))),
            du);

    default:
        break;
    }

    du = expr_derive(u);
    dv = expr_derive(v);
    if (du == NULL || dv == NULL) {
        expr_free(du);
        expr_free(dv);
        return NULL;
    }

    if (n->type == N_ADD || n->type == N_SUB)
        return node_new(n->type, du, dv);

    /* u'v et uv' servent au produit comme au quotient. */
    Node *a = node_new(N_MUL, du, node_copy(v));
    Node *b = node_new(N_MUL, node_copy(u), dv);

    if (n->type == N_MUL)
        return node_new(N_ADD, a, b);

    return node_new(N_DIV,
        node_new(N_SUB, a, b),
        node_new(N_POW, node_copy(v), node_num(2)));
}

static bool is_num(const Node *n, double value)
{
    return n != NULL && n->type == N_NUM && n->value == value;
}

/* Garde un des fils de n et libère le reste. */
static Node *keep(Node *n, Node *child)
{
    if (n->left == child)
        n->left = NULL;
    else
        n->right = NULL;
    expr_free(n);
    return child;
}

static Node *replace(Node *n, double value)
{
    expr_free(n);
    return node_num(value);
}

Node *expr_simplify(Node *n)
{
    if (n == NULL || n->type == N_NUM || n->type == N_VAR)
        return n;

    n->left = expr_simplify(n->left);
    n->right = expr_simplify(n->right);
    Node *a = n->left, *b = n->right;

    /* Calcul des sous-arbres constants, si le résultat est fini. */
    if (a->type == N_NUM && (b == NULL || b->type == N_NUM)) {
        double value = expr_eval(n, 0);
        if (isfinite(value))
            return replace(n, value);
        return n;
    }

    switch (n->type) {
    case N_ADD:
        if (is_num(a, 0)) return keep(n, b);
        if (is_num(b, 0)) return keep(n, a);
        break;
    case N_SUB:
        if (is_num(b, 0)) return keep(n, a);
        break;
    case N_MUL:
        /* Simplification formelle : on ignore le domaine de définition. */
        if (is_num(a, 0) || is_num(b, 0)) return replace(n, 0);
        if (is_num(a, 1)) return keep(n, b);
        if (is_num(b, 1)) return keep(n, a);
        break;
    case N_DIV:
        if (is_num(b, 1)) return keep(n, a);
        break;
    case N_POW:
        if (is_num(b, 1)) return keep(n, a);
        if (is_num(b, 0)) return replace(n, 1);
        break;
    default:
        break;
    }
    return n;
}
