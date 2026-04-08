#include "../s21_decimal.h"

int s21_is_less(s21_decimal value_1, s21_decimal value_2) {
  int res = 0;
  int sign1 = getSign(value_1);
  int sign2 = getSign(value_2);

  if (isNull(value_1) && isNull(value_2)) {
    res = 0;
  } else if (sign1 != sign2) {
    res = (sign1 == 1) ? 1 : 0;
  } else {
    alignmentScale(&value_1, &value_2);
    for (int i = 95; i >= 0; i--) {
      int bit1 = getBit(value_1, i);
      int bit2 = getBit(value_2, i);

      if (bit1 != bit2) {
        if (bit1 < bit2) {
          res = (sign1 == 0) ? 1 : 0;
        } else {
          res = (sign1 == 0) ? 0 : 1;
        }
        return res;
      }
    }
    res = 0;
  }

  return res;
}