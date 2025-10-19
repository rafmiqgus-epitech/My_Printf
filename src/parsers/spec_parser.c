/*
** EPITECH PROJECT, 2025
** spec_parser.c
** File description:
** spec parser function
*/

#include "../../include/my_printf.h"

spec_t spec_parser(const char *format, va_list args)
{
    spec_t spec = {NULL, 0, 0, NULL, NULL};

    format = get_flags(format, &spec);
    format = get_width(format, &spec, args);
    format = get_precision(format, &spec);
    format = get_length(format, &spec);
    get_specifier(format, &spec);
    return spec;
}
