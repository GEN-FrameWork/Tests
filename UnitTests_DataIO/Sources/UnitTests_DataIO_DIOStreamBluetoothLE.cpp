/**-------------------------------------------------------------------------------------------------------------------
*
* @file       UnitTests_DataIO_DIOStreamBluetoothLE.cpp
*
* @brief      DataIO unit tests for Bluetooth LE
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

#include "XString.h"
#include "XSleep.h"

#include "DIOMAC.h"
#include "DIOFactory.h"
#include "DIOStreamEnumDevices.h"
#include "DIOStreamBluetoothLERemoteEnumDevices.h"
#include "DIOStreamBluetoothLEConfig.h"
#include "DIOStreamBluetoothLE.h"

#endif


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/

#ifdef GOOGLETEST_ACTIVE
#if defined(LINUX) || defined(WINDOWS) || defined(ANDROID)
#ifdef DIO_STREAMBLUETOOTHLE_ACTIVE
namespace TEST_DIOSTREAMBLUETOOTHLE
{


TEST(DIOSTREAMBLUETOOTHLEREMOTEENUMDEVICES, SearchModeAssignsValue)
{
  DIOSTREAMBLUETOOTHLEREMOTEENUMDEVICES enumdevices;

  enumdevices.SetSearchMode(DIOSTREAMBLUETOOTHLEREMOTEENUMDEVICES_SEARCHMODE_ADDLIST);
  EXPECT_EQ(enumdevices.GetSearchMode(), (XDWORD)DIOSTREAMBLUETOOTHLEREMOTEENUMDEVICES_SEARCHMODE_ADDLIST);

  enumdevices.SetSearchMode(DIOSTREAMBLUETOOTHLEREMOTEENUMDEVICES_SEARCHMODE_EVENT);
  EXPECT_EQ(enumdevices.GetSearchMode(), (XDWORD)DIOSTREAMBLUETOOTHLEREMOTEENUMDEVICES_SEARCHMODE_EVENT);
}


TEST(DIOSTREAMBLUETOOTHLEREMOTEENUMDEVICES, EnumSearchSkipsWithoutAdapter)
{
  DIOSTREAMENUMDEVICES* enumdevices = GEN_DIOFACTORY.CreateStreamEnumDevices(DIOSTREAMENUMTYPE_BLUETOOTHLE_REMOTE);
  ASSERT_NE(enumdevices, (DIOSTREAMENUMDEVICES*)NULL);

  DIOSTREAMBLUETOOTHLEREMOTEENUMDEVICES* enumble = (DIOSTREAMBLUETOOTHLEREMOTEENUMDEVICES*)enumdevices;
  enumble->SetSearchMode(DIOSTREAMBLUETOOTHLEREMOTEENUMDEVICES_SEARCHMODE_ADDLIST);

  if(!enumble->Search())
    {
      EXPECT_FALSE(enumble->IsSearching());
      EXPECT_TRUE(GEN_DIOFACTORY.DeleteStreamEnumDevices(enumdevices));
      GTEST_SKIP() << "Bluetooth LE search requires a local adapter";
    }

  EXPECT_TRUE(enumble->IsSearching());
  GEN_XSLEEP.MilliSeconds(500);
  EXPECT_TRUE(enumble->StopSearch(true));
  EXPECT_FALSE(enumble->IsSearching());

  EXPECT_TRUE(GEN_DIOFACTORY.DeleteStreamEnumDevices(enumdevices));
}


TEST(DIOSTREAMBLUETOOTHLEREMOTEENUMDEVICES, SearchModeDefaultsToNone)
{
  DIOSTREAMBLUETOOTHLEREMOTEENUMDEVICES enumdevices;

  EXPECT_EQ(enumdevices.GetSearchMode(), (XDWORD)DIOSTREAMBLUETOOTHLEREMOTEENUMDEVICES_SEARCHMODE_NONE);
  EXPECT_FALSE(enumdevices.IsSearching());
  EXPECT_FALSE(enumdevices.IsDeviceAvailable(NL("00:00:00:00:00:00")));
}


TEST(DIOSTREAMBLUETOOTHLECONFIG, DefaultsAndRemoteMAC)
{
  DIOSTREAMBLUETOOTHLECONFIG config;
  XSTRING                    mac(_L("00:00:00:00:00:00"));
  XSTRING                    macout;

  EXPECT_EQ(config.GetType(), DIOSTREAMTYPE_BLUETOOTHLE);
  EXPECT_TRUE(config.GetRemoteMAC()->IsZero());
  EXPECT_TRUE(config.GetServiceUUID()->IsEmpty());
  EXPECT_TRUE(config.GetCharacteristicUUID()->IsEmpty());
  EXPECT_EQ(config.GetConnectTimeout(), 10000);

  EXPECT_TRUE(config.GetRemoteMAC()->Set(mac));
  EXPECT_TRUE(config.GetRemoteMAC()->GetXString(macout));
  EXPECT_EQ(macout.Compare(_L("00:00:00:00:00:00"), true), 0);

  config.GetServiceUUID()->Set(NL("00001800-0000-1000-8000-00805f9b34fb"));
  config.GetCharacteristicUUID()->Set(NL("00002a00-0000-1000-8000-00805f9b34fb"));
  config.SetConnectTimeout(2500);

  EXPECT_EQ(config.GetServiceUUID()->Compare(NL("00001800-0000-1000-8000-00805f9b34fb")), 0);
  EXPECT_EQ(config.GetCharacteristicUUID()->Compare(NL("00002a00-0000-1000-8000-00805f9b34fb")), 0);
  EXPECT_EQ(config.GetConnectTimeout(), 2500);
}


TEST(DIOSTREAMBLUETOOTHLE, DisconnectWithoutOpen)
{
  DIOSTREAMBLUETOOTHLECONFIG config;
  DIOSTREAM*                 stream;

  stream = GEN_DIOFACTORY.CreateStreamIO(&config);
  ASSERT_NE(stream, (DIOSTREAM*)NULL);
  EXPECT_TRUE(stream->Disconnect());
  EXPECT_EQ(stream->GetStatus(), DIOSTREAMSTATUS_DISCONNECTED);
  EXPECT_TRUE(GEN_DIOFACTORY.DeleteStreamIO(stream));
}


TEST(DIOSTREAMBLUETOOTHLE, GattOpenWithoutDevice)
{
  DIOSTREAMBLUETOOTHLECONFIG config;
  XSTRING                    mac(_L("00:00:00:00:00:00"));

  EXPECT_TRUE(config.GetRemoteMAC()->Set(mac));
  config.GetServiceUUID()->Set(NL("00001800-0000-1000-8000-00805f9b34fb"));
  config.GetCharacteristicUUID()->Set(NL("00002a00-0000-1000-8000-00805f9b34fb"));

  DIOSTREAM* stream = GEN_DIOFACTORY.CreateStreamIO(&config);
  ASSERT_NE(stream, (DIOSTREAM*)NULL);
  EXPECT_EQ(stream->GetType(), DIOSTREAMTYPE_BLUETOOTHLE);

  if(!stream->Open())
    {
      EXPECT_TRUE(GEN_DIOFACTORY.DeleteStreamIO(stream));
      GTEST_SKIP() << "Bluetooth LE GATT open requires a reachable device";
    }

  EXPECT_TRUE(stream->Close());
  EXPECT_TRUE(GEN_DIOFACTORY.DeleteStreamIO(stream));
}


}
#endif
#endif
#endif

