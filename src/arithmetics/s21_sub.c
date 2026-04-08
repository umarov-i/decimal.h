#include "../s21_decimal.h"

int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  s21_reset(result);
  int status = 0;
  int sign_1 = getSign(value_1);
  int sign_2 = getSign(value_2);

  if (sign_1 != sign_2) {
    s21_decimal temp_val2 = value_2;
    setSign(&temp_val2, sign_1);
    status = s21_add(value_1, temp_val2, result);
  } else {
    alignmentScale(&value_1, &value_2);

    s21_decimal abs_1 = value_1;
    setSign(&abs_1, 0);
    s21_decimal abs_2 = value_2;
    setSign(&abs_2, 0);

    if (s21_is_greater_or_equal(abs_1, abs_2)) {
      s21_decimal inverted_2 = *convert(&abs_2);
      addBit(abs_1, inverted_2, result);

      setSign(result, sign_1);
      setScale(result, getScale(value_1));

    } else {
      s21_decimal inverted_1 = *convert(&abs_1);
      addBit(abs_2, inverted_1, result);

      setSign(result, !sign_1);
      setScale(result, getScale(value_1));
    }
  }
  return status;
}
