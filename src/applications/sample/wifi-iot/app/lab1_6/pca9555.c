#include "pca9555.h"
#include <stdio.h>
#include <unistd.h>

#include "ohos_init.h"
#include <hi_gpio.h>
#include <hi_errno.h>
#include <hi_i2c.h>
#include <hi_io.h>

#define PCA9555_I2C_IDX              0
#define IOT_I2C_IDX_BAUDRATE         400000
#define DATA_LEN                     2

/*
 * 初始化指定地址的PCA9555器件
 * Initialize the PCA9555 device at the specified address
 */
void PCA9555Init(void)
{
    /*
     * 初始化I2C设备0，并指定波特率为400k
     * Initialize I2C device 0 and specify the baud rate as 400k
     */
    hi_i2c_init(PCA9555_I2C_IDX, IOT_I2C_IDX_BAUDRATE);
    /*
     * 设置I2C设备0的波特率为400k
     * Set the baud rate of I2C device 0 to 400k
     */
    hi_i2c_set_baudrate(PCA9555_I2C_IDX, IOT_I2C_IDX_BAUDRATE);
    /*
     * 设置GPIO13的管脚复用关系为I2C0_SDA
     * Set the pin reuse relationship of GPIO13 to I2C0_ SDA
     */
    hi_io_set_func(HI_IO_NAME_GPIO_13, HI_IO_FUNC_GPIO_13_I2C0_SDA);
    /*
     * 设置GPIO14的管脚复用关系为I2C0_SCL
     * Set the pin reuse relationship of GPIO14 to I2C0_ SCL
     */
    hi_io_set_func(HI_IO_NAME_GPIO_14, HI_IO_FUNC_GPIO_14_I2C0_SCL);
    /*
     * PCA555扩展IO的中断脚为GPIO11，初始化GPIO11
     * The interrupt pin of the PCA555 extended IO is GPIO11. Initialize GPIO11
     */
    hi_gpio_init();
    /*
     * 初始化GPIO11管脚复用为GPIO
     * Initialize GPIO11 pin reuse to GPIO
     */
    hi_io_set_func(HI_IO_NAME_GPIO_11, HI_IO_FUNC_GPIO_10_GPIO);
    /*
     * 初始化GPIO11管脚方向为输入
     * Initialize GPIO11 pin direction as input
     */
    hi_gpio_set_dir(HI_GPIO_IDX_11, HI_GPIO_DIR_IN);
    /*
     * 设置GPIO11为上拉功能
     * Set GPIO11 as pull-up function
     */
    hi_io_set_pull(HI_IO_NAME_GPIO_11, HI_IO_PULL_UP);
}

/*
 * 从指定地址的PCA9555器件的指定寄存器读一字节数据
 * Write one byte of data to the specified register of the PCA9555 device with the specified address
 */
uint32_t PCA9555I2CReadByte(uint8_t *rec_byte)
{
    uint32_t retval;
    uint8_t cmd = 0x00;

    hi_i2c_data i2cData_W;
    i2cData_W.receive_buf = NULL;
    i2cData_W.receive_len = 0;
    i2cData_W.send_buf = &cmd;
    i2cData_W.send_len = 1;

    hi_i2c_data i2cData_R;
    i2cData_R.receive_buf = rec_byte;
    i2cData_R.receive_len = 1;
    i2cData_R.send_buf = NULL;
    i2cData_R.send_len = 0;

    //retval = IoTI2cWrite(PCA9555_I2C_IDX, PCA9555_WRITE, &cmd, 1);
    retval = hi_i2c_write(PCA9555_I2C_IDX, PCA9555_WRITE, &i2cData_W);
    if (retval != HI_ERR_SUCCESS) {
        return retval;
    }
    //retval = IoTI2cRead(PCA9555_I2C_IDX, PCA9555_READ, rec_byte, 1);
    retval = hi_i2c_read(PCA9555_I2C_IDX, PCA9555_READ, &i2cData_R);
    return retval;
}

uint32_t PCA9555I2CLEDReadByte(uint8_t *rec_byte)
{
    uint32_t retval;
    uint8_t cmd = 0x03;

    hi_i2c_data i2cData_W;
    i2cData_W.receive_buf = NULL;
    i2cData_W.receive_len = 0;
    i2cData_W.send_buf = &cmd;
    i2cData_W.send_len = 1;

    hi_i2c_data i2cData_R;
    i2cData_R.receive_buf = rec_byte;
    i2cData_R.receive_len = 1;
    i2cData_R.send_buf = NULL;
    i2cData_R.send_len = 0;

    //retval = IoTI2cWrite(PCA9555_I2C_IDX, PCA9555_WRITE, &cmd, 1);
    retval = hi_i2c_write(PCA9555_I2C_IDX, PCA9555_WRITE, &i2cData_W);
    if (retval != HI_ERR_SUCCESS) {
        return retval;
    }
    //retval = IoTI2cRead(PCA9555_I2C_IDX, PCA9555_READ, rec_byte, 1);
    retval = hi_i2c_read(PCA9555_I2C_IDX, PCA9555_READ, &i2cData_R);
    return retval;
}

/*
 * 向指定地址的PCA9555器件的指定寄存器写一字节数据
 * Write one byte of data to the specified register of the PCA9555 device with the specified address
 */
uint32_t PCA9555I2CWriteByte(uint8_t* buffer, uint32_t buffLen)
{
    hi_i2c_data i2cData;
    i2cData.receive_buf = NULL;
    i2cData.receive_len = 0;
    i2cData.send_buf = buffer;
    i2cData.send_len = buffLen;

    //uint32_t retval = IoTI2cWrite(PCA9555_I2C_IDX, PCA9555_WRITE, buffer, buffLen);
    uint32_t retval = hi_i2c_write(PCA9555_I2C_IDX, PCA9555_WRITE, &i2cData);
    if (retval != HI_ERR_SUCCESS) {
        printf("I2cWrite(0x%x) failed, 0x%x!\n", buffer[0], retval);
        return retval;
    }
    return HI_ERR_SUCCESS;
}

uint32_t SetPCA9555GpioValue(uint8_t addr, uint8_t buffer)
{
    uint8_t write[2] = {addr, buffer};
    PCA9555I2CWriteByte(write, DATA_LEN);
    return HI_ERR_SUCCESS;
}