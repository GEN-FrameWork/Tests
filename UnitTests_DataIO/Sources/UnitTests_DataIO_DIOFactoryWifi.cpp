/**-------------------------------------------------------------------------------------------------------------------
*
* @file       UnitTests_DataIO_DIOFactoryWifi.cpp
*
* @brief      DataIO unit tests for WiFi factory create and delete (no radio)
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

#include "DIOFactory.h"
#include "DIOStreamEnumDevices.h"
#include "DIOStreamDeviceWifi.h"
#include "DIOWifiManagerMode.h"

#endif



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"



/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/

#ifdef GOOGLETEST_ACTIVE
#if defined(LINUX) || defined(WINDOWS) || defined(ANDROID)
#if defined(DIO_STREAMTWIFI_ACTIVE) || defined(DIO_WIFIMANAGERMODE_ACTIVE)
namespace TEST_DIOFACTORYWIFI
{


#ifdef DIO_STREAMTWIFI_ACTIVE
TEST(DIOFACTORY, WifiRemoteEnumCreateAndDelete)
{
  DIOSTREAMENUMDEVICES* enumdevices = GEN_DIOFACTORY.CreateStreamEnumDevices(DIOSTREAMENUMTYPE_WIFI_REMOTE);

  ASSERT_NE(enumdevices, (DIOSTREAMENUMDEVICES*)NULL);
  EXPECT_EQ(enumdevices->GetType(), DIOSTREAMENUMTYPE_WIFI_REMOTE);
  EXPECT_FALSE(enumdevices->IsSearching());
  EXPECT_TRUE(GEN_DIOFACTORY.DeleteStreamEnumDevices(enumdevices));
}


TEST(DIOSTREAMDEVICEWIFI, DefaultsWithoutRadio)
{
  DIOSTREAMDEVICEWIFI device;

  EXPECT_FALSE(device.HasSecurity());
  EXPECT_EQ(device.GetTransmisionPower(), 0);
  EXPECT_TRUE(device.GetName()->IsEmpty());
}
#endif


#ifdef DIO_WIFIMANAGERMODE_ACTIVE
TEST(DIOFACTORY, WifiManagerCreateAndDelete)
{
  DIOWIFIMANAGERMODE* manager = GEN_DIOFACTORY.CreateWifiManagerMode();

  ASSERT_NE(manager, (DIOWIFIMANAGERMODE*)NULL);
  EXPECT_EQ(manager->GetModeType(), DIOWIFIMANAGER_MODETYPE_DEFAULT);
  EXPECT_TRUE(GEN_DIOFACTORY.DeleteWifiManagerMode(manager));
}


TEST(DIOFACTORY, WifiManagerDeleteNull)
{
  EXPECT_FALSE(GEN_DIOFACTORY.DeleteWifiManagerMode(NULL));
}
#endif


}
#endif
#endif
#endif
