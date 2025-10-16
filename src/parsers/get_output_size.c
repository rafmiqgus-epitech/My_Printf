/*
** EPITECH PROJECT, 2025
** my_printf
** File description:
** contains the function necessary to get the final size of the format
*/

#include "../../include/my_printf.h"
#include "../../include/my.h"

static spec_t spec_parser(const char *format)
{
    spec_t spec = {NULL, 0, 0, NULL, NULL};

    format = get_flags(format, &spec);
    format = get_width(format, &spec);
    format = get_precision(format, &spec);
    format = get_length(format, &spec);
    spec = get_specifier(format, &spec);

    return spec;
}

size_t get_output_size(const char *format, va_list args)
{
    size_t size = 0;
    spec_t spec;
    struct spec_metrics spec_sizes;

    if (my_strlen(format) == 0) {
        return 0;
    }
    for (size_t i = 0; format[i]; i++) {
        if (format[i] == '%') {
            spec = spec_parser(&format[i]);
            spec_sizes.content_size = get_content_size(spec, args);
            spec_sizes.spec_size = get_spec_size(spec);
            size += spec_sizes.content_size;
            i += spec_sizes.spec_size;
        } else {
            size += 1;
        }
    }
    return size;
}
