/**-------------------------------------------------------------------------------------------------------------------
*
* @file       UnitTests_Cipher_CipherMLDSA87.cpp
*
* @class      UNITTESTS_CIPHER_CIPHERMLDSA87
* @brief      Cipher unit tests for CIPHERMLDSA87 class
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

#include "UnitTests_Cipher_CipherMLDSA87.h"

#ifdef GOOGLETEST_ACTIVE
#include "gtest/gtest.h"
#endif

#include "CipherMLDSA87.h"
#include "CipherMLDSA87Core.h"
#include "HashSHA2.h"
#include "XBuffer.h"
#include "XString.h"

#include <string.h>



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"



/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


#ifdef GOOGLETEST_ACTIVE
namespace TEST_CIPHERMLDSA87
{

static bool DigestIs(XBYTE* data, XDWORD size, const XCHAR* expect)
{
  HASHSHA2 hash(HASHSHA2TYPE_256);
  XSTRING hex;

  if(!hash.Do(data, size)) return false;
  if(!hash.GetResultString(hex)) return false;

  return hex.Compare(expect, true) == 0;
}


TEST(UNITTESTS_CIPHERMLDSA87_CLASSNAME, KeyPairCreateProducesFipsSizes)
{
  CIPHERMLDSA87 mldsa;
  XBUFFER publickey;
  XBUFFER privatekey;

  ASSERT_TRUE(mldsa.KeyPair_Create(publickey, privatekey));
  EXPECT_EQ(publickey.GetSize(), (XDWORD)CIPHERMLDSA87_PUBLICKEYSIZE);
  EXPECT_EQ(privatekey.GetSize(), (XDWORD)CIPHERMLDSA87_PRIVATEKEYSIZE);
}


TEST(UNITTESTS_CIPHERMLDSA87_CLASSNAME, SignThenVerifyRoundTripRejectsTamper)
{
  CIPHERMLDSA87 keygen;
  XBUFFER publickey;
  XBUFFER privatekey;
  XBUFFER message;
  XBUFFER signature;
  XBYTE text[] = { 'G', 'E', 'N' };

  ASSERT_TRUE(keygen.KeyPair_Create(publickey, privatekey));
  ASSERT_TRUE(message.Add(text, sizeof(text)));

  CIPHERMLDSA87 signer;
  ASSERT_TRUE(signer.Sign(privatekey, message, signature));
  EXPECT_EQ(signature.GetSize(), (XDWORD)CIPHERMLDSA87_SIGNATURESIZE);

  CIPHERMLDSA87 verifier;
  EXPECT_TRUE(verifier.Verify(publickey, message, signature));

  signature.Get()[0] ^= 0x01;
  EXPECT_FALSE(verifier.Verify(publickey, message, signature));
}


TEST(UNITTESTS_CIPHERMLDSA87_CLASSNAME, FIPS204_KnownAnswer_KeyGenAndDeterministicSign)
{
  static const XBYTE seed[32] =
  {
    0xA1, 0x6F, 0x5B, 0x07, 0x96, 0x70, 0x3E, 0x2D, 0x1A, 0x01, 0x40, 0xA3, 0x5C, 0xBF, 0x36, 0xEF,
    0xAB, 0xE7, 0x0E, 0x75, 0x2B, 0xA5, 0x9B, 0x6A, 0x9A, 0x0E, 0x9C, 0x4B, 0x05, 0x30, 0x2F, 0x73
  };
  XBYTE pk[CIPHERMLDSA87_PUBLICKEYSIZE];
  XBYTE sk[CIPHERMLDSA87_PRIVATEKEYSIZE];
  XBYTE rnd[CIPHERMLDSA87_RNDSIZE];
  XBYTE sig[CIPHERMLDSA87_SIGNATURESIZE];
  XBYTE message[] = { 'G', 'E', 'N' };

  memset(rnd, 0, sizeof(rnd));

  ASSERT_TRUE(CIPHERMLDSA87CORE::KeyPair(seed, pk, sk));
  EXPECT_TRUE(DigestIs(pk, sizeof(pk), _L("33f49649f05ec2fc3b050007b18ade043bbc8d1c0ded03a269d540486daaa5f4")));
  EXPECT_TRUE(DigestIs(sk, sizeof(sk), _L("c64e15742f27d7d8e2832f7d55a5c014f2c9536082f3a3181cfc6246908dd649")));

  ASSERT_TRUE(CIPHERMLDSA87CORE::Sign(rnd, sk, message, sizeof(message), NULL, 0, sig));
  EXPECT_TRUE(CIPHERMLDSA87CORE::Verify(pk, message, sizeof(message), NULL, 0, sig));
  EXPECT_TRUE(DigestIs(sig, sizeof(sig), _L("103b66f9bf7382563224daed41a0fbdf2d6d64716ab5a0e9ba6dd5ad1be31f38")));
}


}
#endif
