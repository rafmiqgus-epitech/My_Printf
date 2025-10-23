/*
** EPITECH PROJECT, 2025
** quick_length_dispatch_test.c
** File description:
** Exhaustive unit tests for length handlers
*/

#include <criterion/criterion.h>
#include "../include/my_printf.h"
#include <stdarg.h>
#include <string.h>
#include <limits.h>
#include <float.h>
#include <stdint.h>

static spec_t create_spec(const char *length, char specifier)
{
    spec_t spec = {0};
    strcpy(spec.length, length);
    spec.specifier = specifier;
    spec.precision = 6; // Default precision for floats
    return spec;
}

static char *test_length_handler(spec_t spec, ...)
{
    va_list args;
    va_start(args, spec);
    char *result = length_handler(&spec, args, 0);
    va_end(args);
    return result;
}

// Default length tests (no length modifier)

Test(default_length, d_specifier)
{
    spec_t spec = create_spec("", 'd');
    cr_assert_str_eq(test_length_handler(spec, 0), "0");
    cr_assert_str_eq(test_length_handler(spec, 1), "1");
    cr_assert_str_eq(test_length_handler(spec, -1), "-1");
    cr_assert_str_eq(test_length_handler(spec, 42), "42");
    cr_assert_str_eq(test_length_handler(spec, -42), "-42");
    cr_assert_str_eq(test_length_handler(spec, INT_MAX), "2147483647");
    cr_assert_str_eq(test_length_handler(spec, INT_MIN), "-2147483648");
}

Test(default_length, i_specifier)
{
    spec_t spec = create_spec("", 'i');
    cr_assert_str_eq(test_length_handler(spec, 0), "0");
    cr_assert_str_eq(test_length_handler(spec, 1), "1");
    cr_assert_str_eq(test_length_handler(spec, -1), "-1");
    cr_assert_str_eq(test_length_handler(spec, 42), "42");
    cr_assert_str_eq(test_length_handler(spec, -42), "-42");
    cr_assert_str_eq(test_length_handler(spec, INT_MAX), "2147483647");
    cr_assert_str_eq(test_length_handler(spec, INT_MIN), "-2147483648");
}

Test(default_length, u_specifier)
{
    spec_t spec = create_spec("", 'u');
    cr_assert_str_eq(test_length_handler(spec, 0U), "0");
    cr_assert_str_eq(test_length_handler(spec, 1U), "1");
    cr_assert_str_eq(test_length_handler(spec, 42U), "42");
    cr_assert_str_eq(test_length_handler(spec, UINT_MAX), "4294967295");
}

Test(default_length, o_specifier)
{
    spec_t spec = create_spec("", 'o');
    cr_assert_str_eq(test_length_handler(spec, 0U), "0");
    cr_assert_str_eq(test_length_handler(spec, 1U), "1");
    cr_assert_str_eq(test_length_handler(spec, 7U), "7");
    cr_assert_str_eq(test_length_handler(spec, 8U), "10");
    cr_assert_str_eq(test_length_handler(spec, 42U), "52");
}

Test(default_length, x_specifier)
{
    spec_t spec = create_spec("", 'x');
    cr_assert_str_eq(test_length_handler(spec, 0U), "0");
    cr_assert_str_eq(test_length_handler(spec, 1U), "1");
    cr_assert_str_eq(test_length_handler(spec, 10U), "a");
    cr_assert_str_eq(test_length_handler(spec, 15U), "f");
    cr_assert_str_eq(test_length_handler(spec, 255U), "ff");
}

Test(default_length, X_specifier)
{
    spec_t spec = create_spec("", 'X');
    cr_assert_str_eq(test_length_handler(spec, 0U), "0");
    cr_assert_str_eq(test_length_handler(spec, 1U), "1");
    cr_assert_str_eq(test_length_handler(spec, 10U), "A");
    cr_assert_str_eq(test_length_handler(spec, 15U), "F");
    cr_assert_str_eq(test_length_handler(spec, 255U), "FF");
}

