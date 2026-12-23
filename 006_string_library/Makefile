CC = gcc
CFLAGS = -Wall -Wextra -Werror -pedantic -std=c11
OBJ = s21_strlen.o \
      s21_memchr.o \
	  s21_memcmp.o \
	  s21_memcpy.o \
	  s21_memset.o \
	  s21_strncat.o \
	  s21_strchr.o \
	  s21_strncmp.o \
	  s21_strncpy.o \
	  s21_strcspn.o \
	  s21_strerror.o \
	  s21_strpbrk.o \
	  s21_strrchr.o \
	  s21_strstr.o \
	  s21_strtok.o \
	  s21_sprintf.o
GCOV_OBJ = $(OBJ:.o=.gcov.o)	

all: s21_string.a

s21_string.a: $(OBJ)
	ar rcs s21_string.a $(OBJ)

%.o: %.c s21_string.h
	$(CC) $(CFLAGS) -c $< -o $@

test: s21_string.a
	$(CC) $(CFLAGS) test_check.c s21_string.a $(shell pkg-config --cflags --libs check) -o test_check
	./test_check

clean:
	rm -f $(OBJ) s21_string.a test_check

%.gcov.o: %.c s21_string.h
	$(CC) $(CFLAGS) --coverage -c $< -o $@

s21_string_gcov.a: $(GCOV_OBJ)
	ar rcs s21_string_gcov.a $(GCOV_OBJ)

test_check_gcov: s21_string_gcov.a test_check.c
	$(CC) $(CFLAGS) --coverage test_check.c s21_string_gcov.a $(shell pkg-config --cflags --libs check) -o test_check_gcov
	./test_check_gcov

gcov_report: test_check_gcov
	lcov --capture --directory . --output-file coverage.info
	genhtml coverage.info --output-directory coverage_report

print_report: gcov_report
	xdg-open coverage_report/index.html

clean_report:
	rm -f *.gcda *.gcno *.c.gcov coverage.info test_check_gcov $(GCOV_OBJ) s21_string_gcov.a
	rm -rf coverage_report

fclean: clean clean_report

.PHONY: all clean test gcov_report clean_report fclean print_report