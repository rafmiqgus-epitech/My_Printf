/*
** EPITECH PROJECT, 2025
** test_flags.c
** File description:
** Tests for printf flags: -, +, space, #, 0
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>

int my_printf(const char *format, ...);

void redirect_all_std(void)
{
    cr_redirect_stdout();
    cr_redirect_stderr();
}

// Tests for '-' flag (left-justify)
Test(flags, test_minus_flag_with_int, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%-10d|\n", 42);
    ret2 = printf("%-10d|\n", 42);
    cr_assert_stdout_eq_str("42        |\n42        |\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(flags, test_minus_flag_with_string, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%-10s|\n", "test");
    ret2 = printf("%-10s|\n", "test");
    cr_assert_stdout_eq_str("test      |\ntest      |\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(flags, test_minus_flag_with_char, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%-5c|\n", 'A');
    ret2 = printf("%-5c|\n", 'A');
    cr_assert_stdout_eq_str("A    |\nA    |\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests for '+' flag (always show sign)
Test(flags, test_plus_flag_positive, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%+d\n", 42);
    ret2 = printf("%+d\n", 42);
    cr_assert_stdout_eq_str("+42\n+42\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(flags, test_plus_flag_negative, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%+d\n", -42);
    ret2 = printf("%+d\n", -42);
    cr_assert_stdout_eq_str("-42\n-42\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(flags, test_plus_flag_zero, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%+d\n", 0);
    ret2 = printf("%+d\n", 0);
    cr_assert_stdout_eq_str("+0\n+0\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(flags, test_plus_flag_with_i, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%+i\n", 123);
    ret2 = printf("%+i\n", 123);
    cr_assert_stdout_eq_str("+123\n+123\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests for ' ' (space) flag
Test(flags, test_space_flag_positive, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("% d\n", 42);
    ret2 = printf("% d\n", 42);
    cr_assert_stdout_eq_str(" 42\n 42\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(flags, test_space_flag_negative, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("% d\n", -42);
    ret2 = printf("% d\n", -42);
    cr_assert_stdout_eq_str("-42\n-42\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(flags, test_space_flag_zero, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("% d\n", 0);
    ret2 = printf("% d\n", 0);
    cr_assert_stdout_eq_str(" 0\n 0\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests for '#' flag (alternate form)
Test(flags, test_hash_flag_octal, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%#o\n", 42);
    ret2 = printf("%#o\n", 42);
    cr_assert_stdout_eq_str("052\n052\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(flags, test_hash_flag_octal_zero, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%#o\n", 0);
    ret2 = printf("%#o\n", 0);
    cr_assert_stdout_eq_str("0\n0\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(flags, test_hash_flag_hex_lower, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%#x\n", 42);
    ret2 = printf("%#x\n", 42);
    cr_assert_stdout_eq_str("0x2a\n0x2a\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(flags, test_hash_flag_hex_upper, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%#X\n", 42);
    ret2 = printf("%#X\n", 42);
    cr_assert_stdout_eq_str("0X2A\n0X2A\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(flags, test_hash_flag_hex_zero, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%#x\n", 0);
    ret2 = printf("%#x\n", 0);
    cr_assert_stdout_eq_str("0\n0\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests for '0' flag (zero padding)
Test(flags, test_zero_flag_int, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%010d\n", 42);
    ret2 = printf("%010d\n", 42);
    cr_assert_stdout_eq_str("0000000042\n0000000042\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(flags, test_zero_flag_negative, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%010d\n", -42);
    ret2 = printf("%010d\n", -42);
    cr_assert_stdout_eq_str("-000000042\n-000000042\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(flags, test_zero_flag_hex, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%010x\n", 42);
    ret2 = printf("%010x\n", 42);
    cr_assert_stdout_eq_str("000000002a\n000000002a\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests for combined flags
Test(flags, test_plus_zero_flags, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%+010d\n", 42);
    ret2 = printf("%+010d\n", 42);
    cr_assert_stdout_eq_str("+000000042\n+000000042\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(flags, test_minus_zero_flags, .init = redirect_all_std)
{
    int ret1, ret2;

    // '-' flag overrides '0' flag
    ret1 = my_printf("%-010d|\n", 42);
    ret2 = printf("%-010d|\n", 42);
    cr_assert_stdout_eq_str("42        |\n42        |\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(flags, test_hash_zero_flags, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%#010x\n", 42);
    ret2 = printf("%#010x\n", 42);
    cr_assert_stdout_eq_str("0x0000002a\n0x0000002a\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(flags, test_space_plus_flags, .init = redirect_all_std)
{
    int ret1, ret2;

    // '+' flag overrides ' ' flag
    ret1 = my_printf("% +d\n", 42);
    ret2 = printf("% +d\n", 42);
    cr_assert_stdout_eq_str("+42\n+42\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(flags, test_all_flags_combined, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%#-+10x|\n", 255);
    ret2 = printf("%#-+10x|\n", 255);
    cr_assert_stdout_eq_str("");
    // This tests multiple flags together
}

Test(flags, test_hash_with_precision, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%#.5o\n", 42);
    ret2 = printf("%#.5o\n", 42);
    cr_assert_stdout_eq_str("");
}

Test(flags, test_zero_with_precision, .init = redirect_all_std)
{
    int ret1, ret2;

    // precision overrides '0' flag for integers
    ret1 = my_printf("%010.5d\n", 42);
    ret2 = printf("%010.5d\n", 42);
    cr_assert_stdout_eq_str("     00042\n     00042\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}