Test(default_length, f_specifier)
{
    spec_t spec = create_spec("", 'f');
    cr_assert_str_eq(test_length_handler(spec, 0.0), "0.000000");
    cr_assert_str_eq(test_length_handler(spec, 1.0), "1.000000");
    cr_assert_str_eq(test_length_handler(spec, -1.0), "-1.000000");
    cr_assert_str_eq(test_length_handler(spec, 123.456), "123.456000");
    cr_assert_str_eq(test_length_handler(spec, -123.456), "-123.456000");
    char *dbl_max_result = test_length_handler(spec, DBL_MAX);
    cr_assert_str_eq(dbl_max_result,
        "179769313486231570814527423731704356798070567525844996598917476803157260780028538760589558632766878171540458953514382464234321326889464182768467546703537516986049910576551282076245490090389328944075868508455133942304583236903222948165808559332123348274797826204144723168738177180919299881250404026184124858368.000000");
}

Test(default_length, F_specifier)
{
    spec_t spec = create_spec("", 'F');
    cr_assert_str_eq(test_length_handler(spec, 0.0), "0.000000");
    cr_assert_str_eq(test_length_handler(spec, 1.0), "1.000000");
    cr_assert_str_eq(test_length_handler(spec, -1.0), "-1.000000");
    cr_assert_str_eq(test_length_handler(spec, 123.456), "123.456000");
}

Test(default_length, e_specifier)
{
    spec_t spec = create_spec("", 'e');
    cr_assert_str_eq(test_length_handler(spec, 0.0), "0.000000e+00");
    cr_assert_str_eq(test_length_handler(spec, 1.0), "1.000000e+00");
    cr_assert_str_eq(test_length_handler(spec, -1.0), "-1.000000e+00");
    cr_assert_str_eq(test_length_handler(spec, 123.456), "1.234560e+02");
}

Test(default_length, E_specifier)
{
    spec_t spec = create_spec("", 'E');
    cr_assert_str_eq(test_length_handler(spec, 0.0), "0.000000E+00");
    cr_assert_str_eq(test_length_handler(spec, 1.0), "1.000000E+00");
    cr_assert_str_eq(test_length_handler(spec, -1.0), "-1.000000E+00");
    cr_assert_str_eq(test_length_handler(spec, 123.456), "1.234560E+02");
}

Test(default_length, g_specifier)
{
    spec_t spec = create_spec("", 'g');
    cr_assert_str_eq(test_length_handler(spec, 0.0), "0");
    cr_assert_str_eq(test_length_handler(spec, 1.0), "1");
    cr_assert_str_eq(test_length_handler(spec, -1.0), "-1");
    cr_assert_str_eq(test_length_handler(spec, 123.456), "123.456");
    cr_assert_str_eq(test_length_handler(spec, 0.000001), "1e-06");
}

Test(default_length, G_specifier)
{
    spec_t spec = create_spec("", 'G');
    cr_assert_str_eq(test_length_handler(spec, 0.0), "0");
    cr_assert_str_eq(test_length_handler(spec, 1.0), "1");
    cr_assert_str_eq(test_length_handler(spec, -1.0), "-1");
    cr_assert_str_eq(test_length_handler(spec, 123.456), "123.456");
    cr_assert_str_eq(test_length_handler(spec, 0.000001), "1E-06");
}

Test(default_length, a_specifier)
{
    spec_t spec = create_spec("", 'a');
    cr_assert_str_eq(test_length_handler(spec, 0.0), "0x0p+0");
    cr_assert_str_eq(test_length_handler(spec, 1.0), "0x1p+0");
    cr_assert_str_eq(test_length_handler(spec, -1.0), "-0x1p+0");
    cr_assert_str_eq(test_length_handler(spec, 123.456), "0x1.edd2f2p+6");
}

Test(default_length, A_specifier)
{
    spec_t spec = create_spec("", 'A');
    cr_assert_str_eq(test_length_handler(spec, 0.0), "0X0P+0");
    cr_assert_str_eq(test_length_handler(spec, 1.0), "0X1P+0");
    cr_assert_str_eq(test_length_handler(spec, -1.0), "-0X1P+0");
    cr_assert_str_eq(test_length_handler(spec, 123.456), "0X1.EDD2F2P+6");
}

// hh length tests

Test(hh_length, d_specifier)
{
    spec_t spec = create_spec("hh", 'd');
    cr_assert_str_eq(test_length_handler(spec, (signed char)0), "0");
    cr_assert_str_eq(test_length_handler(spec, (signed char)1), "1");
    cr_assert_str_eq(test_length_handler(spec, (signed char)-1), "-1");
    cr_assert_str_eq(test_length_handler(spec, (signed char)127), "127");
    cr_assert_str_eq(test_length_handler(spec, (signed char)-128), "-128");
}

