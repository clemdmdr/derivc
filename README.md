# derivc

Petit outil en ligne de commande, écrit en C, qui analyse une expression en `x`,
affiche son arbre, calcule sa dérivée formelle et l'évalue.

## Utilisation

```sh
make
./derivc "3*x^2 + 1" 2
```

```
Arbre :
+
    *
        3
        ^
            x
            2
    1
f'(x) = 3*2*x
f(2) = 13
f'(2) = 12
```

Opérateurs : `+ - * / ^`, parenthèses, moins unaire. La multiplication est
toujours explicite (`2*x`, pas `2x`).

## Fonctionnement

1. **Analyse** (`src/parser.c`) : descente récursive, qui construit un arbre binaire.
2. **Dérivation et simplification** (`src/math_ops.c`) : parcours récursifs de l'arbre.
3. **Affichage** (`src/print.c`) : parenthèses ajoutées seulement selon les priorités.

## Tests

```sh
make test
```

Les dérivées sont comparées à une différence finie.

## Limites

- Une seule variable, `x`.
- Pas de dérivée si l'exposant dépend de `x` (il faudrait le logarithme).
- La simplification est basique (`3*2*x` n'est pas réduit en `6*x`) et ne tient
  pas compte du domaine de définition.
