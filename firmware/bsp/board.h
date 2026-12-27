/*
 * board.h — 天空星 STM32F407VET6 青春版
 *
 * 按键只用板载 KEY=PA0（按下为高）。
 * 摄像头俯仰舵机由上位机控制，本固件不占用。
 */
#ifndef BSP_BOARD_H
#define BSP_BOARD_H

#include "regs.h"

#ifndef HSE_VALUE
#define HSE_VALUE 8000000UL
#endif
#define TARGET_SYSCLK 168000000UL

extern uint32_t SystemCoreClock;
extern uint32_t Apb1Clock;
extern uint32_t Apb2Clock;

/* USART1 调试：PA9/PA10 */
#define DBG_USART      USART1_BASE
#define DBG_USART_IRQ  37
#define DBG_TX_PORT    GPIOA_BASE
#define DBG_TX_PIN     9
#define DBG_RX_PORT    GPIOA_BASE
#define DBG_RX_PIN     10
#define DBG_BAUD       115200UL

/* USART2 WT102：PA2/PA3 */
#define IMU_USART      USART2_BASE
#define IMU_USART_IRQ  38
#define IMU_TX_PORT    GPIOA_BASE
#define IMU_TX_PIN     2
#define IMU_RX_PORT    GPIOA_BASE
#define IMU_RX_PIN     3

/* USART6 K230：PC6/PC7 */
#define VIS_USART      USART6_BASE
#define VIS_USART_IRQ  71
#define VIS_TX_PORT    GPIOC_BASE
#define VIS_TX_PIN     6
#define VIS_RX_PORT    GPIOC_BASE
#define VIS_RX_PIN     7

/* 板载 LED PB2，高电平亮 */
#define BOARD_LED_PORT GPIOB_BASE
#define BOARD_LED_PIN  2

/* 板载用户键 PA0，按下为高 */
#define BOARD_KEY_PORT GPIOA_BASE
#define BOARD_KEY_PIN  0

void Board_Init(void);

#endif
