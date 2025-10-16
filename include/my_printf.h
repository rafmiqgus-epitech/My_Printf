/*
** EPITECH PROJECT, 2025
** my_printf
** File description:
** header file for my_printf functions
*/

#ifndef MY_PRINTF_H
    #define MY_PRINTF_H_

    #include <stdarg.h>
    #include <unistd.h>
    #include <stdlib.h>
    #include <stdio.h>

typedef fmt {
    char flags[5];
    int width;
    int precision;
    char length[3];
    char specifier;
} fmt_t;

int my_printf(const char *format, ...);

#endif /* MY_PRINTF_H_ */
