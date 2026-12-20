#include <check.h>
#include <stdlib.h>
#include <string.h>

#include "s21_string.h"

static int sign(int x);

// _____тесткейсы s21_strlen_____
START_TEST(test_s21_strlen_hello_5) {
  ck_assert_int_eq(s21_strlen("hello"), strlen("hello"));
}
END_TEST
START_TEST(test_s21_strlen_0) { ck_assert_int_eq(s21_strlen(""), strlen("")); }
END_TEST
START_TEST(test_s21_strlen__1) {
  ck_assert_int_eq(s21_strlen(" "), strlen(" "));
}
END_TEST
START_TEST(test_s21_strlen_hel_0_lo_3) {
  char* s = "hel\0lo";
  ck_assert_int_eq(s21_strlen(s), strlen(s));
}
END_TEST

// _____тесткейсы s21_memchr_____
START_TEST(test_s21_memchr_hello_h) {
  char* s = "hello";
  ck_assert_ptr_eq(s21_memchr(s, 'h', 5), memchr(s, 'h', 5));
}
END_TEST
START_TEST(test_s21_memchr_hello_o) {
  char* s = "hello";
  ck_assert_ptr_eq(s21_memchr(s, 'o', 5), memchr(s, 'o', 5));
}
END_TEST
START_TEST(test_s21_memchr_n_3) {
  char* s = "hello";
  ck_assert_ptr_eq(s21_memchr(s, 'o', 3), memchr(s, 'o', 3));
}
END_TEST
START_TEST(test_s21_memchr_zero_byte) {
  char* s = "hello";
  ck_assert_ptr_eq(s21_memchr(s, '\0', 6), memchr(s, '\0', 6));
}
END_TEST

// _____тесткейсы s21_memcmp_____
START_TEST(test_s21_memcmp_hello_hello) {
  char* s = "hello";
  char* s2 = "hello";
  ck_assert_int_eq(sign(s21_memcmp(s, s2, 5)), sign(memcmp(s, s2, 5)));
}
END_TEST
START_TEST(test_s21_memcmp_hello_help) {
  char* s = "hello";
  char* s2 = "help";
  ck_assert_int_eq(sign(s21_memcmp(s, s2, 4)), sign(memcmp(s, s2, 4)));
}
END_TEST
START_TEST(test_s21_memcmp_help_hello) {
  char* s = "help";
  char* s2 = "hello";
  ck_assert_int_eq(sign(s21_memcmp(s, s2, 4)), sign(memcmp(s, s2, 4)));
}
END_TEST
START_TEST(test_s21_memcmp_n_zero) {
  char* s = "apple";
  char* s2 = "banana";
  ck_assert_int_eq(sign(s21_memcmp(s, s2, 0)), sign(memcmp(s, s2, 0)));
}
END_TEST
START_TEST(test_s21_memcmp_help_hello_n_3) {
  char* s = "help";
  char* s2 = "hello";
  ck_assert_int_eq(sign(s21_memcmp(s, s2, 3)), sign(memcmp(s, s2, 3)));
}
END_TEST

// _____тесткейсы s21_memcpy_____
START_TEST(test_s21_memcpy_hello) {
  char* a = "hello";
  char b[10];
  char c[10];
  ck_assert_int_eq(memcmp(s21_memcpy(b, a, 6), memcpy(c, a, 6), 6), 0);
}
END_TEST
START_TEST(test_s21_memcpy_return_ptr) {
  char* a = "hello";
  char b[10];
  ck_assert_ptr_eq(s21_memcpy(b, a, 6), b);
}
END_TEST
START_TEST(test_s21_memcpy_he0llo) {
  char a[] = {'h', 'e', '\0', 'l', 'l', 'o'};
  char b[10];
  char c[10];
  ck_assert_int_eq(memcmp(s21_memcpy(b, a, 6), memcpy(c, a, 6), 6), 0);
}
END_TEST

// _____тесткейсы s21_memset_____
START_TEST(test_S21_memset_d_in_hello_n_3) {
  int c = 'd';
  char s[] = "hello";
  char s2[] = "hello";
  ck_assert_int_eq(memcmp(s21_memset(s, c, 3), memset(s2, c, 3), 5), 0);
}
END_TEST
START_TEST(test_S21_memset_d_in_hello_n_0) {
  int c = 'd';
  char s[] = "hello";
  char s2[] = "hello";
  s21_size n = 0;
  ck_assert_int_eq(memcmp(s21_memset(s, c, n), memset(s2, c, n), 5), 0);
}
END_TEST
START_TEST(test_S21_memset___in_hello_n_5) {
  int c = ' ';
  char s[] = "hello";
  char s2[] = "hello";
  ck_assert_int_eq(memcmp(s21_memset(s, c, 5), memset(s2, c, 5), 5), 0);
}
END_TEST

