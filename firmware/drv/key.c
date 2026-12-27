/* 板载 KEY = PA0，按下为高 */
#include "bsp.h"
#include "key.h"

static uint8_t s_stable;
static uint8_t s_last_raw;
static uint32_t s_chg_ms;
static uint8_t s_edge;

void key_init(void)
{
    s_stable = 0;
    s_last_raw = 0;
    s_chg_ms = Tick_Ms();
    s_edge = 0;
}

void key_poll(void)
{
    uint8_t raw = (uint8_t)Gpio_Read(BOARD_KEY_PORT, BOARD_KEY_PIN);
    uint32_t now = Tick_Ms();

    if (raw != s_last_raw) {
        s_last_raw = raw;
        s_chg_ms = now;
        return;
    }
    if ((now - s_chg_ms) < 20U) {
        return;
    }
    if (raw != s_stable) {
        s_stable = raw;
        if (s_stable) {
            s_edge = 1;
        }
    }
}

int key_pressed_edge(void)
{
    int e = s_edge;
    s_edge = 0;
    return e;
}

int key_down(void)
{
    return s_stable;
}
