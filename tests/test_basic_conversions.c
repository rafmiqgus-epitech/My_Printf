/*
** EPITECH PROJECT, 2025
** test_basic_conversions.c
** File description:
** Tests for basic conversion specifiers in my_printf
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>

int my_printf(const char *format, ...);

// Helper to redirect stdout
void redirect_all_std(void)
{
    cr_redirect_stdout();
    cr_redirect_stderr();
}

Test(basic_conversions, test_percent_c, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("char: %c\n", 'A');
    ret2 = printf("char: %c\n", 'A');
    cr_assert_stdout_eq_str("char: A\nchar: A\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(basic_conversions, test_percent_c_multiple, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("%c%c%c\n", 'a', 'b', 'c');
    ret2 = printf("%c%c%c\n", 'a', 'b', 'c');
    cr_assert_stdout_eq_str("abc\nabc\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(basic_conversions, test_percent_s, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("string: %s\n", "Hello World");
    ret2 = printf("string: %s\n", "Hello World");
    cr_assert_stdout_eq_str("string: Hello World\nstring: Hello World\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(basic_conversions, test_percent_s_empty, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("empty: %s\n", "");
    ret2 = printf("empty: %s\n", "");
    cr_assert_stdout_eq_str("empty: \nempty: \n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(basic_conversions, test_percent_d_positive, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("number: %d\n", 42);
    ret2 = printf("number: %d\n", 42);
    cr_assert_stdout_eq_str("number: 42\nnumber: 42\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(basic_conversions, test_percent_d_negative, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("negative: %d\n", -42);
    ret2 = printf("negative: %d\n", -42);
    cr_assert_stdout_eq_str("negative: -42\nnegative: -42\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(basic_conversions, test_percent_d_zero, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("zero: %d\n", 0);
    ret2 = printf("zero: %d\n", 0);
    cr_assert_stdout_eq_str("zero: 0\nzero: 0\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(basic_conversions, test_percent_i, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("integer: %i\n", 123);
    ret2 = printf("integer: %i\n", 123);
    cr_assert_stdout_eq_str("integer: 123\ninteger: 123\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(basic_conversions, test_percent_u, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("unsigned: %u\n", 42);
    ret2 = printf("unsigned: %u\n", 42);
    cr_assert_stdout_eq_str("unsigned: 42\nunsigned: 42\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(basic_conversions, test_percent_u_large, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("unsigned: %u\n", 4294967295U);
    ret2 = printf("unsigned: %u\n", 4294967295U);
    cr_assert_stdout_eq_str("unsigned: 4294967295\nunsigned: 4294967295\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(basic_conversions, test_percent_o, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("octal: %o\n", 42);
    ret2 = printf("octal: %o\n", 42);
    cr_assert_stdout_eq_str("octal: 52\noctal: 52\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(basic_conversions, test_percent_x_lowercase, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("hex: %x\n", 255);
    ret2 = printf("hex: %x\n", 255);
    cr_assert_stdout_eq_str("hex: ff\nhex: ff\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(basic_conversions, test_percent_X_uppercase, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("HEX: %X\n", 255);
    ret2 = printf("HEX: %X\n", 255);
    cr_assert_stdout_eq_str("HEX: FF\nHEX: FF\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(basic_conversions, test_percent_p, .init = redirect_all_std)
{
    int ret1, ret2;
    int var = 42;
    void *ptr = &var;

    ret1 = my_printf("pointer: %p\n", ptr);
    ret2 = printf("pointer: %p\n", ptr);
    cr_assert_stdout_eq_str("");
    // Note: We can't directly compare pointer output as it's system-dependent
    // But we should check that both produce the same format
}

Test(basic_conversions, test_percent_p_null, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("null pointer: %p\n", (void *)0);
    ret2 = printf("null pointer: %p\n", (void *)0);
    cr_assert_stdout_eq_str("");
}

Test(basic_conversions, test_percent_percent, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("percent: %%\n");
    ret2 = printf("percent: %%\n");
    cr_assert_stdout_eq_str("percent: %\npercent: %\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(basic_conversions, test_no_format, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("Hello, World!\n");
    ret2 = printf("Hello, World!\n");
    cr_assert_stdout_eq_str("Hello, World!\nHello, World!\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(basic_conversions, test_mixed_formats, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("String: %s, int: %d, char: %c\n", "test", 42, 'x');
    ret2 = printf("String: %s, int: %d, char: %c\n", "test", 42, 'x');
    cr_assert_stdout_eq_str("String: test, int: 42, char: x\nString: test, int: 42, char: x\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(basic_conversions, test_return_value, .init = redirect_all_std)
{
    int ret1, ret2;

    ret1 = my_printf("Test");
    ret2 = printf("Test");
    cr_assert_eq(ret1, 4, "my_printf should return 4");
    cr_assert_eq(ret2, 4, "printf should return 4");
    cr_assert_eq(ret1, ret2, "Return values should match");
}
