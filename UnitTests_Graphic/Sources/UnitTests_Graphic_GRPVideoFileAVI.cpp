/**-------------------------------------------------------------------------------------------------------------------
*
* @file       UnitTests_Graphic_GRPVideoFileAVI.cpp
*
* @class      UNITTESTS_GRAPHIC_GRPVIDEOFILEAVI
* @brief      Graphic unit tests for GRPVIDEOFILEAVI class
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

#include "UnitTests_Graphic_GRPVideoFileAVI.h"
#include "UnitTests_Graphic_Helper.h"

#ifdef GOOGLETEST_ACTIVE
#include "gtest/gtest.h"
#endif

#include <string.h>

#include "GRPVideoFileAVI.h"
#include "GRPFactory.h"
#include "GRPBitmap.h"
#include "GRP2DColor.h"
#include "GRPProperties.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/

#ifdef GOOGLETEST_ACTIVE
#ifdef GRP_ACTIVE
#ifdef GRP_VIDEO_FILE_AVI_ACTIVE
namespace TEST_GRPVIDEOFILEAVI
{


TEST(UNITTESTS_GRPVIDEOFILEAVI_CLASSNAME, CreateAddFrameCloseOpenGetDataFrame)
{
  XPATH xpath;
  ASSERT_TRUE(UNITTESTS_GRAPHIC_HELPER::BuildAssetPath(xpath, _L("unittests_graphic_tiny.avi")));
  UNITTESTS_GRAPHIC_HELPER::EraseAsset(xpath);

  GRPVIDEOFILE_PROPERTYS props;
  props.width     = 4;
  props.height    = 4;
  props.framerate = 25;
  props.codecstr  = _L("MJPG");

  GRPVIDEOFILEAVI avi;
  ASSERT_TRUE(avi.Create(xpath.Get(), props));

  XDWORD framesize = props.width * props.height * 3;
  XBYTE* frame     = GEN_NEW XBYTE[framesize];
  ASSERT_NE(frame, (XBYTE*)NULL);
  memset(frame, 0x7F, framesize);

  EXPECT_TRUE(avi.AddFrame(frame, framesize));
  EXPECT_EQ(avi.GetPropertys()->nframes, 1u);
  EXPECT_TRUE(avi.Close());

  GEN_DELETE_ARRAY frame;

  GRPVIDEOFILEAVI reader;
  ASSERT_TRUE(reader.Open(xpath.Get()));
  EXPECT_EQ(reader.GetPropertys()->width, 4u);
  EXPECT_EQ(reader.GetPropertys()->height, 4u);
  EXPECT_EQ(reader.GetPropertys()->nframes, 1u);
  EXPECT_EQ(reader.GetPropertys()->framerate, 25u);

  XDWORD sizeframe = 0;
  XBYTE* data      = reader.GetDataFrame(0, sizeframe);
  ASSERT_NE(data, (XBYTE*)NULL);
  EXPECT_EQ(sizeframe, framesize);
  EXPECT_EQ(data[0], 0x7F);
  GEN_DELETE_ARRAY data;

  EXPECT_TRUE(reader.Close());
  UNITTESTS_GRAPHIC_HELPER::EraseAsset(xpath);
}


TEST(UNITTESTS_GRPVIDEOFILEAVI_CLASSNAME, AddBitmapFrameRoundTrip)
{
  #ifndef GRP_BITMAP_FILE_JPG_ACTIVE
  GTEST_SKIP() << "JPG feature required";
  #else

  XPATH xpath;
  ASSERT_TRUE(UNITTESTS_GRAPHIC_HELPER::BuildAssetPath(xpath, _L("unittests_graphic_mjpg.avi")));
  UNITTESTS_GRAPHIC_HELPER::EraseAsset(xpath);

  GRPBITMAP* bitmap = GRPFACTORY::GetInstance().CreateBitmap(16, 16, GRPPROPERTYMODE_32_RGBA_8888);
  ASSERT_NE(bitmap, (GRPBITMAP*)NULL);

  GRP2DCOLOR_RGBA8 red(255, 0, 0, 255);
  for(int y=0; y<16; y++)
    {
      for(int x=0; x<16; x++)
        {
          bitmap->PutPixel(x, y, &red);
        }
    }

  GRPVIDEOFILE_PROPERTYS props;
  props.width     = 16;
  props.height    = 16;
  props.framerate = 10;
  props.quality   = 80;
  props.codecstr  = _L("MJPG");

  GRPVIDEOFILEAVI avi;
  ASSERT_TRUE(avi.Create(xpath.Get(), props));
  EXPECT_TRUE(avi.AddBitmapFrame(bitmap));
  EXPECT_TRUE(avi.AddBitmapFrame(bitmap));
  EXPECT_EQ(avi.GetPropertys()->nframes, 2u);
  EXPECT_TRUE(avi.Close());

  GRPFACTORY::GetInstance().DeleteBitmap(bitmap);

  GRPVIDEOFILEAVI reader;
  ASSERT_TRUE(reader.Open(xpath.Get()));
  EXPECT_EQ(reader.GetPropertys()->nframes, 2u);

  XDWORD size0 = 0;
  XBYTE* jpeg0 = reader.GetDataFrame(0, size0);
  ASSERT_NE(jpeg0, (XBYTE*)NULL);
  EXPECT_GT(size0, 10u);
  EXPECT_EQ(jpeg0[0], 0xFF);
  EXPECT_EQ(jpeg0[1], 0xD8);
  GEN_DELETE_ARRAY jpeg0;

  GRPBITMAP* decoded = reader.GetBitmapFrame(1);
  EXPECT_NE(decoded, (GRPBITMAP*)NULL);
  if(decoded) GRPFACTORY::GetInstance().DeleteBitmap(decoded);

  EXPECT_TRUE(reader.Close());
  UNITTESTS_GRAPHIC_HELPER::EraseAsset(xpath);

  #endif
}


TEST(UNITTESTS_GRPVIDEOFILEAVI_CLASSNAME, OpenMissingFalse)
{
  GRPVIDEOFILEAVI avi;
  EXPECT_FALSE(avi.Open(_L("unittests_graphic_missing_no_such.avi")));
}


}
#endif
#endif
#endif
