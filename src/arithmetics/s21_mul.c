#include "../s21_decimal.h"

int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  s21_reset(result);
  int res = 0;

  if (isNull(value_1) || isNull(value_2)) {
    return 0;
  }

  int sign = getSign(value_1) != getSign(value_2);
  int scale = getScale(value_1) + getScale(value_2);

  s21_decimal temp_res = {0};
  int overflow = 0;

  setSign(&value_1, 0);
  setSign(&value_2, 0);
  setScale(&value_1, 0);
  setScale(&value_2, 0);

  int last_bit_2 = getBitLast(value_2);

  for (int i = 0; i <= last_bit_2; i++) {
    if (getBit(value_2, i)) {
      s21_decimal shifted_v1 = value_1;

      int last_bit_1 = getBitLast(shifted_v1);
      if (last_bit_1 + i > 95) {
        overflow = 1;
        break;
      }

      leftShift(&shifted_v1, i);

      if (addBit(temp_res, shifted_v1, &temp_res)) {
        overflow = 1;
        break;
      }
    }
  }

  if (overflow || scale > 28) {
    if (getScale(value_1) > 0 || getScale(value_2) > 0 || scale > 28) {
      res = sign ? 2 : 1;
    } else {
      res = sign ? 2 : 1;
    }
  } else {
    *result = temp_res;
    setScale(result, scale);
    setSign(result, sign);
  }

  return res;
}