Test(hh_length, i_specifier)
{
    spec_t spec = create_spec("hh", 'i');
    cr_assert_str_eq(test_length_handler(spec, (signed char)0), "0");
    cr_assert_str_eq(test_length_handler(spec, (signed char)1), "1");
    cr_assert_str_eq(test_length_handler(spec, (signed char)-1), "-1");
    cr_assert_str_eq(test_length_handler(spec, (signed char)127), "127");
    cr_assert_str_eq(test_length_handler(spec, (signed char)-128), "-128");
}

Test(hh_length, u_specifier)
{
    spec_t spec = create_spec("hh", 'u');
    cr_assert_str_eq(test_length_handler(spec, (unsigned char)0), "0");
    cr_assert_str_eq(test_length_handler(spec, (unsigned char)1), "1");
    cr_assert_str_eq(test_length_handler(spec, (unsigned char)255), "255");
}

Test(hh_length, o_specifier)
{
    spec_t spec = create_spec("hh", 'o');
    cr_assert_str_eq(test_length_handler(spec, (unsigned char)0), "0");
    cr_assert_str_eq(test_length_handler(spec, (unsigned char)1), "1");
    cr_assert_str_eq(test_length_handler(spec, (unsigned char)7), "7");
    cr_assert_str_eq(test_length_handler(spec, (unsigned char)8), "10");
}

Test(hh_length, x_specifier)
{
    spec_t spec = create_spec("hh", 'x');
    cr_assert_str_eq(test_length_handler(spec, (unsigned char)0), "0");
    cr_assert_str_eq(test_length_handler(spec, (unsigned char)1), "1");
    cr_assert_str_eq(test_length_handler(spec, (unsigned char)10), "a");
    cr_assert_str_eq(test_length_handler(spec, (unsigned char)15), "f");
    cr_assert_str_eq(test_length_handler(spec, (unsigned char)255), "ff");
}

Test(hh_length, X_specifier)
{
    spec_t spec = create_spec("hh", 'X');
    cr_assert_str_eq(test_length_handler(spec, (unsigned char)0), "0");
    cr_assert_str_eq(test_length_handler(spec, (unsigned char)1), "1");
    cr_assert_str_eq(test_length_handler(spec, (unsigned char)10), "A");
    cr_assert_str_eq(test_length_handler(spec, (unsigned char)15), "F");
    cr_assert_str_eq(test_length_handler(spec, (unsigned char)255), "FF");
}

// h length tests

Test(h_length, d_specifier)
{
    spec_t spec = create_spec("h", 'd');
    cr_assert_str_eq(test_length_handler(spec, (short)0), "0");
    cr_assert_str_eq(test_length_handler(spec, (short)1), "1");
    cr_assert_str_eq(test_length_handler(spec, (short)-1), "-1");
    cr_assert_str_eq(test_length_handler(spec, (short)32767), "32767");
    cr_assert_str_eq(test_length_handler(spec, (short)-32768), "-32768");
}

Test(h_length, i_specifier)
{
    spec_t spec = create_spec("h", 'i');
    cr_assert_str_eq(test_length_handler(spec, (short)0), "0");
    cr_assert_str_eq(test_length_handler(spec, (short)1), "1");
    cr_assert_str_eq(test_length_handler(spec, (short)-1), "-1");
    cr_assert_str_eq(test_length_handler(spec, (short)32767), "32767");
    cr_assert_str_eq(test_length_handler(spec, (short)-32768), "-32768");
}

Test(h_length, u_specifier)
{
    spec_t spec = create_spec("h", 'u');
    cr_assert_str_eq(test_length_handler(spec, (unsigned short)0), "0");
    cr_assert_str_eq(test_length_handler(spec, (unsigned short)1), "1");
    cr_assert_str_eq(test_length_handler(spec, (unsigned short)65535), "65535");
}

Test(h_length, o_specifier)
{
    spec_t spec = create_spec("h", 'o');
    cr_assert_str_eq(test_length_handler(spec, (unsigned short)0), "0");
    cr_assert_str_eq(test_length_handler(spec, (unsigned short)1), "1");
    cr_assert_str_eq(test_length_handler(spec, (unsigned short)7), "7");
    cr_assert_str_eq(test_length_handler(spec, (unsigned short)8), "10");
}

