/**-------------------------------------------------------------------------------------------------------------------
*
* @file       UnitTests_DataIO_DIOStreamMPSSE.cpp
*
* @class      UNITTESTS_DATAIO_DIOSTREAMMPSSE
* @brief      DataIO unit tests for MPSSE I2C and SPI streams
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
#include "DIOStreamI2CConfig.h"
#include "DIOStreamSPIConfig.h"
#include "DIOStreamI2CMPSSE.h"
#include "DIOStreamSPIMPSSE.h"
#include "DIOMPSSE.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/

#ifdef GOOGLETEST_ACTIVE
#ifdef DIO_ACTIVE
#ifdef DIO_STREAMMPSSEI2C_ACTIVE
namespace TEST_DIOSTREAMMPSSE
{


TEST(DIOSTREAMI2CMPSSE, FactorySelectsCableAndNativeNames)
{
  DIOSTREAMI2CCONFIG nativecfg;
  DIOSTREAMI2CCONFIG cablecfg;

  nativecfg.GetLocalDeviceName()->Set(_L("/dev/i2c-1"));
  cablecfg.GetLocalDeviceName()->Set(_L("C232HM-EDHSL-0"));

  DIOSTREAM* nativestream = GEN_DIOFACTORY.CreateStreamIO(&nativecfg);
  DIOSTREAM* cablestream  = GEN_DIOFACTORY.CreateStreamIO(&cablecfg);

  ASSERT_NE(nativestream, (DIOSTREAM*)NULL);
  ASSERT_NE(cablestream , (DIOSTREAM*)NULL);

  EXPECT_EQ(nativestream->GetType(), DIOSTREAMTYPE_I2C);
  EXPECT_EQ(cablestream->GetType() , DIOSTREAMTYPE_I2C);

  EXPECT_FALSE(cablestream->Open());

  GEN_DIOFACTORY.DeleteStreamIO(nativestream);
  GEN_DIOFACTORY.DeleteStreamIO(cablestream);
}


TEST(DIOSTREAMI2CMPSSE, TenBitAddressOpenFails)
{
  DIOSTREAMI2CCONFIG cfg;
  DIOSTREAMI2CMPSSE  stream;

  cfg.GetLocalDeviceName()->Set(_L("C232HM"));
  cfg.SetAddressSize(DIOSTREAMI2CCONFIG_ADDRESSSIZE_10BITS);
  cfg.SetRemoteAddress(0x23);

  EXPECT_TRUE(stream.SetConfig(&cfg));
  EXPECT_FALSE(stream.Open());
}


#ifdef DIO_STREAMMPSSESPI_ACTIVE
TEST(DIOSTREAMSPIMPSSE, FactorySelectsCableAndNativeNames)
{
  DIOSTREAMSPICONFIG nativecfg;
  DIOSTREAMSPICONFIG cablecfg;

  nativecfg.GetLocalDeviceName()->Set(_L("/dev/spidev0.0"));
  cablecfg.GetLocalDeviceName()->Set(_L("MPSSE"));

  DIOSTREAM* nativestream = GEN_DIOFACTORY.CreateStreamIO(&nativecfg);
  DIOSTREAM* cablestream  = GEN_DIOFACTORY.CreateStreamIO(&cablecfg);

  ASSERT_NE(nativestream, (DIOSTREAM*)NULL);
  ASSERT_NE(cablestream , (DIOSTREAM*)NULL);

  EXPECT_EQ(nativestream->GetType(), DIOSTREAMTYPE_SPI);
  EXPECT_EQ(cablestream->GetType() , DIOSTREAMTYPE_SPI);

  EXPECT_FALSE(cablestream->Open());

  GEN_DIOFACTORY.DeleteStreamIO(nativestream);
  GEN_DIOFACTORY.DeleteStreamIO(cablestream);
}
#endif


}
#endif
#endif
#endif
