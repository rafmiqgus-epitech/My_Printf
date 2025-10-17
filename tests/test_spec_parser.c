/*
** EPITECH PROJECT, 2025
** test_spec_parser.c
** File description:
** Unit tests for spec_parser function
*/

#include <criterion/criterion.h>
#include "../include/my_printf.h"
#include <string.h>

Test(spec_parser, test_simple_specifier_d)
{
    spec_t spec = spec_parser("d");

    cr_assert_eq(spec.specifier, 'd');
    cr_assert_eq(spec.width, 0);
    cr_assert_eq(spec.precision, 0);
    cr_assert_eq(spec.flags.hash, false);
    cr_assert_eq(spec.flags.zero, false);
    cr_assert_eq(spec.flags.minus, false);
    cr_assert_eq(spec.flags.plus, false);
    cr_assert_eq(spec.flags.space, false);
    cr_assert_eq(spec.length[0], '\0');
}

Test(spec_parser, test_simple_specifier_s)
{
    spec_t spec = spec_parser("s");

    cr_assert_eq(spec.specifier, 's');
    cr_assert_eq(spec.width, 0);
    cr_assert_eq(spec.precision, 0);
}

Test(spec_parser, test_simple_specifier_c)
{
    spec_t spec = spec_parser("c");

    cr_assert_eq(spec.specifier, 'c');
}

Test(spec_parser, test_simple_specifier_x)
{
    spec_t spec = spec_parser("x");

    cr_assert_eq(spec.specifier, 'x');
}

Test(spec_parser, test_simple_specifier_X)
{
    spec_t spec = spec_parser("X");

    cr_assert_eq(spec.specifier, 'X');
}

Test(spec_parser, test_simple_specifier_p)
{
    spec_t spec = spec_parser("p");

    cr_assert_eq(spec.specifier, 'p');
}

Test(spec_parser, test_flag_hash)
{
    spec_t spec = spec_parser("#x");

    cr_assert_eq(spec.flags.hash, true);
    cr_assert_eq(spec.specifier, 'x');
}

Test(spec_parser, test_flag_zero)
{
    spec_t spec = spec_parser("0d");

    cr_assert_eq(spec.flags.zero, true);
    cr_assert_eq(spec.specifier, 'd');
}

Test(spec_parser, test_flag_minus)
{
    spec_t spec = spec_parser("-s");

    cr_assert_eq(spec.flags.minus, true);
    cr_assert_eq(spec.specifier, 's');
}

Test(spec_parser, test_flag_plus)
{
    spec_t spec = spec_parser("+d");

    cr_assert_eq(spec.flags.plus, true);
    cr_assert_eq(spec.specifier, 'd');
}

Test(spec_parser, test_flag_space)
{
    spec_t spec = spec_parser(" d");

    cr_assert_eq(spec.flags.space, true);
    cr_assert_eq(spec.specifier, 'd');
}

Test(spec_parser, test_multiple_flags)
{
    spec_t spec = spec_parser("#+0d");

    cr_assert_eq(spec.flags.hash, true);
    cr_assert_eq(spec.flags.plus, true);
    cr_assert_eq(spec.flags.zero, true);
    cr_assert_eq(spec.specifier, 'd');
}

Test(spec_parser, test_all_flags)
{
    spec_t spec = spec_parser("#0-+ d");

    cr_assert_eq(spec.flags.hash, true);
    cr_assert_eq(spec.flags.zero, true);
    cr_assert_eq(spec.flags.minus, true);
    cr_assert_eq(spec.flags.plus, true);
    cr_assert_eq(spec.flags.space, true);
    cr_assert_eq(spec.specifier, 'd');
}

Test(spec_parser, test_width_single_digit)
{
    spec_t spec = spec_parser("5d");

    cr_assert_eq(spec.width, 5);
    cr_assert_eq(spec.specifier, 'd');
}

Test(spec_parser, test_width_multiple_digits)
{
    spec_t spec = spec_parser("42d");

    cr_assert_eq(spec.width, 42);
    cr_assert_eq(spec.specifier, 'd');
}

Test(spec_parser, test_width_large)
{
    spec_t spec = spec_parser("1234s");

    cr_assert_eq(spec.width, 1234);
    cr_assert_eq(spec.specifier, 's');
}