Test(h_length, x_specifier)
{
    spec_t spec = create_spec("h", 'x');
    cr_assert_str_eq(test_length_handler(spec, (unsigned short)0), "0");
    cr_assert_str_eq(test_length_handler(spec, (unsigned short)1), "1");
    cr_assert_str_eq(test_length_handler(spec, (unsigned short)10), "a");
    cr_assert_str_eq(test_length_handler(spec, (unsigned short)15), "f");
    cr_assert_str_eq(test_length_handler(spec, (unsigned short)255), "ff");
}

Test(h_length, X_specifier)
{
    spec_t spec = create_spec("h", 'X');
    cr_assert_str_eq(test_length_handler(spec, (unsigned short)0), "0");
    cr_assert_str_eq(test_length_handler(spec, (unsigned short)1), "1");
    cr_assert_str_eq(test_length_handler(spec, (unsigned short)10), "A");
    cr_assert_str_eq(test_length_handler(spec, (unsigned short)15), "F");
    cr_assert_str_eq(test_length_handler(spec, (unsigned short)255), "FF");
}

// l length tests

Test(l_length, d_specifier)
{
    spec_t spec = create_spec("l", 'd');
    cr_assert_str_eq(test_length_handler(spec, (long)0), "0");
    cr_assert_str_eq(test_length_handler(spec, (long)1), "1");
    cr_assert_str_eq(test_length_handler(spec, (long)-1), "-1");
    cr_assert_str_eq(test_length_handler(spec, (long)LONG_MAX), "9223372036854775807");
    cr_assert_str_eq(test_length_handler(spec, (long)LONG_MIN), "-9223372036854775808");
}

Test(l_length, i_specifier)
{
    spec_t spec = create_spec("l", 'i');
    cr_assert_str_eq(test_length_handler(spec, (long)0), "0");
    cr_assert_str_eq(test_length_handler(spec, (long)1), "1");
    cr_assert_str_eq(test_length_handler(spec, (long)-1), "-1");
    cr_assert_str_eq(test_length_handler(spec, (long)LONG_MAX), "9223372036854775807");
    cr_assert_str_eq(test_length_handler(spec, (long)LONG_MIN), "-9223372036854775808");
}

Test(l_length, u_specifier)
{
    spec_t spec = create_spec("l", 'u');
    cr_assert_str_eq(test_length_handler(spec, (unsigned long)0), "0");
    cr_assert_str_eq(test_length_handler(spec, (unsigned long)1), "1");
    cr_assert_str_eq(test_length_handler(spec, (unsigned long)ULONG_MAX), "18446744073709551615");
}

Test(l_length, o_specifier)
{
    spec_t spec = create_spec("l", 'o');
    cr_assert_str_eq(test_length_handler(spec, (unsigned long)0), "0");
    cr_assert_str_eq(test_length_handler(spec, (unsigned long)1), "1");
    cr_assert_str_eq(test_length_handler(spec, (unsigned long)7), "7");
    cr_assert_str_eq(test_length_handler(spec, (unsigned long)8), "10");
}

Test(l_length, x_specifier)
{
    spec_t spec = create_spec("l", 'x');
    cr_assert_str_eq(test_length_handler(spec, (unsigned long)0), "0");
    cr_assert_str_eq(test_length_handler(spec, (unsigned long)1), "1");
    cr_assert_str_eq(test_length_handler(spec, (unsigned long)10), "a");
    cr_assert_str_eq(test_length_handler(spec, (unsigned long)15), "f");
    cr_assert_str_eq(test_length_handler(spec, (unsigned long)255), "ff");
}

Test(l_length, X_specifier)
{
    spec_t spec = create_spec("l", 'X');
    cr_assert_str_eq(test_length_handler(spec, (unsigned long)0), "0");
    cr_assert_str_eq(test_length_handler(spec, (unsigned long)1), "1");
    cr_assert_str_eq(test_length_handler(spec, (unsigned long)10), "A");
    cr_assert_str_eq(test_length_handler(spec, (unsigned long)15), "F");
    cr_assert_str_eq(test_length_handler(spec, (unsigned long)255), "FF");
}

