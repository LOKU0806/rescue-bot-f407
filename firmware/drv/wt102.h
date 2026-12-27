#ifndef DRV_WT102_H
#define DRV_WT102_H

#include <stdint.h>

void wt102_init(uint32_t baud);
void wt102_poll(void);
int wt102_ok(void);
float wt102_yaw_deg(void);
float wt102_wz_dps(void);
uint32_t wt102_last_ms(void);
void wt102_bias_start(void);
void wt102_bias_stop(void);
void wt102_yaw_zero(void);

#endif