Test(spec_parser, test_precision_simple)
{
    spec_t spec = spec_parser(".5s");

    cr_assert_eq(spec.precision, 5);
    cr_assert_eq(spec.specifier, 's');
}

Test(spec_parser, test_precision_zero)
{
    spec_t spec = spec_parser(".0d");

    cr_assert_eq(spec.precision, 0);
    cr_assert_eq(spec.specifier, 'd');
}

Test(spec_parser, test_precision_multiple_digits)
{
    spec_t spec = spec_parser(".123d");

    cr_assert_eq(spec.precision, 123);
    cr_assert_eq(spec.specifier, 'd');
}

Test(spec_parser, test_no_precision)
{
    spec_t spec = spec_parser("d");

    cr_assert_eq(spec.precision, 0);
    cr_assert_eq(spec.specifier, 'd');
}

Test(spec_parser, test_length_h)
{
    spec_t spec = spec_parser("hd");

    cr_assert_eq(spec.length[0], 'h');
    cr_assert_eq(spec.length[1], '\0');
    cr_assert_eq(spec.specifier, 'd');
}

Test(spec_parser, test_length_hh)
{
    spec_t spec = spec_parser("hhd");

    cr_assert_eq(spec.length[0], 'h');
    cr_assert_eq(spec.length[1], 'h');
    cr_assert_eq(spec.specifier, 'd');
}

Test(spec_parser, test_length_l)
{
    spec_t spec = spec_parser("ld");

    cr_assert_eq(spec.length[0], 'l');
    cr_assert_eq(spec.length[1], '\0');
    cr_assert_eq(spec.specifier, 'd');
}

Test(spec_parser, test_length_ll)
{
    spec_t spec = spec_parser("lld");

    cr_assert_eq(spec.length[0], 'l');
    cr_assert_eq(spec.length[1], 'l');
    cr_assert_eq(spec.specifier, 'd');
}

Test(spec_parser, test_length_L)
{
    spec_t spec = spec_parser("Lf");

    cr_assert_eq(spec.length[0], 'L');
    cr_assert_eq(spec.specifier, 'f');
}

Test(spec_parser, test_length_j)
{
    spec_t spec = spec_parser("jd");

    cr_assert_eq(spec.length[0], 'j');
    cr_assert_eq(spec.specifier, 'd');
}

Test(spec_parser, test_length_z)
{
    spec_t spec = spec_parser("zu");

    cr_assert_eq(spec.length[0], 'z');
    cr_assert_eq(spec.specifier, 'u');
}

Test(spec_parser, test_length_t)
{
    spec_t spec = spec_parser("td");

    cr_assert_eq(spec.length[0], 't');
    cr_assert_eq(spec.specifier, 'd');
}

Test(spec_parser, test_flags_and_width)
{
    spec_t spec = spec_parser("010d");

    cr_assert_eq(spec.flags.zero, true);
    cr_assert_eq(spec.width, 10);
    cr_assert_eq(spec.specifier, 'd');
}

Test(spec_parser, test_flags_width_precision)
{
    spec_t spec = spec_parser("-10.5s");

    cr_assert_eq(spec.flags.minus, true);
    cr_assert_eq(spec.width, 10);
    cr_assert_eq(spec.precision, 5);
    cr_assert_eq(spec.specifier, 's');
}

Test(spec_parser, test_width_and_precision)
{
    spec_t spec = spec_parser("10.5f");

    cr_assert_eq(spec.width, 10);
    cr_assert_eq(spec.precision, 5);
    cr_assert_eq(spec.specifier, 'f');
}

Test(spec_parser, test_width_and_length)
{
    spec_t spec = spec_parser("10ld");

    cr_assert_eq(spec.width, 10);
    cr_assert_eq(spec.length[0], 'l');
    cr_assert_eq(spec.specifier, 'd');
}

Test(spec_parser, test_precision_and_length)
{
    spec_t spec = spec_parser(".5ld");

    cr_assert_eq(spec.precision, 5);
    cr_assert_eq(spec.length[0], 'l');
    cr_assert_eq(spec.specifier, 'd');
}

