/*
 * i2c.h — 软件 I2C（位翻转，开漏 + 上拉）
 *
 * 用软件 I2C 的原因：F407 硬件 I2C 的勘误和卡死问题多，比赛现场不可控；
 * 软件 I2C 在 100 kHz 下对 MPU6050 / OLED / K230 通信已经足够，且绝不会卡总线。
 */
#ifndef BSP_I2C_H
#define BSP_I2C_H

#include <stdint.h>

void bsp_i2c_init(void);
int  bsp_i2c_write_reg(uint8_t dev, uint8_t reg, uint8_t val);
int  bsp_i2c_read_regs(uint8_t dev, uint8_t reg, uint8_t *buf, uint8_t len);
int  bsp_i2c_probe(uint8_t dev);   /* 返回 0 表示应答 */
void bsp_i2c_delay(void);

#endif /* BSP_I2C_H */
