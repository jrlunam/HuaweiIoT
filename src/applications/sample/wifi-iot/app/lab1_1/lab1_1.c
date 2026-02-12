//LED BLINK LAB
#include <stdio.h>
#include "ohos_init.h"
//Step 1: Add Header Files
#include <hi_io.h>// Sets the I/O function.
#include <hi_gpio.h>// Sets the GPIO direction.
#include <hi_time.h>// Sets the LED blinking latency.

#define DELAY_1S    1000*1000

static void Lab1_1(void)
{
    //Step 2: GPIO Pin Configuration
    // GPIO initialization of LED3
    hi_gpio_init();

    // GPIO Set the pin reuse relationship of GPIO9 to GPIO
    hi_io_set_func(HI_IO_NAME_GPIO_9, HI_IO_FUNC_GPIO_9_GPIO);
    // GPIO direction set to output
    hi_gpio_set_dir(HI_GPIO_IDX_9, HI_GPIO_DIR_OUT);

    while(1)
    {
        //Step 3: Add Service Code
        hi_gpio_set_ouput_val(HI_GPIO_IDX_9, HI_GPIO_VALUE1);
        hi_udelay(DELAY_1S);
        hi_gpio_set_ouput_val(HI_GPIO_IDX_9, HI_GPIO_VALUE0);
        hi_udelay(DELAY_1S);
    }
}

APP_FEATURE_INIT(Lab1_1);