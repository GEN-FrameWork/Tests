/**-------------------------------------------------------------------------------------------------------------------
*
* @file       DevTests_Devices_ESP32Platform.h
*
* @class      DEVTESTS_DEVICES_ESP32PLATFORM
* @brief      Developed tests devices ESP32 platform functions
* @ingroup    TESTS
*
* @copyright  EndoraSoft. All rights reserved.
*
* @cond
* Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated
* documentation files(the "Software"), to deal in the Software without restriction, including without limitation
* the rights to use, copy, modify, merge, publish, distribute, sublicense, and/ or sell copies of the Software,
* and to permit persons to whom the Software is furnished to do so, subject to the following conditions:
*
* The above copyright notice and this permission notice shall be included in all copies or substantial portions of
* the Software.
*
* THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO
* THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.IN NO EVENT SHALL THE
* AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,
* TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
* SOFTWARE.
* @endcond
*
* --------------------------------------------------------------------------------------------------------------------*/
#pragma once

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "XBase.h"


/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

// Test pins that the BSP leaves free.
#if defined(HW_ESP32_BOARD_S3_DEVKITC)
#define DEVTESTS_DEVICES_ESP32_PIN_BUTTON           38
#define DEVTESTS_DEVICES_ESP32_PIN_INTERRUPT        39
#define DEVTESTS_DEVICES_ESP32_PIN_CCS811_WAKEUP    7
#define DEVTESTS_DEVICES_ESP32_PIN_NEOPIXEL         48
#else
#define DEVTESTS_DEVICES_ESP32_PIN_BUTTON           34
#define DEVTESTS_DEVICES_ESP32_PIN_INTERRUPT        35
#define DEVTESTS_DEVICES_ESP32_PIN_CCS811_WAKEUP    4
// GPIO4 is the only free output, so it is shared with the CCS811 wakeup entry.
#define DEVTESTS_DEVICES_ESP32_PIN_NEOPIXEL         4
#endif

#define DEVTESTS_DEVICES_ESP32_WIFI_SSID            _L("GEN-DevTests")
#define DEVTESTS_DEVICES_ESP32_WIFI_PASSWORD        _L("gen-devtests")
#define DEVTESTS_DEVICES_ESP32_LOOPBACK             _L("127.0.0.1")
#define DEVTESTS_DEVICES_ESP32_TCPPORT              5000
#define DEVTESTS_DEVICES_ESP32_TCPSERVERPORT        5001
#define DEVTESTS_DEVICES_ESP32_UDPPORT              6000
#define DEVTESTS_DEVICES_ESP32_TIMEOUT              5       // seconds
#define DEVTESTS_DEVICES_ESP32_SEARCHTIMEOUT        20000   // milliseconds
#define DEVTESTS_DEVICES_ESP32_I2CADDRESS           0x50
#define DEVTESTS_DEVICES_ESP32_EEPROMOFFSET         4088
#define DEVTESTS_DEVICES_ESP32_TESTDIR              _L("/GENTEST")
#define DEVTESTS_DEVICES_ESP32_TESTFILE             _L("/GENTEST/TEST.BIN")


/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class DEVTESTS_DEVICES;


/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/

int       ESP32_Platform_Ini                  (void);
void      ESP32_Platform_Heap_Usage           (void);

bool      ESP32_Test_Core                     (DEVTESTS_DEVICES* tests);
bool      ESP32_Test_DateTime                 (DEVTESTS_DEVICES* tests);
bool      ESP32_Test_Rand                     (DEVTESTS_DEVICES* tests);
bool      ESP32_Test_FATSD                    (DEVTESTS_DEVICES* tests);
bool      ESP32_Test_Storage                  (DEVTESTS_DEVICES* tests);
bool      ESP32_Test_Buses                    (DEVTESTS_DEVICES* tests);
bool      ESP32_Test_NeoPixel                 (DEVTESTS_DEVICES* tests);
bool      ESP32_Test_Network                  (DEVTESTS_DEVICES* tests);
bool      ESP32_Test_Bluetooth                (DEVTESTS_DEVICES* tests);
