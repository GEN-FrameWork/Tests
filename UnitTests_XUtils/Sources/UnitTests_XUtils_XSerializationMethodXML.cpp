/**-------------------------------------------------------------------------------------------------------------------
*
* @file       UnitTests_XUtils_XSerializationMethodXML.cpp
*
* @class      UNITTESTS_XUTILS_XSERIALIZATIONMETHODXML
* @brief      XUtils unit tests for XSerializationMethodXML class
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

#include "UnitTests_XUtils_XSerializationMethodXML.h"

#ifdef GOOGLETEST_ACTIVE
#include "gtest/gtest.h"
#endif

#include "XSerializationMethodXML.h"
#include "XSerializable.h"
#include "XFileXML.h"
#include "XString.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


#ifdef GOOGLETEST_ACTIVE
#ifdef XSERIALIZABLE_XML_ACTIVE
namespace TEST_XSERIALIZATIONMETHODXML
{


class TESTXMLSENSOR : public XSERIALIZABLE
{
  public:
    TESTXMLSENSOR() : temperature(0.0f), humidity(0), active(false) {}
    virtual ~TESTXMLSENSOR() {}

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


class TESTXMLSENSORV2 : public XSERIALIZABLE
{
  public:
    TESTXMLSENSORV2() : temperature(0.0f), humidity(0), active(false), pressure(0) {}
    virtual ~TESTXMLSENSORV2() {}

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


TEST(UNITTESTS_XSERIALIZATIONMETHODXML_CLASSNAME, AddFailsWithoutFileXML)
{
  XSERIALIZATIONMETHODXML method;

  EXPECT_FALSE(method.Add((int)1, _L("value")));
}


TEST(UNITTESTS_XSERIALIZATIONMETHODXML_CLASSNAME, ConstructorDefaultsFileXMLToNull)
{
  XSERIALIZATIONMETHODXML method;

  EXPECT_EQ((void*)NULL, (void*)method.GetFileXML());
  EXPECT_EQ((void*)NULL, (void*)method.GetActualElement());
}


TEST(UNITTESTS_XSERIALIZATIONMETHODXML_CLASSNAME, CreateInstanceBuildsRootElement)
{
  XFILEXML fileXML;

  XSERIALIZATIONMETHOD* method = XSERIALIZABLE::CreateInstance(fileXML);
  ASSERT_TRUE(method != NULL);
  ASSERT_TRUE(fileXML.GetRoot() != NULL);
  EXPECT_EQ(fileXML.GetRoot()->GetName().Compare(XSERIALIZATIONMETHODXML_ROOTNAME), 0);

  GEN_DELETE method;
}


TEST(UNITTESTS_XSERIALIZATIONMETHODXML_CLASSNAME, RoundTripNamedFields)
{
  TESTXMLSENSOR source;
  TESTXMLSENSOR target;
  XFILEXML      fileXML;

  source.SetTemperature(21.5f);
  source.SetHumidity(55);
  source.SetActive(true);
  source.SetLabel(_L("room-a"));

  XSERIALIZATIONMETHOD* writer = XSERIALIZABLE::CreateInstance(fileXML);
  ASSERT_TRUE(writer != NULL);
  EXPECT_TRUE(source.DoSerialize(writer));
  GEN_DELETE writer;

  XSERIALIZATIONMETHOD* reader = XSERIALIZABLE::CreateInstance(fileXML);
  ASSERT_TRUE(reader != NULL);
  EXPECT_TRUE(target.DoDeserialize(reader));
  GEN_DELETE reader;

  EXPECT_FLOAT_EQ(target.GetTemperature(), 21.5f);
  EXPECT_EQ(target.GetHumidity(), 55);
  EXPECT_TRUE(target.GetActive());
  EXPECT_EQ(target.GetLabel().Compare(_L("room-a")), 0);
}


TEST(UNITTESTS_XSERIALIZATIONMETHODXML_CLASSNAME, MissingFieldKeepsLocalValue)
{
  TESTXMLSENSOR   source;
  TESTXMLSENSORV2 target;
  XFILEXML        fileXML;

  source.SetTemperature(18.0f);
  source.SetHumidity(40);
  source.SetActive(false);
  source.SetLabel(_L("garage"));

  target.pressure = 42;

  XSERIALIZATIONMETHOD* writer = XSERIALIZABLE::CreateInstance(fileXML);
  ASSERT_TRUE(writer != NULL);
  EXPECT_TRUE(source.DoSerialize(writer));
  GEN_DELETE writer;

  XSERIALIZATIONMETHOD* reader = XSERIALIZABLE::CreateInstance(fileXML);
  ASSERT_TRUE(reader != NULL);
  EXPECT_TRUE(target.DoDeserialize(reader));
  GEN_DELETE reader;

  EXPECT_FLOAT_EQ(target.temperature, 18.0f);
  EXPECT_EQ(target.humidity, 40);
  EXPECT_EQ(target.pressure, 42);
}


TEST(UNITTESTS_XSERIALIZATIONMETHODXML_CLASSNAME, UnknownFieldIsIgnoredByOlderReader)
{
  TESTXMLSENSORV2 source;
  TESTXMLSENSOR   target;
  XFILEXML        fileXML;

  source.temperature = 12.25f;
  source.humidity    = 33;
  source.active      = true;
  source.label       = _L("lab");
  source.pressure    = 1013;

  XSERIALIZATIONMETHOD* writer = XSERIALIZABLE::CreateInstance(fileXML);
  ASSERT_TRUE(writer != NULL);
  EXPECT_TRUE(source.DoSerialize(writer));
  GEN_DELETE writer;

  XSERIALIZATIONMETHOD* reader = XSERIALIZABLE::CreateInstance(fileXML);
  ASSERT_TRUE(reader != NULL);
  EXPECT_TRUE(target.DoDeserialize(reader));
  GEN_DELETE reader;

  EXPECT_FLOAT_EQ(target.GetTemperature(), 12.25f);
  EXPECT_EQ(target.GetHumidity(), 33);
  EXPECT_TRUE(target.GetActive());
  EXPECT_EQ(target.GetLabel().Compare(_L("lab")), 0);
}


TEST(UNITTESTS_XSERIALIZATIONMETHODXML_CLASSNAME, NestedStructRoundTrip)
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
  XFILEXML  fileXML;

  source.inner.value = 77;

  XSERIALIZATIONMETHOD* writer = XSERIALIZABLE::CreateInstance(fileXML);
  ASSERT_TRUE(writer != NULL);
  EXPECT_TRUE(source.DoSerialize(writer));
  GEN_DELETE writer;

  XSERIALIZATIONMETHOD* reader = XSERIALIZABLE::CreateInstance(fileXML);
  ASSERT_TRUE(reader != NULL);
  EXPECT_TRUE(target.DoDeserialize(reader));
  GEN_DELETE reader;

  EXPECT_EQ(target.inner.value, 77);
}


}
#endif
#endif
