/**-------------------------------------------------------------------------------------------------------------------
*
* @file       UnitTests_DataIO_DIOFactoryBluetooth.cpp
*
* @brief      DataIO unit tests for Bluetooth factory create and delete (no radio)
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
#include "DIOStream.h"
#include "DIOStreamEnumDevices.h"
#include "DIOStreamBluetoothConfig.h"
#ifdef DIO_STREAMBLUETOOTHLE_ACTIVE
#include "DIOStreamBluetoothLEConfig.h"
#include "DIOStreamBluetoothLE.h"
#endif

#endif


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/

#ifdef GOOGLETEST_ACTIVE
#if defined(LINUX) || defined(WINDOWS) || defined(ANDROID)
#if defined(DIO_STREAMBLUETOOTH_ACTIVE) || defined(DIO_STREAMBLUETOOTHLE_ACTIVE)
namespace TEST_DIOFACTORYBLUETOOTH
{


TEST(DIOFACTORY, BluetoothCreateStreamIONullConfig)
{
  EXPECT_EQ(GEN_DIOFACTORY.CreateStreamIO(NULL), (DIOSTREAM*)NULL);
}


#ifdef DIO_STREAMBLUETOOTHLE_ACTIVE
TEST(DIOFACTORY, BluetoothLERemoteEnumCreateAndDelete)
{
  DIOSTREAMENUMDEVICES* enumdevices = GEN_DIOFACTORY.CreateStreamEnumDevices(DIOSTREAMENUMTYPE_BLUETOOTHLE_REMOTE);

  ASSERT_NE(enumdevices, (DIOSTREAMENUMDEVICES*)NULL);
  EXPECT_FALSE(enumdevices->IsSearching());
  EXPECT_TRUE(GEN_DIOFACTORY.DeleteStreamEnumDevices(enumdevices));
}
#endif


TEST(DIOFACTORY, BluetoothLocalEnumCreateAndDelete)
{
  DIOSTREAMENUMDEVICES* enumdevices = GEN_DIOFACTORY.CreateStreamEnumDevices(DIOSTREAMENUMTYPE_BLUETOOTH_LOCAL);

  ASSERT_NE(enumdevices, (DIOSTREAMENUMDEVICES*)NULL);
  EXPECT_FALSE(enumdevices->IsSearching());
  EXPECT_TRUE(GEN_DIOFACTORY.DeleteStreamEnumDevices(enumdevices));
}


TEST(DIOFACTORY, BluetoothRemoteEnumFollowsClassicFeature)
{
  DIOSTREAMENUMDEVICES* enumdevices = GEN_DIOFACTORY.CreateStreamEnumDevices(DIOSTREAMENUMTYPE_BLUETOOTH_REMOTE);

  #ifdef DIO_STREAMBLUETOOTH_ACTIVE
  ASSERT_NE(enumdevices, (DIOSTREAMENUMDEVICES*)NULL);
  EXPECT_FALSE(enumdevices->IsSearching());
  EXPECT_TRUE(GEN_DIOFACTORY.DeleteStreamEnumDevices(enumdevices));
  #else
  EXPECT_EQ(enumdevices, (DIOSTREAMENUMDEVICES*)NULL);
  #endif
}


#ifdef DIO_STREAMBLUETOOTHLE_ACTIVE
TEST(DIOFACTORY, BluetoothLEStreamCreateAndDelete)
{
  DIOSTREAMBLUETOOTHLECONFIG config;
  DIOSTREAM*                 stream;

  stream = GEN_DIOFACTORY.CreateStreamIO(&config);
  DIOSTREAMBLUETOOTHLE* streamle;

  ASSERT_NE(stream, (DIOSTREAM*)NULL);
  EXPECT_EQ(stream->GetType(), DIOSTREAMTYPE_BLUETOOTHLE);

  streamle = (DIOSTREAMBLUETOOTHLE*)stream;
  EXPECT_EQ(streamle->GetConfig(), (DIOSTREAMCONFIG*)&config);
  EXPECT_TRUE(GEN_DIOFACTORY.DeleteStreamIO(stream));
}
#endif


TEST(DIOFACTORY, BluetoothClassicStreamCreateAndDelete)
{
  DIOSTREAMBLUETOOTHCONFIG config;
  DIOSTREAM*               stream;

  stream = GEN_DIOFACTORY.CreateStreamIO(&config);
  ASSERT_NE(stream, (DIOSTREAM*)NULL);
  EXPECT_EQ(stream->GetType(), DIOSTREAMTYPE_BLUETOOTH);
  EXPECT_TRUE(GEN_DIOFACTORY.DeleteStreamIO(stream));
}


TEST(DIOFACTORY, BluetoothDeleteNull)
{
  EXPECT_FALSE(GEN_DIOFACTORY.DeleteStreamIO(NULL));
  EXPECT_FALSE(GEN_DIOFACTORY.DeleteStreamEnumDevices(NULL));
}


}
#endif
#endif
#endif
