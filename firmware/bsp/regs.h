/*
 * regs.h — STM32F407 寄存器定义（最小集，裸机，无 CMSIS/HAL 依赖）
 *
 * 只定义本项目用到的外设，地址取自 RM0090。
 * 约定：所有寄存器用 *_REG 后缀的宏，读改写请用 REG_SET/REG_CLR。
 */
#ifndef BSP_REGS_H
#define BSP_REGS_H

#include <stdint.h>

#define PERIPH_BASE      0x40000000UL
#define APB1PERIPH_BASE  (PERIPH_BASE)
#define APB2PERIPH_BASE  (PERIPH_BASE + 0x00010000UL)
#define AHB1PERIPH_BASE  (PERIPH_BASE + 0x00020000UL)
#define AHB2PERIPH_BASE  (PERIPH_BASE + 0x10000000UL)

#define REG32(addr)      (*(volatile uint32_t *)(addr))
#define REG_SET(addr, m) (REG32(addr) |= (uint32_t)(m))
#define REG_CLR(addr, m) (REG32(addr) &= ~(uint32_t)(m))
#define REG_MOD(addr, clr, set) \
    do { REG32(addr) = (REG32(addr) & ~(uint32_t)(clr)) | (uint32_t)(set); } while (0)

/* ------------------------------------------------------------------ RCC */
#define RCC_BASE    (AHB1PERIPH_BASE + 0x3800UL)
#define RCC_CR      REG32(RCC_BASE + 0x00)
#define RCC_PLLCFGR REG32(RCC_BASE + 0x04)
#define RCC_CFGR    REG32(RCC_BASE + 0x08)
#define RCC_AHB1ENR REG32(RCC_BASE + 0x30)
#define RCC_AHB2ENR REG32(RCC_BASE + 0x34)
#define RCC_APB1ENR REG32(RCC_BASE + 0x40)
#define RCC_APB2ENR REG32(RCC_BASE + 0x44)

#define RCC_CR_HSION   (1UL << 0)
#define RCC_CR_HSIRDY  (1UL << 1)
#define RCC_CR_HSEON   (1UL << 16)
#define RCC_CR_HSERDY  (1UL << 17)
#define RCC_CR_PLLON   (1UL << 24)
#define RCC_CR_PLLRDY  (1UL << 25)

#define RCC_CFGR_SW_PLL    (2UL << 0)
#define RCC_CFGR_SWS_MASK  (3UL << 2)
#define RCC_CFGR_SWS_PLL   (2UL << 2)

#define RCC_AHB1ENR_GPIOAEN (1UL << 0)
#define RCC_AHB1ENR_GPIOBEN (1UL << 1)
#define RCC_AHB1ENR_GPIOCEN (1UL << 2)
#define RCC_AHB1ENR_GPIODEN (1UL << 3)
#define RCC_AHB1ENR_GPIOEEN (1UL << 4)
#define RCC_AHB1ENR_DMA1EN  (1UL << 21)
#define RCC_AHB1ENR_DMA2EN  (1UL << 22)

#define RCC_APB1ENR_TIM2EN   (1UL << 0)
#define RCC_APB1ENR_TIM3EN   (1UL << 1)
#define RCC_APB1ENR_TIM4EN   (1UL << 2)
#define RCC_APB1ENR_TIM5EN   (1UL << 3)
#define RCC_APB1ENR_TIM12EN  (1UL << 6)
#define RCC_APB1ENR_TIM13EN  (1UL << 7)
#define RCC_APB1ENR_TIM14EN  (1UL << 8)
#define RCC_APB1ENR_USART2EN (1UL << 17)
#define RCC_APB1ENR_USART3EN (1UL << 18)
#define RCC_APB1ENR_I2C1EN   (1UL << 21)
#define RCC_APB1ENR_I2C2EN   (1UL << 22)
#define RCC_APB1ENR_I2C3EN   (1UL << 23)

#define RCC_APB2ENR_TIM1EN   (1UL << 0)
#define RCC_APB2ENR_USART1EN (1UL << 4)
#define RCC_APB2ENR_USART6EN (1UL << 5)
#define RCC_APB2ENR_SPI1EN   (1UL << 12)
#define RCC_APB2ENR_SYSCFGEN (1UL << 14)
#define RCC_APB2ENR_ADC1EN   (1UL << 8)

/* ---------------------------------------------------------------- FLASH */
#define FLASH_R_BASE (AHB1PERIPH_BASE + 0x3C00UL)
#define FLASH_ACR    REG32(FLASH_R_BASE + 0x00)

#define FLASH_ACR_LATENCY_5WS 5UL
#define FLASH_ACR_PRFTEN      (1UL << 8)
#define FLASH_ACR_ICEN        (1UL << 9)
#define FLASH_ACR_DCEN        (1UL << 10)

/* ----------------------------------------------------------------- GPIO */
#define GPIOA_BASE (AHB1PERIPH_BASE + 0x0000UL)
#define GPIOB_BASE (AHB1PERIPH_BASE + 0x0400UL)
#define GPIOC_BASE (AHB1PERIPH_BASE + 0x0800UL)
#define GPIOD_BASE (AHB1PERIPH_BASE + 0x0C00UL)
#define GPIOE_BASE (AHB1PERIPH_BASE + 0x1000UL)

