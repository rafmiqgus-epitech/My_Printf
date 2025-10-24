/*
** EPITECH PROJECT, 2025
** hh_length_handler.c
** File description:
** handler for hh length modifier
*/

#include "length_handlers.h"

char *hh_length_handler(spec_t *spec, va_list args, size_t size)
{
    char *str;

    switch (spec->specifier) {
        case 'd':
        case 'i':
            str = signed_to_str((signed char)va_arg(args, int));
            return safe_return(str);
        case 'o':
            str = utoa_base(
                (unsigned char)va_arg(args,
                    unsigned int), "01234567");
            return safe_return(str);
        case 'u':
            str = utoa_base(
                (unsigned char)va_arg(args,
                    unsigned int), "0123456789");
            return safe_return(str);
        case 'x':
            str = utoa_base(
                (unsigned char)va_arg(args,
                    unsigned int), "0123456789abcdef");
            return safe_return(str);
        case 'X':
            str = utoa_base(
                (unsigned char)va_arg(args,
                    unsigned int), "0123456789ABCDEF");
            return safe_return(str);
        default:
            return default_length_handler(spec, args, size);
    }
}
