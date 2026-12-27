#include "bsp.h"

static void uart_pins(uint32_t tx_port, uint32_t tx_pin,
                      uint32_t rx_port, uint32_t rx_pin, uint32_t af)
{
    Gpio_Mode(tx_port, tx_pin, GPIO_MODE_AF, GPIO_PUPD_UP);
    Gpio_Speed(tx_port, tx_pin, GPIO_OSPEED_VHIGH);
    Gpio_AF(tx_port, tx_pin, af);
    Gpio_Mode(rx_port, rx_pin, GPIO_MODE_AF, GPIO_PUPD_UP);
    Gpio_AF(rx_port, rx_pin, af);
}

void Board_Init(void)
{
    Clock_Init();

    RCC_AHB1ENR |= (RCC_AHB1ENR_GPIOAEN | RCC_AHB1ENR_GPIOBEN | RCC_AHB1ENR_GPIOCEN |
                    RCC_AHB1ENR_GPIODEN | RCC_AHB1ENR_GPIOEEN);

    uart_pins(DBG_TX_PORT, DBG_TX_PIN, DBG_RX_PORT, DBG_RX_PIN, 7UL);
    uart_pins(IMU_TX_PORT, IMU_TX_PIN, IMU_RX_PORT, IMU_RX_PIN, 7UL);
    uart_pins(VIS_TX_PORT, VIS_TX_PIN, VIS_RX_PORT, VIS_RX_PIN, 8UL);

    Uart_Init(DBG_USART, DBG_BAUD);

    Tick_Init();

    Gpio_Mode(BOARD_LED_PORT, BOARD_LED_PIN, GPIO_MODE_OUT, GPIO_PUPD_NONE);
    Gpio_Speed(BOARD_LED_PORT, BOARD_LED_PIN, GPIO_OSPEED_LOW);
    Gpio_Write(BOARD_LED_PORT, BOARD_LED_PIN, 0);

    /* PA0 板载已有下拉，按下为高 */
    Gpio_Mode(BOARD_KEY_PORT, BOARD_KEY_PIN, GPIO_MODE_IN, GPIO_PUPD_DOWN);
}
