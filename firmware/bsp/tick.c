/*
 * tick.c — SysTick 1 ms 时基
 */
#include "bsp.h"

static volatile uint32_t s_ms;

void Tick_Init(void)
{
    SYSTICK_LOAD = (SystemCoreClock / 1000UL) - 1UL;
    SYSTICK_VAL = 0UL;
    SYSTICK_CTRL = SYSTICK_CTRL_CLKSOURCE | SYSTICK_CTRL_TICKINT | SYSTICK_CTRL_ENABLE;
}

uint32_t Tick_Ms(void)
{
    return s_ms;
}

void SysTick_Handler(void)
{
    s_ms++;
}

void Delay_Ms(uint32_t ms)
{
    uint32_t start = s_ms;

    while ((s_ms - start) < ms) {
        __WFI();
    }
}

void Delay_Us(uint32_t us)
{
    /* 168 MHz 下约 42 次 nop / µs；仅用于器件时序里的短延时 */
    volatile uint32_t n = us * 42UL;

    while (n--) {
        __NOP();
    }
}
