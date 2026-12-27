#ifndef DRV_VISION_H
#define DRV_VISION_H

#include <stdint.h>
#include "k230_uart3_protocol.h"

typedef struct {
    uint8_t count;
    k230_uart3_detection_t det[K230_UART3_MAX_DETECTIONS];
    uint16_t seq;
    uint32_t stamp_ms;
    uint8_t valid;
} vision_snap_t;

void vision_init(uint32_t baud);
void vision_poll(void);
int vision_ok(void);
void vision_get(vision_snap_t *out);
uint32_t vision_last_ms(void);

#endif
