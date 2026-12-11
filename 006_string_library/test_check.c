#include <check.h>
#include <stdlib.h>

#include "s21_string.h"

START_TEST(test_strlen_hello_5) { ck_assert_int_eq(s21_strlen("hello"), 5); }
END_TEST
START_TEST(test_strlen_0) { ck_assert_int_eq(s21_strlen(""), 0); }
END_TEST
START_TEST(test_strlen__1) { ck_assert_int_eq(s21_strlen(" "), 1); }
END_TEST

int main(void) {
  Suite* s = suite_create("s21_strlen");
  TCase* tc = tcase_create("basic");
  SRunner* sr = srunner_create(s);
  tcase_add_test(tc, test_strlen_hello_5);
  tcase_add_test(tc, test_strlen_0);
  tcase_add_test(tc, test_strlen__1);
  suite_add_tcase(s, tc);
  srunner_run_all(sr, CK_NORMAL);
  int failed = srunner_ntests_failed(sr);
  srunner_free(sr);
  return failed == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}