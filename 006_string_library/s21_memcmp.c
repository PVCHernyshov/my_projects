#include "s21_string.h"

int s21_memcmp(const void* str1, const void* str2, s21_size n) {
  const unsigned char* p1 = str1;
  const unsigned char* p2 = str2;
  for (s21_size i = 0; i < n; i++) {
    if (p1[i] < p2[i]) {
      return -1;
    }
    if (p1[i] > p2[i]) {
      return 1;
    }
  }
  return 0;
}