/**-------------------------------------------------------------------------------------------------------------------
*
* @file       UnitTests_DataIO_DIOCameraMotionDetect.cpp
*
* @class      UNITTESTS_DATAIO_DIOCAMERAMOTIONDETECT
* @brief      DataIO unit tests for DIOCAMERAMOTIONDETECT class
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
#include "DIOCameraMotionDetect.h"
#include "DIOCamera_XEvent.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/

#ifdef GOOGLETEST_ACTIVE
#if defined(DIO_CAMERA_ACTIVE) && defined(DIO_CAMERA_MOTIONDETECT_ACTIVE)
namespace TEST_DIOCAMERAMOTIONDETECT
{


static bool FillRGB24(DIOCAMERAFRAME& frame, XDWORD w, XDWORD h, XBYTE r, XBYTE g, XBYTE b)
{
  frame.SetWidth(w);
  frame.SetHeight(h);
  frame.SetStride(w * 3);
  frame.SetPixelFormat(DIOCAMERA_PIXELFORMAT_RGB24);
  frame.GetBuffer()->Empty();
  if(!frame.GetBuffer()->Resize(w * h * 3)) return false;

  XBYTE* p = frame.GetBuffer()->Get();
  if(!p) return false;

  for(XDWORD i = 0; i < (w * h); i++)
    {
      p[i * 3 + 0] = r;
      p[i * 3 + 1] = g;
      p[i * 3 + 2] = b;
    }

  return true;
}


TEST(DIOCAMERAMOTIONDETECT, DefaultsDisabled)
{
  DIOCAMERAMOTIONDETECT detect;

  EXPECT_FALSE(detect.GetEnabled());
  EXPECT_EQ(detect.GetAnalysisIntervalMs(), (XDWORD)DIOCAMERAMOTIONDETECT_DEFAULT_INTERVAL_MS);
  EXPECT_EQ(detect.GetDownscaleMaxWidth(), (XDWORD)DIOCAMERAMOTIONDETECT_DEFAULT_DOWNSCALE_WIDTH);
  EXPECT_EQ(detect.GetSensitivity(), (XBYTE)DIOCAMERAMOTIONDETECT_DEFAULT_SENSITIVITY);
  EXPECT_FLOAT_EQ(detect.GetMinChangedRatio(), DIOCAMERAMOTIONDETECT_DEFAULT_MIN_CHANGED);
  EXPECT_EQ(detect.GetCooldownMs(), (XDWORD)DIOCAMERAMOTIONDETECT_DEFAULT_COOLDOWN_MS);
  EXPECT_EQ(detect.GetStartupIgnoreMs(), (XDWORD)DIOCAMERAMOTIONDETECT_DEFAULT_STARTUP_IGNORE_MS);
}


TEST(DIOCAMERAMOTIONDETECT, ProcessFrameWhileDisabled)
{
  DIOCAMERAMOTIONDETECT detect;
  DIOCAMERAFRAME        frame;
  ASSERT_TRUE(FillRGB24(frame, 32, 24, 0, 0, 0));

  EXPECT_FALSE(detect.ProcessFrame(frame));
}


TEST(DIOCAMERAMOTIONDETECT, IdenticalFramesNoMotion)
{
  DIOCAMERAMOTIONDETECT detect;
  detect.SetStartupIgnoreMs(0);
  detect.SetEnabled(true);
  detect.SetAnalysisIntervalMs(0);
  detect.SetCooldownMs(0);
  detect.SetMinChangedRatio(0.02f);
  detect.SetSensitivity(40);

  DIOCAMERAFRAME a;
  DIOCAMERAFRAME b;
  ASSERT_TRUE(FillRGB24(a, 64, 48, 10, 10, 10));
  ASSERT_TRUE(FillRGB24(b, 64, 48, 10, 10, 10));

  EXPECT_FALSE(detect.ProcessFrame(a)); // seeds reference
  EXPECT_FALSE(detect.ProcessFrame(b)); // identical → no motion
  EXPECT_LT(detect.GetLastMotionScore(), 0.02f);
}


TEST(DIOCAMERAMOTIONDETECT, BlackToWhiteTriggersMotion)
{
  DIOCAMERAMOTIONDETECT detect;
  detect.SetStartupIgnoreMs(0);
  detect.SetEnabled(true);
  detect.SetAnalysisIntervalMs(0);
  detect.SetCooldownMs(0);
  detect.SetMinChangedRatio(0.02f);
  detect.SetSensitivity(50);

  DIOCAMERAFRAME black;
  DIOCAMERAFRAME white;
  ASSERT_TRUE(FillRGB24(black, 64, 48, 0, 0, 0));
  ASSERT_TRUE(FillRGB24(white, 64, 48, 255, 255, 255));

  EXPECT_FALSE(detect.ProcessFrame(black));
  EXPECT_TRUE(detect.ProcessFrame(white));
  EXPECT_GT(detect.GetLastMotionScore(), 0.5f);
  EXPECT_TRUE(detect.GetLastMotionTriggered());
}


TEST(DIOCAMERAMOTIONDETECT, CooldownBlocksRetrigger)
{
  DIOCAMERAMOTIONDETECT detect;
  detect.SetStartupIgnoreMs(0);
  detect.SetEnabled(true);
  detect.SetAnalysisIntervalMs(0);
  detect.SetCooldownMs(60000);
  detect.SetMinChangedRatio(0.02f);
  detect.SetSensitivity(50);

  DIOCAMERAFRAME black;
  DIOCAMERAFRAME white;
  DIOCAMERAFRAME black2;
  ASSERT_TRUE(FillRGB24(black, 32, 24, 0, 0, 0));
  ASSERT_TRUE(FillRGB24(white, 32, 24, 255, 255, 255));
  ASSERT_TRUE(FillRGB24(black2, 32, 24, 0, 0, 0));

  EXPECT_FALSE(detect.ProcessFrame(black));
  EXPECT_TRUE(detect.ProcessFrame(white));
  EXPECT_FALSE(detect.ProcessFrame(black2)); // would be motion but cooldown
}


TEST(DIOCAMERAMOTIONDETECT, StartupIgnoreSuppressesMotion)
{
  DIOCAMERAMOTIONDETECT detect;
  detect.SetStartupIgnoreMs(60000);
  detect.SetEnabled(true);
  detect.SetAnalysisIntervalMs(0);
  detect.SetCooldownMs(0);
  detect.SetMinChangedRatio(0.02f);
  detect.SetSensitivity(50);

  DIOCAMERAFRAME black;
  DIOCAMERAFRAME white;
  ASSERT_TRUE(FillRGB24(black, 64, 48, 0, 0, 0));
  ASSERT_TRUE(FillRGB24(white, 64, 48, 255, 255, 255));

  EXPECT_FALSE(detect.ProcessFrame(black));
  EXPECT_FALSE(detect.ProcessFrame(white)); // AF settle window → refresh only
  EXPECT_FALSE(detect.GetLastMotionTriggered());
}


TEST(DIOCAMERAMOTIONDETECT, EventMotionScoreSetters)
{
  DIOCAMERA_XEVENT event((XSUBJECT*)NULL, DIOCAMERA_XEVENT_TYPE_MOTION);
  event.SetMotionScore(0.42f);
  EXPECT_FLOAT_EQ(event.GetMotionScore(), 0.42f);
}


}
#endif // DIO_CAMERA_ACTIVE && DIO_CAMERA_MOTIONDETECT_ACTIVE
#endif // GOOGLETEST_ACTIVE
