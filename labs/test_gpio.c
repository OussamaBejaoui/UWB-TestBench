#include <stdio.h>
#include <stdint.h>

int main(void)
{
    uint8_t REGISTER = 0;

    // Activer le bit 2
    REGISTER |= (1U << 2);

    printf("After SET: %u\n", REGISTER);

    // Activer le bit 5
    REGISTER |= (1U << 5);

    printf("After SET bit 5: %u\n", REGISTER);

    // Désactiver le bit 2
    REGISTER &= ~(1U << 2);

    printf("After CLEAR bit 2: %u\n", REGISTER);

    return 0;
}
