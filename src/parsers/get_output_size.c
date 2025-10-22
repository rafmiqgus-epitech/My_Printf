/*
** EPITECH PROJECT, 2025
** my_printf
** File description:
** contains the function necessary to get the final size of the format
*/

#include "../../include/my.h"
#include "../../include/my_printf.h"

static size_t spec_handler(const char *format, size_t *size,
    va_list args, size_t *i)
{
    const char *format_tmp = format;
    struct spec_metrics spec_sizes;
    spec_t spec = spec_parser(&format_tmp[*i], args);

    if (!spec.specifier)
        return 0;
    spec_sizes.content_size = my_strlen(get_spec_content(spec, args, *size));
    spec_sizes.spec_size = get_spec_size(spec);
    *i += spec_sizes.spec_size - 1;
    return spec_sizes.content_size;
}

size_t get_output_size(const char *format, va_list args)
{
    size_t size = 0;
    size_t size_tmp;

    if (my_strlen(format) == 0)
        return 0;
    for (size_t i = 0; format[i]; i++) {
        if (format[i] != '%') {
            size++;
            continue;
        }
        size_tmp = spec_handler(format, &size, args, &i);
        if (size_tmp == 0)
            return 0;
        size += size_tmp;
    }
    return size;
}
