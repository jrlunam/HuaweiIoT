//LED PWM
#include <stdio.h>
#include "ohos_init.h"
//Step 1: Add Header Files
#include "hi_io.h"
#include "hi_gpio.h"
#include "hi_time.h"
#include "hi_pwm.h"


#define DELAY_100MS (100*1000)

void pwm_ctrl(void)
{
    //Step 4: Add Service Code
    for (int i = 1; i <= 8001; i += 10) {
        hi_pwm_start(HI_PWM_PORT_PWM0, i, 16000);
        hi_udelay(1500);
    }
    for (int i = 1; i <= 8001; i -= 10) {
        hi_pwm_start(HI_PWM_PORT_PWM0, i, 16000);
        hi_udelay(1500);
    }
}

void lab1_4(void)
{
    //Step 2: GPIO Pin Configuration
    hi_io_set_func(HI_IO_NAME_GPIO_9, HI_IO_FUNC_GPIO_9_PWM0_OUT);
    hi_gpio_set_dir(HI_GPIO_IDX_9, HI_GPIO_DIR_OUT);    

    //Step 3:PWM Initialization and Clock Configuration
    hi_pwm_init(HI_PWM_PORT_PWM0);
    hi_pwm_set_clock(PWM_CLK_160M);


    while(1)
    {
        pwm_ctrl();
    }
}

APP_FEATURE_INIT(lab1_4);