#define GPIO_MODER(p)   REG32((p) + 0x00)
#define GPIO_OTYPER(p)  REG32((p) + 0x04)
#define GPIO_OSPEEDR(p) REG32((p) + 0x08)
#define GPIO_PUPDR(p)   REG32((p) + 0x0C)
#define GPIO_IDR(p)     REG32((p) + 0x10)
#define GPIO_ODR(p)     REG32((p) + 0x14)
#define GPIO_BSRR(p)    REG32((p) + 0x18)
#define GPIO_AFR(p, n)  REG32((p) + 0x20 + 4 * (n))

#define GPIO_MODE_IN  0UL
#define GPIO_MODE_OUT 1UL
#define GPIO_MODE_AF  2UL
#define GPIO_MODE_AN  3UL

#define GPIO_PUPD_NONE 0UL
#define GPIO_PUPD_UP   1UL
#define GPIO_PUPD_DOWN 2UL

#define GPIO_OSPEED_LOW    0UL
#define GPIO_OSPEED_MED    1UL
#define GPIO_OSPEED_HIGH   2UL
#define GPIO_OSPEED_VHIGH  3UL

/* --------------------------------------------------------------- SYSTICK */
#define SYSTICK_BASE 0xE000E010UL
#define SYSTICK_CTRL REG32(SYSTICK_BASE + 0x00)
#define SYSTICK_LOAD REG32(SYSTICK_BASE + 0x04)
#define SYSTICK_VAL  REG32(SYSTICK_BASE + 0x08)
#define SYSTICK_CALIB REG32(SYSTICK_BASE + 0x0C)

#define SYSTICK_CTRL_ENABLE    (1UL << 0)
#define SYSTICK_CTRL_TICKINT   (1UL << 1)
#define SYSTICK_CTRL_CLKSOURCE (1UL << 2)
#define SYSTICK_CTRL_COUNTFLAG (1UL << 16)

/* ------------------------------------------------------------------ NVIC */
#define NVIC_BASE 0xE000E100UL
#define NVIC_ISER(n) REG32(NVIC_BASE + 0x000UL + 4UL * (n))
#define NVIC_ICER(n) REG32(NVIC_BASE + 0x080UL + 4UL * (n))
#define NVIC_ISPR(n) REG32(NVIC_BASE + 0x100UL + 4UL * (n))
#define NVIC_ICPR(n) REG32(NVIC_BASE + 0x180UL + 4UL * (n))
#define NVIC_IPR(n)  REG32(NVIC_BASE + 0x300UL + 4UL * (n))

/* ------------------------------------------------------------------- SCB */
#define SCB_BASE  0xE000ED00UL
#define SCB_ICSR  REG32(SCB_BASE + 0x04UL)
#define SCB_AIRCR REG32(SCB_BASE + 0x0CUL)
#define SCB_SCR   REG32(SCB_BASE + 0x10UL)

#define SCB_AIRCR_VECTKEY    (0x05FAUL << 16)
#define SCB_AIRCR_SYSRESETREQ (1UL << 2)

/* ---------------------------------------------------------------- USART */
#define USART1_BASE (APB2PERIPH_BASE + 0x1000UL)
#define USART2_BASE (APB1PERIPH_BASE + 0x4400UL)
#define USART3_BASE (APB1PERIPH_BASE + 0x4800UL)
#define USART6_BASE (APB2PERIPH_BASE + 0x1400UL)

#define USART_SR(u)   REG32((u) + 0x00UL)
#define USART_DR(u)   REG32((u) + 0x04UL)
#define USART_BRR(u)  REG32((u) + 0x08UL)
#define USART_CR1(u)  REG32((u) + 0x0CUL)

#define USART_SR_RXNE (1UL << 5)
#define USART_SR_TXE  (1UL << 7)
#define USART_SR_TC   (1UL << 6)
#define USART_SR_ORE  (1UL << 3)

#define USART_CR1_RE   (1UL << 2)
#define USART_CR1_TE   (1UL << 3)
#define USART_CR1_RXNEIE (1UL << 5)
#define USART_CR1_UE   (1UL << 13)

/* ------------------------------------------------------------------ TIM */
#define TIM1_BASE  (APB2PERIPH_BASE + 0x2C00UL)
#define TIM2_BASE  (APB1PERIPH_BASE + 0x0000UL)
#define TIM3_BASE  (APB1PERIPH_BASE + 0x0400UL)
#define TIM4_BASE  (APB1PERIPH_BASE + 0x0800UL)
#define TIM5_BASE  (APB1PERIPH_BASE + 0x0C00UL)
#define TIM12_BASE (APB1PERIPH_BASE + 0x1800UL)

