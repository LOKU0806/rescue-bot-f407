#include <stdio.h>

#include "bsp.h"
#include "chassis.h"
#include "config.h"
#include "console.h"
#include "key.h"
#include "nav.h"
#include "oled.h"
#include "servo.h"
#include "task.h"
#include "vision.h"
#include "wt102.h"

int main(void)
{
    Board_Init();
    Gpio_Write(BOARD_LED_PORT, BOARD_LED_PIN, 0);

    printf("\n=== RescueBot-F407 motion ===\n");
    printf("build %s %s\n", __DATE__, __TIME__);
    printf("vision baud %lu  imu baud %lu\n",
           (unsigned long)VISION_BAUD, (unsigned long)IMU_BAUD);

    chassis_init();
    wt102_init(IMU_BAUD);
    vision_init(VISION_BAUD);
    servo_init();
    oled_init();
    key_init();
    nav_init();
    task_init();
    Console_Init();

    uint32_t last_ctrl = Tick_Ms();
    uint32_t last_task = Tick_Ms();
    uint32_t last_beat = Tick_Ms();

    for (;;) {
        uint32_t now = Tick_Ms();

        wt102_poll();
        vision_poll();
        key_poll();

        if (key_pressed_edge()) {
            if (task_running()) {
                task_request_stop();
            } else {
                task_request_start();
            }
        }

        if ((now - last_ctrl) >= (uint32_t)CTRL_PERIOD_MS) {
            last_ctrl += (uint32_t)CTRL_PERIOD_MS;
            chassis_task();
        }
        if ((now - last_task) >= (uint32_t)TASK_PERIOD_MS) {
            last_task += (uint32_t)TASK_PERIOD_MS;
            task_poll();
        }

        Console_Poll();
        Console_Tick(now);

        if ((now - last_beat) >= 500U) {
            last_beat = now;
            Gpio_Toggle(BOARD_LED_PORT, BOARD_LED_PIN);
        }
    }
}
