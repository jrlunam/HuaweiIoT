/*
 * Copyright (c) 2022 HiSilicon (Shanghai) Technologies CO., LIMITED.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "wifi_device.h"

#include "lwip/netifapi.h"
#include "lwip/api_shell.h"

#include "lwip/ip_addr.h"
#include "lwip/ip4_addr.h"



//#include "lwip/sntp.h"

// Función para inicializar la hora
/*void SincronizarHora(void) {
    printf("Iniciando sincronización SNTP...\r\n");
    sntp_setoperatingmode(SNTP_OPMODE_POLL);
    sntp_setservername(0, "pool.ntp.org"); // Servidor de hora
    sntp_init(NULL);
    
    // Esperamos unos segundos para que se realice la sincronización por red
    for (int i = 0; i < 5; i++) {
        osDelay(100); // Espera total de 5 segundos aprox.
        printf("Sincronizando... %d/5\r\n", i + 1);
    }
}*/

//#include "lwip/netif.h"
//#include "lwip/tcpip.h"

/*#include <time.h>
#include <sys/time.h>

void ForzarHoraActual(void) {
    // Definimos una fecha fija: 9 de febrero de 2026, 21:00:00
    // Esto es suficiente para que la nube de Huawei acepte el token
    struct tm sys_time = {0};
    sys_time.tm_year = 2026 - 1900; // El SDK usa años desde 1900
    sys_time.tm_mon = 1;            // Febrero es 1 (Enero es 0)
    sys_time.tm_mday = 9;
    sys_time.tm_hour = 21;
    sys_time.tm_min = 0;
    sys_time.tm_sec = 0;

    time_t t = mktime(&sys_time);
    if (t != (time_t)-1) {
        struct timeval tv = {0};
        tv.tv_sec = t;
        tv.tv_usec = 0;
        settimeofday(&tv, NULL);
        printf(">>> HORA DEL SISTEMA ACTUALIZADA MANUALMENTE A 2026 <<<\r\n");
    } else {
        printf(">>> ERROR AL CALCULAR EL TIEMPO <<<\r\n");
    }
}*/

/*#include "hi_types.h"
#include "hi_time.h"

// No incluyas time.h si te dio problemas, usa los tipos nativos

void ForzarHoraNativa(void) {
    // 9 de Febrero de 2026 en segundos Unix es aprox: 1770622800
    // Lo pasamos a milisegundos porque la API suele pedir ms
    hi_u64 fake_time_ms = 1770644700ULL * 1000; 
    
    // Intentamos llamar a la función del sistema de HiSilicon
    hi_u32 ret = hi_set_real_time(fake_time_ms);
    
    if (ret == 0) {
        printf(">>> Reloj Hi3861 actualizado a 2026 con exito <<<\r\n");
    } else {
        printf(">>> Error al actualizar reloj nativo: %d <<<\r\n", ret);
    }
}*/

/*#define IP4_ADDR(ipaddr, a,b,c,d) \
    (ipaddr)->addr = PP_HTONL(LWIP_MAKEU32(a,b,c,d))*/

static void PrintLinkedInfo(WifiLinkedInfo* info)
{
    if (!info) return;

    static char macAddress[32] = {0};
    unsigned char* mac = info->bssid;
    int ret = snprintf(macAddress, sizeof(macAddress), "%02X:%02X:%02X:%02X:%02X:%02X",
        mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]); /* mac address 0,1,2,3,4,5 */
    if (ret != 17) {  /* mac len 17 */
        printf("ret failed = %d\r\n", ret);
    }
    printf("bssid: %s, rssi: %d, connState: %d, reason: %d, ssid: %s\r\n",
        macAddress, info->rssi, info->connState, info->disconnectedReason, info->ssid);
}

static volatile int g_connected = 0;

static void OnWifiConnectionChanged(int state, WifiLinkedInfo* info)
{
    if (!info) return;

    printf("%s %d, state = %d, info = \r\n", __FUNCTION__, __LINE__, state);
    PrintLinkedInfo(info);

    if (state == WIFI_STATE_AVALIABLE) {
        g_connected = 1;
    } else {
        g_connected = 0;
    }
}

