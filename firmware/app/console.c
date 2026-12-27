#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bsp.h"
#include "chassis.h"
#include "config.h"
#include "console.h"
#include "nav.h"
#include "servo.h"
#include "task.h"
#include "vision.h"
#include "wt102.h"

#define LINE_MAX 96

static int s_tel;
static uint32_t s_tel_last;

static void help(void)
{
    printf("? | imu | vis | enc | zone n | start | stop | m l r | duty l r | servo n us | tel 0/1\n");
}

void Console_Init(void)
{
    s_tel = 0;
    s_tel_last = 0;
    help();
}

void Console_Poll(void)
{
    char line[LINE_MAX];
    char *tok;
    char *argv[6];
    int argc = 0;

    if (!Uart_GetLine(line, LINE_MAX)) {
        return;
    }
    tok = strtok(line, " \t");
    while (tok && argc < 6) {
        argv[argc++] = tok;
        tok = strtok(NULL, " \t");
    }
    if (argc == 0) {
        return;
    }

    if (strcmp(argv[0], "?") == 0) {
        help();
    } else if (strcmp(argv[0], "imu") == 0) {
        printf("yaw %.2f wz %.2f ok %d\n", (double)wt102_yaw_deg(),
               (double)wt102_wz_dps(), wt102_ok());
    } else if (strcmp(argv[0], "vis") == 0) {
        vision_snap_t s;
        vision_get(&s);
        printf("ok %d n %u seq %u\n", vision_ok(), s.count, s.seq);
        for (uint8_t i = 0; i < s.count; i++) {
            printf("  id %u conf %u x %u y %u\n", s.det[i].class_id, s.det[i].confidence,
                   s.det[i].center_x, s.det[i].center_y);
        }
    } else if (strcmp(argv[0], "enc") == 0) {
        printf("dist %.1f L %.1f R %.1f\n", (double)chassis_distance_mm(),
               (double)chassis_speed_left(), (double)chassis_speed_right());
    } else if (strcmp(argv[0], "zone") == 0 && argc >= 2) {
        task_set_zone(atoi(argv[1]));
        printf("zone %d\n", task_zone());
    } else if (strcmp(argv[0], "start") == 0) {
        task_request_start();
        printf("start\n");
    } else if (strcmp(argv[0], "stop") == 0) {
        task_request_stop();
        printf("stop\n");
    } else if (strcmp(argv[0], "m") == 0 && argc >= 3) {
        chassis_set_wheels((float)atof(argv[1]), (float)atof(argv[2]));
        printf("m\n");
    } else if (strcmp(argv[0], "duty") == 0 && argc >= 3) {
        chassis_set_duty(atoi(argv[1]), atoi(argv[2]));
        printf("duty\n");
    } else if (strcmp(argv[0], "servo") == 0 && argc >= 3) {
        servo_set_us(atoi(argv[1]), (uint16_t)atoi(argv[2]));
        printf("servo\n");
    } else if (strcmp(argv[0], "tel") == 0 && argc >= 2) {
        s_tel = atoi(argv[1]);
        printf("tel %d\n", s_tel);
    } else {
        printf("ERR\n");
    }
}

void Console_Tick(uint32_t now_ms)
{
    if (!s_tel) {
        return;
    }
    if ((now_ms - s_tel_last) < 50U) {
        return;
    }
    s_tel_last = now_ms;
    printf("T,%lu,%s,%.1f,%.1f,%.1f,%d\n",
           (unsigned long)now_ms, task_state_name(),
           (double)nav_yaw(), (double)chassis_distance_mm(),
           (double)wt102_yaw_deg(), vision_ok());
}
