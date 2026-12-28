/**-------------------------------------------------------------------------------------------------------------------
*
* @file       UnitTests_DataIO_DIOStreamBluetooth.cpp
*
* @brief      DataIO unit tests for Bluetooth classic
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
#include "XTimer.h"
#include "XSleep.h"

#include "DIOFactory.h"
#include "DIOStream.h"
#include "DIOStreamEnumDevices.h"
#include "DIOStreamBluetoothConfig.h"
#include "DIOStreamBluetoothLocalEnumDevices.h"
#include "DIOStreamBluetoothRemoteEnumDevices.h"

#endif


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/

#ifdef GOOGLETEST_ACTIVE
#if defined(LINUX) || defined(WINDOWS) || defined(ANDROID)
#ifdef DIO_STREAMBLUETOOTH_ACTIVE
namespace TEST_DIOSTREAMBLUETOOTH
{


TEST(DIOSTREAMBLUETOOTHLOCALENUMDEVICES, SearchSkipsWithoutAdapter)
{
  DIOSTREAMENUMDEVICES* enumdevices = GEN_DIOFACTORY.CreateStreamEnumDevices(DIOSTREAMENUMTYPE_BLUETOOTH_LOCAL);
  ASSERT_NE(enumdevices, (DIOSTREAMENUMDEVICES*)NULL);

  if(!enumdevices->Search() || (enumdevices->GetDevices()->GetSize() == 0))
    {
      EXPECT_TRUE(GEN_DIOFACTORY.DeleteStreamEnumDevices(enumdevices));
      GTEST_SKIP() << "Bluetooth local enum requires a local adapter";
    }

  EXPECT_GT(enumdevices->GetDevices()->GetSize(), (XDWORD)0);
  EXPECT_TRUE(GEN_DIOFACTORY.DeleteStreamEnumDevices(enumdevices));
}


TEST(DIOSTREAMBLUETOOTHREMOTEENUMDEVICES, SearchSkipsWithoutAdapter)
{
  DIOSTREAMENUMDEVICES* enumdevices = GEN_DIOFACTORY.CreateStreamEnumDevices(DIOSTREAMENUMTYPE_BLUETOOTH_REMOTE);
  ASSERT_NE(enumdevices, (DIOSTREAMENUMDEVICES*)NULL);

  if(!enumdevices->Search())
    {
      EXPECT_FALSE(enumdevices->IsSearching());
      EXPECT_TRUE(GEN_DIOFACTORY.DeleteStreamEnumDevices(enumdevices));
      GTEST_SKIP() << "Bluetooth remote enum requires a local adapter";
    }

  if(enumdevices->IsSearching())
    {
      GEN_XSLEEP.MilliSeconds(500);
      EXPECT_TRUE(enumdevices->StopSearch(true));
    }

  EXPECT_FALSE(enumdevices->IsSearching());

  EXPECT_TRUE(GEN_DIOFACTORY.DeleteStreamEnumDevices(enumdevices));
}


#ifdef LINUX
TEST(DIOSTREAMBLUETOOTHREMOTEENUMDEVICES, StopSearchReturnsQuickly)
{
  DIOSTREAMENUMDEVICES* enumdevices = GEN_DIOFACTORY.CreateStreamEnumDevices(DIOSTREAMENUMTYPE_BLUETOOTH_REMOTE);
  XTIMER*               timer       = GEN_XFACTORY.CreateTimer();

  ASSERT_NE(enumdevices, (DIOSTREAMENUMDEVICES*)NULL);
  ASSERT_NE(timer, (XTIMER*)NULL);

  if(!enumdevices->Search())
    {
      GEN_XFACTORY.DeleteTimer(timer);
      EXPECT_TRUE(GEN_DIOFACTORY.DeleteStreamEnumDevices(enumdevices));
      GTEST_SKIP() << "Bluetooth remote enum requires a local adapter";
    }

  timer->Reset();
  if(enumdevices->IsSearching()) EXPECT_TRUE(enumdevices->StopSearch(true));
  EXPECT_LT(timer->GetMeasureSeconds(), (XQWORD)5);
  EXPECT_FALSE(enumdevices->IsSearching());

  GEN_XFACTORY.DeleteTimer(timer);
  EXPECT_TRUE(GEN_DIOFACTORY.DeleteStreamEnumDevices(enumdevices));
}
#endif


#if defined(WINDOWS) || defined(ANDROID)
TEST(DIOSTREAMBLUETOOTH, ServerCloseUnblocksAccept)
{
  DIOSTREAMENUMDEVICES* enumdevices = GEN_DIOFACTORY.CreateStreamEnumDevices(DIOSTREAMENUMTYPE_BLUETOOTH_LOCAL);
  DIOSTREAMBLUETOOTHCONFIG config;
  DIOSTREAM*               stream;
  XTIMER*                  timer;

  ASSERT_NE(enumdevices, (DIOSTREAMENUMDEVICES*)NULL);

  if(!enumdevices->Search() || (enumdevices->GetDevices()->GetSize() == 0))
    {
      EXPECT_TRUE(GEN_DIOFACTORY.DeleteStreamEnumDevices(enumdevices));
      GTEST_SKIP() << "Bluetooth server close requires a local radio";
    }

  EXPECT_TRUE(GEN_DIOFACTORY.DeleteStreamEnumDevices(enumdevices));

  config.SetMode(DIOSTREAMMODE_SERVER);
  stream = GEN_DIOFACTORY.CreateStreamIO(&config);
  ASSERT_NE(stream, (DIOSTREAM*)NULL);
  ASSERT_TRUE(stream->SetConfig(&config));

  if(!stream->Open())
    {
      EXPECT_TRUE(GEN_DIOFACTORY.DeleteStreamIO(stream));
      GTEST_SKIP() << "Bluetooth server open requires a local radio";
    }

  GEN_XSLEEP.MilliSeconds(200);

  timer = GEN_XFACTORY.CreateTimer();
  ASSERT_NE(timer, (XTIMER*)NULL);
  timer->Reset();
  EXPECT_TRUE(stream->Close());
  EXPECT_LT(timer->GetMeasureSeconds(), (XQWORD)5);
  GEN_XFACTORY.DeleteTimer(timer);

  EXPECT_TRUE(GEN_DIOFACTORY.DeleteStreamIO(stream));
}
#endif


}
#endif
#endif
#endif
