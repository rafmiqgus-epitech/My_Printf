/*
** EPITECH PROJECT, 2025
** length_handlers.c
** File description:
** file containing the handlers for each specifier combined with each length
*/

#include "../../lib/my/my.h"
#include "../../include/my_printf.h"
#include <stddef.h>
#include <stdlib.h>
#include <stdarg.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdbool.h>
#include <math.h>

static char *my_uitoa(unsigned long long nb) {
    return my_int_to_base(nb, "0123456789");
}

static char *my_lltoa(long long nb) {
    if (nb == 0) return my_strdup("0");
    int neg = (nb < 0);
    unsigned long long un = neg ? (unsigned long long)-nb : (unsigned long long)nb;
    char *str = my_int_to_base(un, "0123456789");
    if (neg) {
        char *result = malloc(my_strlen(str) + 2);
        result[0] = '-';
        my_strcpy(result + 1, str);
        free(str);
        return result;
    }
    return str;
}

static char *default_length_handler(spec_t *spec, va_list args, size_t size);

static char *safe_return(char *str)
{
    if (!str)
        return NULL;
    return str;
}

static char *hh_length_handler(spec_t *spec, va_list args, size_t size)
{
    char *str;

    if (is_in_char(spec->specifier, "di")) {
        str = my_lltoa((signed char)va_arg(args, int));
        return safe_return(str);
    }
    if (is_in_char(spec->specifier, "ouxX")) {
        unsigned char val = (unsigned char)va_arg(args, unsigned int);
        if (spec->specifier == 'o') str = my_int_to_base(val, "01234567");
        else if (spec->specifier == 'u') str = my_uitoa(val);
        else if (spec->specifier == 'x') str = my_int_to_base(val, "0123456789abcdef");
        else if (spec->specifier == 'X') str = my_int_to_base(val, "0123456789ABCDEF");
        return safe_return(str);
    }
    return default_length_handler(spec, args, size);
}

static char *ll_length_handler(spec_t *spec, va_list args, size_t size)
{
    char *str;

    if (is_in_char(spec->specifier, "di")) {
        str = my_lltoa(va_arg(args, long long));
        return safe_return(str);
    }
    if (is_in_char(spec->specifier, "ouxX")) {
        unsigned long long val = va_arg(args, unsigned long long);
        if (spec->specifier == 'o') str = my_int_to_base(val, "01234567");
        else if (spec->specifier == 'u') str = my_uitoa(val);
        else if (spec->specifier == 'x') str = my_int_to_base(val, "0123456789abcdef");
        else if (spec->specifier == 'X') str = my_int_to_base(val, "0123456789ABCDEF");
        return safe_return(str);
    }
    return default_length_handler(spec, args, size);
}

static char *h_length_handler(spec_t *spec, va_list args, size_t size)
{
    char *str;

    if (is_in_char(spec->specifier, "di")) {
        str = my_lltoa((short)va_arg(args, int));
        return safe_return(str);
    }
    if (is_in_char(spec->specifier, "ouxX")){
        unsigned short val = (unsigned short)va_arg(args, unsigned int);
        if (spec->specifier == 'o') str = my_int_to_base(val, "01234567");
        else if (spec->specifier == 'u') str = my_uitoa(val);
        else if (spec->specifier == 'x') str = my_int_to_base(val, "0123456789abcdef");
        else if (spec->specifier == 'X') str = my_int_to_base(val, "0123456789ABCDEF");
        return safe_return(str);
    }
    return default_length_handler(spec, args, size);
}

static char *j_length_handler(spec_t *spec, va_list args, size_t size)
{
    char *str;

    if (is_in_char(spec->specifier, "di")) {
        str = my_lltoa(va_arg(args, intmax_t));
        return safe_return(str);
    }
    if (is_in_char(spec->specifier, "ouxX")){
        uintmax_t val = va_arg(args, uintmax_t);
        if (spec->specifier == 'o') str = my_int_to_base(val, "01234567");
        else if (spec->specifier == 'u') str = my_uitoa(val);
        else if (spec->specifier == 'x') str = my_int_to_base(val, "0123456789abcdef");
        else if (spec->specifier == 'X') str = my_int_to_base(val, "0123456789ABCDEF");
        return safe_return(str);
    }
    return default_length_handler(spec, args, size);
}

static char *z_length_handler(spec_t *spec, va_list args, size_t size)
{
    char *str;

    if (is_in_char(spec->specifier, "di")) {
        str = my_lltoa(va_arg(args, size_t));
        return safe_return(str);
    }
    if (is_in_char(spec->specifier, "ouxX")) {
        size_t val = va_arg(args, size_t);
        if (spec->specifier == 'o') str = my_int_to_base(val, "01234567");
        else if (spec->specifier == 'u') str = my_uitoa(val);
        else if (spec->specifier == 'x') str = my_int_to_base(val, "0123456789abcdef");
        else if (spec->specifier == 'X') str = my_int_to_base(val, "0123456789ABCDEF");
        return safe_return(str);
    }
    return default_length_handler(spec, args, size);
}

