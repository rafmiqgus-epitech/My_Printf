/*
** EPITECH PROJECT, 2025
** test_precision.c
** File description:
** Tests for printf precision specifiers
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>

int my_printf(const char *format, ...);

void redirect_all_std(void)
{
    cr_redirect_stdout();
    cr_redirect_stderr();
}

// Tests for precision with integers
Test(precision, test_precision_int_basic, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%.5d\n", 42);
    ret2 = printf("%.5d\n", 42);
    cr_assert_stdout_eq_str("00042\n00042\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(precision, test_precision_int_zero, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%.0d\n", 0);
    ret2 = printf("%.0d\n", 0);
    cr_assert_stdout_eq_str("\n\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(precision, test_precision_int_zero_nonzero, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%.0d\n", 42);
    ret2 = printf("%.0d\n", 42);
    cr_assert_stdout_eq_str("42\n42\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(precision, test_precision_int_exact, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%.2d\n", 42);
    ret2 = printf("%.2d\n", 42);
    cr_assert_stdout_eq_str("42\n42\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(precision, test_precision_int_smaller, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%.1d\n", 42);
    ret2 = printf("%.1d\n", 42);
    cr_assert_stdout_eq_str("42\n42\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(precision, test_precision_int_negative, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%.5d\n", -42);
    ret2 = printf("%.5d\n", -42);
    cr_assert_stdout_eq_str("-00042\n-00042\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests for precision with unsigned
Test(precision, test_precision_unsigned, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%.5u\n", 42);
    ret2 = printf("%.5u\n", 42);
    cr_assert_stdout_eq_str("00042\n00042\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests for precision with hex
Test(precision, test_precision_hex_lower, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%.5x\n", 42);
    ret2 = printf("%.5x\n", 42);
    cr_assert_stdout_eq_str("0002a\n0002a\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(precision, test_precision_hex_upper, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%.5X\n", 42);
    ret2 = printf("%.5X\n", 42);
    cr_assert_stdout_eq_str("0002A\n0002A\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(precision, test_precision_hex_zero, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%.0x\n", 0);
    ret2 = printf("%.0x\n", 0);
    cr_assert_stdout_eq_str("\n\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests for precision with octal
Test(precision, test_precision_octal, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%.5o\n", 42);
    ret2 = printf("%.5o\n", 42);
    cr_assert_stdout_eq_str("00052\n00052\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(precision, test_precision_octal_zero, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%.0o\n", 0);
    ret2 = printf("%.0o\n", 0);
    cr_assert_stdout_eq_str("\n\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests for precision with strings
Test(precision, test_precision_string_truncate, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%.3s\n", "Hello");
    ret2 = printf("%.3s\n", "Hello");
    cr_assert_stdout_eq_str("Hel\nHel\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(precision, test_precision_string_exact, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%.5s\n", "Hello");
    ret2 = printf("%.5s\n", "Hello");
    cr_assert_stdout_eq_str("Hello\nHello\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(precision, test_precision_string_larger, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%.10s\n", "Hello");
    ret2 = printf("%.10s\n", "Hello");
    cr_assert_stdout_eq_str("Hello\nHello\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(precision, test_precision_string_zero, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%.0s\n", "Hello");
    ret2 = printf("%.0s\n", "Hello");
    cr_assert_stdout_eq_str("\n\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(precision, test_precision_string_empty, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%.5s\n", "");
    ret2 = printf("%.5s\n", "");
    cr_assert_stdout_eq_str("\n\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests for * (dynamic precision from argument)
Test(precision, test_asterisk_precision_int, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%.*d\n", 5, 42);
    ret2 = printf("%.*d\n", 5, 42);
    cr_assert_stdout_eq_str("00042\n00042\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(precision, test_asterisk_precision_string, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%.*s\n", 3, "Hello");
    ret2 = printf("%.*s\n", 3, "Hello");
    cr_assert_stdout_eq_str("Hel\nHel\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(precision, test_asterisk_precision_negative, .init = redirect_all_std)
{
    int ret1, ret2;

    // Negative precision is ignored
    ret1 = my_printf("%.*d\n", -5, 42);
    ret2 = printf("%.*d\n", -5, 42);
    cr_assert_stdout_eq_str("42\n42\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(precision, test_asterisk_precision_zero, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%.*d\n", 0, 0);
    ret2 = printf("%.*d\n", 0, 0);
    cr_assert_stdout_eq_str("\n\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests for precision with width
Test(precision, test_width_precision_int, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%10.5d|\n", 42);
    ret2 = printf("%10.5d|\n", 42);
    cr_assert_stdout_eq_str("     00042|\n     00042|\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(precision, test_width_precision_string, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%10.3s|\n", "Hello");
    ret2 = printf("%10.3s|\n", "Hello");
    cr_assert_stdout_eq_str("       Hel|\n       Hel|\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(precision, test_width_precision_left_justify, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%-10.5d|\n", 42);
    ret2 = printf("%-10.5d|\n", 42);
    cr_assert_stdout_eq_str("00042     |\n00042     |\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(precision, test_width_precision_left_justify_string, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%-10.3s|\n", "Hello");
    ret2 = printf("%-10.3s|\n", "Hello");
    cr_assert_stdout_eq_str("Hel       |\nHel       |\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests for precision with plus flag
Test(precision, test_precision_plus_flag, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%+.5d\n", 42);
    ret2 = printf("%+.5d\n", 42);
    cr_assert_stdout_eq_str("+00042\n+00042\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(precision, test_precision_space_flag, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("% .5d\n", 42);
    ret2 = printf("% .5d\n", 42);
    cr_assert_stdout_eq_str(" 00042\n 00042\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests for precision with hash flag
Test(precision, test_precision_hash_hex, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%#.5x\n", 42);
    ret2 = printf("%#.5x\n", 42);
    cr_assert_stdout_eq_str("0x0002a\n0x0002a\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(precision, test_precision_hash_octal, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%#.5o\n", 42);
    ret2 = printf("%#.5o\n", 42);
    cr_assert_stdout_eq_str("00052\n00052\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests for precision overriding zero flag
Test(precision, test_precision_overrides_zero_flag, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%010.5d|\n", 42);
    ret2 = printf("%010.5d|\n", 42);
    cr_assert_stdout_eq_str("     00042|\n     00042|\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests for both width and precision as asterisks
Test(precision, test_asterisk_width_and_precision, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%*.*d|\n", 10, 5, 42);
    ret2 = printf("%*.*d|\n", 10, 5, 42);
    cr_assert_stdout_eq_str("     00042|\n     00042|\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(precision, test_asterisk_width_and_precision_string, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%*.*s|\n", 10, 3, "Hello");
    ret2 = printf("%*.*s|\n", 10, 3, "Hello");
    cr_assert_stdout_eq_str("       Hel|\n       Hel|\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}
