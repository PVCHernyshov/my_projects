#include "s21_string.h"

void* s21_memchr(const void* str, int c, s21_size n) {
  const unsigned char* p = str;
  for (s21_size i = 0; i < n; i++) {
    if (p[i] == (unsigned char)c) {
      return (void*)(p + i);
    }
  }
  return S21_NULL;
}