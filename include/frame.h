#ifndef FRAME_H
#define FRAME_H

#include <stddef.h>
#include <stdint.h>

#define FRAME_SOF         0xAAU
#define FRAME_MAX_PAYLOAD 128U
#define FRAME_OVERHEAD    6U   /* SOF + TYPE + LENGTH(2) + CRC(2) */

typedef enum {
    FRAME_OK = 0,
    FRAME_ERR_NULL,
    FRAME_ERR_SIZE,
    FRAME_ERR_SOF,
    FRAME_ERR_CRC
} frame_status_t;

typedef struct {
    uint8_t  type;
    uint16_t length;
    uint8_t  payload[FRAME_MAX_PAYLOAD];
} frame_t;

frame_status_t frame_build(const frame_t *frame, uint8_t *out,
                           size_t out_size, size_t *written);
frame_status_t frame_parse(const uint8_t *in, size_t in_size, frame_t *frame);

#endif /* FRAME_H */
