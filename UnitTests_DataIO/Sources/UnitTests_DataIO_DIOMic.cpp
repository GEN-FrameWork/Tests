/**-------------------------------------------------------------------------------------------------------------------
*
* @file       UnitTests_DataIO_DIOMic.cpp
*
* @class      UNITTESTS_DATAIO_DIOMIC
* @brief      DataIO unit tests for DIOMIC class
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

#include "DIOMic.h"
#include "DIOMicConfig.h"
#include "DIOMicEnumDevices.h"
#include "DIOMicSample.h"
#include "DIOFactory.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/

#ifdef GOOGLETEST_ACTIVE
#ifdef DIO_MIC_ACTIVE
namespace TEST_DIOMIC
{


class DIOMIC_STUB : public DIOMIC
{
  public:

                            DIOMIC_STUB                   ()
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

    virtual bool            CaptureOneSample              (DIOMICSAMPLE& sample)
    {
      XBYTE pcm[] = { 0x10, 0x00, 0x20, 0x00 };

      sample.SetSampleRate(48000);
      sample.SetChannels(1);
      sample.SetBytesPerSample(2);
      sample.SetNSamples(2);
      sample.SetSampleFormat(DIOMIC_SAMPLEFORMAT_S16LE);
      sample.SetTimestamp(100);
      sample.GetBuffer()->Delete();
      sample.GetBuffer()->Add(pcm, sizeof(pcm));

      return true;
    }

  public:

    XDWORD                  opencount;
    XDWORD                  closecount;
};


TEST(DIOMIC, IniEndAndDefaults)
{
  DIOMIC_STUB mic;

  EXPECT_FALSE(mic.IsOpen());
  EXPECT_FALSE(mic.IsCapturing());

  EXPECT_TRUE(mic.Ini());
  EXPECT_TRUE(mic.End());
}


TEST(DIOMIC, ConfigRoundTrip)
{
  DIOMIC_STUB  mic;
  DIOMICCONFIG config;

  config.SetType(DIOMIC_TYPE_WINDOWS);
  config.SetSampleRate(44100);
  config.SetChannels(2);

  mic.SetConfig(&config);
  ASSERT_NE(mic.GetConfig(), (DIOMICCONFIG*)NULL);
  EXPECT_EQ(mic.GetConfig()->GetType(), DIOMIC_TYPE_WINDOWS);
  EXPECT_EQ(mic.GetConfig()->GetSampleRate(), 44100);
  EXPECT_EQ(mic.GetConfig()->GetChannels(), 2);
}


TEST(DIOMIC, OpenCloseRoundTrip)
{
  DIOMIC_STUB mic;

  EXPECT_TRUE(mic.Ini());
  EXPECT_TRUE(mic.Open());
  EXPECT_TRUE(mic.IsOpen());
  EXPECT_EQ(mic.opencount, 1);

  EXPECT_TRUE(mic.Close());
  EXPECT_FALSE(mic.IsOpen());
  EXPECT_EQ(mic.closecount, 1);

  EXPECT_TRUE(mic.End());
}


TEST(DIOMIC, StartStopAndGetLastSample)
{
  DIOMIC_STUB  mic;
  DIOMICCONFIG config;
  DIOMICSAMPLE sample;
  bool         gotsample = false;

  config.SetType(DIOMIC_TYPE_WINDOWS);
  mic.SetConfig(&config);

  EXPECT_TRUE(mic.Ini());
  EXPECT_TRUE(mic.Start());
  EXPECT_TRUE(mic.IsOpen());
  EXPECT_TRUE(mic.IsCapturing());

  for(XDWORD c=0; c<50; c++)
    {
      GEN_XSLEEP.MilliSeconds(20);
      if(mic.GetLastSample(sample) && sample.GetBuffer() && sample.GetBuffer()->GetSize())
        {
          gotsample = true;
          break;
        }
    }

  EXPECT_TRUE(gotsample);
  EXPECT_EQ(sample.GetSampleRate(), 48000);
  EXPECT_EQ(sample.GetChannels(), 1);
  EXPECT_EQ(sample.GetSampleFormat(), DIOMIC_SAMPLEFORMAT_S16LE);
  EXPECT_EQ(sample.GetBuffer()->GetSize(), 4);

  EXPECT_TRUE(mic.Stop());
  EXPECT_FALSE(mic.IsCapturing());
  EXPECT_TRUE(mic.End());
}


TEST(DIOMIC, FactoryDeleteNullSafe)
{
  EXPECT_FALSE(GEN_DIOFACTORY.DeleteMic((DIOMIC*)NULL));
  EXPECT_FALSE(GEN_DIOFACTORY.DeleteMicEnumDevices((DIOMICENUMDEVICES*)NULL));
}


}
#endif
#endif
