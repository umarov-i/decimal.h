#include "../s21_decimal.h"

int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  s21_reset(result);
  int res = 0;

  if (isNull(value_2)) return 3;

  if (isNull(value_1)) return 0;

  int sign = getSign(value_1) != getSign(value_2);
  setSign(&value_1, 0);
  setSign(&value_2, 0);

  int current_scale = getScale(value_1) - getScale(value_2);

  setScale(&value_1, 0);
  setScale(&value_2, 0);

  s21_decimal dividend = value_1;
  s21_decimal divisor = value_2;
  s21_decimal quotient = {0};

  s21_decimal ten = {{10, 0, 0, 0}};

  while (current_scale < 29) {
    s21_decimal temp = dividend;
    if (s21_mul(temp, ten, &temp) == 0) {
      dividend = temp;
      current_scale++;
    } else {
      break;
    }
  }

  s21_decimal tmp_rem = {0};
  s21_decimal tmp_quo = {0};
  for (int i = getBitLast(dividend); i >= 0; i--) {
    leftShift(&tmp_rem, 1);
    if (getBit(dividend, i)) setBit(&tmp_rem, 0, 1);

    leftShift(&tmp_quo, 1);
    if (s21_is_greater_or_equal(tmp_rem, divisor)) {
      s21_sub(tmp_rem, divisor, &tmp_rem);
      setBit(&tmp_quo, 0, 1);
    }
  }
  quotient = tmp_quo;

  if (current_scale < 0) {
    res = sign ? 2 : 1;
  } else {
    if (current_scale > 28) {
      int diff = current_scale - 28;
      s21_bank_rounding(&quotient, diff);
      current_scale = 28;
    }

    *result = quotient;
    setScale(result, current_scale);
    setSign(result, sign);
  }

  return res;
}
