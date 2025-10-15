/*
** EPITECH PROJECT, 2025
** test_edge_cases.c
** File description:
** Tests for edge cases and boundary values in my_printf
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include <limits.h>
#include <stdint.h>

int my_printf(const char *format, ...);

void redirect_all_std(void)
{
    cr_redirect_stdout();
    cr_redirect_stderr();
}

// Tests for NULL strings
Test(edge_cases, test_null_string, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%s\n", (char *)NULL);
    ret2 = printf("%s\n", (char *)NULL);
    cr_assert_stdout_eq_str("(null)\n(null)\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(edge_cases, test_null_string_with_width, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%10s|\n", (char *)NULL);
    ret2 = printf("%10s|\n", (char *)NULL);
    cr_assert_stdout_eq_str("    (null)|\n    (null)|\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(edge_cases, test_null_string_with_precision, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%.3s\n", (char *)NULL);
    ret2 = printf("%.3s\n", (char *)NULL);
    cr_assert_stdout_eq_str("(nu\n(nu\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests for empty strings
Test(edge_cases, test_empty_string, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("'%s'\n", "");
    ret2 = printf("'%s'\n", "");
    cr_assert_stdout_eq_str("''\n''\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(edge_cases, test_empty_string_with_width, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("'%10s'|\n", "");
    ret2 = printf("'%10s'|\n", "");
    cr_assert_stdout_eq_str("'          '|\n'          '|\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests for INT_MIN and INT_MAX
Test(edge_cases, test_int_min, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%d\n", INT_MIN);
    ret2 = printf("%d\n", INT_MIN);
    cr_assert_stdout_eq_str("-2147483648\n-2147483648\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(edge_cases, test_int_max, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%d\n", INT_MAX);
    ret2 = printf("%d\n", INT_MAX);
    cr_assert_stdout_eq_str("2147483647\n2147483647\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(edge_cases, test_int_min_with_width, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%15d|\n", INT_MIN);
    ret2 = printf("%15d|\n", INT_MIN);
    cr_assert_stdout_eq_str("    -2147483648|\n    -2147483648|\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(edge_cases, test_int_max_with_precision, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%.15d\n", INT_MAX);
    ret2 = printf("%.15d\n", INT_MAX);
    cr_assert_stdout_eq_str("000002147483647\n000002147483647\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests for UINT_MAX
Test(edge_cases, test_uint_max, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%u\n", UINT_MAX);
    ret2 = printf("%u\n", UINT_MAX);
    cr_assert_stdout_eq_str("4294967295\n4294967295\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(edge_cases, test_uint_max_hex, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%x\n", UINT_MAX);
    ret2 = printf("%x\n", UINT_MAX);
    cr_assert_stdout_eq_str("ffffffff\nffffffff\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(edge_cases, test_uint_max_octal, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%o\n", UINT_MAX);
    ret2 = printf("%o\n", UINT_MAX);
    cr_assert_stdout_eq_str("37777777777\n37777777777\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests for LONG_MIN and LONG_MAX
Test(edge_cases, test_long_min, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%ld\n", LONG_MIN);
    ret2 = printf("%ld\n", LONG_MIN);
    cr_assert_stdout_eq_str("");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(edge_cases, test_long_max, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%ld\n", LONG_MAX);
    ret2 = printf("%ld\n", LONG_MAX);
    cr_assert_stdout_eq_str("");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests for LLONG_MIN and LLONG_MAX
Test(edge_cases, test_llong_min, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%lld\n", LLONG_MIN);
    ret2 = printf("%lld\n", LLONG_MIN);
    cr_assert_stdout_eq_str("");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(edge_cases, test_llong_max, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%lld\n", LLONG_MAX);
    ret2 = printf("%lld\n", LLONG_MAX);
    cr_assert_stdout_eq_str("9223372036854775807\n9223372036854775807\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests for zero values
Test(edge_cases, test_zero_int, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%d\n", 0);
    ret2 = printf("%d\n", 0);
    cr_assert_stdout_eq_str("0\n0\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(edge_cases, test_zero_unsigned, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%u\n", 0);
    ret2 = printf("%u\n", 0);
    cr_assert_stdout_eq_str("0\n0\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(edge_cases, test_zero_hex, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%x\n", 0);
    ret2 = printf("%x\n", 0);
    cr_assert_stdout_eq_str("0\n0\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(edge_cases, test_zero_octal, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%o\n", 0);
    ret2 = printf("%o\n", 0);
    cr_assert_stdout_eq_str("0\n0\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(edge_cases, test_zero_with_hash_hex, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%#x\n", 0);
    ret2 = printf("%#x\n", 0);
    cr_assert_stdout_eq_str("0\n0\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(edge_cases, test_zero_with_hash_octal, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%#o\n", 0);
    ret2 = printf("%#o\n", 0);
    cr_assert_stdout_eq_str("0\n0\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests for special characters
Test(edge_cases, test_null_char, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("'%c'\n", '\0');
    ret2 = printf("'%c'\n", '\0');
    cr_assert_stdout_eq_str("");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(edge_cases, test_newline_char, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("'%c'\n", '\n');
    ret2 = printf("'%c'\n", '\n');
    cr_assert_stdout_eq_str("'\n'\n'\n'\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(edge_cases, test_tab_char, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("'%c'\n", '\t');
    ret2 = printf("'%c'\n", '\t');
    cr_assert_stdout_eq_str("'\t'\n'\t'\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests for negative values with unsigned conversions
Test(edge_cases, test_negative_as_unsigned, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%u\n", -1);
    ret2 = printf("%u\n", -1);
    cr_assert_stdout_eq_str("4294967295\n4294967295\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(edge_cases, test_negative_as_hex, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%x\n", -1);
    ret2 = printf("%x\n", -1);
    cr_assert_stdout_eq_str("ffffffff\nffffffff\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(edge_cases, test_negative_as_octal, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%o\n", -1);
    ret2 = printf("%o\n", -1);
    cr_assert_stdout_eq_str("37777777777\n37777777777\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests for multiple format specifiers
Test(edge_cases, test_multiple_same_format, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%d %d %d %d %d\n", 1, 2, 3, 4, 5);
    ret2 = printf("%d %d %d %d %d\n", 1, 2, 3, 4, 5);
    cr_assert_stdout_eq_str("1 2 3 4 5\n1 2 3 4 5\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(edge_cases, test_many_format_specifiers, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%d %u %x %o %c %s\n", 42, 42, 42, 42, 'A', "test");
    ret2 = printf("%d %u %x %o %c %s\n", 42, 42, 42, 42, 'A', "test");
    cr_assert_stdout_eq_str("42 42 2a 52 A test\n42 42 2a 52 A test\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests for no format specifiers
Test(edge_cases, test_no_format_plain_text, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("Hello, World!\n");
    ret2 = printf("Hello, World!\n");
    cr_assert_stdout_eq_str("Hello, World!\nHello, World!\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(edge_cases, test_only_percent, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%%\n");
    ret2 = printf("%%\n");
    cr_assert_stdout_eq_str("%\n%\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(edge_cases, test_multiple_percents, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%%%%%%\n");
    ret2 = printf("%%%%%%\n");
    cr_assert_stdout_eq_str("%%%\n%%%\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests for pointer edge cases
Test(edge_cases, test_null_pointer, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%p\n", (void *)0);
    ret2 = printf("%p\n", (void *)0);
    cr_assert_stdout_eq_str("");
}

// Tests for very large widths and precisions
Test(edge_cases, test_very_large_width, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%100d|\n", 42);
    ret2 = printf("%100d|\n", 42);
    cr_assert_stdout_eq_str("");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(edge_cases, test_very_large_precision, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%.100d\n", 42);
    ret2 = printf("%.100d\n", 42);
    cr_assert_stdout_eq_str("");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests for strings with special characters
Test(edge_cases, test_string_with_percent, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%s\n", "100%");
    ret2 = printf("%s\n", "100%");
    cr_assert_stdout_eq_str("100%\n100%\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(edge_cases, test_string_with_backslash, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%s\n", "path\\to\\file");
    ret2 = printf("%s\n", "path\\to\\file");
    cr_assert_stdout_eq_str("path\\to\\file\npath\\to\\file\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}
