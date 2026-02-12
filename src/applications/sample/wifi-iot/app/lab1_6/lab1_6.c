#include <stdio.h>
#include <unistd.h>
#include "ohos_init.h"
//Step 1: Add Header Files
#include "hi_time.h"
#include "hi_io.h"
#include "hi_gpio.h"
#include "pca9555.h"


#define DELAY_US 20
volatile int g_buttonState = 0;

//Key interrupt callback function
void OnFuncKeyPressed(char *arg)
{
    (void) arg;
    g_buttonState = 1;
}

void GetFunKeyState(void)
{
    uint8_t ext_io_state = 0;   //Current value of the key register
    uint8_t ext_io_state_d = 0; //Last value of the key register
    uint8_t status;             //Return value after the key status is read.
    uint8_t led_io_state = 0;   //Value obtained from the LED register
    uint8_t led_curr_state = 0; //Value to be updated to the LED register

    while(1)
    {
        //When a key interrupt is triggered
        if (g_buttonState == 1)
        {
            uint8_t diff;
            //The default value of the output register is 1. After a key is pressed, only the key position is 0.
            //Step 3: Obtaining values from LED registers and key registers
            status = PCA9555I2CReadByte(&ext_io_state);
            PCA9555I2CLEDReadByte(&led_io_state);


            if (status != HI_ERR_SUCCESS) 
            {
                printf("i2c error!\r\n");
                ext_io_state = 0;
                ext_io_state_d = 0;
                g_buttonState = 0;
                continue;
            }

            //Step 4: Calculate the difference between the key register before and after the interrupt.
            diff = ext_io_state ^ ext_io_state_d;

            if (diff == 0) 
            {
                printf("diff = 0! state:%0X, %0X\r\n", ext_io_state, ext_io_state_d);
            }
            //Step 5: Write code to control red LED using Key 3
            //When key 3 is pressed
            if ((diff & 0x04) && ((ext_io_state & 0x04) == 0)) 
            {
                //print the information that key 3 is pressed
                printf("Key 3 is pressed\r\n");
                //Turns off if the RED LED is on and vice versa
                if ((led_io_state & 0x20) == 0x20) {
                    led_curr_state = led_io_state ^ 0x20;
                    SetPCA9555GpioValue(PCA9555_PART1_OUTPUT, led_curr_state);
                }
                else {
                    led_curr_state = led_io_state | 0x20;
                    SetPCA9555GpioValue(PCA9555_PART1_OUTPUT, led_curr_state);
                }
            }
            //Step 6: Write code to control blue LED using Key 2
            //When Key 2 is pressed
            else if ((diff & 0x08) && ((ext_io_state & 0x08) == 0))
            {
                //print the information that key 2 is pressed
                printf("Key 2 is pressed\r\n");
                //Turns off if the BLUE LED is on and vice versa
                if ((led_io_state & 0x10) == 0x10) {
                    led_curr_state = led_io_state ^ 0x10;
                    SetPCA9555GpioValue(PCA9555_PART1_OUTPUT, led_curr_state);
                }
                else {
                    led_curr_state = led_io_state | 0x10;
                    SetPCA9555GpioValue(PCA9555_PART1_OUTPUT, led_curr_state);
                }
                
            }
            //Step 7: Write code to control green LED using Key 1
            //When Key 1 is pressed
            else if ((diff & 0x10) && ((ext_io_state & 0x10) == 0))
            {
                //print the information that key 1 is pressed
                printf("Key 1 is pressed\r\n");
                //Turns off if the GREEN LED is on and vice versa
                if ((led_io_state & 0x08) == 0x08) {
                    led_curr_state = led_io_state ^ 0x08;
                    SetPCA9555GpioValue(PCA9555_PART1_OUTPUT, led_curr_state);
                }
                else {
                    led_curr_state = led_io_state | 0x08;
                    SetPCA9555GpioValue(PCA9555_PART1_OUTPUT, led_curr_state);
                }
                
            }
            status = PCA9555I2CReadByte(&ext_io_state);
            ext_io_state_d = ext_io_state;
            g_buttonState = 0;
        }
        usleep(DELAY_US);
    }
}

void lab1_6(void)
{
    //Step 2: Complete the configuration according to the comments.
    //Initialize the PCA9555
    PCA9555Init();

    //Pin direction configuration of the tri-color lamp
    SetPCA9555GpioValue(PCA9555_PART1_IODIR, PCA9555_OUTPUT);

    //Key interrupt configuration
    hi_gpio_register_isr_function(HI_IO_NAME_GPIO_11, HI_INT_TYPE_EDGE, HI_GPIO_EDGE_FALL_LEVEL_LOW, OnFuncKeyPressed, NULL);
    // SetPCA9555GpioValue(PCA9555_PART1_OUTPUT, LED_OFF);
    /*
    Key Direction Configurations
    The three keys are S1:FUNC2_KEY; S2:FUNC1_KEY; S3:FUNC0_KEY.
    The corresponding chip ports are IO0_4, IO0_3, and IO0_2.
    When setting the direction, the input is 1 and the output is 0.
    Therefore, the address is 0001 1100=>0x1c.
    */
    SetPCA9555GpioValue(PCA9555_PART0_IODIR, 0x1C);

    //Obtains the real-time key status.
    GetFunKeyState();
}

APP_FEATURE_INIT(lab1_6);