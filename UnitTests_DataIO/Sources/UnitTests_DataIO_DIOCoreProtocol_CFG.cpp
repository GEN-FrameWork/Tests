/**-------------------------------------------------------------------------------------------------------------------
*
* @file       UnitTests_DataIO_DIOCoreProtocol_CFG.cpp
*
* @class      UNITTESTS_DATAIO_DIOCOREPROTOCOL_CFG
* @brief      DataIO unit tests for DIOCOREPROTOCOL_CFG class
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

#include "DIOCoreProtocol_CFG.h"
#include "DIOCoreProtocol_Serialization.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/

#ifdef GOOGLETEST_ACTIVE
#ifdef DIO_ACTIVE
#ifdef DIO_COREPROTOCOL_ACTIVE
namespace TEST_DIOCOREPROTOCOL_CFG
{


TEST(DIOCOREPROTOCOL_CFG, DefaultsAndSetters)
{
  DIOCOREPROTOCOL_CFG cfg;

  cfg.SetIsServer(true);
  EXPECT_TRUE(cfg.GetIsServer());

  cfg.SetIsCompressHeader(true);
  cfg.SetIsCompressContent(true);
  cfg.SetIsEncapsulatedBase64(false);
  cfg.SetMinSizeCompressContent(200);
  cfg.SetIsCipher(false);

  EXPECT_TRUE(cfg.GetIsCompressHeader());
  EXPECT_TRUE(cfg.GetIsCompressContent());
  EXPECT_FALSE(cfg.GetIsEncapsulatedBase64());
  EXPECT_EQ(cfg.GetMinSizeCompressContent(), (XDWORD)200);
  EXPECT_FALSE(cfg.GetIsCipher());

  cfg.SetTimeOutNoResponse(7);
  cfg.SetTimeToEliminateConnectionDisconnect(8);
  cfg.SetTimeToCheckConnection(90);
  cfg.SetNTrysToCheckConnection(4);

  EXPECT_EQ(cfg.GetTimeOutNoResponse(), (XDWORD)7);
  EXPECT_EQ(cfg.GetTimeToEliminateConnectionDisconnect(), (XDWORD)8);
  EXPECT_EQ(cfg.GetTimeToCheckConnection(), (XDWORD)90);
  EXPECT_EQ(cfg.GetNTrysToCheckConnection(), (XDWORD)4);

  EXPECT_TRUE(cfg.BusMode_Activate(true, 40, 200));
  EXPECT_TRUE(cfg.BusMode_IsActive());
  EXPECT_EQ(cfg.BusMode_GetTimeOutBusFree(), (XDWORD)40);
  EXPECT_EQ(cfg.BusMode_GetTimeOutSendData(), (XDWORD)200);

  EXPECT_EQ(cfg.GetChannelMode(), DIOCOREPROTOCOL_CHANNELMODE_DUPLEX);
  EXPECT_TRUE(cfg.Channel_IsHalf());
  cfg.BusMode_Activate(false);
  EXPECT_FALSE(cfg.Channel_IsHalf());

  cfg.SetChannelMode(DIOCOREPROTOCOL_CHANNELMODE_HALF);
  EXPECT_EQ(cfg.GetChannelMode(), DIOCOREPROTOCOL_CHANNELMODE_HALF);
  EXPECT_TRUE(cfg.Channel_IsHalf());
  cfg.SetHalfTimeOutBusFree(25);
  cfg.SetHalfTimeOutSendData(90);
  cfg.SetHalfMaxRetries(2);
  cfg.SetHalfMaxFrameSize(128);
  EXPECT_EQ(cfg.Channel_GetTimeOutBusFree(), (XDWORD)25);
  EXPECT_EQ(cfg.Channel_GetTimeOutSendData(), (XDWORD)90);
  EXPECT_EQ(cfg.GetHalfMaxRetries(), (XDWORD)2);
  EXPECT_EQ(cfg.GetHalfMaxFrameSize(), (XDWORD)128);

  EXPECT_EQ(cfg.GetMaxFrameSize(), (XDWORD)DIOCOREPROTOCOL_CFG_DEFAULT_MAXFRAMESIZE);
  cfg.SetMaxFrameSize(32 * 1024);
  EXPECT_EQ(cfg.GetMaxFrameSize(), (XDWORD)(32 * 1024));

  #ifdef DIO_COREPROTOCOL_MEDIAFRAME_ACTIVE
  EXPECT_EQ(cfg.GetMediaMaxFrameSize(), (XDWORD)DIOCOREPROTOCOL_CFG_DEFAULT_MEDIA_MAXFRAMESIZE);
  cfg.SetMediaMaxFrameSize(64 * 1024);
  EXPECT_EQ(cfg.GetMediaMaxFrameSize(), (XDWORD)(64 * 1024));
  #endif

  EXPECT_EQ(cfg.GetCipherMode(), DIOCOREPROTOCOL_CIPHERMODE_NONE);
  cfg.SetCipherMode(DIOCOREPROTOCOL_CIPHERMODE_FASTCIPHER);
  EXPECT_EQ(cfg.GetCipherMode(), DIOCOREPROTOCOL_CIPHERMODE_FASTCIPHER);
  EXPECT_TRUE(cfg.GetIsCipher());

  DIOCOREPROTOCOL_CIPHERMODE parsed = DIOCOREPROTOCOL_CIPHERMODE_NONE;
  XSTRING                    modename;
  EXPECT_TRUE(cfg.CipherMode_FromString(NL("tls"), parsed));
  EXPECT_EQ(parsed, DIOCOREPROTOCOL_CIPHERMODE_TLS);
  EXPECT_TRUE(cfg.CipherMode_ToString(DIOCOREPROTOCOL_CIPHERMODE_FASTCIPHER, modename));
  EXPECT_TRUE(!modename.Compare(NL("fastcipher"), true));
}


TEST(DIOCOREPROTOCOL_CFG, SerializationFormatRoundTrip)
{
  DIOCOREPROTOCOL_CFG cfg;
  XSTRING             name;
  DIOCOREPROTOCOL_SERIALIZATIONFORMAT parsed = DIOCOREPROTOCOL_SERIALIZATIONFORMAT_JSON;

  EXPECT_EQ(cfg.GetSerializationFormat(), DIOCOREPROTOCOL_SERIALIZATIONFORMAT_JSON);

  cfg.SetSerializationFormat(DIOCOREPROTOCOL_SERIALIZATIONFORMAT_BINARY);
  EXPECT_EQ(cfg.GetSerializationFormat(), DIOCOREPROTOCOL_SERIALIZATIONFORMAT_BINARY);

  EXPECT_TRUE(DIOCOREPROTOCOL_SERIALIZATION::FormatToString(DIOCOREPROTOCOL_SERIALIZATIONFORMAT_MSGPACK, name));
  EXPECT_TRUE(DIOCOREPROTOCOL_SERIALIZATION::FormatFromString(name, parsed));
  EXPECT_EQ(parsed, DIOCOREPROTOCOL_SERIALIZATIONFORMAT_MSGPACK);

  name = NL("xml");
  EXPECT_TRUE(DIOCOREPROTOCOL_SERIALIZATION::FormatFromString(name, parsed));
  EXPECT_EQ(parsed, DIOCOREPROTOCOL_SERIALIZATIONFORMAT_XML);

  cfg.SetSerializationFormat(parsed);
  EXPECT_EQ(cfg.GetSerializationFormat(), DIOCOREPROTOCOL_SERIALIZATIONFORMAT_XML);
}


}
#endif
#endif
#endif