Test(l_length, f_specifier)
{
    spec_t spec = create_spec("l", 'f');
    cr_assert_str_eq(test_length_handler(spec, (double)0.0), "0.000000");
    cr_assert_str_eq(test_length_handler(spec, (double)1.0), "1.000000");
    cr_assert_str_eq(test_length_handler(spec, (double)-1.0), "-1.000000");
    cr_assert_str_eq(test_length_handler(spec, (double)123.456), "123.456000");
}

Test(l_length, F_specifier)
{
    spec_t spec = create_spec("l", 'F');
    cr_assert_str_eq(test_length_handler(spec, (double)0.0), "0.000000");
    cr_assert_str_eq(test_length_handler(spec, (double)1.0), "1.000000");
    cr_assert_str_eq(test_length_handler(spec, (double)-1.0), "-1.000000");
    cr_assert_str_eq(test_length_handler(spec, (double)123.456), "123.456000");
}

Test(l_length, e_specifier)
{
    spec_t spec = create_spec("l", 'e');
    cr_assert_str_eq(test_length_handler(spec, (double)0.0), "0.000000e+00");
    cr_assert_str_eq(test_length_handler(spec, (double)1.0), "1.000000e+00");
    cr_assert_str_eq(test_length_handler(spec, (double)-1.0), "-1.000000e+00");
    cr_assert_str_eq(test_length_handler(spec, (double)123.456), "1.234560e+02");
}

Test(l_length, E_specifier)
{
    spec_t spec = create_spec("l", 'E');
    cr_assert_str_eq(test_length_handler(spec, (double)0.0), "0.000000E+00");
    cr_assert_str_eq(test_length_handler(spec, (double)1.0), "1.000000E+00");
    cr_assert_str_eq(test_length_handler(spec, (double)-1.0), "-1.000000E+00");
    cr_assert_str_eq(test_length_handler(spec, (double)123.456), "1.234560E+02");
}

Test(l_length, g_specifier)
{
    spec_t spec = create_spec("l", 'g');
    cr_assert_str_eq(test_length_handler(spec, (double)0.0), "0");
    cr_assert_str_eq(test_length_handler(spec, (double)1.0), "1");
    cr_assert_str_eq(test_length_handler(spec, (double)-1.0), "-1");
    cr_assert_str_eq(test_length_handler(spec, (double)123.456), "123.456");
    cr_assert_str_eq(test_length_handler(spec, (double)0.000001), "1e-06");
}

Test(l_length, G_specifier)
{
    spec_t spec = create_spec("l", 'G');
    cr_assert_str_eq(test_length_handler(spec, (double)0.0), "0");
    cr_assert_str_eq(test_length_handler(spec, (double)1.0), "1");
    cr_assert_str_eq(test_length_handler(spec, (double)-1.0), "-1");
    cr_assert_str_eq(test_length_handler(spec, (double)123.456), "123.456");
    cr_assert_str_eq(test_length_handler(spec, (double)0.000001), "1E-06");
}

Test(l_length, a_specifier)
{
    spec_t spec = create_spec("l", 'a');
    cr_assert_str_eq(test_length_handler(spec, (double)0.0), "0x0p+0");
    cr_assert_str_eq(test_length_handler(spec, (double)1.0), "0x1p+0");
    cr_assert_str_eq(test_length_handler(spec, (double)-1.0), "-0x1p+0");
    cr_assert_str_eq(test_length_handler(spec, (double)123.456), "0x1.edd2f2p+6");
}

Test(l_length, A_specifier)
{
    spec_t spec = create_spec("l", 'A');
    cr_assert_str_eq(test_length_handler(spec, (double)0.0), "0X0P+0");
    cr_assert_str_eq(test_length_handler(spec, (double)1.0), "0X1P+0");
    cr_assert_str_eq(test_length_handler(spec, (double)-1.0), "-0X1P+0");
    cr_assert_str_eq(test_length_handler(spec, (double)123.456), "0X1.EDD2F2P+6");
}

// ll length tests

Test(ll_length, d_specifier)
{
    spec_t spec = create_spec("ll", 'd');
    cr_assert_str_eq(test_length_handler(spec, (long long)0), "0");
    cr_assert_str_eq(test_length_handler(spec, (long long)1), "1");
    cr_assert_str_eq(test_length_handler(spec, (long long)-1), "-1");
    cr_assert_str_eq(test_length_handler(spec, (long long)LLONG_MAX), "9223372036854775807");
    cr_assert_str_eq(test_length_handler(spec, (long long)LLONG_MIN), "-9223372036854775808");
}

