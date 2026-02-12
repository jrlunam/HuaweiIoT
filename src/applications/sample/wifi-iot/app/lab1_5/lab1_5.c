#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <stdint.h>
#include "ohos_init.h"
#include "hi_errno.h"
//Step 1: Add Header Files
#include "hi_io.h"
#include "hi_gpio.h"
#include "hi_uart.h"



#define UART_BUFF_SIZE 100
#define U_SLEEP_TIME   1000000

void Uart1GpioInit(void)
{
    //Step 2: GPIO Pin Configuration
    //GPIO initialization
    hi_gpio_init();

    //Set the pin reuse relationship of GPIO0 to UART1_ TX
    hi_io_set_func(HI_IO_NAME_GPIO_0, HI_IO_FUNC_GPIO_0_UART1_TXD);

    //Set the pin reuse relationship of GPIO1 to UART1_ RX
    hi_io_set_func(HI_IO_NAME_GPIO_1, HI_IO_FUNC_GPIO_1_UART1_RXD);

}

void Uart1Config(void)
{
    uint32_t ret;
    //Step 3: UART Configuration
    /* Initialize UART configuration, baud rate is 9600, data bit is 8, stop bit is 1, parity is NONE */
    hi_uart_attribute uart_attr = {
        .baud_rate = 9600,
        .data_bits = 8,
        .stop_bits = 1,
        .parity = 0,
    };

    ret = hi_uart_init(HI_UART_IDX_1, &uart_attr, NULL);
    if (ret != HI_ERR_SUCCESS) {
        printf("Init Uart1 Falied Error No: %d\n", ret);
        return;
    }
    else
    {
        printf("Init Uart1 successfully!\n");
    } 
}

static void UartTask(void)
{
    const char *data = "Hello OpenHarmony!!!\n";
    uint32_t count = 0;
    uint32_t len = 0;
    unsigned char uartReadBuff[UART_BUFF_SIZE] = {0};

    //Step 4: Add functions based on comments 
    //Initialization of UART1
    Uart1GpioInit();

    //Configurations of UART1 parameters
    Uart1Config();

    while (1) {
        //Step 5: Add Service Code
        //Send data through UART1
        hi_uart_write(HI_UART_IDX_1, (unsigned char*)data, strlen(data));
        //Receive data through UART1
        len = hi_uart_read(HI_UART_IDX_1, uartReadBuff, UART_BUFF_SIZE);
        if (len > 0) {
            //Print the received data
            printf("Uart Read Data is: [ %d ] %s \r\n", count, uartReadBuff);
        }
        usleep(U_SLEEP_TIME);
        count++;
    }
}

APP_FEATURE_INIT(UartTask);
