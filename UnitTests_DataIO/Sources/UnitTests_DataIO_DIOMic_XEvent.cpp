/**-------------------------------------------------------------------------------------------------------------------
*
* @file       UnitTests_DataIO_DIOMic_XEvent.cpp
*
* @class      UNITTESTS_DATAIO_DIOMIC_XEVENT
* @brief      DataIO unit tests for DIOMIC_XEVENT class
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

#include "DIOMicSample.h"
#include "DIOMic_XEvent.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/

#ifdef GOOGLETEST_ACTIVE
#ifdef DIO_MIC_ACTIVE
namespace TEST_DIOMIC_XEVENT
{


TEST(DIOMIC_XEVENT, ConstructAndDefaults)
{
  DIOMIC_XEVENT event((XSUBJECT*)NULL, DIOMIC_XEVENT_TYPE_SAMPLE);

  EXPECT_EQ(event.GetMic(), (DIOMIC*)NULL);
  EXPECT_EQ(event.GetSample(), (DIOMICSAMPLE*)NULL);
  EXPECT_EQ(event.GetErrorCode(), 0);
  ASSERT_NE(event.GetErrorMessage(), (XSTRING*)NULL);
}


TEST(DIOMIC_XEVENT, Setters)
{
  DIOMIC_XEVENT event((XSUBJECT*)NULL, DIOMIC_XEVENT_TYPE_ERROR);
  DIOMICSAMPLE  sample;

  event.SetMic(NULL);
  event.SetSample(&sample);
  event.SetErrorCode(42);
  event.GetErrorMessage()->Set(_L("test error"));

  EXPECT_EQ(event.GetMic(), (DIOMIC*)NULL);
  EXPECT_EQ(event.GetSample(), &sample);
  EXPECT_EQ(event.GetErrorCode(), 42);
  EXPECT_EQ(event.GetErrorMessage()->Compare(_L("test error")), 0);
}


}
#endif
#endif
