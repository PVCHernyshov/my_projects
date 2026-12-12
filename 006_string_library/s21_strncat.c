#include "s21_string.h"

char* s21_strncat(char* dest, const char* src, s21_size n) {
  s21_size len = s21_strlen(dest);
  s21_size i = 0;
  while (i < n && src[i] != '\0') {
    dest[len + i] = src[i];
    i++;
  }
  dest[len + i] = '\0';
  return dest;
}