// _____тесткейсы s21_strncat_____
START_TEST(test_s21_strncat_hello_world_n_6) {
  char dest[20] = "hello";
  char dest2[20] = "hello";
  s21_size n = 6;
  ck_assert_str_eq(s21_strncat(dest, " world", n), strncat(dest2, " world", n));
}
END_TEST
START_TEST(test_s21_strncat_short_ab_n_5) {
  char dest[20] = "hello";
  char dest2[20] = "hello";
  ck_assert_str_eq(s21_strncat(dest, "ab", 5), strncat(dest2, "ab", 5));
}
END_TEST
START_TEST(test_s21_strncat_n_zero) {
  char dest[20] = "hello";
  char dest2[20] = "hello";
  ck_assert_str_eq(s21_strncat(dest, "world", 0), strncat(dest2, "world", 0));
}
END_TEST

// _____тесткейсы s21_strchr_____
START_TEST(test_s21_strchr_hello_l) {
  char* s = "hello";
  int c = 'l';
  ck_assert_ptr_eq(s21_strchr(s, c), strchr(s, c));
}
END_TEST
START_TEST(test_s21_strchr_hello_v) {
  char* s = "hello";
  int c = 'v';
  ck_assert_ptr_eq(s21_strchr(s, c), strchr(s, c));
}
END_TEST
START_TEST(test_s21_strchr_hello_terminator_0) {
  char* s = "hello";
  int c = '\0';
  ck_assert_ptr_eq(s21_strchr(s, c), strchr(s, c));
}
END_TEST

// _____тесткейсы s21_strncmp_____
START_TEST(test_s21_strncmp_hello_hello) {
  char* s = "hello";
  char* s2 = "hello";
  ck_assert_int_eq(sign(s21_strncmp(s, s2, 5)), sign(strncmp(s, s2, 5)));
}
END_TEST
START_TEST(test_s21_strncmp_hello_help) {
  char* s = "hello";
  char* s2 = "help";
  ck_assert_int_eq(sign(s21_strncmp(s, s2, 5)), sign(strncmp(s, s2, 5)));
}
END_TEST
START_TEST(test_s21_strncmp_hello_hello_n_10) {
  char* s = "hello";
  char* s2 = "hello";
  ck_assert_int_eq(sign(s21_strncmp(s, s2, 10)), sign(strncmp(s, s2, 10)));
}
END_TEST
START_TEST(test_s21_strncmp_hello_banana_n_0) {
  char* s = "hello";
  char* s2 = "banana";
  ck_assert_int_eq(sign(s21_strncmp(s, s2, 0)), sign(strncmp(s, s2, 0)));
}
END_TEST

// _____тесткейсы s21_strncpy_____
START_TEST(test_s21_strncpy_hello_n_10) {
  char* s = "hello";
  char s21[10];
  char lib[10];
  ck_assert_int_eq(memcmp(s21_strncpy(s21, s, 10), strncpy(lib, s, 10), 10), 0);
}
END_TEST
START_TEST(test_s21_strncpy_hello_n_4) {
  char* s = "hello";
  char s21[10];
  char lib[10];
  ck_assert_int_eq(memcmp(s21_strncpy(s21, s, 4), strncpy(lib, s, 4), 4), 0);
}
END_TEST
START_TEST(test_s21_strncpy_hello_n_0) {
  char* s = "hello";
  char s21[10];
  char lib[10];
  s21_size n = 0;
  ck_assert_int_eq(memcmp(s21_strncpy(s21, s, n), strncpy(lib, s, n), 0), 0);
}
END_TEST

