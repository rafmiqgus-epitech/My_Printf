/*
** EPITECH PROJECT, 2025
** test_combinations.c
** File description:
** Tests for complex combinations of flags, width, precision, and conversions
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include <limits.h>

int my_printf(const char *format, ...);

void redirect_all_std(void)
{
    cr_redirect_stdout();
    cr_redirect_stderr();
}

// Complex integer formatting combinations
Test(combinations, test_width_precision_int, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%10.5d|\n", 42);
    ret2 = printf("%10.5d|\n", 42);
    cr_assert_stdout_eq_str("     00042|\n     00042|\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(combinations, test_minus_width_precision_int, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%-10.5d|\n", 42);
    ret2 = printf("%-10.5d|\n", 42);
    cr_assert_stdout_eq_str("00042     |\n00042     |\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(combinations, test_plus_width_precision_int, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%+10.5d|\n", 42);
    ret2 = printf("%+10.5d|\n", 42);
    cr_assert_stdout_eq_str("    +00042|\n    +00042|\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(combinations, test_space_width_precision_int, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("% 10.5d|\n", 42);
    ret2 = printf("% 10.5d|\n", 42);
    cr_assert_stdout_eq_str("     00042|\n     00042|\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(combinations, test_zero_width_precision_int, .init = redirect_all_std)
{
    int ret1, ret2;

    // Precision overrides zero flag
    ret1 = my_printf("%010.5d|\n", 42);
    ret2 = printf("%010.5d|\n", 42);
    cr_assert_stdout_eq_str("     00042|\n     00042|\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(combinations, test_plus_zero_width_int, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%+010d|\n", 42);
    ret2 = printf("%+010d|\n", 42);
    cr_assert_stdout_eq_str("+000000042|\n+000000042|\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(combinations, test_minus_plus_width_int, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%-+10d|\n", 42);
    ret2 = printf("%-+10d|\n", 42);
    cr_assert_stdout_eq_str("+42       |\n+42       |\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Complex hex formatting combinations
Test(combinations, test_hash_width_hex, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%#10x|\n", 42);
    ret2 = printf("%#10x|\n", 42);
    cr_assert_stdout_eq_str("      0x2a|\n      0x2a|\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(combinations, test_hash_zero_width_hex, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%#010x|\n", 42);
    ret2 = printf("%#010x|\n", 42);
    cr_assert_stdout_eq_str("0x0000002a|\n0x0000002a|\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(combinations, test_hash_minus_width_hex, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%#-10x|\n", 42);
    ret2 = printf("%#-10x|\n", 42);
    cr_assert_stdout_eq_str("0x2a      |\n0x2a      |\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(combinations, test_hash_width_precision_hex, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%#10.5x|\n", 42);
    ret2 = printf("%#10.5x|\n", 42);
    cr_assert_stdout_eq_str("   0x0002a|\n   0x0002a|\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(combinations, test_hash_precision_hex_uppercase, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%#.8X|\n", 255);
    ret2 = printf("%#.8X|\n", 255);
    cr_assert_stdout_eq_str("0X000000FF|\n0X000000FF|\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Complex octal formatting combinations
Test(combinations, test_hash_width_octal, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%#10o|\n", 42);
    ret2 = printf("%#10o|\n", 42);
    cr_assert_stdout_eq_str("       052|\n       052|\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(combinations, test_hash_zero_width_octal, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%#010o|\n", 42);
    ret2 = printf("%#010o|\n", 42);
    cr_assert_stdout_eq_str("0000000052|\n0000000052|\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(combinations, test_hash_precision_octal, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%#.5o|\n", 42);
    ret2 = printf("%#.5o|\n", 42);
    cr_assert_stdout_eq_str("00052|\n00052|\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Complex string formatting combinations
Test(combinations, test_width_precision_string, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%10.5s|\n", "HelloWorld");
    ret2 = printf("%10.5s|\n", "HelloWorld");
    cr_assert_stdout_eq_str("     Hello|\n     Hello|\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(combinations, test_minus_width_precision_string, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%-10.5s|\n", "HelloWorld");
    ret2 = printf("%-10.5s|\n", "HelloWorld");
    cr_assert_stdout_eq_str("Hello     |\nHello     |\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Complex combinations with negative numbers
Test(combinations, test_negative_plus_width_precision, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%+10.5d|\n", -42);
    ret2 = printf("%+10.5d|\n", -42);
    cr_assert_stdout_eq_str("   -00042|\n   -00042|\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(combinations, test_negative_zero_width, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%010d|\n", -42);
    ret2 = printf("%010d|\n", -42);
    cr_assert_stdout_eq_str("-000000042|\n-000000042|\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(combinations, test_negative_space_width_precision, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("% 10.5d|\n", -42);
    ret2 = printf("% 10.5d|\n", -42);
    cr_assert_stdout_eq_str("   -00042|\n   -00042|\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Combinations with asterisk width and precision
Test(combinations, test_asterisk_width_and_precision_int, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%*.*d|\n", 10, 5, 42);
    ret2 = printf("%*.*d|\n", 10, 5, 42);
    cr_assert_stdout_eq_str("     00042|\n     00042|\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(combinations, test_asterisk_with_plus_flag, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%+*.*d|\n", 10, 5, 42);
    ret2 = printf("%+*.*d|\n", 10, 5, 42);
    cr_assert_stdout_eq_str("    +00042|\n    +00042|\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(combinations, test_asterisk_negative_width, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%*.*d|\n", -10, 5, 42);
    ret2 = printf("%*.*d|\n", -10, 5, 42);
    cr_assert_stdout_eq_str("00042     |\n00042     |\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Combinations with length modifiers
Test(combinations, test_long_with_all_flags, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%+10.5ld|\n", 42L);
    ret2 = printf("%+10.5ld|\n", 42L);
    cr_assert_stdout_eq_str("    +00042|\n    +00042|\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(combinations, test_longlong_hex_with_hash, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%#15.10llx|\n", 0xDEADBEEFLL);
    ret2 = printf("%#15.10llx|\n", 0xDEADBEEFLL);
    cr_assert_stdout_eq_str("  0x00deadbeef|\n  0x00deadbeef|\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(combinations, test_short_with_flags, .init = redirect_all_std)
{
    int ret1, ret2;
    short s = 42;

    ret1 = my_printf("%+010hd|\n", s);
    ret2 = printf("%+010hd|\n", s);
    cr_assert_stdout_eq_str("+000000042|\n+000000042|\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Multiple format specifiers with different combinations
Test(combinations, test_multiple_complex_formats, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%-10s %+10d %#10x\n", "test", 42, 255);
    ret2 = printf("%-10s %+10d %#10x\n", "test", 42, 255);
    cr_assert_stdout_eq_str("test             +42       0xff\ntest             +42       0xff\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(combinations, test_complex_mixed_formats, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%10.5s|%+010d|%#-10x|\n", "HelloWorld", -42, 255);
    ret2 = printf("%10.5s|%+010d|%#-10x|\n", "HelloWorld", -42, 255);
    cr_assert_stdout_eq_str("     Hello|-000000042|0xff      |\n     Hello|-000000042|0xff      |\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Edge cases with combinations
Test(combinations, test_zero_with_minus_flag, .init = redirect_all_std)
{
    int ret1, ret2;

    // Minus flag overrides zero flag
    ret1 = my_printf("%-010d|\n", 42);
    ret2 = printf("%-010d|\n", 42);
    cr_assert_stdout_eq_str("42        |\n42        |\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(combinations, test_plus_with_space_flag, .init = redirect_all_std)
{
    int ret1, ret2;

    // Plus flag overrides space flag
    ret1 = my_printf("% +d\n", 42);
    ret2 = printf("% +d\n", 42);
    cr_assert_stdout_eq_str("+42\n+42\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(combinations, test_all_flags_together, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%#-+10.5d|\n", 42);
    ret2 = printf("%#-+10.5d|\n", 42);
    cr_assert_stdout_eq_str("");
    // Testing that all flags can be parsed together
}

// Extreme combinations
Test(combinations, test_many_conversions_in_row, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%d%d%d%d%d\n", 1, 2, 3, 4, 5);
    ret2 = printf("%d%d%d%d%d\n", 1, 2, 3, 4, 5);
    cr_assert_stdout_eq_str("12345\n12345\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(combinations, test_alternating_text_and_formats, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("a%db%dc%d\n", 1, 2, 3);
    ret2 = printf("a%db%dc%d\n", 1, 2, 3);
    cr_assert_stdout_eq_str("a1b2c3\na1b2c3\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(combinations, test_complex_real_world_format, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("Error at line %d: %s (code: %#x)\n", 42, "Invalid syntax", 0xFF);
    ret2 = printf("Error at line %d: %s (code: %#x)\n", 42, "Invalid syntax", 0xFF);
    cr_assert_stdout_eq_str("Error at line 42: Invalid syntax (code: 0xff)\nError at line 42: Invalid syntax (code: 0xff)\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}