Test(spec_parser, test_complete_format)
{
    spec_t spec = spec_parser("+015.10lld");

    cr_assert_eq(spec.flags.plus, true);
    cr_assert_eq(spec.flags.zero, true);
    cr_assert_eq(spec.width, 15);
    cr_assert_eq(spec.precision, 10);
    cr_assert_eq(spec.length[0], 'l');
    cr_assert_eq(spec.length[1], 'l');
    cr_assert_eq(spec.specifier, 'd');
}

Test(spec_parser, test_complete_format_with_hash)
{
    spec_t spec = spec_parser("#-20.8llx");

    cr_assert_eq(spec.flags.hash, true);
    cr_assert_eq(spec.flags.minus, true);
    cr_assert_eq(spec.width, 20);
    cr_assert_eq(spec.precision, 8);
    cr_assert_eq(spec.length[0], 'l');
    cr_assert_eq(spec.length[1], 'l');
    cr_assert_eq(spec.specifier, 'x');
}

Test(spec_parser, test_all_flags_with_width_precision_length)
{
    spec_t spec = spec_parser("#0-+ 25.12hhd");

    cr_assert_eq(spec.flags.hash, true);
    cr_assert_eq(spec.flags.zero, true);
    cr_assert_eq(spec.flags.minus, true);
    cr_assert_eq(spec.flags.plus, true);
    cr_assert_eq(spec.flags.space, true);
    cr_assert_eq(spec.width, 25);
    cr_assert_eq(spec.precision, 12);
    cr_assert_eq(spec.length[0], 'h');
    cr_assert_eq(spec.length[1], 'h');
    cr_assert_eq(spec.specifier, 'd');
}

Test(spec_parser, test_zero_width)
{
    spec_t spec = spec_parser("0d");

    cr_assert_eq(spec.flags.zero, true);
    cr_assert_eq(spec.width, 0);
    cr_assert_eq(spec.specifier, 'd');
}

Test(spec_parser, test_percent_specifier)
{
    spec_t spec = spec_parser("%");

    cr_assert_eq(spec.specifier, '%');
}

Test(spec_parser, test_width_with_leading_zeros)
{
    spec_t spec = spec_parser("0042d");

    cr_assert_eq(spec.flags.zero, true);
    cr_assert_eq(spec.width, 42);
    cr_assert_eq(spec.specifier, 'd');
}

Test(spec_parser, test_various_specifiers)
{
    spec_t spec;

    spec = spec_parser("i");
    cr_assert_eq(spec.specifier, 'i');

    spec = spec_parser("u");
    cr_assert_eq(spec.specifier, 'u');

    spec = spec_parser("o");
    cr_assert_eq(spec.specifier, 'o');

    spec = spec_parser("f");
    cr_assert_eq(spec.specifier, 'f');

    spec = spec_parser("F");
    cr_assert_eq(spec.specifier, 'F');

    spec = spec_parser("e");
    cr_assert_eq(spec.specifier, 'e');

    spec = spec_parser("E");
    cr_assert_eq(spec.specifier, 'E');

    spec = spec_parser("g");
    cr_assert_eq(spec.specifier, 'g');

    spec = spec_parser("G");
    cr_assert_eq(spec.specifier, 'G');

    spec = spec_parser("a");
    cr_assert_eq(spec.specifier, 'a');

    spec = spec_parser("A");
    cr_assert_eq(spec.specifier, 'A');

    spec = spec_parser("n");
    cr_assert_eq(spec.specifier, 'n');
}

Test(spec_parser, test_realistic_format_1)
{
    spec_t spec = spec_parser("08x");

    cr_assert_eq(spec.flags.zero, true);
    cr_assert_eq(spec.width, 8);
    cr_assert_eq(spec.specifier, 'x');
}

Test(spec_parser, test_realistic_format_2)
{
    spec_t spec = spec_parser("#010x");

    cr_assert_eq(spec.flags.hash, true);
    cr_assert_eq(spec.flags.zero, true);
    cr_assert_eq(spec.width, 10);
    cr_assert_eq(spec.specifier, 'x');
}

Test(spec_parser, test_realistic_format_3)
{
    spec_t spec = spec_parser("-30s");

    cr_assert_eq(spec.flags.minus, true);
    cr_assert_eq(spec.width, 30);
    cr_assert_eq(spec.specifier, 's');
}

