/*
** EPITECH PROJECT, 2025
** my_printf
** File description:
** contains the function necessary to get the final size of the format
*/

#include "../../include/my_printf.h"

size_t get_output_size(const char *format, va_list args)
{
    size_t size = 0;
    struct spec_metrics spec_sizes;

    if (my_strlen(format) == 0) {
        return 0;
    }
    for (size_t i = 0; format[i]; i++) {
        if (format[i] == '%') {
            spec_sizes = get_spec_sizes(&format[i]);
            size += spec_sizes.content_size;
            i += spec_size.spec_size;
        } else {
            size += 1;
        }
    }
    return size;
}
            
