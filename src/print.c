#include <stdio.h>
#include "expr.h"

typedef struct {
    char *data;
    size_t size;
    size_t len;
} Buffer;

static void append(Buffer *b, const char *s)
{
    while (*s != '\0' && b->len + 1 < b->size)
        b->data[b->len++] = *s++;
    b->data[b->len] = '\0';
}

/* Plus le nombre est grand, plus l'opérateur est prioritaire. */
static int priority(const Node *n)
{
    switch (n->type) {
    case N_ADD:
    case N_SUB: return 1;
    case N_MUL:
    case N_DIV: return 2;
    case N_NEG: return 3;
    case N_POW: return 4;
    case N_NUM: return n->value < 0 ? 3 : 5;
    default:    return 5;
    }
}

static const char *symbol(NodeType type)
{
    switch (type) {
    case N_ADD: return "+";
    case N_SUB: return "-";
    case N_MUL: return "*";
    case N_DIV: return "/";
    case N_POW: return "^";
    case N_NEG: return "neg";
    case N_VAR: return "x";
    default:    return "?";
    }
}

static void write_node(Buffer *b, const Node *n);

static void write_child(Buffer *b, const Node *child, int min_priority)
{
    int parens = priority(child) < min_priority;
    if (parens) append(b, "(");
    write_node(b, child);
    if (parens) append(b, ")");
}

static void write_node(Buffer *b, const Node *n)
{
    char number[32];
    int p = priority(n);

    switch (n->type) {
    case N_NUM:
        snprintf(number, sizeof number, "%g", n->value);
        append(b, number);
        return;
    case N_VAR:
        append(b, "x");
        return;
    case N_NEG:
        append(b, "-");
        write_child(b, n->left, p);
        return;
    default:
        break;
    }

    /* '^' est associatif à droite ; '-' et '/' ne le sont pas. */
    int left_min = n->type == N_POW ? p + 1 : p;
    int right_min = (n->type == N_SUB || n->type == N_DIV) ? p + 1 : p;
    int spaced = p == 1;

    write_child(b, n->left, left_min);
    if (spaced) append(b, " ");
    append(b, symbol(n->type));
    if (spaced) append(b, " ");
    write_child(b, n->right, right_min);
}

void expr_to_string(const Node *n, char *out, size_t out_size)
{
    Buffer b = { out, out_size, 0 };
    if (out_size == 0)
        return;
    out[0] = '\0';
    write_node(&b, n);
}

static void print_level(const Node *n, int depth)
{
    if (n == NULL)
        return;
    printf("%*s", depth * 4, "");
    if (n->type == N_NUM)
        printf("%g\n", n->value);
    else
        printf("%s\n", symbol(n->type));
    print_level(n->left, depth + 1);
    print_level(n->right, depth + 1);
}

void expr_print_tree(const Node *n)
{
    print_level(n, 0);
}
