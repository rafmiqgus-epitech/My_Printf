/*
** EPITECH PROJECT, 2025
** my_printf.h
** File description:
** Header file for my_printf function
*/

#ifndef MY_PRINTF_H_
    #define MY_PRINTF_H_

    #include <stdarg.h>
    #include <unistd.h>
    #include <stdlib.h>
    #include <stdio.h>
    #include <stdbool.h>

typedef struct flags {
    bool hash;
    bool zero;
    bool minus;
    bool plus;
    bool space;
} flags_t;

typedef struct spec {
    flags_t flags;
    int width;
    int precision;
    char length[3];
    char specifier;
} spec_t;

struct spec_metrics {
    size_t content_size;
    size_t spec_size;
};

int my_printf(const char *format, ...);
size_t get_output_size(const char *format, va_list args);
spec_t spec_parser(const char *format, va_list args);
void fill_buffer(char *output, const char *format, va_list args);
size_t get_content_size(spec_t spec, va_list args);
size_t handle_length_dispatch(spec_t spec, va_list args);
const char *get_flags(const char *format, spec_t *spec);
const char *get_width(const char *format, spec_t *spec, va_list args);
const char *get_precision(const char *format, spec_t *spec, va_list args);
const char *get_length(const char *format, spec_t *spec);
const char *get_specifier(const char *format, spec_t *spec);
void get_specifier(const char *format, spec_t *spec);
size_t get_spec_size(spec_t spec);
char *get_specifier_content(spec_t spec, va_list args, size_t size);

#endif /* MY_PRINTF_H_ */
