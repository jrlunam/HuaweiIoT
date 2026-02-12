#include <stdio.h>
#include <stdlib.h>

#include "ohos_init.h"
#include "hi_task.h"
#include "hi_watchdog.h"
#include "cmsis_os2.h"
//Step 1: Add Hearder Files
#include "hi_gpio.h"
#include "hi_time.h"
#include "hi_io.h"

//Step 7: Add Header Files
#include "wifi_connecter.h"
#include "cjson_init.h"
#include "cJSON.h"
#include "iot_main.h"
#include "iot_profile.h"

#define DELAY_US10    10
#define DELAY_1S      1000*1000

//WIFI Connect
void WifiConnect(void)
{
     hi_udelay(100*1000);
     WifiDeviceConfig apConfig = { 0 };
     //Step 8: Set Wi-Fi ssid & password
     strcpy(apConfig.ssid, "MIWIFI_hzR3_24"); // Set Wi-Fi ssid
     strcpy(apConfig.preSharedKey, "fPkNhEH6"); // Set Wi-Fi password
     apConfig.securityType = WIFI_SEC_TYPE_PSK;
     //apConfig.securityType = 2;

     int netId = ConnectToHotspot(&apConfig);
}

hi_u8  *float_to_string(hi_double d, hi_u8 *str)
{
	hi_u8 str1[40] = {0};
	hi_s32 j = 0;
    hi_s32 k = 0;
    hi_s32 i = 0;

    if (str == NULL) {
        return;
    }

	i = (hi_s32)d;//Integer part of a floating point number
	while (i > 0) {
		str1[j++] = i % 10 + '0';
		i = i / 10;
	}

	for (k = 0;k < j;k++) {
		str[k] = str1[j-1-k];//The extracted integer part is stored in another array in positive order.
	}
	str[j++] = '.';
 
	d = d - (hi_s32)d;//Decimal part extraction
	for (i = 0;i <1;i++) {
		d = d*10;
		str[j++] = (hi_s32)d + '0';
		d = d - (hi_s32)d;
	}

	str[++j] = '\0';
	return str;
}

//Hardware Initialization
void HWInit(void)
{
    //Step 2: Ultrasonic Module Configuration
    /*
     * Set ultrasonic echo as input mode
     * Set GPIO8 function (set as GPIO function)
     */
    hi_io_set_func(HI_IO_NAME_GPIO_8, HI_IO_FUNC_GPIO_8_GPIO);
    //Set GPIO8 as the input direction
    hi_gpio_set_dir(HI_GPIO_IDX_8, HI_GPIO_DIR_IN);
    /*
     * Set GPIO7 function (set as GPIO function)
     */
    hi_io_set_func(HI_IO_NAME_GPIO_7, HI_IO_FUNC_GPIO_7_GPIO);
    /*
     * Set GPIO7 as the output direction
     */
    hi_gpio_set_dir(HI_GPIO_IDX_7, HI_GPIO_DIR_OUT);

    //Step 15: LED Configuration
    //GPIO Set the pin reuse relationship of GPIO9 to GPIO
    
    //GPIO direction set to output
    
}

//Data Obtaining
float GetDistance(void)
{
    static unsigned long start_time = 0, time = 0;
    float distance = 0.0;
    hi_gpio_value value = HI_GPIO_VALUE0;
    unsigned int flag = 0;

    //Step 3: Controls the TRIG port to send pulse
    //Send a high level pulse of at least 10us to the trig to trigger the range measurement of the sensor
    hi_gpio_set_ouput_val(HI_GPIO_IDX_7, HI_GPIO_VALUE1);
    hi_udelay(DELAY_US10);
    hi_gpio_set_ouput_val(HI_GPIO_IDX_7, HI_GPIO_VALUE0);


    /*Calculate the distance from the obstacle*/
    while (1) {
        /*Get the input level status of GPIO8*/
        hi_gpio_get_input_val(HI_GPIO_IDX_8, &value);
        //Step 4: Calculate the high level duration of the echo port
        /*Judge whether the input level of GPIO8 is high and the flag is 0*/
        if (value == HI_GPIO_VALUE1 && flag == 0) {
            /*get SysTime*/
            start_time = hi_get_us();
            flag = 1;
        }
        /*Judge whether the input level of GPIO8 is low and the flag is 1*/
        if (value == HI_GPIO_VALUE0 && flag == 1) {
            /*Get high level duration*/
            time = hi_get_us() - start_time;
            break;
        }
    }
    //Step 5: Calculate distance based on time
    /* Calculate the distance from the obstacle */
    /* (340 m/s is converted to 0.034 cm/microsecond 2 represents going and coming, twice the distance) */
    distance = time * 0.034 / 2;

    //Step 6: Print the distance measurement result to the serial port
    printf("distance is %0.2f cm\r\n", distance);

    return distance;
}

