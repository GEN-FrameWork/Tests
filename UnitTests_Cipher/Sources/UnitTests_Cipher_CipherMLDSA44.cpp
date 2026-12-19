/**-------------------------------------------------------------------------------------------------------------------
*
* @file       UnitTests_Cipher_CipherMLDSA44.cpp
*
* @class      UNITTESTS_CIPHER_CIPHERMLDSA44
* @brief      Cipher unit tests for CIPHERMLDSA44 class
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

#include "UnitTests_Cipher_CipherMLDSA44.h"

#ifdef GOOGLETEST_ACTIVE
#include "gtest/gtest.h"
#endif

#include "CipherMLDSA44.h"
#include "CipherMLDSA44Core.h"
#include "HashSHA2.h"
#include "XBuffer.h"
#include "XString.h"

#include <string.h>



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"



/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


#ifdef GOOGLETEST_ACTIVE
namespace TEST_CIPHERMLDSA44
{

static bool DigestIs(XBYTE* data, XDWORD size, const XCHAR* expect)
{
  HASHSHA2 hash(HASHSHA2TYPE_256);
  XSTRING hex;

  if(!hash.Do(data, size)) return false;
  if(!hash.GetResultString(hex)) return false;

  return hex.Compare(expect, true) == 0;
}


TEST(UNITTESTS_CIPHERMLDSA44_CLASSNAME, KeyPairCreateProducesFipsSizes)
{
  CIPHERMLDSA44 mldsa;
  XBUFFER publickey;
  XBUFFER privatekey;

  ASSERT_TRUE(mldsa.KeyPair_Create(publickey, privatekey));
  EXPECT_EQ(publickey.GetSize(), (XDWORD)CIPHERMLDSA44_PUBLICKEYSIZE);
  EXPECT_EQ(privatekey.GetSize(), (XDWORD)CIPHERMLDSA44_PRIVATEKEYSIZE);
}


TEST(UNITTESTS_CIPHERMLDSA44_CLASSNAME, SignThenVerifyRoundTripRejectsTamper)
{
  CIPHERMLDSA44 keygen;
  XBUFFER publickey;
  XBUFFER privatekey;
  XBUFFER message;
  XBUFFER signature;
  XBYTE text[] = { 'G', 'E', 'N' };

  ASSERT_TRUE(keygen.KeyPair_Create(publickey, privatekey));
  ASSERT_TRUE(message.Add(text, sizeof(text)));

  CIPHERMLDSA44 signer;
  ASSERT_TRUE(signer.Sign(privatekey, message, signature));
  EXPECT_EQ(signature.GetSize(), (XDWORD)CIPHERMLDSA44_SIGNATURESIZE);

  CIPHERMLDSA44 verifier;
  EXPECT_TRUE(verifier.Verify(publickey, message, signature));

  signature.Get()[0] ^= 0x01;
  EXPECT_FALSE(verifier.Verify(publickey, message, signature));
}


TEST(UNITTESTS_CIPHERMLDSA44_CLASSNAME, FIPS204_KnownAnswer_KeyGenAndDeterministicSign)
{
  static const XBYTE seed[32] =
  {
    0x71, 0x94, 0xB1, 0x3C, 0x95, 0x23, 0x10, 0x10, 0xAF, 0xD2, 0xC9, 0x09, 0x99, 0x2B, 0xD2, 0x00,
    0x3B, 0xA6, 0xF4, 0x37, 0xC3, 0x88, 0x6B, 0xDB, 0xE3, 0xF6, 0xB8, 0x67, 0xA1, 0x4B, 0xA1, 0x61
  };
  XBYTE pk[CIPHERMLDSA44_PUBLICKEYSIZE];
  XBYTE sk[CIPHERMLDSA44_PRIVATEKEYSIZE];
  XBYTE rnd[CIPHERMLDSA44_RNDSIZE];
  XBYTE sig[CIPHERMLDSA44_SIGNATURESIZE];
  XBYTE message[] = { 'G', 'E', 'N' };

  memset(rnd, 0, sizeof(rnd));

  ASSERT_TRUE(CIPHERMLDSA44CORE::KeyPair(seed, pk, sk));
  EXPECT_TRUE(DigestIs(pk, sizeof(pk), _L("838b88b6ac41e2c60698173e08ca173d0b0d2839205806e56a8a3d53195f3a03")));
  EXPECT_TRUE(DigestIs(sk, sizeof(sk), _L("1c911d163cd0a5563e06f22403f7e16334fee17c2abb66f11ddf39ca6307ec58")));

  ASSERT_TRUE(CIPHERMLDSA44CORE::Sign(rnd, sk, message, sizeof(message), NULL, 0, sig));
  EXPECT_TRUE(CIPHERMLDSA44CORE::Verify(pk, message, sizeof(message), NULL, 0, sig));
  EXPECT_TRUE(DigestIs(sig, sizeof(sig), _L("3c79ed069ecb2ed9d36a7e31334e007f8cda99179239c6f07b6e9a5c6fe1e1b3")));
}


}
#endif