Test(ll_length, i_specifier)
{
    spec_t spec = create_spec("ll", 'i');
    cr_assert_str_eq(test_length_handler(spec, (long long)0), "0");
    cr_assert_str_eq(test_length_handler(spec, (long long)1), "1");
    cr_assert_str_eq(test_length_handler(spec, (long long)-1), "-1");
    cr_assert_str_eq(test_length_handler(spec, (long long)LLONG_MAX), "9223372036854775807");
    cr_assert_str_eq(test_length_handler(spec, (long long)LLONG_MIN), "-9223372036854775808");
}

Test(ll_length, u_specifier)
{
    spec_t spec = create_spec("ll", 'u');
    cr_assert_str_eq(test_length_handler(spec, (unsigned long long)0), "0");
    cr_assert_str_eq(test_length_handler(spec, (unsigned long long)1), "1");
    cr_assert_str_eq(test_length_handler(spec, (unsigned long long)ULLONG_MAX), "18446744073709551615");
}

Test(ll_length, o_specifier)
{
    spec_t spec = create_spec("ll", 'o');
    cr_assert_str_eq(test_length_handler(spec, (unsigned long long)0), "0");
    cr_assert_str_eq(test_length_handler(spec, (unsigned long long)1), "1");
    cr_assert_str_eq(test_length_handler(spec, (unsigned long long)7), "7");
    cr_assert_str_eq(test_length_handler(spec, (unsigned long long)8), "10");
}

Test(ll_length, x_specifier)
{
    spec_t spec = create_spec("ll", 'x');
    cr_assert_str_eq(test_length_handler(spec, (unsigned long long)0), "0");
    cr_assert_str_eq(test_length_handler(spec, (unsigned long long)1), "1");
    cr_assert_str_eq(test_length_handler(spec, (unsigned long long)10), "a");
    cr_assert_str_eq(test_length_handler(spec, (unsigned long long)15), "f");
    cr_assert_str_eq(test_length_handler(spec, (unsigned long long)255), "ff");
}

Test(ll_length, X_specifier)
{
    spec_t spec = create_spec("ll", 'X');
    cr_assert_str_eq(test_length_handler(spec, (unsigned long long)0), "0");
    cr_assert_str_eq(test_length_handler(spec, (unsigned long long)1), "1");
    cr_assert_str_eq(test_length_handler(spec, (unsigned long long)10), "A");
    cr_assert_str_eq(test_length_handler(spec, (unsigned long long)15), "F");
    cr_assert_str_eq(test_length_handler(spec, (unsigned long long)255), "FF");
}

// j length tests

Test(j_length, d_specifier)
{
    spec_t spec = create_spec("j", 'd');
    cr_assert_str_eq(test_length_handler(spec, (intmax_t)0), "0");
    cr_assert_str_eq(test_length_handler(spec, (intmax_t)1), "1");
    cr_assert_str_eq(test_length_handler(spec, (intmax_t)-1), "-1");
    cr_assert_str_eq(test_length_handler(spec, (intmax_t)INTMAX_MAX), "9223372036854775807");
    cr_assert_str_eq(test_length_handler(spec, (intmax_t)INTMAX_MIN), "-9223372036854775808");
}

Test(j_length, i_specifier)
{
    spec_t spec = create_spec("j", 'i');
    cr_assert_str_eq(test_length_handler(spec, (intmax_t)0), "0");
    cr_assert_str_eq(test_length_handler(spec, (intmax_t)1), "1");
    cr_assert_str_eq(test_length_handler(spec, (intmax_t)-1), "-1");
    cr_assert_str_eq(test_length_handler(spec, (intmax_t)INTMAX_MAX), "9223372036854775807");
    cr_assert_str_eq(test_length_handler(spec, (intmax_t)INTMAX_MIN), "-9223372036854775808");
}

Test(j_length, u_specifier)
{
    spec_t spec = create_spec("j", 'u');
    cr_assert_str_eq(test_length_handler(spec, (uintmax_t)0), "0");
    cr_assert_str_eq(test_length_handler(spec, (uintmax_t)1), "1");
    cr_assert_str_eq(test_length_handler(spec, (uintmax_t)UINTMAX_MAX), "18446744073709551615");
}

