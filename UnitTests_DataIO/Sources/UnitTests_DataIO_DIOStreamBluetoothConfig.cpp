/**-------------------------------------------------------------------------------------------------------------------
*
* @file       UnitTests_DataIO_DIOStreamBluetoothConfig.cpp
*
* @brief      DataIO unit tests for DIOSTREAMBLUETOOTHCONFIG (no radio)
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

#include "DIOMAC.h"
#include "DIOStreamBluetoothConfig.h"

#endif


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/

#ifdef GOOGLETEST_ACTIVE
#if defined(LINUX) || defined(WINDOWS) || defined(ANDROID)
#if defined(DIO_STREAMBLUETOOTH_ACTIVE) || defined(DIO_STREAMBLUETOOTHLE_ACTIVE)
namespace TEST_DIOSTREAMBLUETOOTHCONFIG
{


TEST(DIOSTREAMBLUETOOTHCONFIG, Defaults)
{
  DIOSTREAMBLUETOOTHCONFIG config;

  EXPECT_EQ(config.GetType(), DIOSTREAMTYPE_BLUETOOTH);
  EXPECT_EQ(config.GetDeviceSelect(), -1);
  EXPECT_EQ(config.GetRemoteChannel(), 0);
  EXPECT_TRUE(config.GetLocalMAC()->IsZero());
  EXPECT_TRUE(config.GetRemoteMAC()->IsZero());
  EXPECT_TRUE(config.GetPIN()->IsEmpty());
  EXPECT_EQ(config.GetServerPropertys(0), (void*)NULL);
  EXPECT_EQ(config.GetServerPropertys(1), (void*)NULL);
  EXPECT_EQ(config.GetServerPropertys(2), (void*)NULL);
  EXPECT_EQ(config.GetServerPropertys(-1), (void*)NULL);
  EXPECT_EQ(config.GetServerPropertys(3), (void*)NULL);
}


TEST(DIOSTREAMBLUETOOTHCONFIG, DeviceChannelMACAndPIN)
{
  DIOSTREAMBLUETOOTHCONFIG config;
  XSTRING                  localmac(_L("11:22:33:44:55:66"));
  XSTRING                  remotemac(_L("AA:BB:CC:DD:EE:FF"));
  XSTRING                  localout;
  XSTRING                  remoteout;

  EXPECT_TRUE(config.SetDeviceSelect(1));
  EXPECT_EQ(config.GetDeviceSelect(), 1);

  EXPECT_TRUE(config.SetRemoteChannel(4));
  EXPECT_EQ(config.GetRemoteChannel(), 4);

  EXPECT_TRUE(config.GetLocalMAC()->Set(localmac));
  EXPECT_TRUE(config.GetRemoteMAC()->Set(remotemac));
  EXPECT_TRUE(config.GetLocalMAC()->GetXString(localout));
  EXPECT_TRUE(config.GetRemoteMAC()->GetXString(remoteout));
  EXPECT_EQ(localout.Compare(_L("11:22:33:44:55:66"), true), 0);
  EXPECT_EQ(remoteout.Compare(_L("AA:BB:CC:DD:EE:FF"), true), 0);

  config.GetPIN()->Set(_L("1234"));
  EXPECT_EQ(config.GetPIN()->Compare(_L("1234")), 0);
}


}
#endif
#endif
#endif
