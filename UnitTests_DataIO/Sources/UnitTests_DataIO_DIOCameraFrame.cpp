/**-------------------------------------------------------------------------------------------------------------------
*
* @file       UnitTests_DataIO_DIOCameraFrame.cpp
*
* @class      UNITTESTS_DATAIO_DIOCAMERAFRAME
* @brief      DataIO unit tests for DIOCAMERAFRAME class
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


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/

#ifdef GOOGLETEST_ACTIVE
#ifdef DIO_CAMERA_ACTIVE
namespace TEST_DIOCAMERAFRAME
{


TEST(DIOCAMERAFRAME, Defaults)
{
  DIOCAMERAFRAME frame;

  EXPECT_EQ(frame.GetWidth(), 0);
  EXPECT_EQ(frame.GetHeight(), 0);
  EXPECT_EQ(frame.GetStride(), 0);
  EXPECT_EQ(frame.GetPixelFormat(), DIOCAMERA_PIXELFORMAT_UNKNOWN);
  EXPECT_EQ(frame.GetTimestamp(), 0);
  EXPECT_EQ(frame.GetSequence(), 0);
  ASSERT_NE(frame.GetBuffer(), (XBUFFER*)NULL);
  EXPECT_EQ(frame.GetBuffer()->GetSize(), 0);
}


TEST(DIOCAMERAFRAME, SettersAndCopyFrom)
{
  DIOCAMERAFRAME src;
  XBYTE          pixels[] = { 1, 2, 3, 4, 5, 6 };

  src.SetWidth(2);
  src.SetHeight(1);
  src.SetStride(6);
  src.SetPixelFormat(DIOCAMERA_PIXELFORMAT_RGB24);
  src.SetTimestamp(1234);
  src.SetSequence(7);
  src.GetBuffer()->Add(pixels, sizeof(pixels));

  DIOCAMERAFRAME dst;
  EXPECT_TRUE(dst.CopyFrom(src));

  EXPECT_EQ(dst.GetWidth(), 2);
  EXPECT_EQ(dst.GetHeight(), 1);
  EXPECT_EQ(dst.GetStride(), 6);
  EXPECT_EQ(dst.GetPixelFormat(), DIOCAMERA_PIXELFORMAT_RGB24);
  EXPECT_EQ(dst.GetTimestamp(), 1234);
  EXPECT_EQ(dst.GetSequence(), 7);
  EXPECT_EQ(dst.GetBuffer()->GetSize(), sizeof(pixels));
}


TEST(DIOCAMERAFRAME, OperatorAssign)
{
  DIOCAMERAFRAME src;
  src.SetWidth(320);
  src.SetHeight(240);
  src.SetPixelFormat(DIOCAMERA_PIXELFORMAT_YUY2);

  DIOCAMERAFRAME dst;
  dst = src;

  EXPECT_EQ(dst.GetWidth(), 320);
  EXPECT_EQ(dst.GetHeight(), 240);
  EXPECT_EQ(dst.GetPixelFormat(), DIOCAMERA_PIXELFORMAT_YUY2);
}


TEST(DIOCAMERAFRAME, MJPEGCompressedCopy)
{
  DIOCAMERAFRAME src;
  XBYTE          jpegsoi[] = { 0xFF, 0xD8, 0xFF, 0xD9 };

  src.SetWidth(640);
  src.SetHeight(480);
  src.SetStride(0);
  src.SetPixelFormat(DIOCAMERA_PIXELFORMAT_MJPEG_COMPRESSED);
  src.SetSequence(3);
  src.GetBuffer()->Add(jpegsoi, sizeof(jpegsoi));

  DIOCAMERAFRAME dst;
  EXPECT_TRUE(dst.CopyFrom(src));

  EXPECT_EQ(dst.GetPixelFormat(), DIOCAMERA_PIXELFORMAT_MJPEG_COMPRESSED);
  EXPECT_EQ(dst.GetWidth(), 640);
  EXPECT_EQ(dst.GetHeight(), 480);
  EXPECT_EQ(dst.GetStride(), 0);
  EXPECT_EQ(dst.GetSequence(), 3);
  EXPECT_EQ(dst.GetBuffer()->GetSize(), sizeof(jpegsoi));
  EXPECT_EQ(dst.GetBuffer()->Get()[0], (XBYTE)0xFF);
  EXPECT_EQ(dst.GetBuffer()->Get()[1], (XBYTE)0xD8);
}


}
#endif
#endif