Test(spec_parser, test_realistic_format_4)
{
    spec_t spec = spec_parser("+d");

    cr_assert_eq(spec.flags.plus, true);
    cr_assert_eq(spec.specifier, 'd');
}

Test(spec_parser, test_realistic_format_5)
{
    spec_t spec = spec_parser(" d");

    cr_assert_eq(spec.flags.space, true);
    cr_assert_eq(spec.specifier, 'd');
}

Test(spec_parser, test_realistic_format_6)
{
    spec_t spec = spec_parser(".2f");

    cr_assert_eq(spec.precision, 2);
    cr_assert_eq(spec.specifier, 'f');
}

Test(spec_parser, test_realistic_format_7)
{
    spec_t spec = spec_parser("10.2f");

    cr_assert_eq(spec.width, 10);
    cr_assert_eq(spec.precision, 2);
    cr_assert_eq(spec.specifier, 'f');
}

Test(spec_parser, test_invalid_specifier_simple)
{
    spec_t spec = spec_parser("q");

    cr_assert_eq(spec.specifier, '\0');
}

Test(spec_parser, test_invalid_specifier_with_flags)
{
    spec_t spec = spec_parser("+q");

    cr_assert_eq(spec.flags.plus, true);
    cr_assert_eq(spec.specifier, '\0');
}

Test(spec_parser, test_invalid_specifier_with_width)
{
    spec_t spec = spec_parser("10z");

    cr_assert_eq(spec.width, 10);
    cr_assert_eq(spec.specifier, '\0');
}

Test(spec_parser, test_invalid_specifier_complete)
{
    spec_t spec = spec_parser("#-15.5llQ");

    cr_assert_eq(spec.flags.hash, true);
    cr_assert_eq(spec.flags.minus, true);
    cr_assert_eq(spec.width, 15);
    cr_assert_eq(spec.precision, 5);
    cr_assert_eq(spec.length[0], 'l');
    cr_assert_eq(spec.length[1], 'l');
    cr_assert_eq(spec.specifier, '\0');
}

Test(spec_parser, test_empty_string)
{
    spec_t spec = spec_parser("");

    cr_assert_eq(spec.specifier, '\0');
    cr_assert_eq(spec.width, 0);
    cr_assert_eq(spec.precision, 0);
}

Test(spec_parser, test_dot_without_digits)
{
    spec_t spec = spec_parser(".s");

    cr_assert_eq(spec.precision, 0);
    cr_assert_eq(spec.specifier, 's');
}

Test(spec_parser, test_dot_without_digits_other_specifier)
{
    spec_t spec = spec_parser(".d");

    cr_assert_eq(spec.precision, 0);
    cr_assert_eq(spec.specifier, 'd');
}

Test(spec_parser, test_width_zero)
{
    spec_t spec = spec_parser("0s");

    cr_assert_eq(spec.flags.zero, true);
    cr_assert_eq(spec.width, 0);
    cr_assert_eq(spec.specifier, 's');
}

Test(spec_parser, test_width_one)
{
    spec_t spec = spec_parser("1d");

    cr_assert_eq(spec.width, 1);
    cr_assert_eq(spec.specifier, 'd');
}

Test(spec_parser, test_precision_one)
{
    spec_t spec = spec_parser(".1s");

    cr_assert_eq(spec.precision, 1);
    cr_assert_eq(spec.specifier, 's');
}

Test(spec_parser, test_very_large_width)
{
    spec_t spec = spec_parser("999999d");

    cr_assert_eq(spec.width, 999999);
    cr_assert_eq(spec.specifier, 'd');
}

Test(spec_parser, test_very_large_precision)
{
    spec_t spec = spec_parser(".999999f");

    cr_assert_eq(spec.precision, 999999);
    cr_assert_eq(spec.specifier, 'f');
}

Test(spec_parser, test_conflicting_flags_minus_zero)
{
    spec_t spec = spec_parser("-010d");

    cr_assert_eq(spec.flags.minus, true);
    cr_assert_eq(spec.flags.zero, true);
    cr_assert_eq(spec.width, 10);
    cr_assert_eq(spec.specifier, 'd');
}

