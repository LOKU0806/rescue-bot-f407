#ifndef APP_NAV_H
#define APP_NAV_H

void nav_init(void);
float nav_wrap180(float deg);
float nav_yaw(void);
void nav_set_heading_ref(void);
float nav_heading_err(float target_deg);
void nav_hold(float target_deg, float speed_mm_s);
void nav_spin(float target_deg);
int nav_turned(float target_deg, float tol_deg);
int nav_drove(float dist_mm);

#endif
