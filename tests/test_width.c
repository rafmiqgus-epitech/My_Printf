/*
** EPITECH PROJECT, 2025
** test_width.c
** File description:
** Tests for printf field width specifiers
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>

int my_printf(const char *format, ...);

void redirect_all_std(void)
{
    cr_redirect_stdout();
    cr_redirect_stderr();
}

// Tests for explicit width with integers
Test(width, test_width_int_right_align, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%10d|\n", 42);
    ret2 = printf("%10d|\n", 42);
    cr_assert_stdout_eq_str("        42|\n        42|\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(width, test_width_int_exact, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%2d|\n", 42);
    ret2 = printf("%2d|\n", 42);
    cr_assert_stdout_eq_str("42|\n42|\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(width, test_width_int_smaller, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%1d|\n", 42);
    ret2 = printf("%1d|\n", 42);
    cr_assert_stdout_eq_str("42|\n42|\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(width, test_width_negative_int, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%10d|\n", -42);
    ret2 = printf("%10d|\n", -42);
    cr_assert_stdout_eq_str("       -42|\n       -42|\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests for width with strings
Test(width, test_width_string, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%10s|\n", "test");
    ret2 = printf("%10s|\n", "test");
    cr_assert_stdout_eq_str("      test|\n      test|\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(width, test_width_string_exact, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%4s|\n", "test");
    ret2 = printf("%4s|\n", "test");
    cr_assert_stdout_eq_str("test|\ntest|\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(width, test_width_string_smaller, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%2s|\n", "test");
    ret2 = printf("%2s|\n", "test");
    cr_assert_stdout_eq_str("test|\ntest|\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests for width with characters
Test(width, test_width_char, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%5c|\n", 'A');
    ret2 = printf("%5c|\n", 'A');
    cr_assert_stdout_eq_str("    A|\n    A|\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(width, test_width_char_exact, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%1c|\n", 'A');
    ret2 = printf("%1c|\n", 'A');
    cr_assert_stdout_eq_str("A|\nA|\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests for width with hex
Test(width, test_width_hex_lower, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%10x|\n", 255);
    ret2 = printf("%10x|\n", 255);
    cr_assert_stdout_eq_str("        ff|\n        ff|\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(width, test_width_hex_upper, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%10X|\n", 255);
    ret2 = printf("%10X|\n", 255);
    cr_assert_stdout_eq_str("        FF|\n        FF|\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests for width with octal
Test(width, test_width_octal, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%10o|\n", 42);
    ret2 = printf("%10o|\n", 42);
    cr_assert_stdout_eq_str("        52|\n        52|\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests for width with unsigned
Test(width, test_width_unsigned, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%10u|\n", 42);
    ret2 = printf("%10u|\n", 42);
    cr_assert_stdout_eq_str("        42|\n        42|\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests for width with pointer
Test(width, test_width_pointer, .init = redirect_all_std)
{
    int ret1, ret2;
    int var = 42;

    ret1 = my_printf("%20p|\n", &var);
    ret2 = printf("%20p|\n", &var);
    cr_assert_stdout_eq_str("");
}

// Tests for * (dynamic width from argument)
Test(width, test_asterisk_width_int, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%*d|\n", 10, 42);
    ret2 = printf("%*d|\n", 10, 42);
    cr_assert_stdout_eq_str("        42|\n        42|\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(width, test_asterisk_width_string, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%*s|\n", 10, "test");
    ret2 = printf("%*s|\n", 10, "test");
    cr_assert_stdout_eq_str("      test|\n      test|\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(width, test_asterisk_width_zero, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%*d|\n", 0, 42);
    ret2 = printf("%*d|\n", 0, 42);
    cr_assert_stdout_eq_str("42|\n42|\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(width, test_asterisk_width_negative, .init = redirect_all_std)
{
    int ret1, ret2;

    // Negative width acts like '-' flag
    ret1 = my_printf("%*d|\n", -10, 42);
    ret2 = printf("%*d|\n", -10, 42);
    cr_assert_stdout_eq_str("42        |\n42        |\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(width, test_asterisk_width_char, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%*c|\n", 5, 'A');
    ret2 = printf("%*c|\n", 5, 'A');
    cr_assert_stdout_eq_str("    A|\n    A|\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests for width with left-justify flag
Test(width, test_width_left_justify_int, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%-10d|\n", 42);
    ret2 = printf("%-10d|\n", 42);
    cr_assert_stdout_eq_str("42        |\n42        |\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(width, test_width_left_justify_string, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%-10s|\n", "test");
    ret2 = printf("%-10s|\n", "test");
    cr_assert_stdout_eq_str("test      |\ntest      |\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests for width with zero padding
Test(width, test_width_zero_padding, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%010d|\n", 42);
    ret2 = printf("%010d|\n", 42);
    cr_assert_stdout_eq_str("0000000042|\n0000000042|\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(width, test_width_zero_padding_negative, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%010d|\n", -42);
    ret2 = printf("%010d|\n", -42);
    cr_assert_stdout_eq_str("-000000042|\n-000000042|\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests for width with plus flag
Test(width, test_width_plus_flag, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%+10d|\n", 42);
    ret2 = printf("%+10d|\n", 42);
    cr_assert_stdout_eq_str("       +42|\n       +42|\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(width, test_width_space_flag, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("% 10d|\n", 42);
    ret2 = printf("% 10d|\n", 42);
    cr_assert_stdout_eq_str("        42|\n        42|\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests for width with hash flag
Test(width, test_width_hash_hex, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%#10x|\n", 42);
    ret2 = printf("%#10x|\n", 42);
    cr_assert_stdout_eq_str("      0x2a|\n      0x2a|\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(width, test_width_hash_octal, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%#10o|\n", 42);
    ret2 = printf("%#10o|\n", 42);
    cr_assert_stdout_eq_str("       052|\n       052|\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests for large widths
Test(width, test_large_width, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%50d|\n", 42);
    ret2 = printf("%50d|\n", 42);
    cr_assert_stdout_eq_str("");
    cr_assert_eq(ret1, ret2, "Return values should match");
}
