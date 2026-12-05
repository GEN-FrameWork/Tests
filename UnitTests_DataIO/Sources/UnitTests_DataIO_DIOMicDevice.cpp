/**-------------------------------------------------------------------------------------------------------------------
*
* @file       UnitTests_DataIO_DIOMicDevice.cpp
*
* @class      UNITTESTS_DATAIO_DIOMICDEVICE
* @brief      DataIO unit tests for DIOMICDEVICE class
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

#include "XString.h"

#include "DIOMicDevice.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/

#ifdef GOOGLETEST_ACTIVE
#ifdef DIO_MIC_ACTIVE
namespace TEST_DIOMICDEVICE
{


TEST(DIOMICDEVICE, Defaults)
{
  DIOMICDEVICE device;

  EXPECT_EQ(device.GetType(), DIOMIC_TYPE_UNKNOWN);
  ASSERT_NE(device.GetID(), (XSTRING*)NULL);
  ASSERT_NE(device.GetName(), (XSTRING*)NULL);
  ASSERT_NE(device.GetUSBPath(), (XSTRING*)NULL);
  EXPECT_TRUE(device.GetID()->IsEmpty());
  EXPECT_TRUE(device.GetName()->IsEmpty());
  EXPECT_TRUE(device.GetUSBPath()->IsEmpty());
}


TEST(DIOMICDEVICE, Setters)
{
  DIOMICDEVICE device;

  device.SetType(DIOMIC_TYPE_WINDOWS);
  device.GetID()->Set(_L("{stub-guid}"));
  device.GetName()->Set(_L("Test Mic"));
  device.GetUSBPath()->Set(_L("USB\\VID_1234&PID_5678"));

  EXPECT_EQ(device.GetType(), DIOMIC_TYPE_WINDOWS);
  EXPECT_EQ(device.GetID()->Compare(_L("{stub-guid}")), 0);
  EXPECT_EQ(device.GetName()->Compare(_L("Test Mic")), 0);
  EXPECT_EQ(device.GetUSBPath()->Compare(_L("USB\\VID_1234&PID_5678")), 0);
}


}
#endif
#endif
