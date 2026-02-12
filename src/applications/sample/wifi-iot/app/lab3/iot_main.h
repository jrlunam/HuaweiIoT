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

#ifndef IOT_MAIN_H
#define IOT_MAIN_H

//Step 14: Modify the platform connection information
/* Please modify the device id and pwd for your own */
//#define CN_IOT_SERVER      "7bba35636c.st1.iotda-device.la-north-2.myhuaweicloud.com:1883" // La URL y la IP con la misma dirección
#define CN_IOT_SERVER      "101.44.24.205:1883" // La URL y la IP con la misma dirección
#define CONFIG_DEVICE_ID   "694885c79313342760c44584_Hi3861_Node1"
//#define CONFIG_DEVICE_ID   "694885c79313342760c44584_Hi3861_Node1_0_0_2026020909"
#define CONFIG_USER_ID   "694885c79313342760c44584_Hi3861_Node1"
#define CONFIG_DEVICE_PWD  "c0fc9c7b7de9a1ebae912cc4969454954aa900a8f9b1c6b1d0a78a1716894168"
//#define CONFIG_DEVICE_PWD  "4fdb03867a69ebdb2302981f81f3e2f57642a510f47de060432"

#define CN_COMMAND_INDEX  "commands/request_id="

#define CONFIG_COMMAND_TIMEOUT    10000L
#define CN_KEEPALIVE_TIME    50
#define CN_CLEANSESSION    1
#define CN_HMAC_PWD_LEN   65 // SHA256 IS 32 BYTES AND END APPEND'\0'
#define CN_EVENT_TIME    "2026020909"
#define CN_CLIENTID_FMT    "%s_0_0_%s" // This is the cient ID format, deviceID_0_0_TIME
#define CN_QUEUE_WAITTIMEOUT    1000
#define CN_QUEUE_MSGNUM    16
#define CN_QUEUE_MSGSIZE    (sizeof(hi_pvoid))

#define CN_TASK_PRIOR    28
#define CN_TASK_STACKSIZE    0X2000
#define CN_TASK_NAME    "IoTMain"

typedef void  (*FnMsgCallBack)(int qos, char *topic, char *payload);

/*
 * This is the iot main function. Please call this function first
*/
void IoTMain(void);


/**
 * Use this function to set the message call back function, when some messages comes,
 * the callback will be called, if you don't care about the message, set it to NULL
 */
int IoTSetMsgCallback(FnMsgCallBack msgCallback);

/*
 * When you want to send some messages to the iot server(including the response message),
 * please call this api
 * @param qos: the mqtt qos,:0,1,2
 * @param topic: the iot mqtt topic
 * @param payload: the mqtt payload
 * @return 0 success while others failed
 * @instruction: if success means we write the message to the queue susccess,
 * not means communicate with the server success
 */
int IotSendMsg(int qos, char *topic, char *payload);

#endif /* IOT_MAIN_H_ */