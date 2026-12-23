#include <math.h>
#include <stdio.h>
#include <string.h>
#include "../src/expr.h"

static int failures = 0;

static void check(int ok, const char *what)
{
    if (!ok) {
        printf("ECHEC : %s\n", what);
        failures++;
    }
}

static void check_value(const char *text, double x, double expected)
{
    char err[128];
    Node *n = expr_parse(text, err, sizeof err);
    check(n != NULL && fabs(expr_eval(n, x) - expected) < 1e-9, text);
    expr_free(n);
}

static void check_invalid(const char *text)
{
    char err[128];
    Node *n = expr_parse(text, err, sizeof err);
    check(n == NULL, text);
    expr_free(n);
}

/* Compare la dérivée formelle à une différence finie. */
static void check_derivative(const char *text, double x)
{
    char err[128];
    Node *f = expr_parse(text, err, sizeof err);
    Node *df = f ? expr_simplify(expr_derive(f)) : NULL;
    double h = 1e-6;
    check(df != NULL && fabs((expr_eval(f, x + h) - expr_eval(f, x - h)) / (2 * h)
                             - expr_eval(df, x)) < 1e-4, text);
    expr_free(f);
    expr_free(df);
}

/* Le texte affiché doit redonner la même fonction une fois relu. */
static void check_roundtrip(const char *text)
{
    char err[128], out[256];
    Node *f = expr_parse(text, err, sizeof err);
    check(f != NULL, text);
    if (f == NULL)
        return;
    expr_to_string(f, out, sizeof out);
    check_value(out, 1.7, expr_eval(f, 1.7));
    expr_free(f);
}

int main(void)
{
    check_value("1 + 2 * 3", 0, 7);
    check_value("(1 + 2) * 3", 0, 9);
    check_value("2 ^ 3 ^ 2", 0, 512);
    check_value("-x^2", 3, -9);
    check_value("10 - 4 - 3", 0, 3);
    check_value("8 / 4 / 2", 0, 1);
    check_value("2^-1", 0, 0.5);

    check_invalid("");
    check_invalid("1 +");
    check_invalid("(x");
    check_invalid("2x");
    check_invalid("1.2.3");

    check_derivative("3*x^2 + 1", 2);
    check_derivative("(x + 1) / (x - 3)", 1);
    check_derivative("-(x^3) * (2 - x)", 1.5);
    check_derivative("x^0.5", 4);

    check_roundtrip("1 - (2 - x)");
    check_roundtrip("x / (x * 2)");
    check_roundtrip("(x^2)^3");
    check_roundtrip("(-x)^2");

    if (failures == 0)
        puts("Tous les tests passent.");
    return failures != 0;
}
