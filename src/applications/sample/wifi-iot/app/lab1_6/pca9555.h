#ifndef PCA9555_H
#define PCA9555_H

#include <stdint.h>

/*
 * 定义Part0、Part1引脚的输出类型
 * Define the output type of Part0 and Part1 pins
 */
#define PCA9555_READ                  (0X4B)
#define PCA9555_WRITE                 (0X4A)

/*
 * 定义PCA9555内部寄存器地址
 * Define PCA9555 internal register address
 */
#define PCA9555_PART0_INPUT           0x00
#define PCA9555_PART1_INPUT           0x01
#define PCA9555_PART0_OUTPUT          0x02
#define PCA9555_PART1_OUTPUT          0x03
#define PCA9555_PART0_IPOL            0x04
#define PCA9555_PART1_IPOL            0x05
#define PCA9555_PART0_IODIR           0x06
#define PCA9555_PART1_IODIR           0x07

#define PCA9555_OUTPUT                0x00

#define GREEN_LED                     0x08
#define BLUE_LED                      0x10
#define RED_LED                       0x20
#define WHITE_LED                     0x38
#define LED_OFF                       0x00
#define DELAY_1S                      1000*1000

void PCA9555Init(void);
uint32_t PCA9555I2CReadByte(uint8_t *rec_byte);
uint32_t PCA9555I2CWriteByte(uint8_t* buffer, uint32_t buffLen);
void GetFunKeyState(void);
uint32_t SetPCA9555GpioValue(uint8_t addr, uint8_t buffer);

#endif // __PCA9555_H__