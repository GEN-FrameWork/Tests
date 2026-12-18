/**-------------------------------------------------------------------------------------------------------------------
*
* @file       UnitTests_DataIO_DIOCoreProtocol_Framing.cpp
*
* @class      UNITTESTS_DATAIO_DIOCOREPROTOCOL_FRAMING
* @brief      DataIO unit tests for CoreProtocol framing, half-duplex and chunks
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

#include "XBuffer.h"
#include "XUUID.h"

#include "DIOCoreProtocol.h"
#include "DIOCoreProtocol_CFG.h"
#include "DIOCoreProtocol_Connection.h"
#include "DIOCoreProtocol_Header.h"
#include "DIOCoreProtocol_Serialization.h"

#include "CipherECDSAX25519.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/

#ifdef GOOGLETEST_ACTIVE
#ifdef DIO_ACTIVE
#ifdef DIO_COREPROTOCOL_ACTIVE
namespace TEST_DIOCOREPROTOCOL_FRAMING
{


static void HeaderRoundTrip(DIOCOREPROTOCOL_SERIALIZATIONFORMAT format)
{
  DIOCOREPROTOCOL_HEADER header;
  DIOCOREPROTOCOL_HEADER decoded;
  XBUFFER                encoded;
  XBUFFER                framed;
  XBUFFER                headerbytes;
  XDWORD                 consumed = 0;
  XBYTE                  tail[8];
  XDWORD                 index;

  ASSERT_TRUE(header.SetSerializationFormat(format));

  header.SetMessageType(DIOCOREPROTOCOL_HEADER_MESSAGETYPE_REQUEST);
  header.SetOperation(DIOCOREPROTOCOL_HEADER_OPERATION_COMMAND);
  header.GetOperationParam()->Set(NL("ping"));
  header.GetProtocolID()->Set(NL("1"));
  header.SetContentType(DIOCOREPROTOCOL_HEADER_CONTENTTYPE_BINARY);
  header.SetContentSize(8);
  header.SetContentCompressSize(0);
  header.SetContentCRC32(0x11);

  ASSERT_TRUE(DIOCOREPROTOCOL_SERIALIZATION::SerializeToBuffer(format, &header, encoded));
  ASSERT_GT(encoded.GetSize(), (XDWORD)0);

  for(index = 0; index < 8; index++)
    {
      tail[index] = (XBYTE)(0xA0 + index);
    }

  ASSERT_TRUE(framed.Add(encoded));
  ASSERT_TRUE(framed.Add(tail, 8));

  ASSERT_TRUE(DIOCOREPROTOCOL_SERIALIZATION::TryConsumeOneHeaderRoot(format, framed, headerbytes, consumed));
  EXPECT_GT(consumed, (XDWORD)0);
  EXPECT_EQ(headerbytes.GetSize(), consumed);
  EXPECT_LT(consumed, framed.GetSize());

  ASSERT_TRUE(decoded.SetSerializationFormat(format));
  ASSERT_TRUE(DIOCOREPROTOCOL_SERIALIZATION::DeserializeFromBuffer(format, &decoded, headerbytes));
  EXPECT_EQ(decoded.GetContentSize(), (XDWORD)8);
  EXPECT_EQ(decoded.GetOperation(), DIOCOREPROTOCOL_HEADER_OPERATION_COMMAND);
  EXPECT_EQ(decoded.GetMessageType(), DIOCOREPROTOCOL_HEADER_MESSAGETYPE_REQUEST);
  EXPECT_EQ(decoded.GetProtocolID()->Compare(NL("1")), 0);
}


#ifdef XSERIALIZABLE_JSON_ACTIVE
TEST(DIOCOREPROTOCOL_FRAMING, HeaderRoundTripJSON)
{
  HeaderRoundTrip(DIOCOREPROTOCOL_SERIALIZATIONFORMAT_JSON);
}
#endif


#ifdef XSERIALIZABLE_BINARY_ACTIVE
TEST(DIOCOREPROTOCOL_FRAMING, HeaderRoundTripBinary)
{
  HeaderRoundTrip(DIOCOREPROTOCOL_SERIALIZATIONFORMAT_BINARY);
}
#endif


#ifdef XSERIALIZABLE_MSGPACK_ACTIVE
TEST(DIOCOREPROTOCOL_FRAMING, HeaderRoundTripMsgPack)
{
  HeaderRoundTrip(DIOCOREPROTOCOL_SERIALIZATIONFORMAT_MSGPACK);
}
#endif


#ifdef XSERIALIZABLE_XML_ACTIVE
TEST(DIOCOREPROTOCOL_FRAMING, HeaderRoundTripXML)
{
  HeaderRoundTrip(DIOCOREPROTOCOL_SERIALIZATIONFORMAT_XML);
}
#endif


TEST(DIOCOREPROTOCOL_FRAMING, HalfDuplexRejectsSecondSend)
{
  DIOCOREPROTOCOL_CONNECTION connection;
  XUUID                      first;
  XUUID                      second;

  ASSERT_TRUE(first.GenerateRandom());
  ASSERT_TRUE(second.GenerateRandom());

  EXPECT_FALSE(connection.HalfDuplex_HasPendingRequest());
  EXPECT_TRUE(connection.HalfDuplex_TryBeginRequest(&first));
  EXPECT_TRUE(connection.HalfDuplex_HasPendingRequest());
  EXPECT_FALSE(connection.HalfDuplex_TryBeginRequest(&second));

  connection.HalfDuplex_CompleteRequest(&second);
  EXPECT_TRUE(connection.HalfDuplex_HasPendingRequest());

  connection.HalfDuplex_CompleteRequest(&first);
  EXPECT_FALSE(connection.HalfDuplex_HasPendingRequest());
  EXPECT_TRUE(connection.HalfDuplex_TryBeginRequest(&second));
}


TEST(DIOCOREPROTOCOL_FRAMING, ChunkAssemblyManyToOne)
{
  XBUFFER           origin;
  XBUFFER           assembled;
  XVECTOR<XBUFFER*> chunks;
  XDWORD            index;
  XDWORD            maxchunk = 64;

  for(index = 0; index < 200; index++)
    {
      ASSERT_TRUE(origin.Add((XBYTE)(index & 0xFF)));
    }

  ASSERT_TRUE(DIOCOREPROTOCOL_CHUNKASSEMBLY::Split(origin, maxchunk, chunks));
  EXPECT_GT(chunks.GetSize(), (XDWORD)1);

  DIOCOREPROTOCOL_CHUNKASSEMBLY assembly;
  XUUID                         id;

  ASSERT_TRUE(id.GenerateRandom());

  for(index = chunks.GetSize(); index > 0; index--)
    {
      XBUFFER* part = chunks.Get(index - 1);
      ASSERT_TRUE(part != NULL);
      ASSERT_TRUE(assembly.Add(&id, index, chunks.GetSize(), (*part)));
    }

  EXPECT_TRUE(assembly.IsComplete());
  ASSERT_TRUE(assembly.Build(assembled));
  EXPECT_TRUE(assembled.Compare(origin));

  chunks.DeleteContents();
  chunks.DeleteAll();
}


TEST(DIOCOREPROTOCOL_FRAMING, FastCipherProtectRoundTrip)
{
  CIPHERECDSAX25519   alice;
  CIPHERECDSAX25519   bob;
  DIOCOREPROTOCOL_CFG cfg;
  DIOCOREPROTOCOL     server(&cfg, NULL);
  DIOCOREPROTOCOL     client(&cfg, NULL);
  XBUFFER             plain;
  XBUFFER             wire;
  XBUFFER             check;

  ASSERT_TRUE(alice.GenerateRandomPrivateKey());
  ASSERT_TRUE(alice.CreatePublicKey());
  ASSERT_TRUE(bob.GenerateRandomPrivateKey());
  ASSERT_TRUE(bob.CreatePublicKey());
  ASSERT_TRUE(alice.CreateSharedKey(bob.GetKey(CIPHERECDSAX25519_TYPEKEY_PUBLIC)));
  ASSERT_TRUE(bob.CreateSharedKey(alice.GetKey(CIPHERECDSAX25519_TYPEKEY_PUBLIC)));

  ASSERT_TRUE(server.FastCipher_Activate(alice.GetKey(CIPHERECDSAX25519_TYPEKEY_SHARED), CIPHERECDSAX25519_MAXKEY, true));
  ASSERT_TRUE(client.FastCipher_Activate(bob.GetKey(CIPHERECDSAX25519_TYPEKEY_SHARED), CIPHERECDSAX25519_MAXKEY, false));

  for(XDWORD c = 0; c < 48; c++)
    {
      ASSERT_TRUE(plain.Add((XBYTE)(c + 1)));
    }

  wire.CopyFrom(plain);
  ASSERT_TRUE(server.FastCipher_ProtectContent(wire));
  EXPECT_GT(wire.GetSize(), plain.GetSize());
  EXPECT_FALSE(wire.Compare(plain));

  check.CopyFrom(wire);
  ASSERT_TRUE(client.FastCipher_UnprotectContent(check));
  EXPECT_TRUE(check.Compare(plain));

  wire.CopyFrom(plain);
  ASSERT_TRUE(client.FastCipher_ProtectContent(wire));
  check.CopyFrom(wire);
  ASSERT_TRUE(server.FastCipher_UnprotectContent(check));
  EXPECT_TRUE(check.Compare(plain));
}


}
#endif
#endif
#endif
