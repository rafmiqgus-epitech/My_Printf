/*
** EPITECH PROJECT, 2025
** my_str_to_word_array.c
** File description:
** splits a string into words
*/

#include "my.h"
#include <stdbool.h>
#include <stdlib.h>
#include <stddef.h>

static bool is_delimiter(char c)
{
    if ((c >= 'a' && c <= 'z') ||
        (c >= 'A' && c <= 'Z') ||
        (c >= '0' && c <= '9')) {
        return false;
    }
    return true;
}

static int count_words(const char *str)
{
    int count = 0;

    for (size_t i = 0; str[i]; ++i) {
        if (!is_delimiter(str[i]) && (i == 0 || is_delimiter(str[i - 1]))) {
            ++count;
        }
    }
    return count;
}

static char *extract_word(char const *str, int start_index, int end_index)
{
    char *res = malloc((end_index - start_index + 2) * sizeof(char));

    for (int i = start_index; i < end_index; i++) {
        res[i - start_index] = str[i];
    }
    res[end_index - start_index] = '\0';
    return res;
}

static void flush_last_word(char const *str, int start,
    char **res, int *words_parsed)
{
    int len = 0;

    while (str[len]) {
        len++;
    }
    if (start < len) {
        res[*words_parsed] = extract_word(str, start, len);
        (*words_parsed)++;
    }
}

char **my_str_to_word_array(char const *str)
{
    char **res = malloc((count_words(str) + 1) * sizeof(char *));
    int words_parsed = 0;
    int to_parse = 0;

    for (int i = 0; str[i]; i++) {
        if (is_delimiter(str[i]) && to_parse < i) {
            res[words_parsed] = extract_word(str, to_parse, i);
            words_parsed++;
        }
        if (is_delimiter(str[i])) {
            to_parse = i + 1;
        }
    }
    flush_last_word(str, to_parse, res, &words_parsed);
    res[words_parsed] = 0;
    return res;
}
