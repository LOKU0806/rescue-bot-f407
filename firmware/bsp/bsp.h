/*
 * bsp.h — 板级驱动对外接口
 */
#ifndef BSP_BSP_H
#define BSP_BSP_H

#include <stdint.h>
#include "board.h"

/* clock.c */
void Clock_Init(void);

/* gpio.c */
void Gpio_Mode(uint32_t port, uint32_t pin, uint32_t mode, uint32_t pupd);
void Gpio_Speed(uint32_t port, uint32_t pin, uint32_t speed);
void Gpio_AF(uint32_t port, uint32_t pin, uint32_t af);
void Gpio_Write(uint32_t port, uint32_t pin, int value);
int Gpio_Read(uint32_t port, uint32_t pin);
void Gpio_Toggle(uint32_t port, uint32_t pin);

/* tick.c */
void Tick_Init(void);
uint32_t Tick_Ms(void);
void Delay_Ms(uint32_t ms);
void Delay_Us(uint32_t us);

/* uart.c */
void Uart_Init(uint32_t usart, uint32_t baud);
void Uart_Putc(char c);
void Uart_Write(const char *s);
void Uart_WriteN(const char *s, uint32_t len);
int Uart_ReadByte(char *c);
int Uart_GetLine(char *buf, int max_len);
int Uart_RxOverflow(void);
void Uart_PortInit(uint32_t usart, uint32_t baud, uint32_t irq);
void Uart_PortWrite(uint32_t usart, const uint8_t *data, uint32_t len);
int Uart_PortReadByte(uint32_t usart, uint8_t *out);

/* 供 printf 重定向 */
void Uart_TxBlocking(const char *s, uint32_t len);

#endif /* BSP_BSP_H */
