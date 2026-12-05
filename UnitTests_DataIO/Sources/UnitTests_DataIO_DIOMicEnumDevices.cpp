/**-------------------------------------------------------------------------------------------------------------------
*
* @file       UnitTests_DataIO_DIOMicEnumDevices.cpp
*
* @class      UNITTESTS_DATAIO_DIOMICENUMDEVICES
* @brief      DataIO unit tests for DIOMICENUMDEVICES class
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

#include "UnitTests_DataIO_Helper.h"

#ifdef GOOGLETEST_ACTIVE
#include "gtest/gtest.h"
#endif

#include "DIOMicDevice.h"
#include "DIOMicEnumDevices.h"
#include "DIOFactory.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/

#ifdef GOOGLETEST_ACTIVE
#ifdef DIO_MIC_ACTIVE
namespace TEST_DIOMICENUMDEVICES
{


class DIOMICENUMDEVICES_STUB : public DIOMICENUMDEVICES
{
  public:

    virtual bool            Search                        ()
    {
      DeleteAllDevices();

      DIOMICDEVICE* device = GEN_NEW DIOMICDEVICE();
      if(!device) return false;

      device->SetType(DIOMIC_TYPE_WINDOWS);
      device->GetID()->Set(_L("stub0"));
      device->GetName()->Set(_L("Stub Mic"));
      devices.Add(device);

      return true;
    }
};


TEST(DIOMICENUMDEVICES, BaseSearchReturnsFalse)
{
  DIOMICENUMDEVICES enumdevices;

  EXPECT_FALSE(enumdevices.Search());
  EXPECT_TRUE(enumdevices.StopSearch());
  ASSERT_NE(enumdevices.GetDevices(), (XVECTOR<DIOMICDEVICE*>*)NULL);
  EXPECT_EQ(enumdevices.GetDevices()->GetSize(), 0);
}


TEST(DIOMICENUMDEVICES, StubSearchAndCleanup)
{
  DIOMICENUMDEVICES_STUB enumdevices;

  EXPECT_TRUE(enumdevices.Search());
  ASSERT_NE(enumdevices.GetDevices(), (XVECTOR<DIOMICDEVICE*>*)NULL);
  EXPECT_EQ(enumdevices.GetDevices()->GetSize(), 1);

  DIOMICDEVICE* device = enumdevices.GetDevices()->Get(0);
  ASSERT_NE(device, (DIOMICDEVICE*)NULL);
  EXPECT_EQ(device->GetType(), DIOMIC_TYPE_WINDOWS);
  EXPECT_EQ(device->GetID()->Compare(_L("stub0")), 0);
}


TEST(DIOMICENUMDEVICES, FactoryCreateDelete)
{
  DIOMICENUMDEVICES* enumdevices = GEN_DIOFACTORY.CreateMicEnumDevices();
  ASSERT_NE(enumdevices, (DIOMICENUMDEVICES*)NULL);

  EXPECT_TRUE(GEN_DIOFACTORY.DeleteMicEnumDevices(enumdevices));
}


}
#endif
#endif
