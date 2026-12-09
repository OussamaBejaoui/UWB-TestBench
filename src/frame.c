#include <string.h>
#include "crc16.h"
#include "frame.h"

frame_status_t frame_build(const frame_t *frame, uint8_t *out,
                           size_t out_size, size_t *written)
{
    if (frame == NULL || out == NULL || written == NULL) {
        return FRAME_ERR_NULL;
    }
    size_t total = (size_t)frame->length + FRAME_OVERHEAD;
    if (frame->length > FRAME_MAX_PAYLOAD || out_size < total) {
        return FRAME_ERR_SIZE;   /* évite le buffer overflow */
    }

    out[0] = FRAME_SOF;
    out[1] = frame->type;
    out[2] = (uint8_t)(frame->length >> 8);     /* Big Endian */
    out[3] = (uint8_t)(frame->length & 0xFFU);
    memcpy(&out[4], frame->payload, frame->length);

    uint16_t crc = crc16_compute(&out[1], (size_t)frame->length + 3U);
    out[total - 2U] = (uint8_t)(crc >> 8);
    out[total - 1U] = (uint8_t)(crc & 0xFFU);

    *written = total;
    return FRAME_OK;
}

frame_status_t frame_parse(const uint8_t *in, size_t in_size, frame_t *frame)
{
    if (in == NULL || frame == NULL) {
        return FRAME_ERR_NULL;
    }
    if (in_size < FRAME_OVERHEAD) {
        return FRAME_ERR_SIZE;
    }
    if (in[0] != FRAME_SOF) {
        return FRAME_ERR_SOF;
    }

    uint16_t length = (uint16_t)(((uint16_t)in[2] << 8) | in[3]);
    if (length > FRAME_MAX_PAYLOAD ||
        in_size != (size_t)length + FRAME_OVERHEAD) {
        return FRAME_ERR_SIZE;   /* ne jamais croire la longueur reçue */
    }

    uint16_t received = (uint16_t)(((uint16_t)in[in_size - 2U] << 8) |
                                   in[in_size - 1U]);
    if (crc16_compute(&in[1], (size_t)length + 3U) != received) {
        return FRAME_ERR_CRC;
    }

    frame->type = in[1];
    frame->length = length;
    memcpy(frame->payload, &in[4], length);
    return FRAME_OK;
}
