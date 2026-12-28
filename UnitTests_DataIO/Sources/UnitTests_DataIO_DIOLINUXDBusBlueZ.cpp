/**-------------------------------------------------------------------------------------------------------------------
*
* @file       UnitTests_DataIO_DIOLINUXDBusBlueZ.cpp
*
* @brief      DataIO unit tests for DIOLINUXDBUSBLUEZ (Linux only)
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

#ifdef LINUX
#ifdef LINUX_DIO_DBUS_ACTIVE

#include "XString.h"
#include "XVector.h"
#include "XSleep.h"
#include "XVariant.h"
#include "XBuffer.h"

#include "DIOLINUXDBus.h"
#include "DIOLINUXDBusBlueZ.h"

#endif
#endif


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/

#ifdef GOOGLETEST_ACTIVE
#ifdef LINUX
#ifdef LINUX_DIO_DBUS_ACTIVE
namespace TEST_DIOLINUXDBUSBLUEZ
{


TEST(DIOLINUXDBUSBLUEZ, DeviceIsClassicKeepsClassAndRejectsRandomLE)
{
  DIOLINUXDBUS_PROPERTIES classic;
  DIOLINUXDBUS_PROPERTIES randomle;
  XVARIANT                value;

  value = (XDWORD)0x240404;
  classic.Add(NL("Class"), value);
  EXPECT_TRUE(DIOLINUXDBUSBLUEZ::Device_IsClassic(&classic));

  value = NL("random");
  randomle.Add(NL("AddressType"), value);
  EXPECT_FALSE(DIOLINUXDBUSBLUEZ::Device_IsClassic(&randomle));
}


TEST(DIOLINUXDBUSBLUEZ, AgentSetPINKeepsValueWithoutBus)
{
  XSTRING pin(_L("1234"));

  EXPECT_TRUE(DIOLINUXDBUSBLUEZ_AGENT::GetInstance().SetPIN(pin));
  EXPECT_TRUE(DIOLINUXDBUSBLUEZ_AGENT::GetInstance().ClearPIN());
}


TEST(DIOLINUXDBUSBLUEZ, DeviceIsLEFiltersClassicAndKeepsAdvertising)
{
  DIOLINUXDBUS_PROPERTIES classic;
  DIOLINUXDBUS_PROPERTIES randomle;
  DIOLINUXDBUS_PROPERTIES advertising;
  XVARIANT                value;
  XBUFFER                 data;
  XBUFFER                 payload;
  XVARIANT                dict;
  XVARIANT                key;
  XBYTE                   bytes[2] = { 0xAA, 0xBB };

  value = (XDWORD)0x240404;
  classic.Add(NL("Class"), value);
  value = (int)-40;
  classic.Add(NL("RSSI"), value);
  EXPECT_FALSE(DIOLINUXDBUSBLUEZ::Device_IsLE(&classic));

  value = NL("random");
  randomle.Add(NL("AddressType"), value);
  EXPECT_TRUE(DIOLINUXDBUSBLUEZ::Device_IsLE(&randomle));

  payload.Add(bytes, 2);
  dict.SetAsMultiple();
  key = (XDWORD)0x0001;
  value = payload;
  dict.Multiple_Add(key);
  dict.Multiple_Add(value);
  advertising.Add(NL("ManufacturerData"), dict);

  EXPECT_TRUE(DIOLINUXDBUSBLUEZ::Device_IsLE(&advertising));
  EXPECT_TRUE(DIOLINUXDBUSBLUEZ::Device_FillAdvertising(&advertising, data));
  ASSERT_EQ(data.GetSize(), (XDWORD)2);
  EXPECT_EQ(data.GetByte(0), (XBYTE)0xAA);
  EXPECT_EQ(data.GetByte(1), (XBYTE)0xBB);
}


TEST(DIOLINUXDBUSBLUEZ, IniWithoutBlueZOrAdapter)
{
  DIOLINUXDBUSBLUEZ dbusbluez;
  DIOLINUXDBUS  dbus;
  bool          hasowner = false;

  if(!dbus.Ini(DBUS_BUS_SYSTEM))
    {
      GTEST_SKIP() << "System DBus is not available";
    }

  dbus.NameHasOwner(NL("org.bluez"), hasowner);
  dbus.End();

  if(!hasowner)
    {
      EXPECT_FALSE(dbusbluez.Ini());
      EXPECT_FALSE(dbusbluez.IsAvailable());
      return;
    }

  if(!dbusbluez.Ini())
    {
      GTEST_SKIP() << "BlueZ is present but no adapter is available";
    }

  EXPECT_TRUE(dbusbluez.IsAvailable());

  XSTRING adapterpath;
  EXPECT_TRUE(dbusbluez.GetAdapterPath(adapterpath));
  EXPECT_FALSE(adapterpath.IsEmpty());

  XSTRING address;
  XSTRING name;
  EXPECT_TRUE(dbusbluez.Adapter_GetAddress(address));
  EXPECT_FALSE(address.IsEmpty());
  EXPECT_TRUE(dbusbluez.Adapter_GetName(name));

  dbusbluez.End();
}


TEST(DIOLINUXDBUSBLUEZ, DiscoveryWhenAdapterExists)
{
  DIOLINUXDBUSBLUEZ                    dbusbluez;
  XVECTOR<DIOLINUXDBUSBLUEZ_DEVICE*>   devices;

  if(!dbusbluez.Ini())
    {
      GTEST_SKIP() << "BlueZ adapter is not available";
    }

  EXPECT_TRUE(dbusbluez.Adapter_SetDiscoveryFilterLE());
  EXPECT_TRUE(dbusbluez.Adapter_StartDiscovery());
  GEN_XSLEEP.MilliSeconds(500);
  EXPECT_TRUE(dbusbluez.GetDevices(&devices));
  EXPECT_TRUE(dbusbluez.Adapter_StopDiscovery());

  devices.DeleteContents();
  devices.DeleteAll();
  dbusbluez.End();
}


TEST(DIOLINUXDBUSBLUEZ, ClassicDiscoveryWhenAdapterExists)
{
  DIOLINUXDBUSBLUEZ                    dbusbluez;
  XVECTOR<DIOLINUXDBUSBLUEZ_DEVICE*>   devices;
  XVECTOR<DIOLINUXDBUSBLUEZ_DEVICE*>   adapters;

  if(!dbusbluez.Ini())
    {
      GTEST_SKIP() << "BlueZ adapter is not available";
    }

  EXPECT_TRUE(dbusbluez.GetAdapters(&adapters));
  EXPECT_GT(adapters.GetSize(), (XDWORD)0);
  EXPECT_TRUE(dbusbluez.Adapter_StartDiscoveryBR());
  GEN_XSLEEP.MilliSeconds(500);
  EXPECT_TRUE(dbusbluez.GetClassicDevices(&devices));
  EXPECT_TRUE(dbusbluez.Adapter_StopDiscovery());

  adapters.DeleteContents();
  adapters.DeleteAll();
  devices.DeleteContents();
  devices.DeleteAll();
  dbusbluez.End();
}


}
#endif
#endif
#endif
