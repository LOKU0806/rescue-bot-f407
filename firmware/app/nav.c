#include "chassis.h"
#include "config.h"
#include "nav.h"
#include "wt102.h"

static float s_yaw0;

void nav_init(void)
{
    s_yaw0 = 0.0f;
}

float nav_wrap180(float deg)
{
    while (deg > 180.0f) {
        deg -= 360.0f;
    }
    while (deg < -180.0f) {
        deg += 360.0f;
    }
    return deg;
}

float nav_yaw(void)
{
    return nav_wrap180(wt102_yaw_deg() - s_yaw0);
}

void nav_set_heading_ref(void)
{
    s_yaw0 = wt102_yaw_deg();
}

float nav_heading_err(float target_deg)
{
    return nav_wrap180(target_deg - nav_yaw());
}

void nav_hold(float target_deg, float speed_mm_s)
{
    float err = nav_heading_err(target_deg);
    float w = HEADING_KP * err;
    chassis_set_velocity(speed_mm_s, -w);
}

void nav_spin(float target_deg)
{
    float err = nav_heading_err(target_deg);
    float w = HEADING_KP * err;
    if (w > 90.0f) {
        w = 90.0f;
    }
    if (w < -90.0f) {
        w = -90.0f;
    }
    chassis_set_velocity(0.0f, -w);
}

int nav_turned(float target_deg, float tol_deg)
{
    float err = nav_heading_err(target_deg);
    if (err < 0.0f) {
        err = -err;
    }
    return err <= tol_deg;
}

int nav_drove(float dist_mm)
{
    float d = chassis_distance_mm();
    if (d < 0.0f) {
        d = -d;
    }
    return d >= dist_mm;
}
