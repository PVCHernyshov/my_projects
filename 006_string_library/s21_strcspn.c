#include "s21_string.h"

s21_size s21_strcspn(const char* str1, const char* str2) {
  s21_size res = 0;
  s21_size len = s21_strlen(str2);

  while (str1[res] != '\0') {
    for (s21_size i = 0; i < len; i++) {
      if (str1[res] == str2[i]) {
        return res;
      }
    }
    res++;
  }
  return res;
}