Test(j_length, o_specifier)
{
    spec_t spec = create_spec("j", 'o');
    cr_assert_str_eq(test_length_handler(spec, (uintmax_t)0), "0");
    cr_assert_str_eq(test_length_handler(spec, (uintmax_t)1), "1");
    cr_assert_str_eq(test_length_handler(spec, (uintmax_t)7), "7");
    cr_assert_str_eq(test_length_handler(spec, (uintmax_t)8), "10");
}

Test(j_length, x_specifier)
{
    spec_t spec = create_spec("j", 'x');
    cr_assert_str_eq(test_length_handler(spec, (uintmax_t)0), "0");
    cr_assert_str_eq(test_length_handler(spec, (uintmax_t)1), "1");
    cr_assert_str_eq(test_length_handler(spec, (uintmax_t)10), "a");
    cr_assert_str_eq(test_length_handler(spec, (uintmax_t)15), "f");
    cr_assert_str_eq(test_length_handler(spec, (uintmax_t)255), "ff");
}

Test(j_length, X_specifier)
{
    spec_t spec = create_spec("j", 'X');
    cr_assert_str_eq(test_length_handler(spec, (uintmax_t)0), "0");
    cr_assert_str_eq(test_length_handler(spec, (uintmax_t)1), "1");
    cr_assert_str_eq(test_length_handler(spec, (uintmax_t)10), "A");
    cr_assert_str_eq(test_length_handler(spec, (uintmax_t)15), "F");
    cr_assert_str_eq(test_length_handler(spec, (uintmax_t)255), "FF");
}

// z length tests

Test(z_length, d_specifier)
{
    spec_t spec = create_spec("z", 'd');
    cr_assert_str_eq(test_length_handler(spec, (size_t)0), "0");
    cr_assert_str_eq(test_length_handler(spec, (size_t)1), "1");
    cr_assert_str_eq(test_length_handler(spec, (size_t)-1), "-1");
    cr_assert_str_eq(test_length_handler(spec, (size_t)SIZE_MAX), "18446744073709551615");
}

Test(z_length, i_specifier)
{
    spec_t spec = create_spec("z", 'i');
    cr_assert_str_eq(test_length_handler(spec, (size_t)0), "0");
    cr_assert_str_eq(test_length_handler(spec, (size_t)1), "1");
    cr_assert_str_eq(test_length_handler(spec, (size_t)-1), "-1");
    cr_assert_str_eq(test_length_handler(spec, (size_t)SIZE_MAX), "18446744073709551615");
}

Test(z_length, u_specifier)
{
    spec_t spec = create_spec("z", 'u');
    cr_assert_str_eq(test_length_handler(spec, (size_t)0), "0");
    cr_assert_str_eq(test_length_handler(spec, (size_t)1), "1");
    cr_assert_str_eq(test_length_handler(spec, (size_t)SIZE_MAX), "18446744073709551615");
}

Test(z_length, o_specifier)
{
    spec_t spec = create_spec("z", 'o');
    cr_assert_str_eq(test_length_handler(spec, (size_t)0), "0");
    cr_assert_str_eq(test_length_handler(spec, (size_t)1), "1");
    cr_assert_str_eq(test_length_handler(spec, (size_t)7), "7");
    cr_assert_str_eq(test_length_handler(spec, (size_t)8), "10");
}

Test(z_length, x_specifier)
{
    spec_t spec = create_spec("z", 'x');
    cr_assert_str_eq(test_length_handler(spec, (size_t)0), "0");
    cr_assert_str_eq(test_length_handler(spec, (size_t)1), "1");
    cr_assert_str_eq(test_length_handler(spec, (size_t)10), "a");
    cr_assert_str_eq(test_length_handler(spec, (size_t)15), "f");
    cr_assert_str_eq(test_length_handler(spec, (size_t)255), "ff");
}

Test(z_length, X_specifier)
{
    spec_t spec = create_spec("z", 'X');
    cr_assert_str_eq(test_length_handler(spec, (size_t)0), "0");
    cr_assert_str_eq(test_length_handler(spec, (size_t)1), "1");
    cr_assert_str_eq(test_length_handler(spec, (size_t)10), "A");
    cr_assert_str_eq(test_length_handler(spec, (size_t)15), "F");
    cr_assert_str_eq(test_length_handler(spec, (size_t)255), "FF");
}