Test(spec_parser, test_conflicting_flags_zero_minus)
{
    spec_t spec = spec_parser("0-10d");

    cr_assert_eq(spec.flags.zero, true);
    cr_assert_eq(spec.flags.minus, true);
    cr_assert_eq(spec.width, 10);
    cr_assert_eq(spec.specifier, 'd');
}

Test(spec_parser, test_conflicting_flags_plus_space)
{
    spec_t spec = spec_parser("+ d");

    cr_assert_eq(spec.flags.plus, true);
    cr_assert_eq(spec.flags.space, true);
    cr_assert_eq(spec.specifier, 'd');
}

Test(spec_parser, test_conflicting_flags_space_plus)
{
    spec_t spec = spec_parser(" +d");

    cr_assert_eq(spec.flags.space, true);
    cr_assert_eq(spec.flags.plus, true);
    cr_assert_eq(spec.specifier, 'd');
}

Test(spec_parser, test_duplicate_flags)
{
    spec_t spec = spec_parser("000d");

    cr_assert_eq(spec.flags.zero, true);
    cr_assert_eq(spec.width, 0);
    cr_assert_eq(spec.specifier, 'd');
}

Test(spec_parser, test_duplicate_hash_flags)
{
    spec_t spec = spec_parser("###x");

    cr_assert_eq(spec.flags.hash, true);
    cr_assert_eq(spec.specifier, 'x');
}

Test(spec_parser, test_all_flags_duplicated)
{
    spec_t spec = spec_parser("##--++  00d");

    cr_assert_eq(spec.flags.hash, true);
    cr_assert_eq(spec.flags.minus, true);
    cr_assert_eq(spec.flags.plus, true);
    cr_assert_eq(spec.flags.space, true);
    cr_assert_eq(spec.flags.zero, true);
    cr_assert_eq(spec.width, 0);
    cr_assert_eq(spec.specifier, 'd');
}

Test(spec_parser, test_precision_with_zero)
{
    spec_t spec = spec_parser(".0f");

    cr_assert_eq(spec.precision, 0);
    cr_assert_eq(spec.specifier, 'f');
}

Test(spec_parser, test_width_and_precision_both_zero)
{
    spec_t spec = spec_parser("0.0d");

    cr_assert_eq(spec.flags.zero, true);
    cr_assert_eq(spec.width, 0);
    cr_assert_eq(spec.precision, 0);
    cr_assert_eq(spec.specifier, 'd');
}

Test(spec_parser, test_width_and_precision_both_one)
{
    spec_t spec = spec_parser("1.1f");

    cr_assert_eq(spec.width, 1);
    cr_assert_eq(spec.precision, 1);
    cr_assert_eq(spec.specifier, 'f');
}

Test(spec_parser, test_only_flags_no_specifier)
{
    spec_t spec = spec_parser("+-#0 ");

    cr_assert_eq(spec.flags.plus, true);
    cr_assert_eq(spec.flags.minus, true);
    cr_assert_eq(spec.flags.hash, true);
    cr_assert_eq(spec.flags.zero, true);
    cr_assert_eq(spec.flags.space, true);
    cr_assert_eq(spec.specifier, '\0');
}

Test(spec_parser, test_only_width_no_specifier)
{
    spec_t spec = spec_parser("42");

    cr_assert_eq(spec.width, 42);
    cr_assert_eq(spec.specifier, '\0');
}

Test(spec_parser, test_only_precision_no_specifier)
{
    spec_t spec = spec_parser(".10");

    cr_assert_eq(spec.precision, 10);
    cr_assert_eq(spec.specifier, '\0');
}

Test(spec_parser, test_only_length_no_specifier)
{
    spec_t spec = spec_parser("ll");

    cr_assert_eq(spec.length[0], 'l');
    cr_assert_eq(spec.length[1], 'l');
    cr_assert_eq(spec.specifier, '\0');
}

Test(spec_parser, test_hash_with_decimal)
{
    spec_t spec = spec_parser("#d");

    cr_assert_eq(spec.flags.hash, true);
    cr_assert_eq(spec.specifier, 'd');
}

Test(spec_parser, test_hash_with_string)
{
    spec_t spec = spec_parser("#s");

    cr_assert_eq(spec.flags.hash, true);
    cr_assert_eq(spec.specifier, 's');
}

