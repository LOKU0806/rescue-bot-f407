/*
 * clock.c — 168 MHz 时钟初始化（HSE 8 MHz 优先，失败回退 HSI 16 MHz）
 */
#include "board.h"

uint32_t SystemCoreClock = 16000000UL;
uint32_t Apb1Clock = 16000000UL;
uint32_t Apb2Clock = 16000000UL;

/* 粗略忙等，仅用于等待起振（此时还没有可用时基） */
static void wait_loops(volatile uint32_t n)
{
    while (n--) {
        __NOP();
    }
}

/* 返回 1 = HSE 起振成功 */
static int hse_start(void)
{
    REG_SET(RCC_BASE + 0x00UL, RCC_CR_HSEON);
    for (volatile uint32_t i = 0; i < 500000UL; i++) {
        if (RCC_CR & RCC_CR_HSERDY) {
            return 1;
        }
    }
    REG_CLR(RCC_BASE + 0x00UL, RCC_CR_HSEON);
    return 0;
}

void Clock_Init(void)
{
    uint32_t pllm;
    uint32_t pllsrc;

    /* HSI 先保证系统能跑 */
    REG_SET(RCC_BASE + 0x00UL, RCC_CR_HSION);
    while ((RCC_CR & RCC_CR_HSIRDY) == 0UL) {
    }

    /* 4 个等待周期起步，等切到 168 MHz 后再提高 */
    REG_MOD(FLASH_R_BASE + 0x00UL, 0xFUL, 5UL);

    if (hse_start()) {
        pllm = HSE_VALUE / 1000000UL; /* 8 MHz -> PLLM = 8 */
        pllsrc = (1UL << 22);
    } else {
        pllm = 16UL; /* HSI 16 MHz -> PLLM = 16 */
        pllsrc = 0UL;
    }

    /* VCO = in / PLLM * PLLN = 336 MHz, SYSCLK = VCO / PLLP(2) = 168 MHz, PLLQ = 7 -> 48 MHz */
    REG32(RCC_BASE + 0x04UL) = (pllm & 0x3FUL) | (336UL << 6) | (0UL << 16) | pllsrc | (7UL << 24);

    REG_SET(RCC_BASE + 0x00UL, RCC_CR_PLLON);
    while ((RCC_CR & RCC_CR_PLLRDY) == 0UL) {
    }

    /* AHB /1, APB1 /4 = 42 MHz, APB2 /2 = 84 MHz */
    REG_MOD(RCC_BASE + 0x08UL, 0xF0UL | (7UL << 10) | (7UL << 13), (0UL << 4) | (5UL << 10) | (4UL << 13));

    /* 切换到 PLL */
    REG_MOD(RCC_BASE + 0x08UL, 3UL, RCC_CFGR_SW_PLL);
    while ((RCC_CFGR & RCC_CFGR_SWS_MASK) != RCC_CFGR_SWS_PLL) {
    }

    /* 168 MHz 需要 5 个等待周期 + 预取 + I/D cache */
    REG_MOD(FLASH_R_BASE + 0x00UL, 0xFUL | FLASH_ACR_PRFTEN | FLASH_ACR_ICEN | FLASH_ACR_DCEN,
            5UL | FLASH_ACR_PRFTEN | FLASH_ACR_ICEN | FLASH_ACR_DCEN);

    SystemCoreClock = TARGET_SYSCLK;
    Apb1Clock = TARGET_SYSCLK / 4UL;
    Apb2Clock = TARGET_SYSCLK / 2UL;

    wait_loops(100);
}
