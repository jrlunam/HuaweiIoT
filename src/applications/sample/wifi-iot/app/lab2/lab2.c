#include <stdio.h>
#include <string.h>
#include "ohos_init.h"
#include "hi_time.h"
//Step 1: Add header file
#include "wifi_connecter.h"

static void Lab2(void)
{
    hi_udelay(100*1000);
    // setup your AP params
    WifiDeviceConfig apConfig = { 0 };
    //Step 2: Fill the Wi-Fi ssid and password
    strcpy(apConfig.ssid, "MIWIFI_hzR3"); // Set Wi-Fi ssid
    strcpy(apConfig.preSharedKey, "fPkNhEH6"); // Set Wi-Fi password
    apConfig.securityType = WIFI_SEC_TYPE_PSK;

    int netId = ConnectToHotspot(&apConfig);
}

SYS_RUN(Lab2);