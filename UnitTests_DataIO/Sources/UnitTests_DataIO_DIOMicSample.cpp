/**-------------------------------------------------------------------------------------------------------------------
*
* @file       UnitTests_DataIO_DIOMicSample.cpp
*
* @class      UNITTESTS_DATAIO_DIOMICSAMPLE
* @brief      DataIO unit tests for DIOMICSAMPLE class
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


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/

#ifdef GOOGLETEST_ACTIVE
#ifdef DIO_MIC_ACTIVE
namespace TEST_DIOMICSAMPLE
{


TEST(DIOMICSAMPLE, Defaults)
{
  DIOMICSAMPLE sample;

  EXPECT_EQ(sample.GetSampleRate(), 0);
  EXPECT_EQ(sample.GetChannels(), 0);
  EXPECT_EQ(sample.GetBytesPerSample(), 0);
  EXPECT_EQ(sample.GetNSamples(), 0);
  EXPECT_EQ(sample.GetSampleFormat(), DIOMIC_SAMPLEFORMAT_UNKNOWN);
  EXPECT_EQ(sample.GetTimestamp(), 0);
  EXPECT_EQ(sample.GetSequence(), 0);
  ASSERT_NE(sample.GetBuffer(), (XBUFFER*)NULL);
  EXPECT_EQ(sample.GetBuffer()->GetSize(), 0);
}


TEST(DIOMICSAMPLE, SettersAndCopyFrom)
{
  DIOMICSAMPLE src;
  XBYTE        pcm[] = { 0x01, 0x00, 0x02, 0x00 };

  src.SetSampleRate(48000);
  src.SetChannels(1);
  src.SetBytesPerSample(2);
  src.SetNSamples(2);
  src.SetSampleFormat(DIOMIC_SAMPLEFORMAT_S16LE);
  src.SetTimestamp(1234);
  src.SetSequence(7);
  src.GetBuffer()->Add(pcm, sizeof(pcm));

  DIOMICSAMPLE dst;
  EXPECT_TRUE(dst.CopyFrom(src));

  EXPECT_EQ(dst.GetSampleRate(), 48000);
  EXPECT_EQ(dst.GetChannels(), 1);
  EXPECT_EQ(dst.GetBytesPerSample(), 2);
  EXPECT_EQ(dst.GetNSamples(), 2);
  EXPECT_EQ(dst.GetSampleFormat(), DIOMIC_SAMPLEFORMAT_S16LE);
  EXPECT_EQ(dst.GetTimestamp(), 1234);
  EXPECT_EQ(dst.GetSequence(), 7);
  EXPECT_EQ(dst.GetBuffer()->GetSize(), sizeof(pcm));
}


TEST(DIOMICSAMPLE, OperatorAssign)
{
  DIOMICSAMPLE src;
  src.SetSampleRate(44100);
  src.SetChannels(2);
  src.SetSampleFormat(DIOMIC_SAMPLEFORMAT_S16LE);

  DIOMICSAMPLE dst;
  dst = src;

  EXPECT_EQ(dst.GetSampleRate(), 44100);
  EXPECT_EQ(dst.GetChannels(), 2);
  EXPECT_EQ(dst.GetSampleFormat(), DIOMIC_SAMPLEFORMAT_S16LE);
}


}
#endif
#endif
