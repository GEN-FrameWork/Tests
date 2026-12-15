/**-------------------------------------------------------------------------------------------------------------------
*
* @file       UnitTests_DataIO_DIOCoreProtocol_FileTransfer.cpp
*
* @class      UNITTESTS_DATAIO_DIOCOREPROTOCOL_FILETRANSFER
* @brief      DataIO unit tests for CoreProtocol file transfer envelope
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

#include "DIOCoreProtocol.h"
#include "DIOCoreProtocol_CFG.h"
#include "DIOCoreProtocol_FileTransfer.h"
#include "DIOCoreProtocol_Header.h"
#include "DIOCoreProtocol_Serialization.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/

#ifdef GOOGLETEST_ACTIVE
#ifdef DIO_ACTIVE
#ifdef DIO_COREPROTOCOL_ACTIVE
#ifdef DIO_COREPROTOCOL_FILETRANSFER_ACTIVE
namespace TEST_DIOCOREPROTOCOL_FILETRANSFER
{


static bool FillPattern(XBUFFER& data, XDWORD size)
{
  XDWORD index;

  if(!data.Resize(size))
    {
      return false;
    }

  for(index = 0; index < size; index++)
    {
      data.Get()[index] = (XBYTE)(index & 0xFF);
    }

  return true;
}


static void EnvelopeRoundTrip(XDWORD payloadsize)
{
  DIOCOREPROTOCOL_FILETRANSFER source;
  DIOCOREPROTOCOL_FILETRANSFER decoded;
  XBUFFER                      envelope;
  XBUFFER                      payload;
  XDWORD                       crc32 = 0;

  ASSERT_TRUE(FillPattern(payload, payloadsize));
  ASSERT_TRUE(source.GetFileData()->CopyFrom(payload));

  source.GetOrigin()->Set(NL("origin/bin.dat"));
  source.GetDestination()->Set(NL("dest/bin.dat"));
  source.SetFileSize(payloadsize);
  ASSERT_TRUE(DIOCOREPROTOCOL_FILETRANSFER::CalculeCRC32(payload, crc32));
  source.SetCRC32(crc32);

  ASSERT_TRUE(source.SerializeEnvelope(envelope));
  ASSERT_GT(envelope.GetSize(), (XDWORD)0);

  ASSERT_TRUE(decoded.DeserializeEnvelope(envelope));
  EXPECT_EQ(decoded.GetOrigin()->Compare(NL("origin/bin.dat")), 0);
  EXPECT_EQ(decoded.GetDestination()->Compare(NL("dest/bin.dat")), 0);
  EXPECT_EQ(decoded.GetFileSize(), payloadsize);
  EXPECT_EQ(decoded.GetCRC32(), crc32);
  EXPECT_EQ(decoded.GetFileData()->GetSize(), payloadsize);

  for(XDWORD index = 0; index < payloadsize; index++)
    {
      EXPECT_EQ(decoded.GetFileData()->Get()[index], payload.Get()[index]);
    }
}


TEST(DIOCOREPROTOCOL_FILETRANSFER, EnvelopeRoundTripSmall)
{
  EnvelopeRoundTrip(128);
}


TEST(DIOCOREPROTOCOL_FILETRANSFER, EnvelopeRoundTripAboveChunk)
{
  EnvelopeRoundTrip(DIOCOREPROTOCOL_CONTENT_MAXCHUNK + 512);
}


TEST(DIOCOREPROTOCOL_FILETRANSFER, ConfirmSerializeRoundTrip)
{
  DIOCOREPROTOCOL_FILETRANSFERCONFIRM confirm;
  DIOCOREPROTOCOL_FILETRANSFERCONFIRM decoded;
  XBUFFER                             encoded;

  confirm.SetStatus(true);
  confirm.GetError()->Set(NL("ok"));

  ASSERT_TRUE(DIOCOREPROTOCOL_SERIALIZATION::SerializeToBuffer(DIOCOREPROTOCOL_SERIALIZATIONFORMAT_BINARY, &confirm, encoded));
  ASSERT_TRUE(DIOCOREPROTOCOL_SERIALIZATION::DeserializeFromBuffer(DIOCOREPROTOCOL_SERIALIZATIONFORMAT_BINARY, &decoded, encoded));
  EXPECT_TRUE(decoded.GetStatus());
  EXPECT_EQ(decoded.GetError()->Compare(NL("ok")), 0);
}


TEST(DIOCOREPROTOCOL_FILETRANSFER, CFGMaxFileSizeDefault)
{
  DIOCOREPROTOCOL_CFG cfg;

  EXPECT_EQ(cfg.GetMaxFileSize(), (XDWORD)DIOCOREPROTOCOL_CFG_DEFAULT_MAXFILESIZE);

  cfg.SetMaxFileSize(1024);
  EXPECT_EQ(cfg.GetMaxFileSize(), (XDWORD)1024);
}


TEST(DIOCOREPROTOCOL_FILETRANSFER, HeaderOperationStrings)
{
  DIOCOREPROTOCOL_HEADER header;
  XSTRING                operationstr;
  DIOCOREPROTOCOL_HEADER_OPERATION operation = DIOCOREPROTOCOL_HEADER_OPERATION_UNKNOWN;

  header.SetOperation(DIOCOREPROTOCOL_HEADER_OPERATION_FILESEND);
#ifdef DIOCOREPROTOCOL_HUMANFORMAT_ACTIVE
  ASSERT_TRUE(header.GetOperationToString(operationstr));
  EXPECT_EQ(operationstr.Compare(DIOCOREPROTOCOL_HEADER_OPERATION_STRING_FILESEND), 0);
  ASSERT_TRUE(header.GetOperationFromString(&operationstr, operation));
  EXPECT_EQ(operation, DIOCOREPROTOCOL_HEADER_OPERATION_FILESEND);

  header.SetOperation(DIOCOREPROTOCOL_HEADER_OPERATION_FILEASK);
  ASSERT_TRUE(header.GetOperationToString(operationstr));
  EXPECT_EQ(operationstr.Compare(DIOCOREPROTOCOL_HEADER_OPERATION_STRING_FILEASK), 0);
  ASSERT_TRUE(header.GetOperationFromString(&operationstr, operation));
  EXPECT_EQ(operation, DIOCOREPROTOCOL_HEADER_OPERATION_FILEASK);
#else
  EXPECT_EQ(header.GetOperation(), DIOCOREPROTOCOL_HEADER_OPERATION_FILESEND);
  header.SetOperation(DIOCOREPROTOCOL_HEADER_OPERATION_FILEASK);
  EXPECT_EQ(header.GetOperation(), DIOCOREPROTOCOL_HEADER_OPERATION_FILEASK);
  (void)operationstr;
  (void)operation;
#endif
}


}
#endif /* DIO_COREPROTOCOL_FILETRANSFER_ACTIVE */
#endif
#endif
#endif
