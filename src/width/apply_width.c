/*
** EPITECH PROJECT, 2025
** aplly_width
** File description:
** functions to handle width in formatted output
*/

#include "../../include/my.h"
#include "../../include/my_printf.h"
#include <stddef.h>
#include <stdlib.h>
#include <stdarg.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdbool.h>
#include <string.h>

char *apply_width(char *content, int width, char pad_char, int left_align)
{
    size_t content_len = strlen(content);
    size_t total_len = (size_t)width;
    size_t pad_len = total_len - content_len;
    char *result = malloc(total_len + 1);

    if ((size_t)width <= content_len)
        return strdup(content);
    if (!result)
        return NULL;
    if (left_align) {
        strcpy(result, content);
        memset(result + content_len, pad_char, pad_len);
    } else {
        memset(result, pad_char, pad_len);
        strcpy(result + pad_len, content);
    }
    result[total_len] = '\0';
    return result;
}

char *handle_width(const char *format, size_t *index, char *content)
{
    int width = 0;
    char pad_char = ' ';
    int left_align = 0;
    char *result = apply_width(content, width, pad_char, left_align);

    if (format[*index] == '-') {
        left_align = 1;
        (*index)++;
    }
    while (format[*index] >= '0' && format[*index] <= '9') {
        if (format[*index] == '0' && width == 0)
            pad_char = '0';
        width = width * 10 + (format[*index] - '0');
        (*index)++;
    }
    free(content);
    return result;
}
