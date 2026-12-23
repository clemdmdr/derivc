#include <stdio.h>
#include <stdlib.h>
#include "expr.h"

#define OUT_SIZE 65536

int main(int argc, char **argv)
{
    if (argc < 2 || argc > 3) {
        fprintf(stderr, "usage : %s \"expression\" [valeur de x]\n", argv[0]);
        return EXIT_FAILURE;
    }

    double x = 0;
    if (argc == 3) {
        char *end;
        x = strtod(argv[2], &end);
        if (end == argv[2] || *end != '\0') {
            fprintf(stderr, "erreur : valeur de x invalide\n");
            return EXIT_FAILURE;
        }
    }

    char err[128];
    Node *f = expr_parse(argv[1], err, sizeof err);
    if (f == NULL) {
        fprintf(stderr, "erreur : %s\n", err);
        return EXIT_FAILURE;
    }

    static char text[OUT_SIZE];
    puts("Arbre :");
    expr_print_tree(f);

    Node *df = expr_derive(f);
    if (df != NULL) {
        df = expr_simplify(df);
        expr_to_string(df, text, sizeof text);
        printf("f'(x) = %s\n", text);
    } else {
        puts("f'(x) : non gérée (exposant qui dépend de x)");
    }

    if (argc == 3) {
        printf("f(%g) = %g\n", x, expr_eval(f, x));
        if (df != NULL)
            printf("f'(%g) = %g\n", x, expr_eval(df, x));
    }

    expr_free(f);
    expr_free(df);
    return EXIT_SUCCESS;
}