static char *l_length_handler(spec_t *spec, va_list args, size_t size)
{
    char *str;

    if (is_in_char(spec->specifier, "di")) {
        str = my_lltoa(va_arg(args, long));
        return safe_return(str);
    }
    if (is_in_char(spec->specifier, "ouxX")){
        unsigned long val = va_arg(args, unsigned long);
        if (spec->specifier == 'o') str = my_int_to_base(val, "01234567");
        else if (spec->specifier == 'u') str = my_uitoa(val);
        else if (spec->specifier == 'x') str = my_int_to_base(val, "0123456789abcdef");
        else if (spec->specifier == 'X') str = my_int_to_base(val, "0123456789ABCDEF");
        return safe_return(str);
    }
    if (spec->specifier == 'f' || spec->specifier == 'F') {
        str = my_ftoa(va_arg(args, double), spec->precision);
        return safe_return(str);
    }
    if (spec->specifier == 'e' || spec->specifier == 'E') {
        str = my_dtoa_scientific(va_arg(args, double), spec->precision, spec->specifier == 'E');
        return safe_return(str);
    }
    if (spec->specifier == 'g' || spec->specifier == 'G') {
        double val = va_arg(args, double);
        double abs_val = val < 0 ? -val : val;
        int exp = 0;
        double temp = abs_val;
        while (temp >= 10.0) { temp /= 10.0; exp++; }
        while (temp < 1.0 && temp > 0.0) { temp *= 10.0; exp--; }
        if (exp < -4 || exp >= spec->precision) {
            str = my_dtoa_scientific(val, spec->precision - 1, spec->specifier == 'G');
        } else {
            str = my_ftoa(val, spec->precision - (int)log10(abs_val) - 1);
        }
        return safe_return(str);
    }
    if (spec->specifier == 'a' || spec->specifier == 'A') {
        str = my_dtoa_hex(va_arg(args, double), spec->precision, spec->specifier == 'A');
        return safe_return(str);
    }
    return default_length_handler(spec, args, size);
}

static char *l_maj_length_handler(spec_t *spec, va_list args, size_t size)
{
    char *str;
    double val = (double)va_arg(args, long double);

    if (spec->specifier == 'f' || spec->specifier == 'F') {
        str = my_ftoa(val, spec->precision);
        return safe_return(str);
    }
    if (spec->specifier == 'e' || spec->specifier == 'E') {
        str = my_dtoa_scientific(val, spec->precision, spec->specifier == 'E');
        return safe_return(str);
    }
    if (spec->specifier == 'g' || spec->specifier == 'G') {
        // For g/G, use scientific if exp < -4 or exp >= precision, else fixed
        double abs_val = val < 0 ? -val : val;
        int exp = 0;
        double temp = abs_val;
        while (temp >= 10.0) { temp /= 10.0; exp++; }
        while (temp < 1.0 && temp > 0.0) { temp *= 10.0; exp--; }
        if (exp < -4 || exp >= spec->precision) {
            str = my_dtoa_scientific(val, spec->precision - 1, spec->specifier == 'G');
        } else {
            str = my_ftoa(val, spec->precision - (int)log10(abs_val) - 1);
        }
        return safe_return(str);
    }
    if (spec->specifier == 'a' || spec->specifier == 'A') {
        str = my_dtoa_hex(val, spec->precision, spec->specifier == 'A');
        return safe_return(str);
    }
    return default_length_handler(spec, args, size);
}

static char *default_length_handler(spec_t *spec, va_list args, size_t size)
{
    char *str;

    if (is_in_char(spec->specifier, "di")) {
        str = my_lltoa(va_arg(args, int));
        return safe_return(str);
    }
    if (is_in_char(spec->specifier, "ouxX")) {
        unsigned int val = va_arg(args, unsigned int);
        if (spec->specifier == 'o') str = my_int_to_base(val, "01234567");
        else if (spec->specifier == 'u') str = my_uitoa(val);
        else if (spec->specifier == 'x') str = my_int_to_base(val, "0123456789abcdef");
        else if (spec->specifier == 'X') str = my_int_to_base(val, "0123456789ABCDEF");
        return safe_return(str);
    }
    if (spec->specifier == 'f' || spec->specifier == 'F') {
        str = my_ftoa(va_arg(args, double), spec->precision);
        return safe_return(str);
    }
    if (spec->specifier == 'e' || spec->specifier == 'E') {
        str = my_dtoa_scientific(va_arg(args, double), spec->precision, spec->specifier == 'E');
        return safe_return(str);
    }
    if (spec->specifier == 'g' || spec->specifier == 'G') {
        double val = va_arg(args, double);
        double abs_val = val < 0 ? -val : val;
        int exp = 0;
        double temp = abs_val;
        while (temp >= 10.0) { temp /= 10.0; exp++; }
        while (temp < 1.0 && temp > 0.0) { temp *= 10.0; exp--; }
        if (exp < -4 || exp >= spec->precision) {
            str = my_dtoa_scientific(val, spec->precision - 1, spec->specifier == 'G');
        } else {
            str = my_ftoa(val, spec->precision - (int)log10(abs_val) - 1);
        }
        return safe_return(str);
    }
    if (spec->specifier == 'a' || spec->specifier == 'A') {
        str = my_dtoa_hex(va_arg(args, double), spec->precision, spec->specifier == 'A');
        return safe_return(str);
    }
    return NULL;
}

char *length_handler(spec_t *spec, va_list args, size_t size)
{
    if (spec->length[0] == '\0')
        return default_length_handler(spec, args, size);
    if (my_strcmp(spec->length, "hh") == 0)
        return hh_length_handler(spec, args, size);
    if (my_strcmp(spec->length, "h") == 0)
        return h_length_handler(spec, args, size);
    if (my_strcmp(spec->length, "l") == 0)
        return l_length_handler(spec, args, size);
    if (my_strcmp(spec->length, "ll") == 0)
        return ll_length_handler(spec, args, size);
    if (my_strcmp(spec->length, "j") == 0)
        return j_length_handler(spec, args, size);
    if (my_strcmp(spec->length, "z") == 0)
        return z_length_handler(spec, args, size);
    if (my_strcmp(spec->length, "L") == 0)
        return l_maj_length_handler(spec, args, size);
    return NULL;
}