// _____тесткейсы s21_strcspn_____
START_TEST(test_s21_strcspn_hello__) {
  char* s = "hello";
  char* s2 = "";
  ck_assert_int_eq(s21_strcspn(s, s2), strcspn(s, s2));
}
END_TEST
START_TEST(test_s21_strcspn_hello_apple_) {
  char* s = "hello";
  char* s2 = "apple";
  ck_assert_int_eq(s21_strcspn(s, s2), strcspn(s, s2));
}
END_TEST
START_TEST(test_s21_strcspn___apple_) {
  char* s = "";
  char* s2 = "apple";
  ck_assert_int_eq(s21_strcspn(s, s2), strcspn(s, s2));
}
END_TEST

// _____тесткейсы s21_strerror_____
START_TEST(test_s21_strerror_errno_5) {
  ck_assert_int_eq(strcmp(s21_strerror(5), strerror(5)), 0);
}
END_TEST
START_TEST(test_s21_strerror_errno_258) {
  ck_assert_int_eq(strcmp(s21_strerror(258), strerror(258)), 0);
}
END_TEST
START_TEST(test_s21_strerror_errno_minus_5) {
  ck_assert_int_eq(strcmp(s21_strerror(-5), strerror(-5)), 0);
}
END_TEST

// _____тесткейсы s21_strpbrk_____
START_TEST(test_s21_strpbrk_hello_world) {
  char* s = "hello";
  char* s2 = "world";
  ck_assert_ptr_eq(s21_strpbrk(s, s2), strpbrk(s, s2));
}
END_TEST
START_TEST(test_s21_strpbrk___world) {
  char* s = "";
  char* s2 = "world";
  ck_assert_ptr_eq(s21_strpbrk(s, s2), strpbrk(s, s2));
}
END_TEST
START_TEST(test_s21_strpbrk_hello___) {
  char* s = "hello";
  char* s2 = "";
  ck_assert_ptr_eq(s21_strpbrk(s, s2), strpbrk(s, s2));
}
END_TEST

// _____тесткейсы s21_strrchr_____
START_TEST(test_s21_strrchr_hello_l) {
  char* s = "hello";
  int c = 'l';
  ck_assert_ptr_eq(s21_strrchr(s, c), strrchr(s, c));
}
END_TEST
START_TEST(test_s21_strrchr_hello_0) {
  char* s = "hello";
  int c = '\0';
  ck_assert_ptr_eq(s21_strrchr(s, c), strrchr(s, c));
}
END_TEST
START_TEST(test_s21_strrchr_hello_z) {
  char* s = "hello";
  int c = 'z';
  ck_assert_ptr_eq(s21_strrchr(s, c), strrchr(s, c));
}
END_TEST

// _____тесткейсы s21_strstr_____
START_TEST(test_s21_strstr_hello_ell) {
  char* s = "hello";
  char* s2 = "ell";
  ck_assert_ptr_eq(s21_strstr(s, s2), strstr(s, s2));
}
END_TEST
START_TEST(test_s21_strstr_ell_hello) {
  char* s = "ell";
  char* s2 = "hello";
  ck_assert_ptr_eq(s21_strstr(s, s2), strstr(s, s2));
}
END_TEST
START_TEST(test_s21_strstr_hello) {
  char* s = "hello";
  char* s2 = "";
  ck_assert_ptr_eq(s21_strstr(s, s2), strstr(s, s2));
}
END_TEST

// _____тесткейсы s21_strtok_____
START_TEST(test_s21_strtok_basic) {
  char str_s21[] = "hello,world,foo,bar";
  char str_std[] = "hello,world,foo,bar";
  char delim[] = ",";
  char* token_s21 = s21_strtok(str_s21, delim);
  char* token_std = strtok(str_std, delim);
  while (token_s21 != S21_NULL && token_std != NULL) {
    ck_assert_str_eq(token_s21, token_std);
    token_s21 = s21_strtok(S21_NULL, delim);
    token_std = strtok(NULL, delim);
  }
  ck_assert_ptr_eq(token_s21, token_std);
}
END_TEST
START_TEST(test_s21_strtok_multiple_delims) {
  char str_s21[] = "   hello   world  ";
  char str_std[] = "   hello   world  ";
  char delim[] = " ";
  char* t1 = s21_strtok(str_s21, delim);
  char* t2 = strtok(str_std, delim);
  while (t1 != S21_NULL && t2 != NULL) {
    ck_assert_str_eq(t1, t2);
    t1 = s21_strtok(S21_NULL, delim);
    t2 = strtok(NULL, delim);
  }
  ck_assert_ptr_eq(t1, t2);
}
END_TEST
START_TEST(test_s21_strtok_only_delims) {
  char str_s21[] = ",,,";
  char str_std[] = ",,,";
  char delim[] = ",";
  char* t1 = s21_strtok(str_s21, delim);
  char* t2 = strtok(str_std, delim);
  ck_assert_ptr_eq(t1, t2);
}
END_TEST

