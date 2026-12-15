/**-------------------------------------------------------------------------------------------------------------------
*
* @file       UnitTests_XUtils_XSerializationMethodMsgPack.cpp
*
* @class      UNITTESTS_XUTILS_XSERIALIZATIONMETHODMSGPACK
* @brief      XUtils unit tests for XSerializationMethodMsgPack class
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

#include "UnitTests_XUtils_XSerializationMethodMsgPack.h"

#ifdef GOOGLETEST_ACTIVE
#include "gtest/gtest.h"
#endif

#include "XSerializationMethodMsgPack.h"
#include "XSerializable.h"
#include "XBuffer.h"
#include "XString.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


#ifdef GOOGLETEST_ACTIVE
#ifdef XSERIALIZABLE_MSGPACK_ACTIVE
namespace TEST_XSERIALIZATIONMETHODMSGPACK
{


class TESTMSGPACKSENSOR : public XSERIALIZABLE
{
  public:
    TESTMSGPACKSENSOR() : temperature(0.0f), humidity(0), active(false) {}
    virtual ~TESTMSGPACKSENSOR() {}

    float    GetTemperature()                 { return temperature; }
    void     SetTemperature(float value)      { temperature = value; }

    int      GetHumidity()                    { return humidity; }
    void     SetHumidity(int value)           { humidity = value; }

    bool     GetActive()                      { return active; }
    void     SetActive(bool value)            { active = value; }

    XSTRING& GetLabel()                       { return label; }
    void     SetLabel(XCHAR* value)           { label = value; }

    virtual bool Serialize()
    {
      Primitive_Add<float>(temperature, _L("temperature"));
      Primitive_Add<int>(humidity, _L("humidity"));
      Primitive_Add<bool>(active, _L("active"));
      Primitive_Add<XSTRING*>(&label, _L("label"));
      return true;
    }

    virtual bool Deserialize()
    {
      Primitive_Extract<float>(temperature, _L("temperature"));
      Primitive_Extract<int>(humidity, _L("humidity"));
      Primitive_Extract<bool>(active, _L("active"));
      Primitive_Extract<XSTRING>(label, _L("label"));
      return true;
    }

  private:
    float   temperature;
    int     humidity;
    bool    active;
    XSTRING label;
};


class TESTMSGPACKSENSORV2 : public XSERIALIZABLE
{
  public:
    TESTMSGPACKSENSORV2() : temperature(0.0f), humidity(0), active(false), pressure(0) {}
    virtual ~TESTMSGPACKSENSORV2() {}

    virtual bool Serialize()
    {
      Primitive_Add<float>(temperature, _L("temperature"));
      Primitive_Add<int>(humidity, _L("humidity"));
      Primitive_Add<bool>(active, _L("active"));
      Primitive_Add<XSTRING*>(&label, _L("label"));
      Primitive_Add<int>(pressure, _L("pressure"));
      return true;
    }

    virtual bool Deserialize()
    {
      Primitive_Extract<float>(temperature, _L("temperature"));
      Primitive_Extract<int>(humidity, _L("humidity"));
      Primitive_Extract<bool>(active, _L("active"));
      Primitive_Extract<XSTRING>(label, _L("label"));
      Primitive_Extract<int>(pressure, _L("pressure"));
      return true;
    }

    float   temperature;
    int     humidity;
    bool    active;
    XSTRING label;
    int     pressure;
};


TEST(UNITTESTS_XSERIALIZATIONMETHODMSGPACK_CLASSNAME, AddFailsWithoutBuffer)
{
  XSERIALIZATIONMETHODMSGPACK method;

  EXPECT_FALSE(method.Add((int)1, _L("value")));
}


TEST(UNITTESTS_XSERIALIZATIONMETHODMSGPACK_CLASSNAME, ConstructorDefaultsBufferDataToNull)
{
  XSERIALIZATIONMETHODMSGPACK method;

  EXPECT_EQ((void*)NULL, (void*)method.GetBufferData());
}


TEST(UNITTESTS_XSERIALIZATIONMETHODMSGPACK_CLASSNAME, SetGetBufferDataRoundTrips)
{
  XSERIALIZATIONMETHODMSGPACK method;
  XBUFFER                     buffer;

  method.SetBufferData(&buffer);
  EXPECT_EQ((void*)&buffer, (void*)method.GetBufferData());
}


TEST(UNITTESTS_XSERIALIZATIONMETHODMSGPACK_CLASSNAME, RoundTripNamedFields)
{
  TESTMSGPACKSENSOR source;
  TESTMSGPACKSENSOR target;
  XBUFFER           buffer;

  source.SetTemperature(21.5f);
  source.SetHumidity(55);
  source.SetActive(true);
  source.SetLabel(_L("room-a"));

  XSERIALIZATIONMETHOD* writer = XSERIALIZABLE::CreateInstanceMsgPack(buffer);
  ASSERT_TRUE(writer != NULL);
  EXPECT_TRUE(source.DoSerialize(writer));
  GEN_DELETE writer;

  ASSERT_GT(buffer.GetSize(), 0u);

  XSERIALIZATIONMETHOD* reader = XSERIALIZABLE::CreateInstanceMsgPack(buffer);
  ASSERT_TRUE(reader != NULL);
  EXPECT_TRUE(target.DoDeserialize(reader));
  GEN_DELETE reader;

  EXPECT_FLOAT_EQ(target.GetTemperature(), 21.5f);
  EXPECT_EQ(target.GetHumidity(), 55);
  EXPECT_TRUE(target.GetActive());
  EXPECT_EQ(target.GetLabel().Compare(_L("room-a")), 0);
}


TEST(UNITTESTS_XSERIALIZATIONMETHODMSGPACK_CLASSNAME, MissingFieldKeepsLocalValue)
{
  TESTMSGPACKSENSOR   source;
  TESTMSGPACKSENSORV2 target;
  XBUFFER             buffer;

  source.SetTemperature(18.0f);
  source.SetHumidity(40);
  source.SetActive(false);
  source.SetLabel(_L("garage"));

  target.pressure = 42;

  XSERIALIZATIONMETHOD* writer = XSERIALIZABLE::CreateInstanceMsgPack(buffer);
  ASSERT_TRUE(writer != NULL);
  EXPECT_TRUE(source.DoSerialize(writer));
  GEN_DELETE writer;

  XSERIALIZATIONMETHOD* reader = XSERIALIZABLE::CreateInstanceMsgPack(buffer);
  ASSERT_TRUE(reader != NULL);
  EXPECT_TRUE(target.DoDeserialize(reader));
  GEN_DELETE reader;

  EXPECT_FLOAT_EQ(target.temperature, 18.0f);
  EXPECT_EQ(target.humidity, 40);
  EXPECT_EQ(target.pressure, 42);
}


TEST(UNITTESTS_XSERIALIZATIONMETHODMSGPACK_CLASSNAME, UnknownFieldIsIgnoredByOlderReader)
{
  TESTMSGPACKSENSORV2 source;
  TESTMSGPACKSENSOR   target;
  XBUFFER             buffer;

  source.temperature = 12.25f;
  source.humidity    = 33;
  source.active      = true;
  source.label       = _L("lab");
  source.pressure    = 1013;

  XSERIALIZATIONMETHOD* writer = XSERIALIZABLE::CreateInstanceMsgPack(buffer);
  ASSERT_TRUE(writer != NULL);
  EXPECT_TRUE(source.DoSerialize(writer));
  GEN_DELETE writer;

  XSERIALIZATIONMETHOD* reader = XSERIALIZABLE::CreateInstanceMsgPack(buffer);
  ASSERT_TRUE(reader != NULL);
  EXPECT_TRUE(target.DoDeserialize(reader));
  GEN_DELETE reader;

  EXPECT_FLOAT_EQ(target.GetTemperature(), 12.25f);
  EXPECT_EQ(target.GetHumidity(), 33);
  EXPECT_TRUE(target.GetActive());
  EXPECT_EQ(target.GetLabel().Compare(_L("lab")), 0);
}


TEST(UNITTESTS_XSERIALIZATIONMETHODMSGPACK_CLASSNAME, NestedStructRoundTrip)
{
  class TESTINNER : public XSERIALIZABLE
  {
    public:
      TESTINNER() : value(0) {}
      virtual ~TESTINNER() {}

      virtual bool Serialize()
      {
        Primitive_Add<int>(value, _L("value"));
        return true;
      }

      virtual bool Deserialize()
      {
        Primitive_Extract<int>(value, _L("value"));
        return true;
      }

      int value;
  };

  class TESTOUTER : public XSERIALIZABLE
  {
    public:
      TESTOUTER() {}
      virtual ~TESTOUTER() {}

      virtual bool Serialize()
      {
        Class_Add<TESTINNER>(&inner, _L("inner"));
        return true;
      }

      virtual bool Deserialize()
      {
        Class_Extract<TESTINNER>(&inner, _L("inner"));
        return true;
      }

      TESTINNER inner;
  };

  TESTOUTER source;
  TESTOUTER target;
  XBUFFER   buffer;

  source.inner.value = 77;

  XSERIALIZATIONMETHOD* writer = XSERIALIZABLE::CreateInstanceMsgPack(buffer);
  ASSERT_TRUE(writer != NULL);
  EXPECT_TRUE(source.DoSerialize(writer));
  GEN_DELETE writer;

  XSERIALIZATIONMETHOD* reader = XSERIALIZABLE::CreateInstanceMsgPack(buffer);
  ASSERT_TRUE(reader != NULL);
  EXPECT_TRUE(target.DoDeserialize(reader));
  GEN_DELETE reader;

  EXPECT_EQ(target.inner.value, 77);
}


}
#endif
#endif