static void OnWifiScanStateChanged(int state, int size)
{
    printf("%s %d, state = %X, size = %d\r\n", __FUNCTION__, __LINE__, state, size);
}

static WifiEvent g_defaultWifiEventListener = {
    .OnWifiConnectionChanged = OnWifiConnectionChanged,
    .OnWifiScanStateChanged = OnWifiScanStateChanged
};

static struct netif* g_iface = NULL;

void debug_netif_state(struct netif *netif) {

    printf("\n=== Network Interface Debug ===\n");
    printf("Netif pointer: %p\n", netif);
    printf("Netif name: %c%c\n\n", netif->name[0], netif->name[1]);
    //printf("Netif num: %s\n", netif->num);
    printf("Netif is up: %s\n", netif_is_up(netif) ? "YES" : "NO");
    printf("Netif is link up: %s\n", netif_is_link_up(netif) ? "YES" : "NO");
    printf("Netif is valid: %s\n", netif_is_valid(netif) ? "YES" : "NO");
    /*printf("Netif is ready: %s\n", netif_is_ready(netif) ? "YES" : "NO");*/
    printf("DHCP status: %d\n", netif->state);
    printf("Current IP: %s\n", ip4addr_ntoa(&netif->ip_addr));
    printf("Current Gateway: %s\n", ip4addr_ntoa(&netif->gw));
    printf("Current Netmask: %s\n", ip4addr_ntoa(&netif->netmask));
    printf("===============================\n");

}

int ConnectToHotspot(WifiDeviceConfig* apConfig)
{
    WifiErrorCode errCode;
    int netId = -1;

    errCode = RegisterWifiEvent(&g_defaultWifiEventListener);
    printf("RegisterWifiEvent: %d\r\n", errCode);

    errCode = EnableWifi();
    printf("EnableWifi: %d\r\n", errCode);

    errCode = AddDeviceConfig(apConfig, &netId);
    printf("AddDeviceConfig: %d\r\n", errCode);

    g_connected = 0;
    errCode = ConnectTo(netId);
    printf("ConnectTo(%d): %d\r\n", netId, errCode);

    while (!g_connected) {
        osDelay(10); // wait 10=100ms  until connect to AP
    }
    printf("g_connected: %d\r\n", g_connected);

    g_iface = netifapi_netif_find("wlan0");
    printf("g_iface: %d\r\n", g_iface);
   
    /*printf("Interfaz antes de arrancar:\r\n");
    debug_netif_state(g_iface);*/

    if (g_iface) {

        // 1. FORZAR LA INTERFAZ A "UP"
        netifapi_netif_set_up(g_iface);
        
        // 2. INICIAR DHCP
        err_t ret = netifapi_dhcp_start(g_iface);
        printf("netifapi_dhcp_start: %d\r\n", ret);

        // 3. ESPERA REALISTA (Mínimo 5-10 segundos o bucle de chequeo)
        printf("Esperando IP...\r\n");
        for (int i = 0; i < 10; i++) {
            osDelay(300); // 3 segundos cada iteración
            if (ip4_addr_isany_val(*netif_ip4_addr(g_iface)) == 0) {
                printf("IP Obtenida con éxito!\r\n");
                //SincronizarHora();
                //ForzarHoraNativa();
                break;
            }
            printf("Aún sin IP, reintentando... (%d/10)\r\n", i+1);
        }

        ret = netifapi_netif_common(g_iface, dhcp_clients_info_show, NULL);
    }
    
    return netId;
}

void DisconnectWithHotspot(int netId)
{
    if (g_iface) {
        err_t ret = netifapi_dhcp_stop(g_iface);
        printf("netifapi_dhcp_stop: %d\r\n", ret);
    }

    WifiErrorCode errCode = Disconnect(); // disconnect with your AP
    printf("Disconnect: %d\r\n", errCode);

    errCode = UnRegisterWifiEvent(&g_defaultWifiEventListener);
    printf("UnRegisterWifiEvent: %d\r\n", errCode);

    RemoveDevice(netId); // remove AP config
    printf("RemoveDevice: %d\r\n", errCode);

    errCode = DisableWifi();
    printf("DisableWifi: %d\r\n", errCode);
}
