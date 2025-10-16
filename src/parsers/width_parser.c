/*
** EPITECH PROJECT, 2025
** spec_parser.c
** File description:
** width parser function
*/

#include "../../include/my_printf.h"
#include <stddef.h>

const char *get_width(const char *format, spec_t *spec)
{
    size_t size = 0;
    size_t i;

    for (i = 0; format[i] >= '0' && format[i] <= '9' && format[i]; i++) {
        size = size * 10 + (format[i] - 48);
    }
    spec->width = size;
    return &format[i];
}