int main(void) {
  Suite* s = suite_create("s21_string");
  TCase* tc = tcase_create("basic");
  SRunner* sr = srunner_create(s);
  tcase_add_test(tc, test_s21_strlen_hello_5);
  tcase_add_test(tc, test_s21_strlen_0);
  tcase_add_test(tc, test_s21_strlen__1);
  tcase_add_test(tc, test_s21_strlen_hel_0_lo_3);

  tcase_add_test(tc, test_s21_memchr_hello_h);
  tcase_add_test(tc, test_s21_memchr_hello_o);
  tcase_add_test(tc, test_s21_memchr_n_3);
  tcase_add_test(tc, test_s21_memchr_zero_byte);

  tcase_add_test(tc, test_s21_memcmp_hello_hello);
  tcase_add_test(tc, test_s21_memcmp_hello_help);
  tcase_add_test(tc, test_s21_memcmp_help_hello);
  tcase_add_test(tc, test_s21_memcmp_n_zero);
  tcase_add_test(tc, test_s21_memcmp_help_hello_n_3);

  tcase_add_test(tc, test_s21_memcpy_hello);
  tcase_add_test(tc, test_s21_memcpy_return_ptr);
  tcase_add_test(tc, test_s21_memcpy_he0llo);

  tcase_add_test(tc, test_S21_memset_d_in_hello_n_3);
  tcase_add_test(tc, test_S21_memset_d_in_hello_n_0);
  tcase_add_test(tc, test_S21_memset___in_hello_n_5);

  tcase_add_test(tc, test_s21_strncat_hello_world_n_6);
  tcase_add_test(tc, test_s21_strncat_short_ab_n_5);
  tcase_add_test(tc, test_s21_strncat_n_zero);

  tcase_add_test(tc, test_s21_strchr_hello_l);
  tcase_add_test(tc, test_s21_strchr_hello_v);
  tcase_add_test(tc, test_s21_strchr_hello_terminator_0);

  tcase_add_test(tc, test_s21_strncmp_hello_hello);
  tcase_add_test(tc, test_s21_strncmp_hello_help);
  tcase_add_test(tc, test_s21_strncmp_hello_hello_n_10);
  tcase_add_test(tc, test_s21_strncmp_hello_banana_n_0);

  tcase_add_test(tc, test_s21_strncpy_hello_n_10);
  tcase_add_test(tc, test_s21_strncpy_hello_n_4);
  tcase_add_test(tc, test_s21_strncpy_hello_n_0);

  tcase_add_test(tc, test_s21_strcspn_hello__);
  tcase_add_test(tc, test_s21_strcspn_hello_apple_);
  tcase_add_test(tc, test_s21_strcspn___apple_);

  tcase_add_test(tc, test_s21_strerror_errno_5);
  tcase_add_test(tc, test_s21_strerror_errno_258);
  tcase_add_test(tc, test_s21_strerror_errno_minus_5);

  tcase_add_test(tc, test_s21_strpbrk_hello_world);
  tcase_add_test(tc, test_s21_strpbrk___world);
  tcase_add_test(tc, test_s21_strpbrk_hello___);

  tcase_add_test(tc, test_s21_strrchr_hello_l);
  tcase_add_test(tc, test_s21_strrchr_hello_0);
  tcase_add_test(tc, test_s21_strrchr_hello_z);

  tcase_add_test(tc, test_s21_strstr_hello_ell);
  tcase_add_test(tc, test_s21_strstr_ell_hello);
  tcase_add_test(tc, test_s21_strstr_hello);

  tcase_add_test(tc, test_s21_strtok_basic);
  tcase_add_test(tc, test_s21_strtok_multiple_delims);
  tcase_add_test(tc, test_s21_strtok_only_delims);

  suite_add_tcase(s, tc);
  srunner_run_all(sr, CK_NORMAL);
  int failed = srunner_ntests_failed(sr);
  srunner_free(sr);
  return failed == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}

static int sign(int x) {
  int rc = 0;
  if (x < 0) {
    rc = -1;
  }
  if (x > 0) {
    rc = 1;
  }
  return rc;
}