Test(spec_parser, test_plus_with_unsigned)
{
    spec_t spec = spec_parser("+u");

    cr_assert_eq(spec.flags.plus, true);
    cr_assert_eq(spec.specifier, 'u');
}

Test(spec_parser, test_space_with_string)
{
    spec_t spec = spec_parser(" s");

    cr_assert_eq(spec.flags.space, true);
    cr_assert_eq(spec.specifier, 's');
}

Test(spec_parser, test_zero_with_string)
{
    spec_t spec = spec_parser("0s");

    cr_assert_eq(spec.flags.zero, true);
    cr_assert_eq(spec.specifier, 's');
}

Test(spec_parser, test_minus_with_precision)
{
    spec_t spec = spec_parser("-.5s");

    cr_assert_eq(spec.flags.minus, true);
    cr_assert_eq(spec.precision, 5);
    cr_assert_eq(spec.specifier, 's');
}

Test(spec_parser, test_complex_width_leading_zeros)
{
    spec_t spec = spec_parser("0000123d");

    cr_assert_eq(spec.flags.zero, true);
    cr_assert_eq(spec.width, 123);
    cr_assert_eq(spec.specifier, 'd');
}

Test(spec_parser, test_precision_large_value)
{
    spec_t spec = spec_parser(".123456789d");

    cr_assert_eq(spec.precision, 123456789);
    cr_assert_eq(spec.specifier, 'd');
}

Test(spec_parser, test_width_large_value)
{
    spec_t spec = spec_parser("123456789d");

    cr_assert_eq(spec.width, 123456789);
    cr_assert_eq(spec.specifier, 'd');
}

Test(spec_parser, test_length_h_with_all_components)
{
    spec_t spec = spec_parser("+-#0 42.10hd");

    cr_assert_eq(spec.flags.plus, true);
    cr_assert_eq(spec.flags.minus, true);
    cr_assert_eq(spec.flags.hash, true);
    cr_assert_eq(spec.flags.zero, true);
    cr_assert_eq(spec.flags.space, true);
    cr_assert_eq(spec.width, 42);
    cr_assert_eq(spec.precision, 10);
    cr_assert_eq(spec.length[0], 'h');
    cr_assert_eq(spec.specifier, 'd');
}

Test(spec_parser, test_length_hh_with_all_components)
{
    spec_t spec = spec_parser("#-100.50hhd");

    cr_assert_eq(spec.flags.hash, true);
    cr_assert_eq(spec.flags.minus, true);
    cr_assert_eq(spec.width, 100);
    cr_assert_eq(spec.precision, 50);
    cr_assert_eq(spec.length[0], 'h');
    cr_assert_eq(spec.length[1], 'h');
    cr_assert_eq(spec.specifier, 'd');
}

Test(spec_parser, test_length_j_with_unsigned)
{
    spec_t spec = spec_parser("ju");

    cr_assert_eq(spec.length[0], 'j');
    cr_assert_eq(spec.specifier, 'u');
}

Test(spec_parser, test_length_z_with_octal)
{
    spec_t spec = spec_parser("zo");

    cr_assert_eq(spec.length[0], 'z');
    cr_assert_eq(spec.specifier, 'o');
}

Test(spec_parser, test_length_t_with_hex)
{
    spec_t spec = spec_parser("tx");

    cr_assert_eq(spec.length[0], 't');
    cr_assert_eq(spec.specifier, 'x');
}

Test(spec_parser, test_length_L_with_float)
{
    spec_t spec = spec_parser("Lf");

    cr_assert_eq(spec.length[0], 'L');
    cr_assert_eq(spec.specifier, 'f');
}

Test(spec_parser, test_minimal_width_precision)
{
    spec_t spec = spec_parser("1.0s");

    cr_assert_eq(spec.width, 1);
    cr_assert_eq(spec.precision, 0);
    cr_assert_eq(spec.specifier, 's');
}

Test(spec_parser, test_scientific_notation_specifiers)
{
    spec_t spec;

    spec = spec_parser("e");
    cr_assert_eq(spec.specifier, 'e');

    spec = spec_parser("E");
    cr_assert_eq(spec.specifier, 'E');

    spec = spec_parser(".5e");
    cr_assert_eq(spec.precision, 5);
    cr_assert_eq(spec.specifier, 'e');
}

