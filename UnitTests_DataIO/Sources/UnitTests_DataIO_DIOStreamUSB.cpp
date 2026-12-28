/**-------------------------------------------------------------------------------------------------------------------
*
* @file       UnitTests_DataIO_DIOStreamUSB.cpp
*
* @class      UNITTESTS_DATAIO_DIOSTREAMUSB
* @brief      DataIO unit tests for DIOSTREAMUSB raw mode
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

#include "DIOFactory.h"
#include "DIOStreamUSBConfig.h"
#include "DIOStreamUSB.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/

#ifdef GOOGLETEST_ACTIVE
#ifdef DIO_ACTIVE
#ifdef DIO_STREAMUSB_ACTIVE
namespace TEST_DIOSTREAMUSB
{


TEST(DIOSTREAMUSBCONFIG, RawModeDefaultIsOff)
{
  DIOSTREAMUSBCONFIG cfg;

  EXPECT_EQ(cfg.GetType(), DIOSTREAMTYPE_USB);
  EXPECT_FALSE(cfg.IsRawMode());

  cfg.SetRawMode(true);
  EXPECT_TRUE(cfg.IsRawMode());

  cfg.SetRawMode(false);
  EXPECT_FALSE(cfg.IsRawMode());
}


TEST(DIOSTREAMUSB, BaseRawOperationsFailAndStreamContractRemains)
{
  DIOSTREAMUSB       stream;
  DIOSTREAMUSBCONFIG cfg;

  EXPECT_TRUE(stream.SetConfig(&cfg));
  EXPECT_FALSE(stream.IsRawMode());
  EXPECT_FALSE(stream.Open());
  EXPECT_FALSE(stream.Close());
  EXPECT_FALSE(stream.ClaimInterface(0));
  EXPECT_FALSE(stream.ReleaseInterface(0));
  EXPECT_EQ(stream.ControlTransfer(0xC0, 0x0C, 0, 1, NULL, 0, 100), -1);
  EXPECT_EQ(stream.BulkWrite(0x02, NULL, 0, 100), -1);
  EXPECT_EQ(stream.BulkRead(0x81, NULL, 0, 100), -1);

  stream.SetRawMode(true);
  EXPECT_TRUE(stream.IsRawMode());
  EXPECT_TRUE(cfg.IsRawMode());
}


TEST(DIOSTREAMUSB, PlatformRawOpenFailsWithoutDevice)
{
  DIOSTREAMUSBCONFIG cfg;

  cfg.SetRawMode(true);
  cfg.GetResource()->Set(_L("GEN_MPSSE_NO_DEVICE"));

  DIOSTREAM* stream = GEN_DIOFACTORY.CreateStreamIO(&cfg);
  ASSERT_NE(stream, (DIOSTREAM*)NULL);

  EXPECT_FALSE(stream->Open());

  GEN_DIOFACTORY.DeleteStreamIO(stream);
}


}
#endif
#endif
#endif
