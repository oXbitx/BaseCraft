#ifndef CONVERTER_H
# define CONVERTER_H

# include <limits.h>
# include <stdlib.h>
#include <string.h>

long long hex_string_to_decimal(const char *str);
char *decimal_to_hex(long long dec);

#endif

