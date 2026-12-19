#include "s21_string.h"

char* s21_strpbrk(const char* str1, const char* str2) {
  s21_size n = 0;
  s21_size len = s21_strlen(str2);
  while (str1[n] != '\0') {
    for (s21_size i = 0; i < len; i++) {
      if (str2[i] == str1[n]) {
        return (char*)&str1[n];
      }
    }
    n++;
  }
  return S21_NULL;
}