/*
 * i2c.c — 软件 I2C（开漏 + 上拉，约 100–200 kHz）
 *
 * 引脚（见 docs/04-引脚分配.md）：
 *   SCL = PB10  OLED
 *   SDA = PB11
 */
#include "bsp.h"
#include "i2c.h"

#define I2C_SCL_PORT GPIOB_BASE
#define I2C_SCL_PIN  10U
#define I2C_SDA_PORT GPIOB_BASE
#define I2C_SDA_PIN  11U

#define SCL_H() Gpio_Write(I2C_SCL_PORT, I2C_SCL_PIN, 1)
#define SCL_L() Gpio_Write(I2C_SCL_PORT, I2C_SCL_PIN, 0)
#define SDA_H() Gpio_Write(I2C_SDA_PORT, I2C_SDA_PIN, 1)
#define SDA_L() Gpio_Write(I2C_SDA_PORT, I2C_SDA_PIN, 0)
#define SDA_R() Gpio_Read(I2C_SDA_PORT, I2C_SDA_PIN)

void bsp_i2c_delay(void)
{
    /* 168 MHz 下约 5 µs → ~100–200 kHz（上拉电阻大时被拉长也无妨） */
    for (volatile uint32_t i = 0; i < 60U; i++) {
        __NOP();
    }
}

void bsp_i2c_init(void)
{
    /* 开漏输出（OTYPER=1）、上拉使能 */
    Gpio_Mode(I2C_SCL_PORT, I2C_SCL_PIN, GPIO_MODE_OUT, GPIO_PUPD_UP);
    Gpio_Mode(I2C_SDA_PORT, I2C_SDA_PIN, GPIO_MODE_OUT, GPIO_PUPD_UP);
    REG_SET(I2C_SCL_PORT + 0x04UL, 1UL << I2C_SCL_PIN);
    REG_SET(I2C_SDA_PORT + 0x04UL, 1UL << I2C_SDA_PIN);
    Gpio_Speed(I2C_SCL_PORT, I2C_SCL_PIN, GPIO_OSPEED_HIGH);
    Gpio_Speed(I2C_SDA_PORT, I2C_SDA_PIN, GPIO_OSPEED_HIGH);

    SCL_H();
    SDA_H();
}

static void i2c_start(void)
{
    SDA_H();
    SCL_H();
    bsp_i2c_delay();
    SDA_L();
    bsp_i2c_delay();
    SCL_L();
    bsp_i2c_delay();
}

static void i2c_stop(void)
{
    SCL_L();
    SDA_L();
    bsp_i2c_delay();
    SCL_H();
    bsp_i2c_delay();
    SDA_H();
    bsp_i2c_delay();
}

/* 发送一个字节，返回 0 = 收到 ACK */
static int i2c_write_byte(uint8_t b)
{
    for (int i = 0; i < 8; i++) {
        if (b & 0x80U) {
            SDA_H();
        } else {
            SDA_L();
        }
        b <<= 1;
        bsp_i2c_delay();
        SCL_H();
        bsp_i2c_delay();
        SCL_L();
        bsp_i2c_delay();
    }

    /* 读 ACK */
    SDA_H();
    bsp_i2c_delay();
    SCL_H();
    bsp_i2c_delay();
    int ack = SDA_R();
    SCL_L();
    bsp_i2c_delay();
    return ack; /* 0 = ACK */
}

static uint8_t i2c_read_byte(int ack)
{
    uint8_t b = 0;

    SDA_H();
    for (int i = 0; i < 8; i++) {
        b <<= 1;
        SCL_H();
        bsp_i2c_delay();
        if (SDA_R()) {
            b |= 1U;
        }
        SCL_L();
        bsp_i2c_delay();
    }

    /* 发送 ACK/NACK：0 = ACK，1 = NACK */
    if (ack) {
        SDA_H();
    } else {
        SDA_L();
    }
    bsp_i2c_delay();
    SCL_H();
    bsp_i2c_delay();
    SCL_L();
    bsp_i2c_delay();
    SDA_H();
    return b;
}

int bsp_i2c_write_reg(uint8_t dev, uint8_t reg, uint8_t val)
{
    int err;

    i2c_start();
    err = i2c_write_byte((uint8_t)(dev << 1));
    if (err) {
        i2c_stop();
        return 1;
    }
    err = i2c_write_byte(reg);
    if (err) {
        i2c_stop();
        return 2;
    }
    err = i2c_write_byte(val);
    i2c_stop();
    return err ? 3 : 0;
}

int bsp_i2c_read_regs(uint8_t dev, uint8_t reg, uint8_t *buf, uint8_t len)
{
    int err;

    i2c_start();
    err = i2c_write_byte((uint8_t)(dev << 1));
    if (err) {
        i2c_stop();
        return 1;
    }
    err = i2c_write_byte(reg);
    if (err) {
        i2c_stop();
        return 2;
    }

    /* 重复起始 + 读 */
    i2c_start();
    err = i2c_write_byte((uint8_t)((dev << 1) | 1U));
    if (err) {
        i2c_stop();
        return 3;
    }
    for (uint8_t i = 0; i < len; i++) {
        buf[i] = i2c_read_byte(i == (uint8_t)(len - 1));
    }
    i2c_stop();
    return 0;
}

int bsp_i2c_probe(uint8_t dev)
{
    int err;

    i2c_start();
    err = i2c_write_byte((uint8_t)(dev << 1));
    i2c_stop();
    return err;
}
