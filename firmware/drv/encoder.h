#ifndef DRV_ENCODER_H
#define DRV_ENCODER_H

#include <stdint.h>

void drv_encoder_init(void);
void drv_encoder_reset(void);
int32_t drv_encoder_read(int idx);
int32_t drv_encoder_take_delta(int idx);
void drv_encoder_set_dir(int idx, int sign);

#endif
