/*
** EPITECH PROJECT, 2025
** precision_parser.c
** File description:
** precision parser function
*/

#include "../../include/my_printf.h"
#include <stddef.h>

const char *get_precision(const char *format, spec_t *spec)
{
    size_t precision = 0;
    size_t i;

    if (format[0] != '.')
        return format;
    for (i = 1; format[i] >= '0' && format[i] <= '9' && format[i]; i++) {
        precision = precision * 10 + (format[i] - 48);
    }
    spec->precision = precision;
    return &format[i];
}
