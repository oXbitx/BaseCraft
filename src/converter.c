#include "converter.h"

//check hex
static int hex_to_decimal(char c)
{
    if (c >= '0' && c <= '9')
        return (c - '0');
    if (c >= 'A' && c <= 'F')
        return (c - 'A' + 10);
    if (c >= 'a' && c <= 'f')
        return (c - 'a' + 10);
    return (-1);
}

//hex to decimal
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
//decimal to hex
static int count_digits(long long digit)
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
static void rec(unsigned long long dec, char** buffer)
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

//binary to decimal 
int binary_to_decimal(const char *str, long long *result)
{
    int signe;
    int digit;

    signe = 1;
    if (!str || !*str || !result)
        return (0);
    if ((*str == '-' || *str == '+')
        && (*(str + 1) == '0' || *(str + 1) == '1'))
    {
        if (*str == '-')
            signe = -1;
        str++;
    }
    *result = 0;
    while (*str == '0' || *str == '1')
    {
        digit = *str - '0';
        if (signe == 1 && (*result > (LLONG_MAX - digit) / 2))
            return (0);
        if (signe == -1 && (*result < (LLONG_MIN + digit) / 2))
            return (0);
        if (signe == 1)
            *result = *result * 2 + digit;
        else 
            *result = *result * 2 - digit;
        str++;
    }
    if (*str)
        return (0);
    return (1);
}

// binary to hex 
char *binary_to_hex(const char *str)
{
    char *result;
    long long tmp;

    if (!str || !*str)
        return (NULL);
    if (!binary_to_decimal(str, &tmp))
        return (NULL);
    result = decimal_to_hex(tmp);
    return (result);
}

//hex to binary
void rec2(int max, int digit, char **buffer)
{
    if (digit >= 2 || max != 0)
        rec2(max - 1, digit / 2, buffer);
    *(*buffer)++ = (digit % 2) + '0';
}
char* hex_digit_to_binary(char hex)
{
    int dec;
    char *result;
    char *buffer;

    if (!(buffer = malloc(sizeof(char) * 5)))
        return (NULL);
    result = buffer;
    if ((dec = (int)hex_to_decimal(hex)) == -1)
    {
        free(buffer);
        return (NULL);
    }
    rec2(3, dec, &buffer);
    *buffer = 0;
    return (result);
}

char *hex_string_to_binary(const char *str)
{
    char *binary;
    char* buff;
    int x;
    int i;
    
    if (!str || !*str)
        return (NULL);
    if (*str == '0' && (*(str+1) == 'x' || *(str + 1) == 'X'))
    {
        if (!*str)
            return (NULL);
    }
    if(!(buff = malloc((sizeof(char) * strlen(str) * 4) + 1) ))
        return (NULL);
    x = 0;
    while(*str)
    {
        binary = hex_digit_to_binary(*str);
        if (!binary)
        {
            free(binary);
            free(buff);
            return (NULL);
        }
        i = 0;
        while(binary[i])
        {
            buff[x] = binary[i];
            x++;
            i++;
        }
        free(binary);
        str++;
    }
    buff[x] = 0;
    return (buff);
}

#include <stdio.h>
int main(int ac, char **av)
{
    long long number;

    if (binary_to_decimal("-1", &number))
        printf("%lld\n", number);
    else
        printf("Invalid input\n");
    return 0;
}