// L length tests

Test(L_length, f_specifier)
{
    spec_t spec = create_spec("L", 'f');
    cr_assert_str_eq(test_length_handler(spec, (long double)0.0L), "0.000000");
    cr_assert_str_eq(test_length_handler(spec, (long double)1.0L), "1.000000");
    cr_assert_str_eq(test_length_handler(spec, (long double)-1.0L), "-1.000000");
    cr_assert_str_eq(test_length_handler(spec, (long double)123.456L), "123.456000");
}

Test(L_length, F_specifier)
{
    spec_t spec = create_spec("L", 'F');
    cr_assert_str_eq(test_length_handler(spec, (long double)0.0L), "0.000000");
    cr_assert_str_eq(test_length_handler(spec, (long double)1.0L), "1.000000");
    cr_assert_str_eq(test_length_handler(spec, (long double)-1.0L), "-1.000000");
    cr_assert_str_eq(test_length_handler(spec, (long double)123.456L), "123.456000");
}

Test(L_length, e_specifier)
{
    spec_t spec = create_spec("L", 'e');
    cr_assert_str_eq(test_length_handler(spec, (long double)0.0L), "0.000000e+00");
    cr_assert_str_eq(test_length_handler(spec, (long double)1.0L), "1.000000e+00");
    cr_assert_str_eq(test_length_handler(spec, (long double)-1.0L), "-1.000000e+00");
    cr_assert_str_eq(test_length_handler(spec, (long double)123.456L), "1.234560e+02");
}

Test(L_length, E_specifier)
{
    spec_t spec = create_spec("L", 'E');
    cr_assert_str_eq(test_length_handler(spec, (long double)0.0L), "0.000000E+00");
    cr_assert_str_eq(test_length_handler(spec, (long double)1.0L), "1.000000E+00");
    cr_assert_str_eq(test_length_handler(spec, (long double)-1.0L), "-1.000000E+00");
    cr_assert_str_eq(test_length_handler(spec, (long double)123.456L), "1.234560E+02");
}

Test(L_length, g_specifier)
{
    spec_t spec = create_spec("L", 'g');
    cr_assert_str_eq(test_length_handler(spec, (long double)0.0L), "0");
    cr_assert_str_eq(test_length_handler(spec, (long double)1.0L), "1");
    cr_assert_str_eq(test_length_handler(spec, (long double)-1.0L), "-1");
    cr_assert_str_eq(test_length_handler(spec, (long double)123.456L), "123.456");
    cr_assert_str_eq(test_length_handler(spec, (long double)0.000001L), "1e-06");
}

Test(L_length, G_specifier)
{
    spec_t spec = create_spec("L", 'G');
    cr_assert_str_eq(test_length_handler(spec, (long double)0.0L), "0");
    cr_assert_str_eq(test_length_handler(spec, (long double)1.0L), "1");
    cr_assert_str_eq(test_length_handler(spec, (long double)-1.0L), "-1");
    cr_assert_str_eq(test_length_handler(spec, (long double)123.456L), "123.456");
    cr_assert_str_eq(test_length_handler(spec, (long double)0.000001L), "1E-06");
}

Test(L_length, a_specifier)
{
    spec_t spec = create_spec("L", 'a');
    cr_assert_str_eq(test_length_handler(spec, (long double)0.0L), "0x0p+0");
    cr_assert_str_eq(test_length_handler(spec, (long double)1.0L), "0x1p+0");
    cr_assert_str_eq(test_length_handler(spec, (long double)-1.0L), "-0x1p+0");
    cr_assert_str_eq(test_length_handler(spec, (long double)123.456L), "0x1.edd2f2p+6");
}

Test(L_length, A_specifier)
{
    spec_t spec = create_spec("L", 'A');
    cr_assert_str_eq(test_length_handler(spec, (long double)0.0L), "0X0P+0");
    cr_assert_str_eq(test_length_handler(spec, (long double)1.0L), "0X1P+0");
    cr_assert_str_eq(test_length_handler(spec, (long double)-1.0L), "-0X1P+0");
    cr_assert_str_eq(test_length_handler(spec, (long double)123.456L), "0X1.EDD2F2P+6");
}
