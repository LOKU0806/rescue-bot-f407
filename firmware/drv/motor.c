/*
 * motor.c — AT8236，TIM1 四路 PWM，10 kHz
 * PE9/PE11 左 IN1/IN2，PE13/PE14 右 IN1/IN2，AF1
 * TIM1 在 APB2，定时器时钟 168 MHz
 */
#include "bsp.h"
#include "motor.h"

#define MOTOR_PWM_PERIOD 16799U

static int s_duty[2];

static void pwm_ccr(int ch, uint32_t val)
{
    switch (ch) {
    case 0: TIM_CCR1(TIM1_BASE) = val; break;
    case 1: TIM_CCR2(TIM1_BASE) = val; break;
    case 2: TIM_CCR3(TIM1_BASE) = val; break;
    default: TIM_CCR4(TIM1_BASE) = val; break;
    }
}

void drv_motor_init(void)
{
    const uint32_t pins[4] = {9U, 11U, 13U, 14U};

    RCC_AHB1ENR |= RCC_AHB1ENR_GPIOEEN;
    RCC_APB2ENR |= RCC_APB2ENR_TIM1EN;

    for (int i = 0; i < 4; i++) {
        Gpio_Mode(GPIOE_BASE, pins[i], GPIO_MODE_AF, GPIO_PUPD_DOWN);
        Gpio_Speed(GPIOE_BASE, pins[i], GPIO_OSPEED_VHIGH);
        Gpio_AF(GPIOE_BASE, pins[i], 1UL);
    }

    TIM_PSC(TIM1_BASE) = 0U;
    TIM_ARR(TIM1_BASE) = MOTOR_PWM_PERIOD;
    TIM_CCMR1(TIM1_BASE) = (6UL << 4) | TIM_CCMR1_OC1PE | (6UL << 12) | TIM_CCMR1_OC2PE;
    TIM_CCMR2(TIM1_BASE) = (6UL << 4) | TIM_CCMR1_OC1PE | (6UL << 12) | TIM_CCMR1_OC2PE;
    TIM_CCER(TIM1_BASE) = TIM_CCER_CC1E | TIM_CCER_CC2E | TIM_CCER_CC3E | TIM_CCER_CC4E;
    TIM_CCR1(TIM1_BASE) = 0U;
    TIM_CCR2(TIM1_BASE) = 0U;
    TIM_CCR3(TIM1_BASE) = 0U;
    TIM_CCR4(TIM1_BASE) = 0U;
    TIM_BDTR(TIM1_BASE) = TIM_BDTR_MOE;
    TIM_CR1(TIM1_BASE) = TIM_CR1_ARPE;
    TIM_EGR(TIM1_BASE) = TIM_EGR_UG;
    TIM_CR1(TIM1_BASE) |= TIM_CR1_CEN;

    drv_motor_coast();
}

void drv_motor_set(int idx, int duty)
{
    uint32_t mag;
    int ch_in1;

    if (idx < 0 || idx > 1) {
        return;
    }
    if (duty > 1000) {
        duty = 1000;
    }
    if (duty < -1000) {
        duty = -1000;
    }

    mag = (uint32_t)((duty < 0 ? -duty : duty) * (int)(MOTOR_PWM_PERIOD + 1U) / 1000);
    ch_in1 = idx * 2;
    s_duty[idx] = duty;

    if (duty > 0) {
        pwm_ccr(ch_in1, mag);
        pwm_ccr(ch_in1 + 1, 0U);
    } else if (duty < 0) {
        pwm_ccr(ch_in1, 0U);
        pwm_ccr(ch_in1 + 1, mag);
    } else {
        pwm_ccr(ch_in1, 0U);
        pwm_ccr(ch_in1 + 1, 0U);
    }
}

void drv_motor_stop(void)
{
    for (int i = 0; i < 2; i++) {
        pwm_ccr(i * 2, MOTOR_PWM_PERIOD);
        pwm_ccr(i * 2 + 1, MOTOR_PWM_PERIOD);
        s_duty[i] = 0;
    }
}

void drv_motor_coast(void)
{
    for (int i = 0; i < 2; i++) {
        pwm_ccr(i * 2, 0U);
        pwm_ccr(i * 2 + 1, 0U);
        s_duty[i] = 0;
    }
}

int drv_motor_get(int idx)
{
    return (idx >= 0 && idx <= 1) ? s_duty[idx] : 0;
}
