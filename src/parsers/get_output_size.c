/*
** EPITECH PROJECT, 2025
** my_printf
** File description:
** contains the function necessary to get the final size of the format
*/

#include "../../include/my.h"
#include "../../include/my_printf.h"

size_t get_output_size(const char *format, va_list args)
{
    size_t size = 0;
    spec_t spec;
    struct spec_metrics spec_sizes;
    const char *format_tmp;

    if (my_strlen(format) == 0) {
        return 0;
    }
    for (size_t i = 0; format[i]; i++) {
        if (format[i] != '%') {
            size++;
            continue;
        }
        format_tmp = format;
        spec = spec_parser(&format_tmp[i], args);
        spec_sizes.content_size = my_strlen(get_spec_content(spec, args, size));
        spec_sizes.spec_size = get_spec_size(spec);
        size += spec_sizes.content_size;
        i += spec_sizes.spec_size - 1;
    }
    return size;
}
