#ifndef DRV_SERVO_H
#define DRV_SERVO_H

#include <stdint.h>

void servo_init(void);
void servo_set_us(int idx, uint16_t pulse_us);
void servo_door(int open);
void servo_aux(int open);

#endif
