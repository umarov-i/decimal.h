#include "../s21_decimal.h"

int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  s21_reset(result);
  int status = 0;
  int sign_1 = getSign(value_1);
  int sign_2 = getSign(value_2);

  if (sign_1 != sign_2) {
    if (sign_1 == 1) {
      status = s21_sub(value_2, *setSign(&value_1, 0), result);
    } else {
      status = s21_sub(value_1, *setSign(&value_2, 0), result);
    }
  } else {
    alignmentScale(&value_1, &value_2);

    int overflow = addBit(value_1, value_2, result);

    if (overflow) {
      int scale = getScale(value_1);

      if (scale == 0) {
        status = (sign_1 == 1) ? 2 : 1;
        s21_reset(result);
      } else {
        s21_bank_rounding(&value_1, 1);
        s21_bank_rounding(&value_2, 1);

        status = s21_add(value_1, value_2, result);
      }
    } else {
      setSign(result, sign_1);
      setScale(result, getScale(value_1));
    }
  }
  return status;
}
