#include <stdio.h>
#include <string.h>

#include "crc16.h"

int main(void)
{
    const char *message = "123456789";

    uint16_t crc = crc16_compute(
        (const uint8_t *)message,
        strlen(message)
    );

    printf("CRC16 = 0x%04X\n", crc);

    if (crc == 0x29B1)
    {
        printf("TEST PASSED\n");
        return 0;
    }

    printf("TEST FAILED\n");
    return 1;
}
