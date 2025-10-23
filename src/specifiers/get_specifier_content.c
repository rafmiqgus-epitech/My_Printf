/*
** EPITECH PROJECT, 2025
** get_specifier_content.c
** File description:
** functions to get the content of a specifier based on a spec_t and a va_list
*/

#include "../../include/my_printf.h"
#include "../../include/my.h"
#include <stdarg.h>

static char *pointer_handler(void *ptr)
{
    unsigned long addr = (unsigned long)ptr;
    char *hex_addr = my_int_to_base(addr, "0123456789abcdef");
    char *ptr_str;

    if (!hex_addr) {
        return NULL;
    }
    ptr_str = my_strcat("0x", hex_addr);
    free(hex_addr);
    return ptr_str;
}

char *get_specifier_content(spec_t *spec, va_list args, size_t size)
{
    char *str_ptr;

    switch (spec->specifier) {
        case '%':
            return "%";
        case 's':
            return va_arg(args, char *);
        case 'p':
            str_ptr = pointer_handler(va_arg(args, void *));
            if (!str_ptr) {
                return NULL;
            } else {
                return str_ptr;
            }
        default:
            return length_handler(spec, args, size);
    }
}