Test(spec_parser, test_hex_float_specifiers)
{
    spec_t spec;

    spec = spec_parser("a");
    cr_assert_eq(spec.specifier, 'a');

    spec = spec_parser("A");
    cr_assert_eq(spec.specifier, 'A');

    spec = spec_parser("#a");
    cr_assert_eq(spec.flags.hash, true);
    cr_assert_eq(spec.specifier, 'a');
}

Test(spec_parser, test_pointer_with_flags)
{
    spec_t spec = spec_parser("#-20p");

    cr_assert_eq(spec.flags.hash, true);
    cr_assert_eq(spec.flags.minus, true);
    cr_assert_eq(spec.width, 20);
    cr_assert_eq(spec.specifier, 'p');
}

Test(spec_parser, test_n_specifier_with_length)
{
    spec_t spec = spec_parser("lln");

    cr_assert_eq(spec.length[0], 'l');
    cr_assert_eq(spec.length[1], 'l');
    cr_assert_eq(spec.specifier, 'n');
}

Test(spec_parser, test_char_with_width)
{
    spec_t spec = spec_parser("10c");

    cr_assert_eq(spec.width, 10);
    cr_assert_eq(spec.specifier, 'c');
}

Test(spec_parser, test_char_with_minus_and_width)
{
    spec_t spec = spec_parser("-10c");

    cr_assert_eq(spec.flags.minus, true);
    cr_assert_eq(spec.width, 10);
    cr_assert_eq(spec.specifier, 'c');
}

Test(spec_parser, test_octal_with_hash)
{
    spec_t spec = spec_parser("#o");

    cr_assert_eq(spec.flags.hash, true);
    cr_assert_eq(spec.specifier, 'o');
}

Test(spec_parser, test_octal_with_hash_and_width)
{
    spec_t spec = spec_parser("#10o");

    cr_assert_eq(spec.flags.hash, true);
    cr_assert_eq(spec.width, 10);
    cr_assert_eq(spec.specifier, 'o');
}

Test(spec_parser, test_uppercase_hex_with_hash)
{
    spec_t spec = spec_parser("#X");

    cr_assert_eq(spec.flags.hash, true);
    cr_assert_eq(spec.specifier, 'X');
}

Test(spec_parser, test_multiple_invalid_chars)
{
    spec_t spec = spec_parser("qwk");

    cr_assert_eq(spec.specifier, '\0');
}

Test(spec_parser, test_invalid_char_after_valid_format)
{
    spec_t spec = spec_parser("10dq");

    cr_assert_eq(spec.width, 10);
    cr_assert_eq(spec.specifier, 'd');
}

Test(spec_parser, test_g_specifier_variations)
{
    spec_t spec;

    spec = spec_parser("g");
    cr_assert_eq(spec.specifier, 'g');

    spec = spec_parser("G");
    cr_assert_eq(spec.specifier, 'G');

    spec = spec_parser(".5g");
    cr_assert_eq(spec.precision, 5);
    cr_assert_eq(spec.specifier, 'g');

    spec = spec_parser("#g");
    cr_assert_eq(spec.flags.hash, true);
    cr_assert_eq(spec.specifier, 'g');
}

Test(spec_parser, test_float_variations)
{
    spec_t spec;

    spec = spec_parser("f");
    cr_assert_eq(spec.specifier, 'f');

    spec = spec_parser("F");
    cr_assert_eq(spec.specifier, 'F');

    spec = spec_parser("10.2f");
    cr_assert_eq(spec.width, 10);
    cr_assert_eq(spec.precision, 2);
    cr_assert_eq(spec.specifier, 'f');

    spec = spec_parser("+010.2f");
    cr_assert_eq(spec.flags.plus, true);
    cr_assert_eq(spec.flags.zero, true);
    cr_assert_eq(spec.width, 10);
    cr_assert_eq(spec.precision, 2);
    cr_assert_eq(spec.specifier, 'f');
}

