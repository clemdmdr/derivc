#include <stdio.h>
#include <stdlib.h>
#include "expr.h"

static Node *alloc_node(void)
{
    Node *n = calloc(1, sizeof *n);
    if (n == NULL) {
        fputs("mémoire insuffisante\n", stderr);
        exit(EXIT_FAILURE);
    }
    return n;
}

Node *node_num(double value)
{
    Node *n = alloc_node();
    n->type = N_NUM;
    n->value = value;
    return n;
}

Node *node_new(NodeType type, Node *left, Node *right)
{
    Node *n = alloc_node();
    n->type = type;
    n->left = left;
    n->right = right;
    return n;
}

Node *node_copy(const Node *n)
{
    if (n == NULL)
        return NULL;
    Node *c = node_new(n->type, node_copy(n->left), node_copy(n->right));
    c->value = n->value;
    return c;
}

void expr_free(Node *n)
{
    if (n == NULL)
        return;
    expr_free(n->left);
    expr_free(n->right);
    free(n);
}
