CC = gcc
CFLAGS = -Wextra -Werror -Wall -pedantic -std=c11

s21_cat: cat.c
	$(CC) $(CFLAGS) cat.c -o s21_cat

clean:
	rm -f s21_cat t_*.txt

test:
	./tests_cat.sh

.PHONY: s21_cat clean test