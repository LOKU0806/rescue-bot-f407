#ifndef APP_CONFIG_H
#define APP_CONFIG_H

/* 两驱四轮 + MG513X：13 线霍尔，减速比 1:28，轮径 65 mm。现场再标定。 */
#define WHEEL_DIAMETER_MM      65.0f
#define ENCODER_LINES_PER_REV  13.0f
#define GEAR_RATIO             28.0f
#define ENCODER_QUADRATURE     4.0f
#define COUNTS_PER_M (ENCODER_LINES_PER_REV * GEAR_RATIO * ENCODER_QUADRATURE \
                      / (3.14159265f * WHEEL_DIAMETER_MM / 1000.0f))

#define WHEEL_TRACK_MM 180.0f

#define MOTOR_LEFT_DIR    1
#define MOTOR_RIGHT_DIR   1
#define ENCODER_LEFT_DIR  1
#define ENCODER_RIGHT_DIR 1

#define SPEED_KP       2.5f
#define SPEED_KI       120.0f
#define SPEED_MAX_MM_S 500.0f
#define SPEED_ACCEL_MM_S2 1200.0f

#define HEADING_KP     4.0f
#define HEADING_MAX_DIFF 180.0f

#define CTRL_PERIOD_MS 5
#define TASK_PERIOD_MS 20

/* 视觉：协议/上位机是 115200；仓库 main.py 仍写 9600。先按 115200，不通就改这个宏。 */
#define VISION_BAUD        115200UL
#define VISION_TIMEOUT_MS  200U
#define IMU_BAUD           115200UL

/* 开局盲走距离，后面再量再改 */
#define DIST_LEAVE_MM     400.0f
#define DIST_CENTER_MM   1500.0f
#define DIST_COLLECT_MM   180.0f
#define DIST_BACK_MM     1400.0f
#define DIST_UNLOAD_MM    200.0f
#define CRUISE_MM_S       280.0f
#define APPROACH_MM_S     180.0f

#define START_ZONE_DEFAULT 1

#endif
