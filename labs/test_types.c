#include <stdio.h>
#include <stdint.h>

int main(void)
{
    uint8_t a = 255;
    uint16_t b = 65535;
    int16_t c = -15;

    printf("uint8_t  : %u\n", (unsigned int)a);
    printf("uint16_t : %u\n", (unsigned int)b);
    printf("int16_t  : %d\n", (int)c);

    printf("\nMemory sizes:\n");

    printf("uint8_t  : %zu bytes\n", sizeof(a));
    printf("uint16_t : %zu bytes\n", sizeof(b));
    printf("int16_t  : %zu bytes\n", sizeof(c));

    return 0;
}
