#include "s21_string.h"

int s21_strncmp(const char* str1, const char* str2, s21_size n) {
  s21_size i = 0;
  while (i < n && *str1 == *str2 && *str1 != '\0') {
    str1++;
    str2++;
    i++;
  }
  if (i == n || *str1 == *str2) {
    return 0;
  }
  return *str1 < *str2 ? -1 : 1;
}