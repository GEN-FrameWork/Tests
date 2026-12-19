/**-------------------------------------------------------------------------------------------------------------------
*
* @file       UnitTests_DataIO_DIOCameraConfig.cpp
*
* @class      UNITTESTS_DATAIO_DIOCAMERACONFIG
* @brief      DataIO unit tests for DIOCAMERACONFIG class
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

#include "DIOCameraConfig.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/

#ifdef GOOGLETEST_ACTIVE
#ifdef DIO_CAMERA_ACTIVE
namespace TEST_DIOCAMERACONFIG
{


TEST(DIOCAMERACONFIG, Defaults)
{
  DIOCAMERACONFIG config;

  EXPECT_EQ(config.GetType(), DIOCAMERA_TYPE_UNKNOWN);
  ASSERT_NE(config.GetDeviceID(), (XSTRING*)NULL);
  ASSERT_NE(config.GetURI(), (XSTRING*)NULL);
  EXPECT_EQ(config.GetWidth(), 640);
  EXPECT_EQ(config.GetHeight(), 480);
  EXPECT_EQ(config.GetFPS(), 30);
  EXPECT_EQ(config.GetPixelFormat(), DIOCAMERA_PIXELFORMAT_RGB24);
}


TEST(DIOCAMERACONFIG, Setters)
{
  DIOCAMERACONFIG config;

  config.SetType(DIOCAMERA_TYPE_USB_WEB);
  config.GetDeviceID()->Set(_L("0"));
  config.GetURI()->Set(_L("http://127.0.0.1/mjpg"));
  config.SetWidth(640);
  config.SetHeight(480);
  config.SetFPS(30);
  config.SetPixelFormat(DIOCAMERA_PIXELFORMAT_RGB24);

  EXPECT_EQ(config.GetType(), DIOCAMERA_TYPE_USB_WEB);
  EXPECT_EQ(config.GetDeviceID()->Compare(_L("0")), 0);
  EXPECT_EQ(config.GetURI()->Compare(_L("http://127.0.0.1/mjpg")), 0);
  EXPECT_EQ(config.GetWidth(), 640);
  EXPECT_EQ(config.GetHeight(), 480);
  EXPECT_EQ(config.GetFPS(), 30);
  EXPECT_EQ(config.GetPixelFormat(), DIOCAMERA_PIXELFORMAT_RGB24);
}


TEST(DIOCAMERACONFIG, PixelFormatMJPEGCompressed)
{
  DIOCAMERACONFIG config;

  EXPECT_EQ(config.GetPixelFormat(), DIOCAMERA_PIXELFORMAT_RGB24);

  config.SetPixelFormat(DIOCAMERA_PIXELFORMAT_MJPEG_COMPRESSED);
  EXPECT_EQ(config.GetPixelFormat(), DIOCAMERA_PIXELFORMAT_MJPEG_COMPRESSED);

  config.SetPixelFormat(DIOCAMERA_PIXELFORMAT_RGB24);
  EXPECT_EQ(config.GetPixelFormat(), DIOCAMERA_PIXELFORMAT_RGB24);
}


}
#endif
#endif
