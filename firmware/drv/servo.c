/*
 * TIM12 50 Hz：PB14 后挡门 SG90，PB15 备用舵机 MG996R
 * 摄像头舵机由上位机控制，这里不管。
 */
#include "bsp.h"
#include "servo.h"

void servo_init(void)
{
    RCC_AHB1ENR |= RCC_AHB1ENR_GPIOBEN;
    RCC_APB1ENR |= RCC_APB1ENR_TIM12EN;

    Gpio_Mode(GPIOB_BASE, 14U, GPIO_MODE_AF, GPIO_PUPD_NONE);
    Gpio_Mode(GPIOB_BASE, 15U, GPIO_MODE_AF, GPIO_PUPD_NONE);
    Gpio_AF(GPIOB_BASE, 14U, 9UL);
    Gpio_AF(GPIOB_BASE, 15U, 9UL);

    /* APB1 timer clk 84 MHz，PSC=83 → 1 MHz，ARR=19999 → 50 Hz */
    TIM_PSC(TIM12_BASE) = 83U;
    TIM_ARR(TIM12_BASE) = 19999U;
    TIM_CCMR1(TIM12_BASE) = (6UL << 4) | TIM_CCMR1_OC1PE | (6UL << 12) | TIM_CCMR1_OC2PE;
    TIM_CCER(TIM12_BASE) = TIM_CCER_CC1E | TIM_CCER_CC2E;
    TIM_CR1(TIM12_BASE) = TIM_CR1_ARPE;
    TIM_EGR(TIM12_BASE) = TIM_EGR_UG;
    TIM_CR1(TIM12_BASE) |= TIM_CR1_CEN;

    servo_door(0);
    servo_aux(0);
}

void servo_set_us(int idx, uint16_t pulse_us)
{
    if (pulse_us < 500) {
        pulse_us = 500;
    }
    if (pulse_us > 2500) {
        pulse_us = 2500;
    }
    if (idx == 0) {
        TIM_CCR1(TIM12_BASE) = pulse_us;
    } else {
        TIM_CCR2(TIM12_BASE) = pulse_us;
    }
}

void servo_door(int open)
{
    servo_set_us(0, open ? 2000 : 1000);
}

void servo_aux(int open)
{
    servo_set_us(1, open ? 2000 : 1000);
}
