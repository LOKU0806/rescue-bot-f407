#include "bsp.h"
#include "config.h"
#include "chassis.h"
#include "encoder.h"
#include "motor.h"

#define DT_S ((float)CTRL_PERIOD_MS / 1000.0f)

static float s_target_l, s_target_r;
static float s_ramp_l, s_ramp_r;
static float s_meas_l, s_meas_r;
static float s_integ_l, s_integ_r;
static int32_t s_odom_l, s_odom_r;
static int s_open_loop;
static int s_open_l, s_open_r;

static float clampf(float v, float lo, float hi)
{
    return (v < lo) ? lo : ((v > hi) ? hi : v);
}

void chassis_init(void)
{
    drv_motor_init();
    drv_encoder_init();
    drv_encoder_set_dir(0, ENCODER_LEFT_DIR);
    drv_encoder_set_dir(1, ENCODER_RIGHT_DIR);
    s_target_l = s_target_r = 0.0f;
    s_ramp_l = s_ramp_r = 0.0f;
    s_integ_l = s_integ_r = 0.0f;
    s_odom_l = s_odom_r = 0;
    s_open_loop = 0;
    drv_motor_coast();
}

void chassis_set_wheels(float l_mm_s, float r_mm_s)
{
    s_target_l = clampf(l_mm_s, -SPEED_MAX_MM_S, SPEED_MAX_MM_S);
    s_target_r = clampf(r_mm_s, -SPEED_MAX_MM_S, SPEED_MAX_MM_S);
    s_open_loop = 0;
}

void chassis_set_velocity(float v_mm_s, float w_deg_s)
{
    float half = (w_deg_s * 0.0174533f) * (WHEEL_TRACK_MM * 0.5f);
    half = clampf(half, -HEADING_MAX_DIFF, HEADING_MAX_DIFF);
    chassis_set_wheels(v_mm_s - half, v_mm_s + half);
}

void chassis_set_duty(int left, int right)
{
    s_open_loop = 1;
    s_open_l = left;
    s_open_r = right;
}

void chassis_stop(void)
{
    s_target_l = s_target_r = 0.0f;
    s_ramp_l = s_ramp_r = 0.0f;
    s_integ_l = s_integ_r = 0.0f;
    s_open_loop = 0;
    drv_motor_stop();
}

static float ramp(float cur, float target)
{
    float step = SPEED_ACCEL_MM_S2 * DT_S;
    float e = target - cur;
    if (e > step) {
        return cur + step;
    }
    if (e < -step) {
        return cur - step;
    }
    return target;
}

static int speed_pi(float target, float meas, float *integ)
{
    float err = target - meas;
    float out;

    *integ += err * DT_S;
    *integ = clampf(*integ, -400.0f, 400.0f);
    out = SPEED_KP * err + SPEED_KI * (*integ);
    return (int)clampf(out, -1000.0f, 1000.0f);
}

void chassis_task(void)
{
    int32_t dl = drv_encoder_take_delta(0);
    int32_t dr = drv_encoder_take_delta(1);

    s_odom_l += dl;
    s_odom_r += dr;
    s_meas_l = ((float)dl / COUNTS_PER_M) * (1000.0f / (float)CTRL_PERIOD_MS);
    s_meas_r = ((float)dr / COUNTS_PER_M) * (1000.0f / (float)CTRL_PERIOD_MS);

    if (s_open_loop) {
        drv_motor_set(MOTOR_LEFT, s_open_l * MOTOR_LEFT_DIR);
        drv_motor_set(MOTOR_RIGHT, s_open_r * MOTOR_RIGHT_DIR);
        return;
    }

    s_ramp_l = ramp(s_ramp_l, s_target_l);
    s_ramp_r = ramp(s_ramp_r, s_target_r);
    drv_motor_set(MOTOR_LEFT, speed_pi(s_ramp_l, s_meas_l, &s_integ_l) * MOTOR_LEFT_DIR);
    drv_motor_set(MOTOR_RIGHT, speed_pi(s_ramp_r, s_meas_r, &s_integ_r) * MOTOR_RIGHT_DIR);
}

float chassis_speed_left(void) { return s_meas_l; }
float chassis_speed_right(void) { return s_meas_r; }

float chassis_distance_mm(void)
{
    return ((float)(s_odom_l + s_odom_r) * 0.5f) / COUNTS_PER_M * 1000.0f;
}

void chassis_reset_odom(void)
{
    drv_encoder_reset();
    s_odom_l = 0;
    s_odom_r = 0;
    s_integ_l = 0.0f;
    s_integ_r = 0.0f;
}
