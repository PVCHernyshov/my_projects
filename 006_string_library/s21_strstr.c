#include "s21_string.h"

char* s21_strstr(const char* haystack, const char* needle) {
  s21_size len_hay = s21_strlen(haystack);
  s21_size len_nee = s21_strlen(needle);

  if (len_nee <= len_hay) {
    for (s21_size h = 0; h <= len_hay - len_nee; h++) {
      s21_size n;
      for (n = 0; n < len_nee; n++) {
        if (haystack[h + n] != needle[n]) {
          break;
        }
      }
      if (n == len_nee) {
        return (char*)&haystack[h];
      }
    }
  }
  return S21_NULL;
}