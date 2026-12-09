#include <assert.h>
#include <string.h>
#include "frame.h"

int main(void)
{
    frame_t tx = { .type = 1, .length = 3, .payload = {0x10, 0x20, 0x30} };
    frame_t rx;
    uint8_t buf[FRAME_MAX_PAYLOAD + FRAME_OVERHEAD];
    size_t n = 0;

    /* Aller-retour */
    assert(frame_build(&tx, buf, sizeof(buf), &n) == FRAME_OK);
    assert(n == 9);
    assert(frame_parse(buf, n, &rx) == FRAME_OK);
    assert(rx.type == 1 && rx.length == 3);
    assert(memcmp(rx.payload, tx.payload, 3) == 0);

    /* Cas d'erreur */
    assert(frame_build(&tx, buf, 8, &n) == FRAME_ERR_SIZE);
    assert(frame_parse(buf, 5, &rx) == FRAME_ERR_SIZE);
    buf[4] ^= 0x01;                       /* un bit corrompu */
    assert(frame_parse(buf, 9, &rx) == FRAME_ERR_CRC);
    buf[0] = 0x00;
    assert(frame_parse(buf, 9, &rx) == FRAME_ERR_SOF);

    return 0;
}
