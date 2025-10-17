/*
** EPITECH PROJECT, 2025
** spec_parser.c
** File description:
** flags parser function
*/

#include "../../include/my_printf.h"
#include <stddef.h>

static bool is_length(char c)
{
    return (c == 'h' || c == 'l' || c == 'L' ||
        c == 'j' || c == 'z' || c == 't');
}

const char *get_length(const char *format, spec_t *spec)
{
    if (is_length(format[0])) {
        if (format[0] == 'h' && format[1] == 'h') {
            spec->length[0] = 'h';
            spec->length[1] = 'h';
            return &format[2];
        }
        if (format[0] == 'l' && format[1] == 'l') {
            spec->length[0] = 'l';
            spec->length[1] = 'l';
            return &format[2];
        }
        spec->length[0] = format[0];
        return &format[1];
    }
    spec->length[0] = '\0';
    return format;
}
