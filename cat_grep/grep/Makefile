CC = gcc
CFLAGS = -Wall -Wextra -Werror -pedantic -std=c11

s21_grep: grep.c
	$(CC) $(CFLAGS) grep.c -o s21_grep

clean:
	rm -f s21_grep t_*.txt
	
test:
	./tests_grep.sh

.PHONY: s21_cat clean test