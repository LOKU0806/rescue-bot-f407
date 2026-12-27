/*
 * 左轮 TIM3 PA6/PA7，右轮 TIM4 PD12/PD13，编码器模式四倍频
 */
#include "bsp.h"
#include "encoder.h"

#define ENC_PERIOD 0xFFFFU

static int8_t s_dir[2] = {1, 1};
static int32_t s_total[2];
static uint16_t s_last[2];
static int8_t s_ready;
static int32_t s_delta[2];

static uint32_t tim_of(int idx)
{
    return (idx == 0) ? TIM3_BASE : TIM4_BASE;
}

static void enc_hw_init(uint32_t tim, uint32_t port_a, uint32_t pin_a,
                        uint32_t port_b, uint32_t pin_b)
{
    Gpio_Mode(port_a, pin_a, GPIO_MODE_AF, GPIO_PUPD_UP);
    Gpio_Mode(port_b, pin_b, GPIO_MODE_AF, GPIO_PUPD_UP);
    Gpio_AF(port_a, pin_a, 2UL);
    Gpio_AF(port_b, pin_b, 2UL);

    TIM_PSC(tim) = 0U;
    TIM_ARR(tim) = ENC_PERIOD;
    TIM_CCMR1(tim) = (1UL << 0) | (1UL << 8);
    TIM_CCMR1(tim) |= (5UL << 4) | (5UL << 12);
    TIM_CCER(tim) = TIM_CCER_CC1E | TIM_CCER_CC2E;
    TIM_SMCR(tim) = TIM_SMCR_SMS_ENCODER3;
    TIM_CNT(tim) = 0U;
    TIM_CR1(tim) = TIM_CR1_CEN;
}

void drv_encoder_init(void)
{
    RCC_APB1ENR |= (RCC_APB1ENR_TIM3EN | RCC_APB1ENR_TIM4EN);
    RCC_AHB1ENR |= (RCC_AHB1ENR_GPIOAEN | RCC_AHB1ENR_GPIODEN);

    enc_hw_init(TIM3_BASE, GPIOA_BASE, 6U, GPIOA_BASE, 7U);
    enc_hw_init(TIM4_BASE, GPIOD_BASE, 12U, GPIOD_BASE, 13U);

    s_ready = 1;
    drv_encoder_reset();
}

void drv_encoder_reset(void)
{
    s_total[0] = 0;
    s_total[1] = 0;
    s_delta[0] = 0;
    s_delta[1] = 0;
    s_last[0] = (uint16_t)TIM_CNT(TIM3_BASE);
    s_last[1] = (uint16_t)TIM_CNT(TIM4_BASE);
}

static void enc_update(int idx)
{
    uint16_t now = (uint16_t)TIM_CNT(tim_of(idx));
    int16_t d = (int16_t)(now - s_last[idx]);
    int32_t v = (int32_t)d * s_dir[idx];

    s_last[idx] = now;
    s_total[idx] += v;
    s_delta[idx] += v;
}

int32_t drv_encoder_read(int idx)
{
    if (idx < 0 || idx > 1) {
        return 0;
    }
    if (s_ready) {
        enc_update(idx);
    }
    return s_total[idx];
}

int32_t drv_encoder_take_delta(int idx)
{
    int32_t d;

    if (idx < 0 || idx > 1) {
        return 0;
    }
    if (s_ready) {
        enc_update(idx);
    }
    d = s_delta[idx];
    s_delta[idx] = 0;
    return d;
}

void drv_encoder_set_dir(int idx, int sign)
{
    if (idx >= 0 && idx <= 1) {
        s_dir[idx] = (sign < 0) ? -1 : 1;
    }
}
