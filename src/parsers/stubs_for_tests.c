
#include "../../include/my_printf.h"
#include <stdarg.h>

void fill_buffer(char *output, const char *format, va_list args)
{
    (void)output;
    (void)format;
    (void)args;
}

size_t get_content_size(spec_t *spec, va_list args)
{
    return handle_length_dispatch(spec, args);
}
