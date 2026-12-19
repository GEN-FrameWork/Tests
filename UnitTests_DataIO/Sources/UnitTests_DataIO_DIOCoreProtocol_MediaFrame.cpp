/**-------------------------------------------------------------------------------------------------------------------
*
* @file       UnitTests_DataIO_DIOCoreProtocol_MediaFrame.cpp
*
* @class      UNITTESTS_DATAIO_DIOCOREPROTOCOL_MEDIAFRAME
* @brief      DataIO unit tests for CoreProtocol media frame envelope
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

#include "DIOCoreProtocol_Header.h"
#include "DIOCoreProtocol_MediaFrame.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/

#ifdef GOOGLETEST_ACTIVE
#ifdef DIO_ACTIVE
#ifdef DIO_COREPROTOCOL_ACTIVE
#ifdef DIO_COREPROTOCOL_MEDIAFRAME_ACTIVE
namespace TEST_DIOCOREPROTOCOL_MEDIAFRAME
{


TEST(DIOCOREPROTOCOL_MEDIAFRAME, EnvelopeRoundTrip)
{
  DIOCOREPROTOCOL_MEDIAFRAME source;
  DIOCOREPROTOCOL_MEDIAFRAME decoded;
  XBUFFER                    envelope;
  XBYTE                      payload[] = { 0xFF, 0xD8, 0x01, 0x02, 0xFF, 0xD9 };

  source.SetStreamID(7);
  source.SetPixelFormat(4); /* DIOCAMERA_PIXELFORMAT_MJPEG_COMPRESSED */
  source.SetWidth(640);
  source.SetHeight(480);
  source.SetSequence(42);
  source.SetTimestamp(1000);
  source.GetPayload()->Add(payload, sizeof(payload));

  ASSERT_TRUE(source.SerializeEnvelope(envelope));
  ASSERT_GT(envelope.GetSize(), (XDWORD)0);

  ASSERT_TRUE(decoded.DeserializeEnvelope(envelope));
  EXPECT_EQ(decoded.GetStreamID(), (XDWORD)7);
  EXPECT_EQ(decoded.GetPixelFormat(), (XDWORD)4);
  EXPECT_EQ(decoded.GetWidth(), (XDWORD)640);
  EXPECT_EQ(decoded.GetHeight(), (XDWORD)480);
  EXPECT_EQ(decoded.GetSequence(), (XQWORD)42);
  EXPECT_EQ(decoded.GetTimestamp(), (XQWORD)1000);
  EXPECT_EQ(decoded.GetPayload()->GetSize(), sizeof(payload));
  EXPECT_EQ(decoded.GetPayload()->Get()[0], (XBYTE)0xFF);
  EXPECT_EQ(decoded.GetPayload()->Get()[1], (XBYTE)0xD8);
}


TEST(DIOCOREPROTOCOL_MEDIAFRAME, RejectBadMagic)
{
  DIOCOREPROTOCOL_MEDIAFRAME decoded;
  XBUFFER                    envelope;

  envelope.Add((XDWORD)0xDEADBEEF);
  envelope.Add((XDWORD)1);

  EXPECT_FALSE(decoded.DeserializeEnvelope(envelope));
}


TEST(DIOCOREPROTOCOL_HEADER, FrameSendOperationString)
{
  #ifdef DIOCOREPROTOCOL_HUMANFORMAT_ACTIVE
  DIOCOREPROTOCOL_HEADER header;
  XSTRING                opstr;

  header.SetOperation(DIOCOREPROTOCOL_HEADER_OPERATION_FRAMESEND);
  EXPECT_TRUE(header.GetOperationToString(opstr));
  EXPECT_EQ(opstr.Compare(DIOCOREPROTOCOL_HEADER_OPERATION_STRING_FRAMESEND), 0);

  DIOCOREPROTOCOL_HEADER_OPERATION op = DIOCOREPROTOCOL_HEADER_OPERATION_UNKNOWN;
  EXPECT_TRUE(header.GetOperationFromString(&opstr, op));
  EXPECT_EQ(op, DIOCOREPROTOCOL_HEADER_OPERATION_FRAMESEND);
  #endif
}


}
#endif
#endif
#endif
#endif
