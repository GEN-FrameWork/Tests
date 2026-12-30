/**-------------------------------------------------------------------------------------------------------------------
*
* @file       DevTests_Devices_ESP32Platform.cpp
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
/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Defines.h"


/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DevTests_Devices_ESP32Platform.h"

#include <string.h>

#include "GEN_ESP32_Board.h"
#include "XESP32_FATSD_SPI.h"

#include "XFactory.h"
#include "XTimer.h"
#include "XSleep.h"
#include "XTrace.h"
#include "XSystem.h"
#include "XDateTime.h"
#include "XRand.h"
#include "XBuffer.h"
#include "XThreadCollected.h"
#include "XFile.h"
#include "XDir.h"
#include "XEEPROMMemoryManager.h"

#ifdef ESP32_SNTP_ACTIVE
#include "XESP32DateTime.h"
#endif

#include "DIOFactory.h"
#include "DIOGPIO.h"
#include "DIOStream.h"
#include "DIOStreamEnumDevices.h"
#include "DIOStreamUARTConfig.h"
#include "DIOStreamI2CConfig.h"
#include "DIOStreamSPIConfig.h"
#include "DIOStreamSPI.h"

#ifdef DIO_STREAMUSB_ACTIVE
#include "DIOStreamUSBConfig.h"
#endif

#ifdef DIO_LEDNEOPIXELWS2812B_ACTIVE
#include "DIOLedNeoPixelWS2812B.h"
#endif

#ifdef DIO_WIFIMANAGERMODE_ACTIVE
#include "DIOWifiManagerMode.h"
#endif

#if defined(DIO_STREAMTCPIP_ACTIVE) || defined(DIO_STREAMUDP_ACTIVE) || defined(DIO_STREAMTWIFI_ACTIVE)
#include "DIOIP.h"
#include "DIOURL.h"
#include "DIOStreamDeviceIP.h"
#include "DIOStreamIPLocalEnumDevices.h"
#endif

#ifdef DIO_STREAMTCPIP_ACTIVE
#include "DIOStreamTCPIP.h"
#include "DIOStreamTCPIPConfig.h"
#include "DIOStreamTCPIPServer.h"
#endif

#ifdef DIO_STREAMTLS_ACTIVE
#include "DIOStreamTLSConfig.h"
#endif

#ifdef DIO_STREAMUDP_ACTIVE
#include "DIOStreamUDP.h"
#include "DIOStreamUDPConfig.h"
#endif

#ifdef DIO_STREAMICMP_ACTIVE
#include "DIOStreamICMP.h"
#include "DIOStreamICMPConfig.h"
#endif

#ifdef DIO_PING_ACTIVE
#include "DIOPing.h"
#endif

#if defined(DIO_STREAMBLUETOOTH_ACTIVE) || defined(DIO_STREAMBLUETOOTHLE_ACTIVE)
#include "DIOMAC.h"
#endif

#ifdef DIO_STREAMBLUETOOTH_ACTIVE
#include "DIOStreamBluetoothConfig.h"
#endif

#ifdef DIO_STREAMBLUETOOTHLE_ACTIVE
#include "DIOStreamBluetoothLEConfig.h"
#endif

#include "DevTests_Devices.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         static bool ESP32_Test_Result(XCHAR* name, bool status)
* @brief      Trace the result of one ESP32 check.
* @ingroup    TESTS
* 
* @param[in]  name : name value.
* @param[in]  status : status value.
* 
* @return     static : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
static bool ESP32_Test_Result(XCHAR* name, bool status)
{
  XTRACE_PRINTCOLOR((status?XTRACE_COLOR_BLUE:XTRACE_COLOR_RED), _L("[ESP32] %s: %s"), name, (status?_L("Ok."):_L("Error!")));

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         static void ESP32_Test_Thread(void* param)
* @brief      Count the runs of a cooperative thread.
* @ingroup    TESTS
* 
* @param[in]  param : param value.
* 
* @return     static : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
static void ESP32_Test_Thread(void* param)
{
  (*(int*)param)++;
}


#if defined(DIO_STREAMTWIFI_ACTIVE) || defined(DIO_STREAMBLUETOOTH_ACTIVE) || defined(DIO_STREAMBLUETOOTHLE_ACTIVE)

/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         static int ESP32_Test_EnumDevices(DIOSTREAMENUMTYPE type)
* @brief      Run a device search and return the number of devices found.
* @ingroup    TESTS
* 
* @param[in]  type : type value.
* 
* @return     static : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
static int ESP32_Test_EnumDevices(DIOSTREAMENUMTYPE type)
{
  DIOSTREAMENUMDEVICES* enumdevices = GEN_DIOFACTORY.CreateStreamEnumDevices(type);
  if(!enumdevices) return -1;

  int count = -1;

  if(enumdevices->Search())
    {
      int waited = 0;
      while(enumdevices->IsSearching() && (waited < DEVTESTS_DEVICES_ESP32_SEARCHTIMEOUT))
        {
          GEN_XSLEEP.MilliSeconds(10);
          waited += 10;
        }

      if(enumdevices->IsSearching()) enumdevices->StopSearch(true);
       else                          count = (int)enumdevices->GetDevices()->GetSize();
    }

  GEN_DIOFACTORY.DeleteStreamEnumDevices(enumdevices);

  return count;
}


#endif


#if defined(DIO_STREAMTCPIP_ACTIVE) || defined(DIO_STREAMUDP_ACTIVE)

/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         static bool ESP32_Test_Exchange(DIOSTREAM* sender, DIOSTREAM* receiver)
* @brief      Send a block of data between two streams and compare it.
* @ingroup    TESTS
* 
* @param[in]  sender : sender value.
* @param[in]  receiver : receiver value.
* 
* @return     static : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
static bool ESP32_Test_Exchange(DIOSTREAM* sender, DIOSTREAM* receiver)
{
  XBYTE sent[8]     = { 0x47, 0x45, 0x4E, 0x20, 0x45, 0x53, 0x50, 0x33 };
  XBYTE received[8] = { 0 };

  if(!sender || !receiver) return false;

  if(sender->Write(sent, sizeof(sent)) != sizeof(sent)) return false;
  if(!receiver->WaitToFilledReadingBuffer(sizeof(received), DEVTESTS_DEVICES_ESP32_TIMEOUT)) return false;
  if(receiver->Read(received, sizeof(received)) != sizeof(received)) return false;

  return !memcmp(sent, received, sizeof(sent));
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         static void ESP32_Test_DeleteStream(DIOSTREAM* stream)
* @brief      Close and delete a stream.
* @ingroup    TESTS
* 
* @param[in]  stream : stream value.
* 
* @return     static : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
static void ESP32_Test_DeleteStream(DIOSTREAM* stream)
{
  if(!stream) return;

  stream->Close();
  GEN_DIOFACTORY.DeleteStreamIO(stream);
}


#endif


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         int ESP32_Platform_Ini(void)
* @brief      Initializes ESP32 platform resources.
* @ingroup    TESTS
*
* @return     int : non-zero if the platform initialization is successful.
*
* --------------------------------------------------------------------------------------------------------------------*/
int ESP32_Platform_Ini(void)
{
  // The DevKitC BSP defines one LED, so only the red LED entry is created.
  GEN_DIOGPIO.GPIOEntry_CreateByPin(DEVTESTS_DEVICES_GPIOENTRYID_LED_RED, GEN_ESP32_BOARD_PIN_LED);
  GEN_DIOGPIO.GPIOEntry_CreateByPin(DEVTESTS_DEVICES_GPIOENTRYID_BTN_BLUE, DEVTESTS_DEVICES_ESP32_PIN_BUTTON);

  GEN_DIOGPIO.GPIOEntry_CreateByPin(DEVTESTS_DEVICES_GPIOENTRYID_TEST_INTERRUPT, DEVTESTS_DEVICES_ESP32_PIN_INTERRUPT);

  GEN_DIOGPIO.GPIOEntry_CreateByPin(DEVTESTS_DEVICES_GPIOENTRYID_I2C_CCS811_WAKEUP, DEVTESTS_DEVICES_ESP32_PIN_CCS811_WAKEUP);

  #ifdef DIO_LEDNEOPIXELWS2812B_ACTIVE
  GEN_DIOGPIO.GPIOEntry_CreateByPin(DEVTESTS_DEVICES_GPIOENTRYID_LED_NEOPIXEL, DEVTESTS_DEVICES_ESP32_PIN_NEOPIXEL);
  #endif

  // DIOESP32STREAMSPI drives the display and SD chip selects.
  GEN_DIOGPIO.GPIOEntry_CreateByPin(DEVTESTS_DEVICES_GPIOENTRYID_SPI_DISPLAY_RESET, GEN_ESP32_BOARD_PIN_DISPLAY_RST);
  GEN_DIOGPIO.GPIOEntry_CreateByPin(DEVTESTS_DEVICES_GPIOENTRYID_SPI_DISPLAY_DC, GEN_ESP32_BOARD_PIN_DISPLAY_DC);

  if(GEN_ESP32_IsPinAvailable(GEN_ESP32_BOARD_PIN_DISPLAY_BL))
    {
      GEN_DIOGPIO.GPIOEntry_CreateByPin(DEVTESTS_DEVICES_GPIOENTRYID_SPI_DISPLAY_BACKLIGHT, GEN_ESP32_BOARD_PIN_DISPLAY_BL);
    }

  return 1;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void ESP32_Platform_Heap_Usage(void)
* @brief      Trace the total and free heap memory.
* @ingroup    TESTS
* 
* --------------------------------------------------------------------------------------------------------------------*/
void ESP32_Platform_Heap_Usage(void)
{
  XDWORD total = 0;
  XDWORD free  = 0;

  if(GEN_XSYSTEM.GetMemoryInfo(total, free))
    {
      XTRACE_PRINTCOLOR(XTRACE_COLOR_BLUE, _L("RAM Memory Total %uk / Free: %uk"), (int)total, (int)free);
    }
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool ESP32_Test_Core(DEVTESTS_DEVICES* tests)
* @brief      Test the ESP32 board, system, timer, sleep and cooperative threads.
* @ingroup    TESTS
* 
* @param[in]  tests : tests value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool ESP32_Test_Core(DEVTESTS_DEVICES* tests)
{
  bool status = true;

  status &= ESP32_Test_Result(_L("Board pins"), GEN_ESP32_IsPinAvailable(GEN_ESP32_BOARD_PIN_LED) && !GEN_ESP32_IsPinAvailable(-1));

  XSTRING platform;
  int     revision = 0;
  status &= ESP32_Test_Result(_L("System"), (GEN_XSYSTEM.GetTypeHardware(&revision) == XSYSTEM_HARDWARETYPE_MICRO_ESP32) &&
                                            (GEN_XSYSTEM.GetPlatform(&platform) == XSYSTEM_PLATFORM_ESP32) && !platform.IsEmpty());
  XTRACE_PRINTCOLOR(XTRACE_COLOR_BLUE, _L("[ESP32] Platform %s"), platform.Get());

  XDWORD total = 0;
  XDWORD free  = 0;
  status &= ESP32_Test_Result(_L("Memory"), GEN_XSYSTEM.GetMemoryInfo(total, free) && total && free && (free <= total));
  ESP32_Platform_Heap_Usage();

  status &= ESP32_Test_Result(_L("ShutDown unsupported"), !GEN_XSYSTEM.ShutDown(XSYSTEM_CHANGESTATUSTYPE_SESSION_LOGOFF));

  XTIMER* timer = GEN_XFACTORY.CreateTimer();
  if(timer)
    {
      timer->Reset();
      GEN_XSLEEP.MilliSeconds(50);
      XQWORD elapsed = timer->GetMeasureMilliSeconds();
      GEN_XSLEEP.MicroSeconds(100);
      GEN_XSLEEP.NanoSeconds(1000);

      status &= ESP32_Test_Result(_L("Timer and sleep"), (elapsed >= 50) && (elapsed < 500));
      GEN_XFACTORY.DeleteTimer(timer);
    }
   else status &= ESP32_Test_Result(_L("Timer and sleep"), false);

  int runs = 0;
  XTHREADCOLLECTED* thread = CREATEXTHREAD(XTHREADGROUPID_UNGROUP, _L("ESP32_Test_Thread"), ESP32_Test_Thread, (void*)&runs);
  if(thread)
    {
      bool started = thread->Ini();
      GEN_XSLEEP.MilliSeconds(50);
      thread->End();

      int stopped = runs;
      GEN_XSLEEP.MilliSeconds(20);

      status &= ESP32_Test_Result(_L("Cooperative thread"), started && (stopped > 0) && (runs == stopped));
      DELETEXTHREAD(XTHREADGROUPID_UNGROUP, thread);
    }
   else status &= ESP32_Test_Result(_L("Cooperative thread"), false);

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool ESP32_Test_DateTime(DEVTESTS_DEVICES* tests)
* @brief      Test reading and writing the ESP32 system clock.
* @ingroup    TESTS
* 
* @param[in]  tests : tests value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool ESP32_Test_DateTime(DEVTESTS_DEVICES* tests)
{
  XDATETIME* datetime = GEN_XFACTORY.CreateDateTime();
  if(!datetime) return ESP32_Test_Result(_L("DateTime"), false);

  bool status = datetime->Read(false);

  XDATETIME saved;
  saved.CopyFrom(datetime);

  datetime->SetYear(2026);
  datetime->SetMonth(6);
  datetime->SetDay(15);
  datetime->SetHours(12);
  datetime->SetMinutes(30);
  datetime->SetSeconds(0);
  datetime->SetMilliSeconds(0);

  status &= datetime->Write(false);
  GEN_XSLEEP.MilliSeconds(1100);
  status &= datetime->Read(false);
  status &= (datetime->GetYear() == 2026) && (datetime->GetMonth() == 6) && (datetime->GetDay() == 15) &&
            (datetime->GetHours() == 12) && (datetime->GetMinutes() == 30) && (datetime->GetSeconds() >= 1);

  DWORD fattime = get_fattime();
  status &= (((fattime >> 25) + 1980) == 2026) && (((fattime >> 21) & 0x0F) == 6) && (((fattime >> 16) & 0x1F) == 15);

  status &= datetime->Read(true);
  status &= datetime->Write(true);
  datetime->GetMeridianDifference();
  datetime->IsDayLigthSavingTime();

  datetime->CopyFrom(saved);
  datetime->SetIsLocal(false);
  status &= datetime->Write(false);

  GEN_XFACTORY.DeleteDateTime(datetime);

  return ESP32_Test_Result(_L("DateTime"), status);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool ESP32_Test_Rand(DEVTESTS_DEVICES* tests)
* @brief      Test the ESP32 random generator.
* @ingroup    TESTS
* 
* @param[in]  tests : tests value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool ESP32_Test_Rand(DEVTESTS_DEVICES* tests)
{
  XRAND* xrand = GEN_XFACTORY.CreateRand();
  if(!xrand) return ESP32_Test_Result(_L("Rand"), false);

  bool status = xrand->Ini();
  bool seen[10];
  memset(seen, 0, sizeof(seen));

  for(int c=0; c<200; c++)
    {
      int value = xrand->MaxElements(10);
      if((value < 0) || (value > 9)) status = false;
       else                          seen[value] = true;

      value = xrand->Max(255);
      if((value < 0) || (value > 255)) status = false;

      value = xrand->Between(-5, 5);
      if((value < -5) || (value > 5)) status = false;
    }

  for(int c=0; c<10; c++) status &= seen[c];

  XBYTE buffer[16];
  status &= xrand->Generate(buffer, sizeof(buffer));

  XTRACE_PRINTCOLOR(XTRACE_COLOR_BLUE, _L("[ESP32] Rand secure: %s"), (xrand->IsCryptographicallySecure()?_L("yes"):_L("no")));

  GEN_XFACTORY.DeleteRand(xrand);

  return ESP32_Test_Result(_L("Rand"), status);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool ESP32_Test_FATSD(DEVTESTS_DEVICES* tests)
* @brief      Test the ESP32 microSD driver.
* @ingroup    TESTS
* 
* @param[in]  tests : tests value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool ESP32_Test_FATSD(DEVTESTS_DEVICES* tests)
{
  bool mounted = XESP32_FATSD_SPI::Mount();

  XESP32_FATSD_SPI* fatsd = XESP32_FATSD_SPI::GetActive();
  if(!fatsd) return ESP32_Test_Result(_L("FATSD"), false);

  if(!mounted)
    {
      XTRACE_PRINTCOLOR(XTRACE_COLOR_BLUE, _L("[ESP32] FATSD: no microSD card mounted"));
      return ESP32_Test_Result(_L("FATSD without card"), (fatsd->Disk_Status(0) & STA_NOINIT) != 0);
    }

  XBYTE sector[XESP32_FATSD_SPI_SECTORSIZE];
  bool  status = (fatsd->Disk_Read(0, sector, 0, 1) == RES_OK);

  return ESP32_Test_Result(_L("FATSD"), status);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool ESP32_Test_Storage(DEVTESTS_DEVICES* tests)
* @brief      Test the ESP32 file, directory and EEPROM modules.
* @ingroup    TESTS
* 
* @param[in]  tests : tests value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool ESP32_Test_Storage(DEVTESTS_DEVICES* tests)
{
  bool status = true;
  bool mounted = XESP32_FATSD_SPI::Mount();

  XDIR*  xdir  = GEN_XFACTORY.Create_Dir();
  XFILE* xfile = GEN_XFACTORY.Create_File();

  XBYTE sent[8]     = { 0x47, 0x45, 0x4E, 0x20, 0x45, 0x53, 0x50, 0x33 };
  XBYTE received[8] = { 0 };

  if(xdir && xfile)
    {
      if(mounted)
        {
          status &= ESP32_Test_Result(_L("Dir"), xdir->Make(DEVTESTS_DEVICES_ESP32_TESTDIR, true) && xdir->Exist(DEVTESTS_DEVICES_ESP32_TESTDIR));

          bool file = xfile->Create(DEVTESTS_DEVICES_ESP32_TESTFILE) && xfile->Write(sent, sizeof(sent));
          xfile->Close();

          file = file && xfile->Open(DEVTESTS_DEVICES_ESP32_TESTFILE, true) && xfile->Read(received, sizeof(received)) && !memcmp(sent, received, sizeof(sent));
          xfile->Close();

          file &= xfile->Erase(DEVTESTS_DEVICES_ESP32_TESTFILE);
          status &= ESP32_Test_Result(_L("File"), file);

          status &= ESP32_Test_Result(_L("Dir delete"), xdir->Delete(DEVTESTS_DEVICES_ESP32_TESTDIR, true));
        }
       else
        {
          // Without a card both modules must fail cleanly.
          status &= ESP32_Test_Result(_L("Dir without card"), !xdir->Exist(DEVTESTS_DEVICES_ESP32_TESTDIR) && !xdir->Make(DEVTESTS_DEVICES_ESP32_TESTDIR, true));
          status &= ESP32_Test_Result(_L("File without card"), !xfile->Exist(DEVTESTS_DEVICES_ESP32_TESTFILE) && !xfile->Open(DEVTESTS_DEVICES_ESP32_TESTFILE, true));
        }
    }
   else status &= ESP32_Test_Result(_L("File and dir"), false);

  if(xfile) GEN_XFACTORY.Delete_File(xfile);
  if(xdir)  GEN_XFACTORY.Delete_Dir(xdir);

  XBYTE saved[8] = { 0 };
  bool  eeprom   = GEN_XEEPROMMEMORYMANAGER.Ini();
  if(eeprom)
    {
      memset(received, 0, sizeof(received));

      eeprom = GEN_XEEPROMMEMORYMANAGER.Read(DEVTESTS_DEVICES_ESP32_EEPROMOFFSET, saved, sizeof(saved));
      if(eeprom)
        {
          eeprom = GEN_XEEPROMMEMORYMANAGER.Write(DEVTESTS_DEVICES_ESP32_EEPROMOFFSET, sent, sizeof(sent)) &&
                   GEN_XEEPROMMEMORYMANAGER.Read(DEVTESTS_DEVICES_ESP32_EEPROMOFFSET, received, sizeof(received)) &&
                   !memcmp(sent, received, sizeof(sent));

          eeprom &= GEN_XEEPROMMEMORYMANAGER.Write(DEVTESTS_DEVICES_ESP32_EEPROMOFFSET, saved, sizeof(saved));
        }

      eeprom &= GEN_XEEPROMMEMORYMANAGER.End();
    }

  status &= ESP32_Test_Result(_L("EEPROM"), eeprom);

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         static bool ESP32_Test_OpenStream(DIOSTREAMCONFIG* config)
* @brief      Open and close a stream.
* @ingroup    TESTS
* 
* @param[in]  config : config value.
* 
* @return     static : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
static bool ESP32_Test_OpenStream(DIOSTREAMCONFIG* config)
{
  DIOSTREAM* stream = GEN_DIOFACTORY.CreateStreamIO(config);
  if(!stream) return false;

  bool status = stream->Open() && (stream->GetStatus() == DIOSTREAMSTATUS_CONNECTED);

  status &= stream->Close();
  GEN_DIOFACTORY.DeleteStreamIO(stream);

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool ESP32_Test_Buses(DEVTESTS_DEVICES* tests)
* @brief      Test the ESP32 GPIO, UART, I2C, SPI and USB modules.
* @ingroup    TESTS
* 
* @param[in]  tests : tests value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool ESP32_Test_Buses(DEVTESTS_DEVICES* tests)
{
  bool status = true;

  bool gpio = GEN_DIOGPIO.SetMode(DEVTESTS_DEVICES_GPIOENTRYID_LED_RED, DIOGPIO_MODE_OUTPUT) &&
              GEN_DIOGPIO.SetValue(DEVTESTS_DEVICES_GPIOENTRYID_LED_RED, true) &&
              GEN_DIOGPIO.SetValue(DEVTESTS_DEVICES_GPIOENTRYID_LED_RED, false) &&
              GEN_DIOGPIO.SetMode(DEVTESTS_DEVICES_GPIOENTRYID_BTN_BLUE, DIOGPIO_MODE_INPUT);
  status &= ESP32_Test_Result(_L("GPIO"), gpio);

  DIOSTREAMUARTCONFIG uartconfig;
  uartconfig.SetPort(1);
  uartconfig.SetBaudRate(GEN_ESP32_BOARD_UART_BAUDRATE);
  status &= ESP32_Test_Result(_L("UART"), ESP32_Test_OpenStream(&uartconfig));

  DIOSTREAMI2CCONFIG i2cconfig;
  i2cconfig.SetMode(DIOSTREAMMODE_MASTER);
  i2cconfig.SetPort(1);
  i2cconfig.SetRemoteAddress(DEVTESTS_DEVICES_ESP32_I2CADDRESS);
  status &= ESP32_Test_Result(_L("I2C"), ESP32_Test_OpenStream(&i2cconfig));

  DIOSTREAMSPICONFIG spiconfig;
  spiconfig.SetMode(DIOSTREAMMODE_MASTER);
  spiconfig.SetPort(1);
  // No chip select is driven, so attached devices ignore the transfer.
  spiconfig.SetSPIMode(DIOSTREAMSPI_NO_CS);

  DIOSTREAMSPI* spi = (DIOSTREAMSPI*)GEN_DIOFACTORY.CreateStreamIO(&spiconfig);
  bool spistatus = spi && spi->Open();
  if(spistatus)
    {
      XBYTE sent[4]     = { 0xFF, 0xFF, 0xFF, 0xFF };
      XBYTE received[4] = { 0 };

      spistatus = spi->TransferBuffer(received, sent, sizeof(sent));
    }
  if(spi)
    {
      spistatus &= spi->Close();
      GEN_DIOFACTORY.DeleteStreamIO(spi);
    }
  status &= ESP32_Test_Result(_L("SPI"), spistatus);

  #ifdef DIO_STREAMUSB_ACTIVE
  DIOSTREAMUSBCONFIG usbconfig;
  usbconfig.SetMode(DIOSTREAMMODE_CLIENT);
  status &= ESP32_Test_Result(_L("USB"), ESP32_Test_OpenStream(&usbconfig));
  #endif

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool ESP32_Test_NeoPixel(DEVTESTS_DEVICES* tests)
* @brief      Test the ESP32 NeoPixel RMT output.
* @ingroup    TESTS
* 
* @param[in]  tests : tests value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool ESP32_Test_NeoPixel(DEVTESTS_DEVICES* tests)
{
  #ifdef DIO_LEDNEOPIXELWS2812B_ACTIVE
  DIOLEDNEOPIXELWS2812B* led = GEN_DIOFACTORY.CreateLedNeopixelWS2812B();
  if(!led) return ESP32_Test_Result(_L("NeoPixel"), false);

  led->SetDataGPIOEntryID(DEVTESTS_DEVICES_GPIOENTRYID_LED_NEOPIXEL);
  led->SetBrightnessLevel(32);

  XBYTE data[3] = { 0x00, 0xFF, 0x00 };

  bool status = led->Ini(1);
  if(status)
    {
      status &= led->SendData(data, sizeof(data));
      GEN_XSLEEP.MilliSeconds(200);
      status &= led->End();
    }

  GEN_DIOFACTORY.DeleteLedNeopixelWS2812B(led);

  return ESP32_Test_Result(_L("NeoPixel"), status);
  #else
  return false;
  #endif
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool ESP32_Test_Network(DEVTESTS_DEVICES* tests)
* @brief      Test the ESP32 Wi-Fi and IP streams over loopback.
* @ingroup    TESTS
* 
* @param[in]  tests : tests value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool ESP32_Test_Network(DEVTESTS_DEVICES* tests)
{
  bool status = true;

  #ifdef DIO_WIFIMANAGERMODE_ACTIVE
  DIOWIFIMANAGERMODE* wifi = GEN_DIOFACTORY.CreateWifiManagerMode();
  if(!wifi) return ESP32_Test_Result(_L("Wi-Fi"), false);

  status &= ESP32_Test_Result(_L("Wi-Fi list"), wifi->APList_Reload());
  XTRACE_PRINTCOLOR(XTRACE_COLOR_BLUE, _L("[ESP32] Wi-Fi networks: %d"), (int)wifi->APList_Get()->GetSize());
  #endif

  #ifdef DIO_STREAMTWIFI_ACTIVE
  int networks = ESP32_Test_EnumDevices(DIOSTREAMENUMTYPE_WIFI_REMOTE);
  status &= ESP32_Test_Result(_L("Wi-Fi scan"), networks >= 0);
  #endif

  #ifdef DIO_WIFIMANAGERMODE_ACTIVE
  status &= ESP32_Test_Result(_L("Wi-Fi access point"), wifi->SetMode_AP(DEVTESTS_DEVICES_ESP32_WIFI_SSID, DEVTESTS_DEVICES_ESP32_WIFI_PASSWORD, false) && !wifi->IsDisconnected());
  XTRACE_PRINTCOLOR(XTRACE_COLOR_BLUE, _L("[ESP32] Wi-Fi RSSI level: %d"), GEN_XSYSTEM.GetWifiRSSILevel());

  XRAND* xrand = GEN_XFACTORY.CreateRand();
  status &= ESP32_Test_Result(_L("Rand entropy"), xrand && xrand->IsCryptographicallySecure());
  if(xrand) GEN_XFACTORY.DeleteRand(xrand);

  #ifdef ESP32_SNTP_ACTIVE
  bool sntp = XESP32DATETIME::SNTP_Ini() && XESP32DATETIME::SNTP_IsIni();
  XESP32DATETIME::SNTP_End();
  status &= ESP32_Test_Result(_L("SNTP"), sntp && !XESP32DATETIME::SNTP_IsIni());
  #endif

  DIOSTREAMIPLOCALENUMDEVICES* interfaces = (DIOSTREAMIPLOCALENUMDEVICES*)GEN_DIOFACTORY.CreateStreamEnumDevices(DIOSTREAMENUMTYPE_IP_LOCAL);
  if(interfaces)
    {
      DIOSTREAMDEVICEIP* device = (DIOSTREAMDEVICEIP*)interfaces->GetFirstActiveDevice();
      status &= ESP32_Test_Result(_L("IP interfaces"), device != NULL);
      if(device)
        {
          XSTRING ip;
          device->GetIP()->GetXString(ip);
          XTRACE_PRINTCOLOR(XTRACE_COLOR_BLUE, _L("[ESP32] IP %s"), ip.Get());
        }
      GEN_DIOFACTORY.DeleteStreamEnumDevices(interfaces);
    }
   else status &= ESP32_Test_Result(_L("IP interfaces"), false);
  #endif

  #ifdef DIO_STREAMTCPIP_ACTIVE
  DIOSTREAMTCPIPCONFIG tcpserverconfig;
  DIOSTREAMTCPIPCONFIG tcpclientconfig;

  tcpserverconfig.SetMode(DIOSTREAMMODE_SERVER);
  tcpserverconfig.SetRemotePort(DEVTESTS_DEVICES_ESP32_TCPPORT);
  tcpclientconfig.SetMode(DIOSTREAMMODE_CLIENT);
  tcpclientconfig.GetRemoteURL()->Set(DEVTESTS_DEVICES_ESP32_LOOPBACK);
  tcpclientconfig.SetRemotePort(DEVTESTS_DEVICES_ESP32_TCPPORT);

  DIOSTREAM* tcpserver = GEN_DIOFACTORY.CreateStreamIO(&tcpserverconfig);
  DIOSTREAM* tcpclient = GEN_DIOFACTORY.CreateStreamIO(&tcpclientconfig);

  bool tcp = tcpserver && tcpclient && tcpserver->Open() && tcpclient->Open() &&
             tcpclient->WaitToConnected(DEVTESTS_DEVICES_ESP32_TIMEOUT) && tcpserver->WaitToConnected(DEVTESTS_DEVICES_ESP32_TIMEOUT) &&
             ESP32_Test_Exchange(tcpclient, tcpserver) && ESP32_Test_Exchange(tcpserver, tcpclient);
  status &= ESP32_Test_Result(_L("TCP"), tcp);

  ESP32_Test_DeleteStream(tcpclient);
  ESP32_Test_DeleteStream(tcpserver);

  DIOSTREAMTCPIPCONFIG multiconfig;
  multiconfig.SetMode(DIOSTREAMMODE_SERVERMULTISOCKET);
  multiconfig.SetRemotePort(DEVTESTS_DEVICES_ESP32_TCPSERVERPORT);
  tcpclientconfig.SetRemotePort(DEVTESTS_DEVICES_ESP32_TCPSERVERPORT);

  DIOSTREAMTCPIPSERVER* multi = (DIOSTREAMTCPIPSERVER*)GEN_DIOFACTORY.CreateStreamIO(&multiconfig);
  tcpclient = GEN_DIOFACTORY.CreateStreamIO(&tcpclientconfig);

  tcp = multi && tcpclient && multi->Open() && multi->WaitToConnected(DEVTESTS_DEVICES_ESP32_TIMEOUT) &&
        tcpclient->Open() && tcpclient->WaitToConnected(DEVTESTS_DEVICES_ESP32_TIMEOUT);
  if(tcp)
    {
      GEN_XSLEEP.MilliSeconds(100);
      tcp = (multi->GetNumConnectedMultiSocketStreams() == 1) && ESP32_Test_Exchange(tcpclient, multi->GetMultiSocketStreams()->Get(0));
    }
  status &= ESP32_Test_Result(_L("TCP multi-socket server"), tcp);

  ESP32_Test_DeleteStream(tcpclient);
  ESP32_Test_DeleteStream(multi);
  #endif

  #ifdef DIO_STREAMTLS_ACTIVE
  DIOSTREAMTLSCONFIG tlsconfig;
  tlsconfig.SetMode(DIOSTREAMMODE_CLIENT);
  tlsconfig.GetRemoteURL()->Set(DEVTESTS_DEVICES_ESP32_LOOPBACK);
  tlsconfig.SetRemotePort(DEVTESTS_DEVICES_ESP32_TCPPORT);

  // Without a TLS server the connection must fail.
  DIOSTREAM* tls = GEN_DIOFACTORY.CreateStreamIO(&tlsconfig);
  status &= ESP32_Test_Result(_L("TLS"), tls && !tls->Open());
  if(tls) GEN_DIOFACTORY.DeleteStreamIO(tls);
  #endif

  #ifdef DIO_STREAMUDP_ACTIVE
  DIOSTREAMUDPCONFIG udpserverconfig;
  DIOSTREAMUDPCONFIG udpclientconfig;

  udpserverconfig.SetMode(DIOSTREAMMODE_SERVER);
  udpserverconfig.SetRemotePort(DEVTESTS_DEVICES_ESP32_UDPPORT);
  udpclientconfig.SetMode(DIOSTREAMMODE_CLIENT);
  udpclientconfig.GetRemoteURL()->Set(DEVTESTS_DEVICES_ESP32_LOOPBACK);
  udpclientconfig.SetRemotePort(DEVTESTS_DEVICES_ESP32_UDPPORT);

  DIOSTREAM* udpserver = GEN_DIOFACTORY.CreateStreamIO(&udpserverconfig);
  DIOSTREAM* udpclient = GEN_DIOFACTORY.CreateStreamIO(&udpclientconfig);

  bool udp = udpserver && udpclient && udpserver->Open() && udpclient->Open() &&
             ESP32_Test_Exchange(udpclient, udpserver) && ESP32_Test_Exchange(udpserver, udpclient);
  status &= ESP32_Test_Result(_L("UDP"), udp);

  ESP32_Test_DeleteStream(udpclient);
  ESP32_Test_DeleteStream(udpserver);

  DIOURL url;
  url.Set(_L("localhost"));
  XSTRING resolved;
  status &= ESP32_Test_Result(_L("DNS resolver"), url.ResolveURL(resolved) && !resolved.Compare(DEVTESTS_DEVICES_ESP32_LOOPBACK));
  #endif

  #ifdef DIO_STREAMICMP_ACTIVE
  DIOSTREAMICMPCONFIG icmpconfig;
  icmpconfig.SetMode(DIOSTREAMMODE_CLIENT);
  icmpconfig.GetRemoteURL()->Set(DEVTESTS_DEVICES_ESP32_LOOPBACK);

  DIOSTREAM* icmp = GEN_DIOFACTORY.CreateStreamIO(&icmpconfig);
  status &= ESP32_Test_Result(_L("ICMP"), icmp && icmp->Open() && icmp->WaitToConnected(DEVTESTS_DEVICES_ESP32_TIMEOUT));
  if(icmp)
    {
      icmp->Close();
      GEN_DIOFACTORY.DeleteStreamIO(icmp);
    }
  #endif

  #ifdef DIO_PING_ACTIVE
  GEN_DIOPING.Set(DEVTESTS_DEVICES_ESP32_LOOPBACK);
  status &= ESP32_Test_Result(_L("Ping"), GEN_DIOPING.Do(1, 100, true) && (GEN_DIOPING.GetReplys()->GetSize() == 1));
  #endif

  #ifdef DIO_WIFIMANAGERMODE_ACTIVE
  status &= ESP32_Test_Result(_L("Wi-Fi disconnect"), wifi->Disconnect() && wifi->IsDisconnected());
  GEN_DIOFACTORY.DeleteWifiManagerMode(wifi);
  #endif

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool ESP32_Test_Bluetooth(DEVTESTS_DEVICES* tests)
* @brief      Test the ESP32 Bluetooth and BLE backends.
* @ingroup    TESTS
* 
* @param[in]  tests : tests value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool ESP32_Test_Bluetooth(DEVTESTS_DEVICES* tests)
{
  bool status = true;

  #if defined(DIO_STREAMBLUETOOTH_ACTIVE) || defined(DIO_STREAMBLUETOOTHLE_ACTIVE)
  status &= ESP32_Test_Result(_L("Bluetooth adapter"), ESP32_Test_EnumDevices(DIOSTREAMENUMTYPE_BLUETOOTH_LOCAL) == 1);
  #endif

  #ifdef DIO_STREAMBLUETOOTHLE_ACTIVE
  int bledevices = ESP32_Test_EnumDevices(DIOSTREAMENUMTYPE_BLUETOOTHLE_REMOTE);
  status &= ESP32_Test_Result(_L("BLE scan"), bledevices >= 0);
  XTRACE_PRINTCOLOR(XTRACE_COLOR_BLUE, _L("[ESP32] BLE devices: %d"), bledevices);

  DIOSTREAMBLUETOOTHLECONFIG bleconfig;
  bleconfig.SetMode(DIOSTREAMMODE_CLIENT);

  // A client without a remote address must not open.
  DIOSTREAM* ble = GEN_DIOFACTORY.CreateStreamIO(&bleconfig);
  status &= ESP32_Test_Result(_L("BLE stream"), ble && !ble->Open());
  if(ble) GEN_DIOFACTORY.DeleteStreamIO(ble);
  #endif

  #ifdef DIO_STREAMBLUETOOTH_ACTIVE
  int btdevices = ESP32_Test_EnumDevices(DIOSTREAMENUMTYPE_BLUETOOTH_REMOTE);
  status &= ESP32_Test_Result(_L("Bluetooth scan"), btdevices >= 0);
  XTRACE_PRINTCOLOR(XTRACE_COLOR_BLUE, _L("[ESP32] Bluetooth devices: %d"), btdevices);

  DIOSTREAMBLUETOOTHCONFIG btconfig;
  btconfig.SetMode(DIOSTREAMMODE_SERVER);

  DIOSTREAM* bt = GEN_DIOFACTORY.CreateStreamIO(&btconfig);
  status &= ESP32_Test_Result(_L("Bluetooth SPP server"), bt && bt->Open());
  if(bt)
    {
      GEN_XSLEEP.MilliSeconds(200);
      bt->Close();
      GEN_DIOFACTORY.DeleteStreamIO(bt);
    }
  #endif

  return status;
}
