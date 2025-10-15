/*
** EPITECH PROJECT, 2025
** test_length_modifiers.c
** File description:
** Tests for printf length modifiers: hh, h, l, ll, L, z, t, j
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include <stdint.h>
#include <stddef.h>

int my_printf(const char *format, ...);

void redirect_all_std(void)
{
    cr_redirect_stdout();
    cr_redirect_stderr();
}

// Tests for 'hh' (char)
Test(length_modifiers, test_hh_signed, .init = redirect_all_std)
{
    int ret1, ret2;
    char c = 42;

    ret1 = my_printf("%hhd\n", c);
    ret2 = printf("%hhd\n", c);
    cr_assert_stdout_eq_str("42\n42\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(length_modifiers, test_hh_unsigned, .init = redirect_all_std)
{
    int ret1, ret2;
    unsigned char c = 200;

    ret1 = my_printf("%hhu\n", c);
    ret2 = printf("%hhu\n", c);
    cr_assert_stdout_eq_str("200\n200\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(length_modifiers, test_hh_negative, .init = redirect_all_std)
{
    int ret1, ret2;
    signed char c = -42;

    ret1 = my_printf("%hhd\n", c);
    ret2 = printf("%hhd\n", c);
    cr_assert_stdout_eq_str("-42\n-42\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(length_modifiers, test_hh_hex, .init = redirect_all_std)
{
    int ret1, ret2;
    unsigned char c = 255;

    ret1 = my_printf("%hhx\n", c);
    ret2 = printf("%hhx\n", c);
    cr_assert_stdout_eq_str("ff\nff\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests for 'h' (short)
Test(length_modifiers, test_h_signed, .init = redirect_all_std)
{
    int ret1, ret2;
    short s = 1234;

    ret1 = my_printf("%hd\n", s);
    ret2 = printf("%hd\n", s);
    cr_assert_stdout_eq_str("1234\n1234\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(length_modifiers, test_h_unsigned, .init = redirect_all_std)
{
    int ret1, ret2;
    unsigned short s = 60000;

    ret1 = my_printf("%hu\n", s);
    ret2 = printf("%hu\n", s);
    cr_assert_stdout_eq_str("60000\n60000\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(length_modifiers, test_h_negative, .init = redirect_all_std)
{
    int ret1, ret2;
    short s = -1234;

    ret1 = my_printf("%hd\n", s);
    ret2 = printf("%hd\n", s);
    cr_assert_stdout_eq_str("-1234\n-1234\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(length_modifiers, test_h_hex, .init = redirect_all_std)
{
    int ret1, ret2;
    unsigned short s = 65535;

    ret1 = my_printf("%hx\n", s);
    ret2 = printf("%hx\n", s);
    cr_assert_stdout_eq_str("ffff\nffff\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(length_modifiers, test_h_octal, .init = redirect_all_std)
{
    int ret1, ret2;
    unsigned short s = 1000;

    ret1 = my_printf("%ho\n", s);
    ret2 = printf("%ho\n", s);
    cr_assert_stdout_eq_str("1750\n1750\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests for 'l' (long)
Test(length_modifiers, test_l_signed, .init = redirect_all_std)
{
    int ret1, ret2;
    long l = 123456789L;

    ret1 = my_printf("%ld\n", l);
    ret2 = printf("%ld\n", l);
    cr_assert_stdout_eq_str("123456789\n123456789\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(length_modifiers, test_l_unsigned, .init = redirect_all_std)
{
    int ret1, ret2;
    unsigned long l = 4000000000UL;

    ret1 = my_printf("%lu\n", l);
    ret2 = printf("%lu\n", l);
    cr_assert_stdout_eq_str("4000000000\n4000000000\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(length_modifiers, test_l_negative, .init = redirect_all_std)
{
    int ret1, ret2;
    long l = -123456789L;

    ret1 = my_printf("%ld\n", l);
    ret2 = printf("%ld\n", l);
    cr_assert_stdout_eq_str("-123456789\n-123456789\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(length_modifiers, test_l_hex, .init = redirect_all_std)
{
    int ret1, ret2;
    unsigned long l = 0xDEADBEEFUL;

    ret1 = my_printf("%lx\n", l);
    ret2 = printf("%lx\n", l);
    cr_assert_stdout_eq_str("deadbeef\ndeadbeef\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(length_modifiers, test_l_octal, .init = redirect_all_std)
{
    int ret1, ret2;
    unsigned long l = 8888UL;

    ret1 = my_printf("%lo\n", l);
    ret2 = printf("%lo\n", l);
    cr_assert_stdout_eq_str("21270\n21270\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests for 'll' (long long)
Test(length_modifiers, test_ll_signed, .init = redirect_all_std)
{
    int ret1, ret2;
    long long ll = 9223372036854775807LL;

    ret1 = my_printf("%lld\n", ll);
    ret2 = printf("%lld\n", ll);
    cr_assert_stdout_eq_str("9223372036854775807\n9223372036854775807\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(length_modifiers, test_ll_unsigned, .init = redirect_all_std)
{
    int ret1, ret2;
    unsigned long long ll = 18446744073709551615ULL;

    ret1 = my_printf("%llu\n", ll);
    ret2 = printf("%llu\n", ll);
    cr_assert_stdout_eq_str("18446744073709551615\n18446744073709551615\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(length_modifiers, test_ll_negative, .init = redirect_all_std)
{
    int ret1, ret2;
    long long ll = -9223372036854775807LL;

    ret1 = my_printf("%lld\n", ll);
    ret2 = printf("%lld\n", ll);
    cr_assert_stdout_eq_str("-9223372036854775807\n-9223372036854775807\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(length_modifiers, test_ll_hex, .init = redirect_all_std)
{
    int ret1, ret2;
    unsigned long long ll = 0xDEADBEEFCAFEBABEULL;

    ret1 = my_printf("%llx\n", ll);
    ret2 = printf("%llx\n", ll);
    cr_assert_stdout_eq_str("deadbeefcafebabedeadbeefcafebabe\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests for 'z' (size_t)
Test(length_modifiers, test_z_size, .init = redirect_all_std)
{
    int ret1, ret2;
    size_t z = 123456;

    ret1 = my_printf("%zu\n", z);
    ret2 = printf("%zu\n", z);
    cr_assert_stdout_eq_str("123456\n123456\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(length_modifiers, test_z_hex, .init = redirect_all_std)
{
    int ret1, ret2;
    size_t z = 0xABCDEF;

    ret1 = my_printf("%zx\n", z);
    ret2 = printf("%zx\n", z);
    cr_assert_stdout_eq_str("abcdef\nabcdef\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests for 't' (ptrdiff_t)
Test(length_modifiers, test_t_signed, .init = redirect_all_std)
{
    int ret1, ret2;
    ptrdiff_t t = 123456;

    ret1 = my_printf("%td\n", t);
    ret2 = printf("%td\n", t);
    cr_assert_stdout_eq_str("123456\n123456\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(length_modifiers, test_t_negative, .init = redirect_all_std)
{
    int ret1, ret2;
    ptrdiff_t t = -123456;

    ret1 = my_printf("%td\n", t);
    ret2 = printf("%td\n", t);
    cr_assert_stdout_eq_str("-123456\n-123456\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests for 'j' (intmax_t)
Test(length_modifiers, test_j_signed, .init = redirect_all_std)
{
    int ret1, ret2;
    intmax_t j = 9223372036854775807LL;

    ret1 = my_printf("%jd\n", j);
    ret2 = printf("%jd\n", j);
    cr_assert_stdout_eq_str("9223372036854775807\n9223372036854775807\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(length_modifiers, test_j_unsigned, .init = redirect_all_std)
{
    int ret1, ret2;
    uintmax_t j = 18446744073709551615ULL;

    ret1 = my_printf("%ju\n", j);
    ret2 = printf("%ju\n", j);
    cr_assert_stdout_eq_str("18446744073709551615\n18446744073709551615\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(length_modifiers, test_j_negative, .init = redirect_all_std)
{
    int ret1, ret2;
    intmax_t j = -9223372036854775807LL;

    ret1 = my_printf("%jd\n", j);
    ret2 = printf("%jd\n", j);
    cr_assert_stdout_eq_str("-9223372036854775807\n-9223372036854775807\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

// Tests combining length modifiers with flags
Test(length_modifiers, test_l_with_width, .init = redirect_all_std)
{
    int ret1, ret2;
    long l = 42L;

    ret1 = my_printf("%10ld|\n", l);
    ret2 = printf("%10ld|\n", l);
    cr_assert_stdout_eq_str("        42|\n        42|\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(length_modifiers, test_ll_with_precision, .init = redirect_all_std)
{
    int ret1, ret2;
    long long ll = 42LL;

    ret1 = my_printf("%.10lld\n", ll);
    ret2 = printf("%.10lld\n", ll);
    cr_assert_stdout_eq_str("0000000042\n0000000042\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(length_modifiers, test_h_with_plus_flag, .init = redirect_all_std)
{
    int ret1, ret2;
    short s = 42;

    ret1 = my_printf("%+hd\n", s);
    ret2 = printf("%+hd\n", s);
    cr_assert_stdout_eq_str("+42\n+42\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}

Test(length_modifiers, test_l_with_hash_flag, .init = redirect_all_std)
{
    int ret1, ret2;
    unsigned long l = 42UL;

    ret1 = my_printf("%#lx\n", l);
    ret2 = printf("%#lx\n", l);
    cr_assert_stdout_eq_str("0x2a\n0x2a\n");
    cr_assert_eq(ret1, ret2, "Return values should match");
}
