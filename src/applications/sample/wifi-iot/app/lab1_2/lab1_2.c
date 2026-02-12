//TRICOLOR LED CONTROL
#include <stdio.h>
#include <unistd.h>
#include "ohos_init.h"
//Step 1: Add Header Files
#include "hi_time.h"
#include "pca9555.h"


static void Lab1_2(void)
{
    //Step 2: Initialization of the I2C function and tri-color LED pin
    PCA9555Init();

    //Step 3: PCA9555 IO direction configuration
    SetPCA9555GpioValue(PCA9555_PART1_IODIR, PCA9555_OUTPUT);

    /*
     * Control the left tricolor running lights, green, blue, red and white: light up once every second
     * Green light: IO1_ 3 ==> 0000 1000 ==> 0x08
     * Blue light: IO1_4 ==> 0001 0000 ==> 0x10
     * Red light: IO1_5 ==>  0010 0000 ==> 0x20
     * White light: all three lights are on==>0011 1000==>0x38
     */
    while (1) 
    {
        //Step 4: Add Service Code
        /*
         * Set green light: IO1_ 3 Output high level to turn on the left green light
         */
        SetPCA9555GpioValue(PCA9555_PART1_OUTPUT, GREEN_LED);
        printf("¡Verde!\r\n");
        /*
         * Delay function milliseconds (set high level duration)
         */
        hi_udelay(DELAY_1S);
        /*
         * Set blue light: IO1_ 4 Output high to turn on the left car blue light
         */
        SetPCA9555GpioValue(PCA9555_PART1_OUTPUT, BLUE_LED);
        printf("¡Azul!\r\n");
        /*
         * Delay function milliseconds (set high level duration)
         */
        hi_udelay(DELAY_1S);
        /*
         * Set red light: IO1_ 3 Output high level to turn on the left vehicle red light
         */
        SetPCA9555GpioValue(PCA9555_PART1_OUTPUT, RED_LED);
        printf("¡Rojo!\r\n");
        /*
         * Delay function milliseconds (set high level duration)
         */
        hi_udelay(DELAY_1S);
        /*
         * Set IO1_ 3 IO1_ 4 IO1_ 5 output high level, left vehicle white light
         */
        SetPCA9555GpioValue(PCA9555_PART1_OUTPUT, WHITE_LED);
        printf("¡Blanco!\r\n");
        /*
         * Delay function milliseconds (set high level duration)
         */
        hi_udelay(DELAY_1S);
    }
}

APP_FEATURE_INIT(Lab1_2);