#ifndef SRC_S21_DECIMAL_H_
#define SRC_S21_DECIMAL_H_

#include <limits.h>
#include <math.h>
#include <stdio.h>

typedef struct {
  unsigned int bits[4];
} s21_decimal;

typedef union {
  int ui;
  float fl;
} fbits;

#define S21_MAX_UINT 4294967295

#include "./arithmetics/s21_arithmetics.h"
#include "./comparison/s21_comparison.h"
#include "./convertors/s21_convertors.h"
#include "./helper_functions/s21_auxiliary.h"
#include "./other/s21_other.h"

#endif  //  SRC_S21_DECIMAL_H_
