#ifndef CONVERTER_H
# define CONVERTER_H

# include <limits.h>
# include <stdlib.h>

int hex_to_decimal(char c);
long long hex_string_to_decimal(const char *str);
char *decimal_to_hex(long long dec);

#endif

