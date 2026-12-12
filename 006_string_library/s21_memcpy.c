#include "s21_string.h"

void* s21_memcpy(void* dest, const void* src, s21_size n) {
  const unsigned char* str = src;
  unsigned char* cpy = dest;
  for (s21_size i = 0; i < n; i++) {
    cpy[i] = str[i];
  }
  return (void*)cpy;
}