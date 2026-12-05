/**-------------------------------------------------------------------------------------------------------------------
*
* @file       UnitTests_Graphic_GRPVideoFileMP4.cpp
*
* @class      UNITTESTS_GRAPHIC_GRPVIDEOFILEMP4
* @brief      Graphic unit tests for GRPVIDEOFILEMP4 class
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

#include "UnitTests_Graphic_GRPVideoFileMP4.h"
#include "UnitTests_Graphic_Helper.h"

#ifdef GOOGLETEST_ACTIVE
#include "gtest/gtest.h"
#endif

#include <string.h>

#include "GRPVideoFileMP4.h"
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
#ifdef GRP_VIDEO_FILE_MP4_ACTIVE
namespace TEST_GRPVIDEOFILEMP4
{


TEST(UNITTESTS_GRPVIDEOFILEMP4_CLASSNAME, OpenMissingFalse)
{
  GRPVIDEOFILEMP4 mp4;
  EXPECT_FALSE(mp4.Open(_L("unittests_graphic_missing_no_such.mp4")));
}


TEST(UNITTESTS_GRPVIDEOFILEMP4_CLASSNAME, CreateAddBitmapCloseOpenRoundTrip)
{
  XPATH xpath;
  ASSERT_TRUE(UNITTESTS_GRAPHIC_HELPER::BuildAssetPath(xpath, _L("unittests_graphic_tiny.mp4")));
  UNITTESTS_GRAPHIC_HELPER::EraseAsset(xpath);

  GRPBITMAP* bitmap = GRPFACTORY::GetInstance().CreateBitmap(64, 64, GRPPROPERTYMODE_32_RGBA_8888);
  ASSERT_NE(bitmap, (GRPBITMAP*)NULL);

  GRP2DCOLOR_RGBA8 green(0, 255, 0, 255);
  for(int y=0; y<64; y++)
    {
      for(int x=0; x<64; x++)
        {
          bitmap->PutPixel(x, y, &green);
        }
    }

  GRPVIDEOFILE_PROPERTYS props;
  props.width     = 64;
  props.height    = 64;
  props.framerate = 10;
  props.bitrate   = 500000;
  props.codecstr  = _L("H264");

  GRPVIDEOFILEMP4 writer;
  bool            created = writer.Create(xpath.Get(), props);
  if(!created)
    {
      GRPFACTORY::GetInstance().DeleteBitmap(bitmap);
      GTEST_SKIP() << "FFmpeg H.264 encoder unavailable in this FFmpeg build";
    }

  EXPECT_TRUE(writer.AddBitmapFrame(bitmap));
  EXPECT_TRUE(writer.AddBitmapFrame(bitmap));
  EXPECT_GE(writer.GetPropertys()->nframes, 1u);
  EXPECT_TRUE(writer.Close());

  GRPFACTORY::GetInstance().DeleteBitmap(bitmap);

  GRPVIDEOFILEMP4 reader;
  ASSERT_TRUE(reader.Open(xpath.Get()));
  EXPECT_EQ(reader.GetPropertys()->width, 64u);
  EXPECT_EQ(reader.GetPropertys()->height, 64u);
  EXPECT_GE(reader.GetPropertys()->nframes, 1u);

  XDWORD sizeframe = 0;
  XBYTE* data      = reader.GetDataFrame(0, sizeframe);
  EXPECT_NE(data, (XBYTE*)NULL);
  EXPECT_GT(sizeframe, 0u);
  if(data) GEN_DELETE_ARRAY data;

  GRPBITMAP* decoded0 = reader.GetBitmapFrame(0);
  EXPECT_NE(decoded0, (GRPBITMAP*)NULL);
  if(decoded0) GRPFACTORY::GetInstance().DeleteBitmap(decoded0);

  // Incremental forward decode (H1): second frame must succeed without full restart.
  if(reader.GetPropertys()->nframes >= 2u)
    {
      GRPBITMAP* decoded1 = reader.GetBitmapFrame(1);
      EXPECT_NE(decoded1, (GRPBITMAP*)NULL);
      if(decoded1) GRPFACTORY::GetInstance().DeleteBitmap(decoded1);

      // Same-frame re-query (pause path): must still work via cached AVFrame + decode Sws.
      GRPBITMAP* decoded1b = reader.GetBitmapFrame(1);
      EXPECT_NE(decoded1b, (GRPBITMAP*)NULL);
      if(decoded1b) GRPFACTORY::GetInstance().DeleteBitmap(decoded1b);

      // Seek backward: flush path.
      GRPBITMAP* decoded0b = reader.GetBitmapFrame(0);
      EXPECT_NE(decoded0b, (GRPBITMAP*)NULL);
      if(decoded0b) GRPFACTORY::GetInstance().DeleteBitmap(decoded0b);
    }

  EXPECT_TRUE(reader.Close());
  UNITTESTS_GRAPHIC_HELPER::EraseAsset(xpath);
}


TEST(UNITTESTS_GRPVIDEOFILEMP4_CLASSNAME, CreateAddAudioCloseOpenRoundTrip)
{
  XPATH xpath;
  ASSERT_TRUE(UNITTESTS_GRAPHIC_HELPER::BuildAssetPath(xpath, _L("unittests_graphic_tiny_av.mp4")));
  UNITTESTS_GRAPHIC_HELPER::EraseAsset(xpath);

  GRPBITMAP* bitmap = GRPFACTORY::GetInstance().CreateBitmap(64, 64, GRPPROPERTYMODE_32_RGBA_8888);
  ASSERT_NE(bitmap, (GRPBITMAP*)NULL);

  GRP2DCOLOR_RGBA8 blue(0, 0, 255, 255);
  for(int y=0; y<64; y++)
    {
      for(int x=0; x<64; x++)
        {
          bitmap->PutPixel(x, y, &blue);
        }
    }

  GRPVIDEOFILE_PROPERTYS props;
  props.width           = 64;
  props.height          = 64;
  props.framerate       = 10;
  props.bitrate         = 500000;
  props.codecstr        = _L("H264");
  props.hasaudio        = true;
  props.audiosamplerate = 48000;
  props.audiochannels   = 1;
  props.audiobitrate    = 64000;
  props.audiocodecstr   = _L("AAC");

  GRPVIDEOFILEMP4 writer;
  bool            created = writer.Create(xpath.Get(), props);
  if(!created)
    {
      GRPFACTORY::GetInstance().DeleteBitmap(bitmap);
      GTEST_SKIP() << "FFmpeg video/AAC encoder unavailable in this FFmpeg build";
    }

  EXPECT_TRUE(writer.AddBitmapFrame(bitmap));
  EXPECT_TRUE(writer.AddBitmapFrame(bitmap));

  // One AAC frame is typically 1024 samples; feed a bit more than two frames of silence.
  const XDWORD nsamples = 2048;
  const XDWORD nbytes   = nsamples * props.audiochannels * 2;
  XBYTE*       pcm      = GEN_NEW XBYTE[nbytes];
  ASSERT_NE(pcm, (XBYTE*)NULL);
  memset(pcm, 0, nbytes);

  EXPECT_TRUE(writer.AddAudioSamples(pcm, nbytes, nsamples, props.audiosamplerate, props.audiochannels));
  GEN_DELETE_ARRAY pcm;

  EXPECT_TRUE(writer.Close());
  GRPFACTORY::GetInstance().DeleteBitmap(bitmap);

  GRPVIDEOFILEMP4 reader;
  ASSERT_TRUE(reader.Open(xpath.Get()));
  EXPECT_TRUE(reader.GetPropertys()->hasaudio);
  EXPECT_EQ(reader.GetPropertys()->audiosamplerate, 48000u);
  EXPECT_EQ(reader.GetPropertys()->audiochannels, 1u);
  EXPECT_GE(reader.GetPropertys()->nframes, 1u);
  EXPECT_TRUE(reader.Close());

  UNITTESTS_GRAPHIC_HELPER::EraseAsset(xpath);
}


}
#endif
#endif
#endif
