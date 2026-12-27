#ifndef DRV_MOTOR_H
#define DRV_MOTOR_H

#define MOTOR_LEFT  0
#define MOTOR_RIGHT 1

void drv_motor_init(void);
void drv_motor_set(int idx, int duty);
void drv_motor_stop(void);
void drv_motor_coast(void);
int  drv_motor_get(int idx);

#endif
