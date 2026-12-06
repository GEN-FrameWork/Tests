/**-------------------------------------------------------------------------------------------------------------------
*
* @file       UnitTests_DataIO_DIOCamera_XEvent.cpp
*
* @class      UNITTESTS_DATAIO_DIOCAMERA_XEVENT
* @brief      DataIO unit tests for DIOCAMERA_XEVENT class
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

#include "DIOCameraFrame.h"
#include "DIOCamera_XEvent.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/

#ifdef GOOGLETEST_ACTIVE
#ifdef DIO_CAMERA_ACTIVE
namespace TEST_DIOCAMERA_XEVENT
{


TEST(DIOCAMERA_XEVENT, ConstructAndDefaults)
{
  DIOCAMERA_XEVENT event((XSUBJECT*)NULL, DIOCAMERA_XEVENT_TYPE_FRAME);

  EXPECT_EQ(event.GetCamera(), (DIOCAMERA*)NULL);
  EXPECT_EQ(event.GetFrame(), (DIOCAMERAFRAME*)NULL);
  EXPECT_EQ(event.GetErrorCode(), 0);
  ASSERT_NE(event.GetErrorMessage(), (XSTRING*)NULL);
  #ifdef DIO_CAMERA_MOTIONDETECT_ACTIVE
  EXPECT_FLOAT_EQ(event.GetMotionScore(), 0.0f);
  #endif
}


TEST(DIOCAMERA_XEVENT, Setters)
{
  DIOCAMERA_XEVENT event((XSUBJECT*)NULL, DIOCAMERA_XEVENT_TYPE_ERROR);
  DIOCAMERAFRAME   frame;

  event.SetCamera(NULL);
  event.SetFrame(&frame);
  event.SetErrorCode(42);
  event.GetErrorMessage()->Set(_L("test error"));
  #ifdef DIO_CAMERA_MOTIONDETECT_ACTIVE
  event.SetMotionScore(0.25f);
  #endif

  EXPECT_EQ(event.GetCamera(), (DIOCAMERA*)NULL);
  EXPECT_EQ(event.GetFrame(), &frame);
  EXPECT_EQ(event.GetErrorCode(), 42);
  EXPECT_EQ(event.GetErrorMessage()->Compare(_L("test error")), 0);
  #ifdef DIO_CAMERA_MOTIONDETECT_ACTIVE
  EXPECT_FLOAT_EQ(event.GetMotionScore(), 0.25f);
  #endif
}


}
#endif
#endif