#define TIM_CR1(t)  REG32((t) + 0x00UL)
#define TIM_DIER(t) REG32((t) + 0x0CUL)
#define TIM_SR(t)   REG32((t) + 0x10UL)
#define TIM_EGR(t)  REG32((t) + 0x14UL)
#define TIM_CCMR1(t) REG32((t) + 0x18UL)
#define TIM_CCMR2(t) REG32((t) + 0x1CUL)
#define TIM_CCER(t) REG32((t) + 0x20UL)
#define TIM_CNT(t)  REG32((t) + 0x24UL)
#define TIM_PSC(t)  REG32((t) + 0x28UL)
#define TIM_ARR(t)  REG32((t) + 0x2CUL)
#define TIM_CCR1(t) REG32((t) + 0x34UL)
#define TIM_CCR2(t) REG32((t) + 0x38UL)
#define TIM_CCR3(t) REG32((t) + 0x3CUL)
#define TIM_CCR4(t) REG32((t) + 0x40UL)
#define TIM_BDTR(t) REG32((t) + 0x44UL)
#define TIM_SMCR(t) REG32((t) + 0x08UL)
#define TIM_BDTR_MOE (1UL << 15)

#define TIM_CR1_CEN   (1UL << 0)
#define TIM_CR1_ARPE  (1UL << 7)
#define TIM_EGR_UG    (1UL << 0)
#define TIM_CCMR1_OC1PE (1UL << 3)
#define TIM_CCMR1_OC2PE (1UL << 11)
#define TIM_CCER_CC1E (1UL << 0)
#define TIM_CCER_CC2E (1UL << 4)
#define TIM_CCER_CC3E (1UL << 8)
#define TIM_CCER_CC4E (1UL << 12)
#define TIM_SMCR_SMS_ENCODER3 (3UL << 0)

/* ------------------------------------------------------------------ I2C */
#define I2C1_BASE (APB1PERIPH_BASE + 0x5400UL)
#define I2C2_BASE (APB1PERIPH_BASE + 0x5800UL)
#define I2C3_BASE (APB1PERIPH_BASE + 0x5C00UL)

#define I2C_CR1(i)   REG32((i) + 0x00UL)
#define I2C_CR2(i)   REG32((i) + 0x04UL)
#define I2C_OAR1(i)  REG32((i) + 0x08UL)
#define I2C_DR(i)    REG32((i) + 0x10UL)
#define I2C_SR1(i)   REG32((i) + 0x14UL)
#define I2C_SR2(i)   REG32((i) + 0x18UL)
#define I2C_CCR(i)   REG32((i) + 0x1CUL)
#define I2C_TRISE(i) REG32((i) + 0x20UL)

/* ----------------------------------------------------------------- EXTI */
#define EXTI_BASE   (APB2PERIPH_BASE + 0x3C00UL)
#define EXTI_IMR    REG32(EXTI_BASE + 0x00UL)
#define EXTI_EMR    REG32(EXTI_BASE + 0x04UL)
#define EXTI_RTSR   REG32(EXTI_BASE + 0x08UL)
#define EXTI_FTSR   REG32(EXTI_BASE + 0x0CUL)
#define EXTI_PR     REG32(EXTI_BASE + 0x14UL)

#define SYSCFG_BASE     (APB2PERIPH_BASE + 0x3800UL)
#define SYSCFG_EXTICR(n) REG32(SYSCFG_BASE + 0x08UL + 4UL * (n))

/* ------------------------------------------------------------------ ADC */
#define ADC1_BASE (APB2PERIPH_BASE + 0x2000UL)
#define ADC_SR(a)     REG32((a) + 0x00UL)
#define ADC_CR1(a)    REG32((a) + 0x04UL)
#define ADC_CR2(a)    REG32((a) + 0x08UL)
#define ADC_SMPR1(a)  REG32((a) + 0x0CUL)
#define ADC_SMPR2(a)  REG32((a) + 0x10UL)
#define ADC_SQR1(a)   REG32((a) + 0x2CUL)
#define ADC_SQR3(a)   REG32((a) + 0x34UL)
#define ADC_DR(a)     REG32((a) + 0x4CUL)
#define ADC_CCR       REG32(0x40012304UL)

/* ----------------------------------------------------------------- IWDG */
#define IWDG_BASE (APB1PERIPH_BASE + 0x3000UL)
#define IWDG_KR   REG32(IWDG_BASE + 0x00UL)
#define IWDG_PR   REG32(IWDG_BASE + 0x04UL)
#define IWDG_RLR  REG32(IWDG_BASE + 0x08UL)
#define IWDG_SR   REG32(IWDG_BASE + 0x0CUL)

/* ---------------------------------------------------------------- 其他 */
#if defined(__CC_ARM) || defined(__ARMCC_VERSION)
#define __DSB() __dsb(0xF)
#define __ISB() __isb(0xF)
#define __WFI() __wfi()
#define __NOP() __nop()
#else
#define __DSB() __asm volatile("dsb 0xF" ::: "memory")
#define __ISB() __asm volatile("isb 0xF" ::: "memory")
#define __WFI() __asm volatile("wfi")
#define __NOP() __asm volatile("nop")
#endif

#endif /* BSP_REGS_H */
