//BUTTON INT
#include <stdio.h>
#include <unistd.h>
#include "hi_timer.h"
#include "ohos_init.h"
#include "hi_errno.h"
//Step 1: Add Header Files
#include "hi_io.h"
#include "hi_gpio.h"
#include "pca9555.h"


#define DELAY_US    20
static volatile int g_buttonState = 0;

//Interrupt callback function
void OnFuncKeyPressed(char *arg)
{
    (void) arg;
    g_buttonState = 1;
}

//Key interrupt initialization
void FuncKeyInit(void)
{
    //Step 2: GPIO interrupt function configuration
    //Enable the interrupt function of GPIO11.
    hi_gpio_register_isr_function(HI_IO_NAME_GPIO_11, HI_INT_TYPE_EDGE, HI_GPIO_EDGE_FALL_LEVEL_LOW, OnFuncKeyPressed, NULL);
    //Step 3: Key pin direction configuration                                
    //S3:IO0_2,S4:IO0_3,S5:IO0_4 0001 1100 => 0x1c Set the IO0_2, IO0_3, and IO_4 directions to input. 1 indicates input, and 0-bit output.
    SetPCA9555GpioValue(PCA9555_PART0_IODIR, 0x1c);
}

void GetFunKeyState(void)
{
    uint8_t ext_io_state = 0;//Register value when the current interrupt occurs
    uint8_t ext_io_state_d = 0;//Register value when the last interrupt occurred
    uint8_t status;

    while (1) {
        if (g_buttonState == 1){
            uint8_t diff;
            //Reads different hardware addresses when keys are pressed and lifted
            status = PCA9555I2CReadByte(&ext_io_state);
            if (status != HI_ERR_SUCCESS) {
                printf("i2c error!\r\n");
                ext_io_state = 0;
                ext_io_state_d = 0;
                g_buttonState = 0;
                continue;
            }
            //Determine the key position based on the difference between the key press and the key lift.
            diff = ext_io_state ^ ext_io_state_d;
            //Step 4: Complete the code according to the prompts in the comments.
            //When the difference is zero, it indicates that there is an error and the error content is printed.
            if (diff==0) {
                printf("diff = 0! state:%0X, %0X\r\n", ext_io_state, ext_io_state_d);
            }

            //When the difference is 04, it indicates that key S3 is pressed and the content is printed.
            if ((diff & 0x04) && ((ext_io_state & 0x04) == 0)) {
                printf("Tecla S3 esta presionada\r\n");
            }

            //When the difference is 08, it indicates that key S2 is pressed and the content is printed.
            else if ((diff & 0x08) && ((ext_io_state & 0x08) == 0)) {
                printf("Tecla S2 esta presionada\r\n");
            }
            

            //When the difference is 10, it indicates that key S1 is pressed and the content is printed.
            else if ((diff & 0x10) && ((ext_io_state & 0x10) == 0)) {
                printf("Tecla S1 esta presionada\r\n");
            }
            

            status = PCA9555I2CReadByte(&ext_io_state);
            ext_io_state_d = ext_io_state;
            g_buttonState = 0;
        }
        usleep(DELAY_US);
    }
}

void ButtonControl(void)
{
    /*Initializing the I/O expansion chip*/
    PCA9555Init();
    //Step 5: Completing the code according to the comments
    /*Key interrupt initialization*/
    FuncKeyInit();
    /*Obtains the real-time key status*/
    GetFunKeyState();
}

APP_FEATURE_INIT(ButtonControl);