Test(spec_parser, test_extreme_combinations)
{
    spec_t spec = spec_parser("+-#0 999.888hhX");

    cr_assert_eq(spec.flags.plus, true);
    cr_assert_eq(spec.flags.minus, true);
    cr_assert_eq(spec.flags.hash, true);
    cr_assert_eq(spec.flags.zero, true);
    cr_assert_eq(spec.flags.space, true);
    cr_assert_eq(spec.width, 999);
    cr_assert_eq(spec.precision, 888);
    cr_assert_eq(spec.length[0], 'h');
    cr_assert_eq(spec.length[1], 'h');
    cr_assert_eq(spec.specifier, 'X');
}

Test(spec_parser, test_incomplete_format_just_percent)
{
    spec_t spec = spec_parser("");

    cr_assert_eq(spec.specifier, '\0');
    cr_assert_eq(spec.width, 0);
    cr_assert_eq(spec.precision, 0);
}

Test(spec_parser, test_invalid_chars_after_percent)
{
    spec_t spec = spec_parser("((()))");

    cr_assert_eq(spec.specifier, '\0');
}

Test(spec_parser, test_invalid_chars_parentheses)
{
    spec_t spec = spec_parser("()");

    cr_assert_eq(spec.specifier, '\0');
}

Test(spec_parser, test_invalid_chars_brackets)
{
    spec_t spec = spec_parser("[]");

    cr_assert_eq(spec.specifier, '\0');
}

Test(spec_parser, test_invalid_chars_braces)
{
    spec_t spec = spec_parser("{}");

    cr_assert_eq(spec.specifier, '\0');
}

Test(spec_parser, test_invalid_chars_special_symbols)
{
    spec_t spec = spec_parser("@$&");

    cr_assert_eq(spec.specifier, '\0');
}

Test(spec_parser, test_invalid_chars_punctuation)
{
    spec_t spec = spec_parser("!?;:");

    cr_assert_eq(spec.specifier, '\0');
}

Test(spec_parser, test_invalid_chars_with_width)
{
    spec_t spec = spec_parser("10@");

    cr_assert_eq(spec.width, 10);
    cr_assert_eq(spec.specifier, '\0');
}

Test(spec_parser, test_invalid_chars_with_flags)
{
    spec_t spec = spec_parser("+@");

    cr_assert_eq(spec.flags.plus, true);
    cr_assert_eq(spec.specifier, '\0');
}

Test(spec_parser, test_invalid_chars_mixed)
{
    spec_t spec = spec_parser("!@$");

    cr_assert_eq(spec.specifier, '\0');
}

Test(spec_parser, test_format_with_underscore)
{
    spec_t spec = spec_parser("_");

    cr_assert_eq(spec.specifier, '\0');
}

Test(spec_parser, test_format_with_backslash)
{
    spec_t spec = spec_parser("\\");

    cr_assert_eq(spec.specifier, '\0');
}

Test(spec_parser, test_format_with_quotes)
{
    spec_t spec = spec_parser("\"'`");

    cr_assert_eq(spec.specifier, '\0');
}

Test(spec_parser, test_format_with_asterisk)
{
    spec_t spec = spec_parser("*");

    cr_assert_eq(spec.specifier, '\0');
}

Test(spec_parser, test_format_with_tilde)
{
    spec_t spec = spec_parser("~");

    cr_assert_eq(spec.specifier, '\0');
}

Test(spec_parser, test_format_with_pipe)
{
    spec_t spec = spec_parser("|");

    cr_assert_eq(spec.specifier, '\0');
}

Test(spec_parser, test_format_with_caret)
{
    spec_t spec = spec_parser("^");

    cr_assert_eq(spec.specifier, '\0');
}

Test(spec_parser, test_format_with_ampersand)
{
    spec_t spec = spec_parser("&");

    cr_assert_eq(spec.specifier, '\0');
}

Test(spec_parser, test_number_after_invalid)
{
    spec_t spec = spec_parser("@10");

    cr_assert_eq(spec.specifier, '\0');
}

Test(spec_parser, test_valid_after_all_components_missing_spec)
{
    spec_t spec = spec_parser("+-10.5ll");

    cr_assert_eq(spec.flags.plus, true);
    cr_assert_eq(spec.flags.minus, true);
    cr_assert_eq(spec.width, 10);
    cr_assert_eq(spec.precision, 5);
    cr_assert_eq(spec.length[0], 'l');
    cr_assert_eq(spec.length[1], 'l');
    cr_assert_eq(spec.specifier, '\0');
}
