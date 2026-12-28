/**-------------------------------------------------------------------------------------------------------------------
*
* @file       UnitTests_DataIO_DIOLINUXDBus.cpp
*
* @brief      DataIO unit tests for DIOLINUXDBUS (Linux only)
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
#include "XVariant.h"
#include "XBuffer.h"
#include "XVector.h"

#include "DIOLINUXDBus.h"

#endif
#endif


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/

#ifdef GOOGLETEST_ACTIVE
#ifdef LINUX
#ifdef LINUX_DIO_DBUS_ACTIVE
namespace TEST_DIOLINUXDBUS
{


TEST(DIOLINUXDBUS, PropertiesAddAndGet)
{
  DIOLINUXDBUS_PROPERTIES properties;
  XVARIANT                value;
  XVARIANT                read;
  XSTRING                 text;
  bool                    flag = false;
  int                     rssi = 0;

  value = NL("BlueZ");
  EXPECT_TRUE(properties.Add(NL("Name"), value));

  value = true;
  EXPECT_TRUE(properties.Add(NL("Powered"), value));

  value = (int)-42;
  EXPECT_TRUE(properties.Add(NL("RSSI"), value));

  EXPECT_EQ(properties.GetSize(), (XDWORD)3);
  EXPECT_TRUE(properties.IsExist(NL("Name")));
  EXPECT_TRUE(properties.Get(NL("Name"), text));
  EXPECT_EQ(text.Compare(NL("BlueZ")), 0);

  EXPECT_TRUE(properties.Get(NL("Powered"), flag));
  EXPECT_TRUE(flag);

  EXPECT_TRUE(properties.Get(NL("RSSI"), rssi));
  EXPECT_EQ(rssi, -42);

  EXPECT_TRUE(properties.Get(NL("Name"), read));
  EXPECT_TRUE(properties.DeleteAll());
  EXPECT_EQ(properties.GetSize(), (XDWORD)0);
}


TEST(DIOLINUXDBUS, ManagedObjectInterfaces)
{
  DIOLINUXDBUS_MANAGEDOBJECT object;
  DIOLINUXDBUS_INTERFACE*    iface = GEN_NEW DIOLINUXDBUS_INTERFACE();
  XVARIANT                   value;

  ASSERT_NE(iface, (DIOLINUXDBUS_INTERFACE*)NULL);

  object.GetPath()->Set(NL("/org/bluez/hci0"));
  iface->GetName()->Set(NL("org.bluez.Adapter1"));

  value = true;
  iface->GetProperties()->Add(NL("Powered"), value);
  object.GetInterfaces()->Add(iface);

  EXPECT_EQ(object.GetPath()->Compare(NL("/org/bluez/hci0")), 0);
  EXPECT_NE(object.GetInterface(NL("org.bluez.Adapter1")), (DIOLINUXDBUS_INTERFACE*)NULL);
  EXPECT_NE(object.GetProperties(NL("org.bluez.Adapter1")), (DIOLINUXDBUS_PROPERTIES*)NULL);
  EXPECT_TRUE(object.GetProperties(NL("org.bluez.Adapter1"))->IsExist(NL("Powered")));
  EXPECT_EQ(object.GetInterface(NL("org.bluez.Device1")), (DIOLINUXDBUS_INTERFACE*)NULL);

  EXPECT_TRUE(object.DeleteAllInterfaces());
}


TEST(DIOLINUXDBUS, IniSystemBusAndNameHasOwner)
{
  DIOLINUXDBUS dbus;
  bool         hasowner = false;
  bool         bluez    = false;

  if(!dbus.Ini(DBUS_BUS_SYSTEM))
    {
      GTEST_SKIP() << "System DBus is not available";
    }

  EXPECT_TRUE(dbus.IsConnected());
  EXPECT_NE(dbus.GetConnectionName(), (XSTRING*)NULL);
  EXPECT_FALSE(dbus.GetConnectionName()->IsEmpty());

  EXPECT_TRUE(dbus.NameHasOwner(NL("org.freedesktop.DBus"), hasowner));
  EXPECT_TRUE(hasowner);

  EXPECT_TRUE(dbus.NameHasOwner(NL("org.bluez"), bluez));

  EXPECT_TRUE(dbus.Signal_Add(NL("org.freedesktop.DBus"), NL("NameOwnerChanged")));
  EXPECT_TRUE(dbus.Signal_IsTypeAdd(NL("org.freedesktop.DBus")));

  EXPECT_TRUE(dbus.End());
  EXPECT_FALSE(dbus.IsConnected());
}


TEST(DIOLINUXDBUS, CallListNames)
{
  DIOLINUXDBUS         dbus;
  DIOLINUXDBUS_MESSAGE message;
  DIOLINUXDBUS_MESSAGE reply;
  XVECTOR<XSTRING*>    names;
  bool                 founddbus = false;

  if(!dbus.Ini(DBUS_BUS_SYSTEM))
    {
      GTEST_SKIP() << "System DBus is not available";
    }

  message.GetDestination()->Set(NL("org.freedesktop.DBus"));
  message.GetPath()->Set(NL("/org/freedesktop/DBus"));
  message.GetIFace()->Set(NL("org.freedesktop.DBus"));
  message.GetMethod()->Set(NL("ListNames"));

  ASSERT_TRUE(message.Create());
  ASSERT_TRUE(dbus.CallMethod(message, reply));
  EXPECT_TRUE(reply.GetResult(names));
  EXPECT_GT(names.GetSize(), (XDWORD)0);

  for(XDWORD c=0; c<names.GetSize(); c++)
    {
      if(names.Get(c) && (names.Get(c)->Compare(NL("org.freedesktop.DBus")) == 0)) founddbus = true;
    }

  EXPECT_TRUE(founddbus);

  names.DeleteContents();
  names.DeleteAll();
  reply.Delete();
  message.Delete();
  dbus.End();
}


TEST(DIOLINUXDBUS, FlattenDictBuffersFromManufacturerData)
{
  XVARIANT dict;
  XVARIANT key;
  XVARIANT value;
  XBUFFER  payload;
  XBUFFER  flat;
  XBYTE    bytes[3] = { 0x01, 0x02, 0x03 };

  payload.Add(bytes, 3);

  dict.SetAsMultiple();
  key = (XDWORD)0x004C;
  value = payload;
  dict.Multiple_Add(key);
  dict.Multiple_Add(value);

  EXPECT_TRUE(DIOLINUXDBUS::FlattenDictBuffers(dict, flat));
  ASSERT_EQ(flat.GetSize(), (XDWORD)3);
  EXPECT_EQ(flat.GetByte(0), (XBYTE)0x01);
  EXPECT_EQ(flat.GetByte(1), (XBYTE)0x02);
  EXPECT_EQ(flat.GetByte(2), (XBYTE)0x03);
}


TEST(DIOLINUXDBUS, PropertiesGetIdOnBusDriver)
{
  DIOLINUXDBUS dbus;
  XVARIANT     result;
  XSTRING      text;

  if(!dbus.Ini(DBUS_BUS_SYSTEM))
    {
      GTEST_SKIP() << "System DBus is not available";
    }

  if(dbus.Properties_Get(NL("org.freedesktop.DBus"), NL("/org/freedesktop/DBus"), NL("org.freedesktop.DBus"), NL("Features"), result))
    {
      EXPECT_NE(result.GetType(), XVARIANT_TYPE_NULL);
    }
   else
    {
      DIOLINUXDBUS_MESSAGE message;
      DIOLINUXDBUS_MESSAGE reply;

      message.GetDestination()->Set(NL("org.freedesktop.DBus"));
      message.GetPath()->Set(NL("/org/freedesktop/DBus"));
      message.GetIFace()->Set(NL("org.freedesktop.DBus"));
      message.GetMethod()->Set(NL("GetId"));

      ASSERT_TRUE(message.Create());
      ASSERT_TRUE(dbus.CallMethod(message, reply));
      EXPECT_TRUE(reply.GetResult(text));
      EXPECT_FALSE(text.IsEmpty());

      reply.Delete();
      message.Delete();
    }

  dbus.End();
}


}
#endif
#endif
#endif
