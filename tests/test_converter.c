#include "converter.h"
#include <stdio.h>
int main(void)
{
    char *result;

    result = decimal_to_hex(0);
    printf("0 = %s\n", result);
    free(result);

    result = decimal_to_hex(255);
    printf("255 = %s\n", result);
    free(result);

    result = decimal_to_hex(-255);
    printf("-255 = %s\n", result);
    free(result);

    result = decimal_to_hex(LLONG_MIN);
    printf("LLONG_MIN = %s\n", result);
    free(result);

    return (0);
}
