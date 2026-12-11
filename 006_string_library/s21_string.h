#ifndef S21_STRING_H
#define S21_STRING_H

typedef unsigned long s21_size;
#define S21_NULL ((void*)0)

s21_size s21_strlen(const char* c);
void* s21_memchr(const void* str, int c, s21_size n);

#endif