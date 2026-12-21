#include <stdbool.h>

#include "s21_string.h"

static bool search_signs(char c, const char* delim);

char* s21_strtok(char* str, const char* delim) {
  static char* ptr_start = S21_NULL;
  char* token_start;

  if (str == S21_NULL) {
    str = ptr_start;
  }

  if (str == S21_NULL || *str == '\0') {
    return S21_NULL;
  }

  while (*str != '\0' && search_signs(*str, delim)) {
    str++;
  }

  if (*str == '\0') {
    return S21_NULL;
  }

  token_start = str;

  while (*str != '\0' && !search_signs(*str, delim)) {
    str++;
  }

  if (*str != '\0') {
    *str = '\0';
    ptr_start = str + 1;
  } else {
    ptr_start = str;
  }

  return token_start;
}

static bool search_signs(char c, const char* delim) {
  for (s21_size j = 0; delim[j] != '\0'; j++) {
    if (c == delim[j]) {
      return true;
    }
  }
  return false;
}