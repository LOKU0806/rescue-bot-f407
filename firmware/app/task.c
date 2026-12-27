/*
 * 任务状态机。F407 决定走位；视觉只提供检测快照。
 * 视觉 200 ms 无有效帧 → 降级为陀螺仪 + 里程计。
 */
#include "bsp.h"
#include "chassis.h"
#include "config.h"
#include "nav.h"
#include "oled.h"
#include "servo.h"
#include "task.h"
#include "vision.h"
#include "wt102.h"

typedef enum {
    ST_IDLE = 0,
    ST_ARM,
    ST_LEAVE,
    ST_GO_CENTER,
    ST_COLLECT,
    ST_BACK,
    ST_CHECK,
    ST_UNLOAD,
    ST_REAPPROACH,
    ST_STOP
} state_t;

static state_t s_st;
static uint32_t s_enter_ms;
static int s_zone;
static int s_first;
static float s_out_hdg;
static float s_back_hdg;
static int s_degraded;

static const char *name_of(state_t st)
{
    switch (st) {
    case ST_IDLE: return "IDLE";
    case ST_ARM: return "ARM";
    case ST_LEAVE: return "LEAVE";
    case ST_GO_CENTER: return "GO_CENTER";
    case ST_COLLECT: return "COLLECT";
    case ST_BACK: return "BACK";
    case ST_CHECK: return "CHECK";
    case ST_UNLOAD: return "UNLOAD";
    case ST_REAPPROACH: return "REAPPROACH";
    default: return "STOP";
    }
}

static void enter(state_t st)
{
    s_st = st;
    s_enter_ms = Tick_Ms();
    chassis_reset_odom();
    oled_show(name_of(st), s_degraded ? "DEG" : "OK");
}

static uint32_t elapsed(void)
{
    return Tick_Ms() - s_enter_ms;
}

static int best_target_dx(int *dx)
{
    vision_snap_t snap;
    int found = 0;
    int best = 1000;
    int best_dx = 0;

    vision_get(&snap);
    for (uint8_t i = 0; i < snap.count; i++) {
        uint8_t id = snap.det[i].class_id;
        int d;
        if (id > 2) {
            continue; /* 只要绿/黑/橘，丢掉危险和安全区 */
        }
        if (s_first && id != 0) {
            continue;
        }
        d = (int)snap.det[i].center_x - 500;
        if (d < 0) {
            d = -d;
        }
        if (!found || d < best) {
            found = 1;
            best = d;
            best_dx = (int)snap.det[i].center_x - 500;
        }
    }
    if (found) {
        *dx = best_dx;
    }
    return found;
}

static int box_has_hazard(void)
{
    vision_snap_t snap;
    vision_get(&snap);
    for (uint8_t i = 0; i < snap.count; i++) {
        if (snap.det[i].class_id == 3) {
            return 1;
        }
    }
    return 0;
}

void task_init(void)
{
    s_zone = START_ZONE_DEFAULT;
    s_first = 1;
    s_degraded = 0;
    s_out_hdg = 0.0f;
    s_back_hdg = 180.0f;
    enter(ST_IDLE);
    chassis_stop();
}

void task_set_zone(int zone)
{
    if (zone >= 1 && zone <= 4) {
        s_zone = zone;
    }
}

int task_zone(void)
{
    return s_zone;
}

void task_request_start(void)
{
    if (s_st == ST_IDLE || s_st == ST_STOP) {
        s_first = 1;
        s_degraded = 0;
        enter(ST_ARM);
        wt102_bias_start();
    }
}

void task_request_stop(void)
{
    chassis_stop();
    servo_door(0);
    enter(ST_STOP);
}

int task_running(void)
{
    return s_st != ST_IDLE && s_st != ST_STOP;
}

const char *task_state_name(void)
{
    return name_of(s_st);
}

void task_poll(void)
{
    if (!vision_ok()) {
        s_degraded = 1;
    } else {
        s_degraded = 0;
    }

    switch (s_st) {
    case ST_IDLE:
    case ST_STOP:
        chassis_stop();
        break;

    case ST_ARM:
        chassis_stop();
        if (elapsed() >= 800U) {
            wt102_bias_stop();
            nav_set_heading_ref();
            s_out_hdg = 0.0f;
            s_back_hdg = 180.0f;
            enter(ST_LEAVE);
        }
        break;

    case ST_LEAVE:
        nav_hold(s_out_hdg, CRUISE_MM_S);
        if (nav_drove(DIST_LEAVE_MM) || elapsed() > 4000U) {
            enter(ST_GO_CENTER);
        }
        break;

    case ST_GO_CENTER:
        if (!s_degraded) {
            int dx;
            if (best_target_dx(&dx)) {
                float hdg = s_out_hdg + (float)dx * 0.04f;
                nav_hold(hdg, APPROACH_MM_S);
            } else {
                nav_hold(s_out_hdg, CRUISE_MM_S);
            }
        } else {
            nav_hold(s_out_hdg, CRUISE_MM_S);
        }
        if (nav_drove(DIST_CENTER_MM) || elapsed() > 12000U) {
            enter(ST_COLLECT);
        }
        break;

    case ST_COLLECT:
        nav_hold(s_out_hdg, APPROACH_MM_S);
        servo_door(0);
        if (nav_drove(DIST_COLLECT_MM) || elapsed() > 3000U) {
            enter(ST_BACK);
        }
        break;

    case ST_BACK:
        if (!nav_turned(s_back_hdg, 8.0f) && chassis_distance_mm() < 30.0f) {
            nav_spin(s_back_hdg);
        } else {
            nav_hold(s_back_hdg, CRUISE_MM_S);
        }
        if (nav_drove(DIST_BACK_MM) || elapsed() > 12000U) {
            enter(ST_CHECK);
        }
        break;

    case ST_CHECK:
        chassis_stop();
        if (!s_degraded && box_has_hazard()) {
            /* 看到危险目标：不送安全区，直接再去收集 */
            enter(ST_REAPPROACH);
            break;
        }
        enter(ST_UNLOAD);
        break;

    case ST_UNLOAD:
        servo_door(1);
        nav_hold(s_back_hdg, APPROACH_MM_S);
        if (nav_drove(DIST_UNLOAD_MM) || elapsed() > 3000U) {
            chassis_stop();
            servo_door(0);
            s_first = 0;
            enter(ST_REAPPROACH);
        }
        break;

    case ST_REAPPROACH:
        if (!nav_turned(s_out_hdg, 8.0f) && chassis_distance_mm() < 30.0f) {
            nav_spin(s_out_hdg);
            break;
        }
        if (!s_degraded) {
            int dx;
            if (best_target_dx(&dx)) {
                nav_hold(s_out_hdg + (float)dx * 0.04f, APPROACH_MM_S);
                if (nav_drove(DIST_CENTER_MM * 0.6f) || elapsed() > 10000U) {
                    enter(ST_COLLECT);
                }
                break;
            }
        }
        nav_hold(s_out_hdg, CRUISE_MM_S);
        if (nav_drove(DIST_CENTER_MM) || elapsed() > 12000U) {
            enter(ST_COLLECT);
        }
        break;
    }
}
