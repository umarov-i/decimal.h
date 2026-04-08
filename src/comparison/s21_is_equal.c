#include "../s21_decimal.h"

int s21_is_equal(s21_decimal value_1, s21_decimal value_2) {
  if (isNull(value_1) && isNull(value_2)) {
    return 1;
  }

  if (getSign(value_1) != getSign(value_2)) {
    return 0;
  }

  alignmentScale(&value_1, &value_2);

  int res = 1;
  if (value_1.bits[0] != value_2.bits[0] ||
      value_1.bits[1] != value_2.bits[1] ||
      value_1.bits[2] != value_2.bits[2]) {
    res = 0;
  }

  return res;
}