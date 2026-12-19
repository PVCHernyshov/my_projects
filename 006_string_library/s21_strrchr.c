#include "s21_string.h"

char* s21_strrchr(const char* str, int c) {
  char value = c;
  s21_size len = s21_strlen(str);
  for (s21_size i = 0; i <= len; i++) {
    if (str[len - i] == value) {
      return (char*)str + (len - i);
    }
  }
  return S21_NULL;
}