#ifndef APP_CHASSIS_H
#define APP_CHASSIS_H

#include <stdint.h>

void chassis_init(void);
void chassis_task(void);
void chassis_set_wheels(float l_mm_s, float r_mm_s);
void chassis_set_velocity(float v_mm_s, float w_deg_s);
void chassis_set_duty(int left, int right);
void chassis_stop(void);
float chassis_speed_left(void);
float chassis_speed_right(void);
float chassis_distance_mm(void);
void chassis_reset_odom(void);

#endif
