#include "converter.h"

int hex_to_decimal(char c)
{
    if (c >= '0' && c <= '9')
        return (c - '0');
    if (c >= 'A' && c <= 'F')
        return (c - 'A' + 10);
    if (c >= 'a' && c <= 'f')
        return (c - 'a' + 10);
    return (-1);
}

long long hex_string_to_decimal(const char *str)
{
    long long result;
    int digit;
    
    if (!str || !*str)
        return (-1);
    if (
        *str == '0' && 
        ((*(str + 1) == 'x') || 
         (*(str + 1) == 'X'))
        )
        str+=2;
    if (!str || !*str)
        return (-1);
    result = 0;
    while (*str)
    {
        digit = hex_to_decimal(*str);
        if (digit == -1)
            return (-1);
        if (result > (LLONG_MAX - digit) / 16)
            return (-1);
        result = (result * 16) + digit;
        str++;
    }
    return (result);
}

int count_digits(long long digit)
{
    unsigned long long tmp;
    int i;

    i = 0;
    tmp = (unsigned long long)digit;
    if (digit < 0)
    {
        tmp = 0ULL - tmp;
        i++;
    }
    if (tmp == 0)
        return (1);
    while (tmp)
    {
        tmp /= 16;
        i++;
    }
    return (i);
}
void rec(unsigned long long dec, char** buffer)
{
    if (dec >= 16)
        rec(dec / 16, buffer);
    *(*buffer)++ = "0123456789abcdef"[dec % 16]; 
}
char *decimal_to_hex(long long dec)
{
    char* start;
   char* buffer;
   int count;
    unsigned long long tmp;

    tmp = (unsigned long long)dec;
   count = count_digits(dec);
   if (!(buffer = malloc(sizeof(char) * (count + 1))))
       return (NULL);
    start = buffer;
    if (dec < 0)
    {
        *buffer++ = '-';
        tmp = 0ULL - tmp;
    }
    rec(tmp, &buffer);
    *buffer = 0;
    return (start);
}
