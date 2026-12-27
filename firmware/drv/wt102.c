/*
 * WT102 串口 IMU：0x55 帧，0x53 角度，0x52 角速度，115200
 */
#include "bsp.h"
#include "wt102.h"

static uint8_t s_buf[11];
static uint8_t s_n;
static float s_yaw;
static float s_wz;
static uint32_t s_last_ms;
static uint8_t s_got;

static int16_t le_i16(uint8_t lo, uint8_t hi)
{
    return (int16_t)((uint16_t)lo | ((uint16_t)hi << 8));
}

static void handle_frame(void)
{
    uint8_t sum = 0;
    for (int i = 0; i < 10; i++) {
        sum = (uint8_t)(sum + s_buf[i]);
    }
    if (sum != s_buf[10]) {
        return;
    }
    if (s_buf[1] == 0x53) {
        s_yaw = (float)le_i16(s_buf[6], s_buf[7]) / 32768.0f * 180.0f;
        s_got = 1;
        s_last_ms = Tick_Ms();
    } else if (s_buf[1] == 0x52) {
        s_wz = (float)le_i16(s_buf[4], s_buf[5]) / 32768.0f * 500.0f;
        s_last_ms = Tick_Ms();
    }
}

void wt102_init(uint32_t baud)
{
    s_n = 0;
    s_yaw = 0.0f;
    s_wz = 0.0f;
    s_got = 0;
    s_last_ms = 0;
    Uart_PortInit(IMU_USART, baud, IMU_USART_IRQ);
}

void wt102_poll(void)
{
    uint8_t b;

    while (Uart_PortReadByte(IMU_USART, &b)) {
        if (s_n == 0) {
            if (b != 0x55) {
                continue;
            }
        }
        s_buf[s_n++] = b;
        if (s_n >= 11) {
            handle_frame();
            s_n = 0;
        }
    }
}

int wt102_ok(void)
{
    if (!s_got) {
        return 0;
    }
    return (Tick_Ms() - s_last_ms) < 200U;
}

float wt102_yaw_deg(void)
{
    return s_yaw;
}

float wt102_wz_dps(void)
{
    return s_wz;
}

uint32_t wt102_last_ms(void)
{
    return s_last_ms;
}

static void wt102_send5(uint8_t a, uint8_t b, uint8_t c, uint8_t d, uint8_t e)
{
    uint8_t f[5] = {a, b, c, d, e};
    Uart_PortWrite(IMU_USART, f, 5);
}

void wt102_bias_start(void)
{
    wt102_send5(0xFF, 0xAA, 0xA6, 0x01, 0x00);
}

void wt102_bias_stop(void)
{
    wt102_send5(0xFF, 0xAA, 0xA6, 0x04, 0x00);
}

void wt102_yaw_zero(void)
{
    wt102_send5(0xFF, 0xAA, 0x69, 0x88, 0xB5);
    Delay_Ms(200);
    wt102_send5(0xFF, 0xAA, 0x76, 0x00, 0x00);
    Delay_Ms(200);
}
