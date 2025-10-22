/*
** EPITECH PROJECT, 2025
** length_handlers.c
** File description:
** file containing the handlers for each specifier combined with each length
*/

#include "../../include/my.h"
#include "../../include/my_printf.h"
#include <stddef.h>
#include <stdlib.h>
#include <stdarg.h>

static char *default_length_handler(spec_t spec, va_list args, size_t size)
{
    char *str;

    if (spec.specifier == 'd' || spec.specifier == 'i') {
        str = my_itoa(va_arg(args, int));
        if (!str)
            return NULL;
        return str;
    }
    if (spec.specifier == 'o' || spec.specifier == 'u' ||
        spec.specifier == 'x' || spec.specifier == 'X') {
        str = my_itoa(va_arg(args, unsigned int));
        if (!str)
            return NULL;
        return str;
    }
    if (spec.specifier == 'f' || spec.specifier == 'F' ||
        spec.specifier == 'e' || spec.specifier == 'E' ||
        spec.specifier == 'g' || spec.specifier == 'G' ||
        spec.specifier == 'a' || spec.specifier == 'A') {
        str = my_ftoa(va_arg(args, double));
        if (!str)
            return NULL;
        free(str);
        return str;
    }
    if (spec.specifier == 'n') {
        int *ptr = va_arg(args, int *);
        *ptr = size;
        str = malloc(1);
        str[0] = '\0';
        return str;
    }
}

char *length_handler(spec_t spec, va_list args, size_t size)
{
    if (spec.length[0] == '\0')
        return default_length_handler(spec, args, size);
    if (my_strcmp(spec.length, "hh") == 0)
        return hh_length_handler(spec, args, size);
    if (my_strcmp(spec.length, "h") == 0)
        return h_length_handler(spec, args, size);
    if (my_strcmp(spec.length, "l") == 0)
        return l_length_handler(spec, args, size);
    if (my_strcmp(spec.length, "ll") == 0)
        return ll_length_handler(spec, args, size);
    if (my_strcmp(spec.length, "j") == 0)
        return j_length_handler(spec, args, size);
    if (my_strcmp(spec.length, "z") == 0)
        return z_length_handler(spec, args, size);
    return NULL;
}