//Data Publish
void IoTPublish(void)
{
    IoTProfileService service;
    IoTProfileKV property;
    hi_u8 distance_buff[6] = {0};
    hi_float distance;

    //Step 9: Obtain distance data and transfer it to string
    distance = GetDistance();
    float_to_string(distance, distance_buff);

    
    memset_s(&property, sizeof(property), 0, sizeof(property));
    //Step 10: Complete each parameters of property
    property.type = EN_IOT_DATATYPE_STRING;
    property.key = "distance";    
    property.value = (char *)distance_buff;
    property.nxt = NULL;


    memset_s(&service, sizeof(service), 0, sizeof(service));
    service.serviceID = "SmartVehicle";
    service.serviceProperty = &property;
    service.eventTime = NULL;
    service.nxt = NULL;

    //Step 11: Send the assembled JSON data
    IoTProfilePropertyReport(CONFIG_DEVICE_ID, &service);
}

//Command responsing
// static void DemoMsgRcvCallBack(int qos, char *topic, char *payload)
// {
//     const char *requesID;
//     char *tmp;
//     hi_gpio_value status;
//     IoTCmdResp resp;
//     IoTProfileKV doorStatus;
//     if (payload != NULL)
//     {
//         printf("RCVMSG:QOS:%d TOPIC:%s PAYLOAD:%s\r\n", qos, topic, payload);
//         cJSON* cjson = cJSON_Parse(payload);
//         cJSON *paras = cJSON_GetObjectItem(cjson, "paras");
//         char *value = cJSON_GetObjectItem(paras, "door")->valuestring;
//         printf("Params Value:%s\r\n", value);

//         //Step 16: Complete Command Response Control Service Code
        

//         //command response
//         tmp = strstr(topic, CN_COMMAND_INDEX);
//         hi_gpio_get_output_val(HI_GPIO_IDX_9, &status);
//         if (tmp !=NULL)
//         {
//             if ((status == HI_GPIO_VALUE1) && (strcmp(value, "ON") == 0))
//             {
//                 doorStatus.iValue = 1;
//                 resp.retCode = 0;
//             }
//             else if ((status == HI_GPIO_VALUE0) && (strcmp(value, "OFF") == 0))
//             {
//                 doorStatus.iValue = 0;
//                 resp.retCode = 0;
//             }
//             doorStatus.type = EN_IOT_DATATYPE_INT;
//             doorStatus.key = "doorStatus";
//             doorStatus.nxt = NULL;

//             requesID = tmp + strlen(CN_COMMAND_INDEX);
//             resp.requestID = requesID;
//             resp.respName = "SMART_VEHICLE_DOOR";
//             resp.paras = &doorStatus;
//             IoTProfileCmdResp(CONFIG_DEVICE_ID, &resp);
//         }
//     }
// }

void Lab3(void)
{
    hi_watchdog_disable();
    HWInit();
    //Step 12: Uncomment the functions below
    WifiConnect();
    CJsonInit();
    IoTMain();
    //Step 17: Uncomment the Command response function
    // IoTSetMsgCallback(DemoMsgRcvCallBack);
    while (1) {
        //Step 13: Annotate GetDistance function and uncomment the IoTPublish function
        IoTPublish();
        //GetDistance();
        hi_sleep(1000);
    }
}

SYS_RUN(Lab3);