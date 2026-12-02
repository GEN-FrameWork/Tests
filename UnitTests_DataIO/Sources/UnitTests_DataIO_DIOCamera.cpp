/**-------------------------------------------------------------------------------------------------------------------
*
* @file       UnitTests_DataIO_DIOCamera.cpp
*
* @class      UNITTESTS_DATAIO_DIOCAMERA
* @brief      DataIO unit tests for DIOCAMERA class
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

#include "XSleep.h"

#include "DIOCamera.h"
#include "DIOCameraConfig.h"
#include "DIOCameraEnumDevices.h"
#include "DIOCameraFrame.h"
#include "DIOFactory.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/

#ifdef GOOGLETEST_ACTIVE
#ifdef DIO_CAMERA_ACTIVE
namespace TEST_DIOCAMERA
{


class DIOCAMERA_STUB : public DIOCAMERA
{
  public:

                            DIOCAMERA_STUB                ()
    {
      opencount  = 0;
      closecount = 0;
    }

  protected:

    virtual bool            OpenDevice                    ()
    {
      opencount++;
      return true;
    }

    virtual bool            CloseDevice                   ()
    {
      closecount++;
      return true;
    }

    virtual bool            CaptureOneFrame               (DIOCAMERAFRAME& frame)
    {
      XBYTE pixels[] = { 10, 20, 30 };

      frame.SetWidth(1);
      frame.SetHeight(1);
      frame.SetStride(3);
      frame.SetPixelFormat(DIOCAMERA_PIXELFORMAT_RGB24);
      frame.SetTimestamp(100);
      frame.GetBuffer()->Delete();
      frame.GetBuffer()->Add(pixels, sizeof(pixels));

      return true;
    }

  public:

    XDWORD                  opencount;
    XDWORD                  closecount;
};


TEST(DIOCAMERA, IniEndAndDefaults)
{
  DIOCAMERA_STUB camera;

  EXPECT_FALSE(camera.IsOpen());
  EXPECT_FALSE(camera.IsActive());
  EXPECT_FALSE(camera.IsCapturing());
  EXPECT_FALSE(camera.IsExclusiveLocked());

  EXPECT_TRUE(camera.Ini());
  EXPECT_TRUE(camera.End());
}


TEST(DIOCAMERA, ConfigRoundTrip)
{
  DIOCAMERA_STUB  camera;
  DIOCAMERACONFIG config;

  config.SetType(DIOCAMERA_TYPE_USB_WEB);
  config.SetWidth(640);
  config.SetHeight(480);

  camera.SetConfig(&config);
  ASSERT_NE(camera.GetConfig(), (DIOCAMERACONFIG*)NULL);
  EXPECT_EQ(camera.GetConfig()->GetType(), DIOCAMERA_TYPE_USB_WEB);
  EXPECT_EQ(camera.GetConfig()->GetWidth(), 640);
  EXPECT_EQ(camera.GetConfig()->GetHeight(), 480);
}


TEST(DIOCAMERA, LockExclusiveRoundTrip)
{
  DIOCAMERA_STUB camera;

  EXPECT_TRUE(camera.Ini());
  EXPECT_TRUE(camera.LockExclusive());
  EXPECT_TRUE(camera.IsExclusiveLocked());
  EXPECT_TRUE(camera.IsOpen());
  EXPECT_EQ(camera.opencount, 1);

  EXPECT_TRUE(camera.UnlockExclusive());
  EXPECT_FALSE(camera.IsExclusiveLocked());
  EXPECT_FALSE(camera.IsOpen());
  EXPECT_EQ(camera.closecount, 1);

  EXPECT_TRUE(camera.End());
}


TEST(DIOCAMERA, ActivateDeactivateAndGetLastFrame)
{
  DIOCAMERA_STUB  camera;
  DIOCAMERACONFIG config;
  DIOCAMERAFRAME  frame;
  bool            gotframe = false;

  config.SetType(DIOCAMERA_TYPE_USB_WEB);
  camera.SetConfig(&config);

  EXPECT_TRUE(camera.Ini());
  EXPECT_TRUE(camera.Activate());
  EXPECT_TRUE(camera.IsActive());
  EXPECT_TRUE(camera.IsCapturing());

  for(XDWORD c=0; c<50; c++)
    {
      GEN_XSLEEP.MilliSeconds(20);
      if(camera.GetLastFrame(frame) && frame.GetBuffer() && frame.GetBuffer()->GetSize())
        {
          gotframe = true;
          break;
        }
    }

  EXPECT_TRUE(gotframe);
  EXPECT_EQ(frame.GetWidth(), 1);
  EXPECT_EQ(frame.GetHeight(), 1);
  EXPECT_EQ(frame.GetPixelFormat(), DIOCAMERA_PIXELFORMAT_RGB24);
  EXPECT_EQ(frame.GetBuffer()->GetSize(), 3);

  EXPECT_TRUE(camera.Deactivate());
  EXPECT_FALSE(camera.IsActive());
  EXPECT_FALSE(camera.IsCapturing());
  EXPECT_TRUE(camera.End());
}


TEST(DIOCAMERA, FactoryDeleteNullSafe)
{
  EXPECT_FALSE(GEN_DIOFACTORY.DeleteCamera((DIOCAMERA*)NULL));
  EXPECT_FALSE(GEN_DIOFACTORY.DeleteCameraEnumDevices((DIOCAMERAENUMDEVICES*)NULL));
}


}
#endif
#endif
