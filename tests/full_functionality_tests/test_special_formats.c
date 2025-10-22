/*
** EPITECH PROJECT, 2025
** test_special_formats.c
** File description:
** Tests for special format specifiers and edge cases
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include <math.h>
#include <float.h>

int my_printf(const char *format, ...);

void redirect_all_std(void)
{
    cr_redirect_stdout();
    cr_redirect_stderr();
}

// Tests for %n (number of characters written)
Test(special_formats, test_percent_n_basic, .init = redirect_all_std)
{
    int ret1, ret2;
    int count1 = 0, count2 = 0;

    ret1 = my_printf("Hello%n World\n", &count1);
    ret2 = printf("Hello%n World\n", &count2);
    cr_assert_stdout_eq_str("Hello World\nHello World\n");
    cr_assert_eq(count1, 5, "my_printf should set count to 5");
    cr_assert_eq(count2, 5, "printf should set count to 5");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(special_formats, test_percent_n_with_formats, .init = redirect_all_std)
{
    int ret1, ret2;
    int count1 = 0, count2 = 0;

    ret1 = my_printf("%d %s%n test\n", 42, "hello", &count1);
    ret2 = printf("%d %s%n test\n", 42, "hello", &count2);
    cr_assert_stdout_eq_str("42 hello test\n42 hello test\n");
    cr_assert_eq(count1, 8, "Count should be 8");
    cr_assert_eq(count2, 8, "Count should be 8");
}

Test(special_formats, test_percent_n_multiple, .init = redirect_all_std)
{
    int ret1, ret2;
    int count1_a = 0, count1_b = 0;
    int count2_a = 0, count2_b = 0;

    ret1 = my_printf("abc%ndef%n\n", &count1_a, &count1_b);
    ret2 = printf("abc%ndef%n\n", &count2_a, &count2_b);
    cr_assert_stdout_eq_str("abcdef\nabcdef\n");
    cr_assert_eq(count1_a, 3, "First count should be 3");
    cr_assert_eq(count1_b, 6, "Second count should be 6");
    cr_assert_eq(count2_a, 3, "First count should be 3");
    cr_assert_eq(count2_b, 6, "Second count should be 6");
}

// Tests for %f (floating point)
Test(special_formats, test_percent_f_basic, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%f\n", 3.14159);
    ret2 = printf("%f\n", 3.14159);
    cr_assert_stdout_eq_str("3.141590\n3.141590\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(special_formats, test_percent_f_negative, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%f\n", -3.14159);
    ret2 = printf("%f\n", -3.14159);
    cr_assert_stdout_eq_str("-3.141590\n-3.141590\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(special_formats, test_percent_f_zero, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%f\n", 0.0);
    ret2 = printf("%f\n", 0.0);
    cr_assert_stdout_eq_str("0.000000\n0.000000\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(special_formats, test_percent_f_precision, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%.2f\n", 3.14159);
    ret2 = printf("%.2f\n", 3.14159);
    cr_assert_stdout_eq_str("3.14\n3.14\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(special_formats, test_percent_f_width_precision, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%10.2f|\n", 3.14);
    ret2 = printf("%10.2f|\n", 3.14);
    cr_assert_stdout_eq_str("      3.14|\n      3.14|\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(special_formats, test_percent_f_plus_flag, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%+f\n", 3.14);
    ret2 = printf("%+f\n", 3.14);
    cr_assert_stdout_eq_str("+3.140000\n+3.140000\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests for %e (scientific notation lowercase)
Test(special_formats, test_percent_e_basic, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%e\n", 1234.5);
    ret2 = printf("%e\n", 1234.5);
    cr_assert_stdout_eq_str("");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(special_formats, test_percent_e_precision, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%.2e\n", 1234.5);
    ret2 = printf("%.2e\n", 1234.5);
    cr_assert_stdout_eq_str("");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests for %E (scientific notation uppercase)
Test(special_formats, test_percent_E_basic, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%E\n", 1234.5);
    ret2 = printf("%E\n", 1234.5);
    cr_assert_stdout_eq_str("");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests for %g (shortest representation)
Test(special_formats, test_percent_g_basic, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%g\n", 123.456);
    ret2 = printf("%g\n", 123.456);
    cr_assert_stdout_eq_str("123.456\n123.456\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(special_formats, test_percent_g_large, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%g\n", 1234567.89);
    ret2 = printf("%g\n", 1234567.89);
    cr_assert_stdout_eq_str("");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests for %G (shortest representation uppercase)
Test(special_formats, test_percent_G_basic, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%G\n", 1234567.89);
    ret2 = printf("%G\n", 1234567.89);
    cr_assert_stdout_eq_str("");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests for special float values
Test(special_formats, test_infinity, .init = redirect_all_std)
{
    int ret1, ret2;
    double inf = INFINITY;

    ret1 = my_printf("%f\n", inf);
    ret2 = printf("%f\n", inf);
    cr_assert_stdout_eq_str("");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(special_formats, test_negative_infinity, .init = redirect_all_std)
{
    int ret1, ret2;
    double ninf = -INFINITY;

    ret1 = my_printf("%f\n", ninf);
    ret2 = printf("%f\n", ninf);
    cr_assert_stdout_eq_str("");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(special_formats, test_nan, .init = redirect_all_std)
{
    int ret1, ret2;
    double nan_val = NAN;

    ret1 = my_printf("%f\n", nan_val);
    ret2 = printf("%f\n", nan_val);
    cr_assert_stdout_eq_str("");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests for %a (hexadecimal float)
Test(special_formats, test_percent_a_basic, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%a\n", 3.14);
    ret2 = printf("%a\n", 3.14);
    cr_assert_stdout_eq_str("");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(special_formats, test_percent_A_uppercase, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%A\n", 3.14);
    ret2 = printf("%A\n", 3.14);
    cr_assert_stdout_eq_str("");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests for long double with L modifier
Test(special_formats, test_long_double, .init = redirect_all_std)
{
    int ret1, ret2;
    long double ld = 3.141592653589793238L;

    ret1 = my_printf("%Lf\n", ld);
    ret2 = printf("%Lf\n", ld);
    cr_assert_stdout_eq_str("");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(special_formats, test_long_double_precision, .init = redirect_all_std)
{
    int ret1, ret2;
    long double ld = 3.141592653589793238L;

    ret1 = my_printf("%.10Lf\n", ld);
    ret2 = printf("%.10Lf\n", ld);
    cr_assert_stdout_eq_str("");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests for hash flag with floats
Test(special_formats, test_float_hash_flag, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%#.0f\n", 42.0);
    ret2 = printf("%#.0f\n", 42.0);
    cr_assert_stdout_eq_str("42.\n42.\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(special_formats, test_float_hash_g, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%#g\n", 100.0);
    ret2 = printf("%#g\n", 100.0);
    cr_assert_stdout_eq_str("");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests for very small and very large floats
Test(special_formats, test_very_small_float, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%e\n", DBL_MIN);
    ret2 = printf("%e\n", DBL_MIN);
    cr_assert_stdout_eq_str("");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(special_formats, test_very_large_float, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%e\n", DBL_MAX);
    ret2 = printf("%e\n", DBL_MAX);
    cr_assert_stdout_eq_str("");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests for float zero padding
Test(special_formats, test_float_zero_padding, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%010.2f\n", 3.14);
    ret2 = printf("%010.2f\n", 3.14);
    cr_assert_stdout_eq_str("0000003.14\n0000003.14\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(special_formats, test_float_left_justify, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%-10.2f|\n", 3.14);
    ret2 = printf("%-10.2f|\n", 3.14);
    cr_assert_stdout_eq_str("3.14      |\n3.14      |\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests for mixed formats including floats
Test(special_formats, test_mixed_int_float, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("int: %d, float: %.2f\n", 42, 3.14159);
    ret2 = printf("int: %d, float: %.2f\n", 42, 3.14159);
    cr_assert_stdout_eq_str("int: 42, float: 3.14\nint: 42, float: 3.14\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests for invalid format specifiers (should handle gracefully)
Test(special_formats, test_unknown_specifier, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("Test %z\n", 42);
    ret2 = printf("Test %z\n", 42);
    cr_assert_stdout_eq_str("");
    // Behavior for unknown specifiers may vary
}

// Tests for format string edge cases
Test(special_formats, test_percent_at_end, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("test%");
    ret2 = printf("test%");
    cr_assert_stdout_eq_str("");
    // Incomplete format at end
}

Test(special_formats, test_empty_format_string, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("");
    ret2 = printf("");
    cr_assert_stdout_eq_str("");
    cr_assert_eq(ret1, 0, "Should return 0");
    cr_assert_eq(ret2, 0, "Should return 0");
}
