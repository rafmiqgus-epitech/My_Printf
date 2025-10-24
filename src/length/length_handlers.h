/*
** EPITECH PROJECT, 2025
** length_handlers.h
** File description:
** prototypes for length handlers
*/

#ifndef LENGTH_HANDLERS_H_
#define LENGTH_HANDLERS_H_

#include "../../include/my.h"
#include "../../include/my_printf.h"
#include <stddef.h>
#include <stdlib.h>
#include <stdarg.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdbool.h>
#include <string.h>

char *hh_length_handler(spec_t *spec, va_list args, size_t size);
char *h_length_handler(spec_t *spec, va_list args, size_t size);
char *ll_length_handler(spec_t *spec, va_list args, size_t size);
char *j_length_handler(spec_t *spec, va_list args, size_t size);
char *z_length_handler(spec_t *spec, va_list args, size_t size);
char *l_length_handler(spec_t *spec, va_list args, size_t size);
char *l_maj_length_handler(spec_t *spec, va_list args, size_t size);
char *default_length_handler(spec_t *spec, va_list args, size_t size);

char *safe_return(char *str);
char *utoa_base(unsigned long long nb, const char *base);
char *signed_to_str(long long nb);

#endif /* !LENGTH_HANDLERS_H_ */
