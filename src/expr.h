#ifndef EXPR_H
#define EXPR_H

#include <stddef.h>

typedef enum {
    N_NUM, N_VAR, N_ADD, N_SUB, N_MUL, N_DIV, N_POW, N_NEG
} NodeType;

/* Un noeud de l'arbre. Les feuilles sont des nombres ou la variable x. */
typedef struct Node {
    NodeType type;
    double value;            /* utilisé seulement par N_NUM */
    struct Node *left;       /* seul fils de N_NEG */
    struct Node *right;
} Node;

/* Renvoie NULL si l'expression est invalide, avec un message dans err. */
Node *expr_parse(const char *text, char *err, size_t err_size);

double expr_eval(const Node *n, double x);

/* Dérivée par rapport à x : nouvel arbre, ou NULL si non gérée. */
Node *expr_derive(const Node *n);

/* Simplifie l'arbre (consomme n et renvoie la nouvelle racine). */
Node *expr_simplify(Node *n);

void expr_to_string(const Node *n, char *out, size_t out_size);
void expr_print_tree(const Node *n);
void expr_free(Node *n);

/* Constructeurs : prennent possession des fils. */
Node *node_num(double value);
Node *node_new(NodeType type, Node *left, Node *right);
Node *node_copy(const Node *n);

#endif
