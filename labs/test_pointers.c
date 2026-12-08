#include <stdio.h>
#include <stdint.h>

int main(void)
{
    uint8_t temperature = 25;

    uint8_t *ptr = &temperature;

    printf("Temperature: %u\n", (unsigned int)temperature);

    printf("Pointer address: %p\n", (void *)ptr);

    printf("Value through pointer: %u\n", (unsigned int)*ptr);

    *ptr = 40;

    printf("New temperature: %u\n", (unsigned int)temperature);

    return 0;
}
