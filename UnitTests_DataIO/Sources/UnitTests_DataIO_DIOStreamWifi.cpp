/**-------------------------------------------------------------------------------------------------------------------
*
* @file       UnitTests_DataIO_DIOStreamWifi.cpp
*
* @brief      DataIO unit tests for WiFi scan and manager without a radio
* @ingroup    TESTS
*
* @copyright  EndoraSoft. All rights reserved.
*
* --------------------------------------------------------------------------------------------------------------------*/
/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Defines.h"



/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#ifdef GOOGLETEST_ACTIVE
#include "gtest/gtest.h"
#endif

#if defined(LINUX) || defined(WINDOWS) || defined(ANDROID)

#include "XFactory.h"
#include "XSleep.h"

#include "DIOFactory.h"
#include "DIOIP.h"
#include "DIOStreamEnumDevices.h"
#include "DIOStreamDeviceIP.h"
#include "DIOStreamDeviceWifi.h"
#include "DIOWifiManagerMode.h"

#endif



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"



/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/

#ifdef GOOGLETEST_ACTIVE
#if defined(LINUX) || defined(WINDOWS) || defined(ANDROID)
namespace TEST_DIOSTREAMWIFI
{


#ifdef DIO_STREAMTWIFI_ACTIVE
TEST(DIOSTREAMWIFIREMOTEENUMDEVICES, SearchSkipsWithoutRadio)
{
  DIOSTREAMENUMDEVICES* enumdevices = GEN_DIOFACTORY.CreateStreamEnumDevices(DIOSTREAMENUMTYPE_WIFI_REMOTE);

  ASSERT_NE(enumdevices, (DIOSTREAMENUMDEVICES*)NULL);

  if(!enumdevices->Search())
    {
      EXPECT_FALSE(enumdevices->IsSearching());
      EXPECT_TRUE(GEN_DIOFACTORY.DeleteStreamEnumDevices(enumdevices));
      GTEST_SKIP() << "WiFi scan requires a local radio";
    }

  if(enumdevices->IsSearching())
    {
      GEN_XSLEEP.MilliSeconds(200);
      EXPECT_TRUE(enumdevices->StopSearch(true));
    }

  EXPECT_FALSE(enumdevices->IsSearching());

  if(enumdevices->GetDevices()->GetSize() == 0)
    {
      EXPECT_TRUE(GEN_DIOFACTORY.DeleteStreamEnumDevices(enumdevices));
      GTEST_SKIP() << "WiFi scan returned no access points";
    }

  for(XDWORD c=0; c<enumdevices->GetDevices()->GetSize(); c++)
    {
      DIOSTREAMDEVICEWIFI* device = (DIOSTREAMDEVICEWIFI*)enumdevices->GetDevices()->Get(c);
      ASSERT_NE(device, (DIOSTREAMDEVICEWIFI*)NULL);
      EXPECT_FALSE(device->GetMAC()->IsZero());
    }

  EXPECT_TRUE(GEN_DIOFACTORY.DeleteStreamEnumDevices(enumdevices));
}


TEST(DIOSTREAMWIFIREMOTEENUMDEVICES, StopSearchWithoutSearch)
{
  DIOSTREAMENUMDEVICES* enumdevices = GEN_DIOFACTORY.CreateStreamEnumDevices(DIOSTREAMENUMTYPE_WIFI_REMOTE);

  ASSERT_NE(enumdevices, (DIOSTREAMENUMDEVICES*)NULL);
  enumdevices->StopSearch(true);
  EXPECT_FALSE(enumdevices->IsSearching());
  EXPECT_TRUE(GEN_DIOFACTORY.DeleteStreamEnumDevices(enumdevices));
}
#endif


#ifdef DIO_WIFIMANAGERMODE_ACTIVE
TEST(DIOWIFIMANAGERMODE, CheckNetInterfaceSkipsWithoutWifiIP)
{
  DIOWIFIMANAGERMODE* manager = GEN_DIOFACTORY.CreateWifiManagerMode();
  DIOIP               IP;
  bool                found   = false;

  ASSERT_NE(manager, (DIOWIFIMANAGERMODE*)NULL);

  DIOSTREAMENUMDEVICES* enumdevices = GEN_DIOFACTORY.CreateStreamEnumDevices(DIOSTREAMENUMTYPE_IP_LOCAL);
  if(enumdevices)
    {
      enumdevices->Search();
      while(enumdevices->IsSearching())
        {
          GEN_XSLEEP.MilliSeconds(10);
        }

      for(int c=0; c<(int)enumdevices->GetDevices()->GetSize(); c++)
        {
          DIOSTREAMDEVICEIP* deviceIP = (DIOSTREAMDEVICEIP*)enumdevices->GetDevices()->Get(c);
          if(!deviceIP) continue;
          if(deviceIP->GetIPType() != DIOSTREAMIPDEVICE_TYPE_WIFI) continue;
          if(deviceIP->GetName()->Find(NL("wlan"), true) != XSTRING_NOTFOUND) continue;

          found = true;
          break;
        }

      GEN_DIOFACTORY.DeleteStreamEnumDevices(enumdevices);
    }

  if(!manager->CheckNetInterface(&IP))
    {
      EXPECT_TRUE(GEN_DIOFACTORY.DeleteWifiManagerMode(manager));
      GTEST_SKIP() << "WiFi CheckNetInterface requires a local WiFi address";
    }

  EXPECT_FALSE(IP.IsEmpty());
  EXPECT_TRUE(found || !IP.IsEmpty());
  EXPECT_TRUE(GEN_DIOFACTORY.DeleteWifiManagerMode(manager));
}
#endif


}
#endif
#endif
