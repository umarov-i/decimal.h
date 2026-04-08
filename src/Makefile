CFLAGS = -Wall -Wextra -Werror -pedantic -std=c11
GCOVFLAGS = -fprofile-arcs -ftest-coverage

HEADERS = s21_decimal.h \
          arithmetics/s21_arithmetics.h \
          comparison/s21_comparison.h \
          convertors/s21_convertors.h \
          helper_functions/s21_auxiliary.h \
          other/s21_other.h

SOURCES_ALL = \
    helper_functions/s21_auxiliary.c \
    arithmetics/s21_add.c \
    arithmetics/s21_div.c \
    arithmetics/s21_mod.c \
    arithmetics/s21_mul.c \
    arithmetics/s21_sub.c \
    comparison/s21_is_equal.c \
    comparison/s21_is_greater.c \
    comparison/s21_is_greater_or_equal.c \
    comparison/s21_is_less.c \
    comparison/s21_is_less_or_equal.c \
    comparison/s21_is_not_equal.c \
    convertors/s21_from_decimal_to_float.c \
    convertors/s21_from_decimal_to_int.c \
    convertors/s21_from_float_to_decimal.c \
    convertors/s21_from_int_to_decimal.c \
    other/s21_copy.c \
    other/s21_floor.c \
    other/s21_negate.c \
    other/s21_reset.c \
    other/s21_round.c \
    other/s21_truncate.c

OBJ_LIBRARY := $(patsubst %.c, %.o, $(SOURCES_ALL))

%.o: %.c $(HEADERS)
	gcc $(CFLAGS) -c $< -o $@

all: s21_decimal.a test gcov_report

s21_decimal.a: $(OBJ_LIBRARY) $(HEADERS)
	ar rcs s21_decimal.a $(OBJ_LIBRARY)
	ranlib s21_decimal.a
	rm -rf ./*/*.o

test: s21_decimal.a test/main.c
	gcc $(CFLAGS) test/main.c s21_decimal.a -o test.out -lm -lcheck -lsubunit
	./test.out

gcov_report:
	$(MAKE) clean
	$(MAKE) OBJ_LIBRARY="$(patsubst %.c, %.o, $(SOURCES_ALL))" CFLAGS="$(CFLAGS) $(GCOVFLAGS)" s21_decimal.a
	gcc $(GCOVFLAGS) test/main.c s21_decimal.a -o report.out -lm -lcheck -lsubunit
	./report.out
	gcov -f $(SOURCES_ALL)
	lcov -t "gcov_report" -o Coverage_Report.info -c -d .
	genhtml -o ./report Coverage_Report.info
	xdg-open ./report/index-sort-f.html || true


check:
	clang-format -n ./*/*.c
	clang-format -i ./*/*.c

rebuild: clean all

valgrind: test
	valgrind --tool=memcheck --leak-check=yes ./test.out

clean:
	find . -name "*.o" -delete
	find . -name "*.a" -delete
	find . -name "*.gcno" -delete
	find . -name "*.gcda" -delete
	find . -name "*.info" -delete
	find . -name "*.out" -delete
	find . -name "*.gcov" -delete
	rm -rf ./report
