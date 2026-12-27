/*
 * gpio.c — GPIO 配置（MODER / PUPDR / AFR）
 */
#include "bsp.h"

void Gpio_Mode(uint32_t port, uint32_t pin, uint32_t mode, uint32_t pupd)
{
    uint32_t sh = pin * 2UL;
    uint32_t reg;

    reg = GPIO_MODER(port);
    reg &= ~(3UL << sh);
    reg |= (mode & 3UL) << sh;
    GPIO_MODER(port) = reg;

    REG_MOD(port + 0x0CUL, 3UL << sh, (pupd & 3UL) << sh);
}

void Gpio_Speed(uint32_t port, uint32_t pin, uint32_t speed)
{
    uint32_t sh = pin * 2UL;
    REG_MOD(port + 0x08UL, 3UL << sh, (speed & 3UL) << sh);
}

void Gpio_AF(uint32_t port, uint32_t pin, uint32_t af)
{
    uint32_t idx = pin >> 3;
    uint32_t sh = (pin & 7UL) * 4UL;
    uint32_t reg = GPIO_AFR(port, idx);

    reg &= ~(0xFUL << sh);
    reg |= (af & 0xFUL) << sh;
    GPIO_AFR(port, idx) = reg;
}

void Gpio_Write(uint32_t port, uint32_t pin, int value)
{
    GPIO_BSRR(port) = value ? (1UL << pin) : (1UL << (pin + 16UL));
}

int Gpio_Read(uint32_t port, uint32_t pin)
{
    return (GPIO_IDR(port) >> pin) & 1UL;
}

void Gpio_Toggle(uint32_t port, uint32_t pin)
{
    uint32_t odr = GPIO_ODR(port);
    GPIO_BSRR(port) = ((odr >> pin) & 1UL) ? (1UL << (pin + 16UL)) : (1UL << pin);
}
