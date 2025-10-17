/*
** EPITECH PROJECT, 2025
** my_printf
** File description:
** contains the function necessary to get the final size of the format
*/

#include "../../include/my_printf.h"
#include "../../include/my.h"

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
        format_tmp = my_strdup(&format[i]);
        spec = spec_parser(&format_tmp[i]);
        spec_sizes.content_size = get_content_size(spec, args);
        spec_sizes.spec_size = get_spec_size(spec);
        size += spec_sizes.content_size;
        i += spec_sizes.spec_size;
    }
    return size;
}
