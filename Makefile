CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -pedantic -O2
LIB = src/node.c src/parser.c src/math_ops.c src/print.c

derivc: src/main.c $(LIB) src/expr.h
	$(CC) $(CFLAGS) -o $@ src/main.c $(LIB) -lm

test: tests/test.c $(LIB) src/expr.h
	$(CC) $(CFLAGS) -o run_tests tests/test.c $(LIB) -lm
	./run_tests

clean:
	rm -f derivc run_tests

.PHONY: test clean
