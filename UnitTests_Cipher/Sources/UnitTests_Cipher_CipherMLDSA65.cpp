/**-------------------------------------------------------------------------------------------------------------------
*
* @file       UnitTests_Cipher_CipherMLDSA65.cpp
*
* @class      UNITTESTS_CIPHER_CIPHERMLDSA65
* @brief      Cipher unit tests for CIPHERMLDSA65 class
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

#include "UnitTests_Cipher_CipherMLDSA65.h"

#ifdef GOOGLETEST_ACTIVE
#include "gtest/gtest.h"
#endif

#include "CipherMLDSA65.h"
#include "CipherMLDSA65Core.h"
#include "HashSHA2.h"
#include "XBuffer.h"
#include "XString.h"

#include <string.h>



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"



/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


#ifdef GOOGLETEST_ACTIVE
namespace TEST_CIPHERMLDSA65
{

static bool DigestIs(XBYTE* data, XDWORD size, const XCHAR* expect)
{
  HASHSHA2 hash(HASHSHA2TYPE_256);
  XSTRING hex;

  if(!hash.Do(data, size)) return false;
  if(!hash.GetResultString(hex)) return false;

  return hex.Compare(expect, true) == 0;
}


TEST(UNITTESTS_CIPHERMLDSA65_CLASSNAME, KeyPairCreateProducesFipsSizes)
{
  CIPHERMLDSA65 mldsa;
  XBUFFER publickey;
  XBUFFER privatekey;

  ASSERT_TRUE(mldsa.KeyPair_Create(publickey, privatekey));
  EXPECT_EQ(publickey.GetSize(), (XDWORD)CIPHERMLDSA65_PUBLICKEYSIZE);
  EXPECT_EQ(privatekey.GetSize(), (XDWORD)CIPHERMLDSA65_PRIVATEKEYSIZE);
}


TEST(UNITTESTS_CIPHERMLDSA65_CLASSNAME, SignThenVerifyRoundTrip)
{
  CIPHERMLDSA65 keygen;
  XBUFFER publickey;
  XBUFFER privatekey;
  XBUFFER message;
  XBUFFER signature;
  XBYTE text[] = { 'G', 'E', 'N' };

  ASSERT_TRUE(keygen.KeyPair_Create(publickey, privatekey));
  ASSERT_TRUE(message.Add(text, sizeof(text)));

  CIPHERMLDSA65 signer;
  ASSERT_TRUE(signer.Sign(privatekey, message, signature));
  EXPECT_EQ(signature.GetSize(), (XDWORD)CIPHERMLDSA65_SIGNATURESIZE);

  CIPHERMLDSA65 verifier;
  EXPECT_TRUE(verifier.Verify(publickey, message, signature));
}


TEST(UNITTESTS_CIPHERMLDSA65_CLASSNAME, TamperedSignatureAndWrongKeyFail)
{
  CIPHERMLDSA65 keygena;
  CIPHERMLDSA65 keygenb;
  XBUFFER publickeya;
  XBUFFER privatekeya;
  XBUFFER publickeyb;
  XBUFFER privatekeyb;
  XBUFFER message;
  XBUFFER signature;
  XBYTE text[] = { 'm', 'l', 'd', 's', 'a' };

  ASSERT_TRUE(keygena.KeyPair_Create(publickeya, privatekeya));
  ASSERT_TRUE(keygenb.KeyPair_Create(publickeyb, privatekeyb));
  ASSERT_TRUE(message.Add(text, sizeof(text)));

  CIPHERMLDSA65 signer;
  ASSERT_TRUE(signer.Sign(privatekeya, message, signature));

  signature.Get()[0] ^= 0x01;

  CIPHERMLDSA65 verifier;
  EXPECT_FALSE(verifier.Verify(publickeya, message, signature));

  signature.Get()[0] ^= 0x01;
  EXPECT_TRUE(verifier.Verify(publickeya, message, signature));
  EXPECT_FALSE(verifier.Verify(publickeyb, message, signature));

  XBUFFER empty;
  EXPECT_FALSE(verifier.Verify(empty, message, signature));
  EXPECT_FALSE(verifier.Verify(publickeya, message, empty));
}


TEST(UNITTESTS_CIPHERMLDSA65_CLASSNAME, FIPS204_KnownAnswer_KeyGenAndDeterministicSign)
{
  // ACVP ML-DSA-keyGen-FIPS204 tgId 2 tcId 1, plus a deterministic signature of "GEN".
  static const XBYTE seed[32] =
  {
    0xA9, 0x91, 0xFD, 0x42, 0xB0, 0x71, 0xD4, 0x9C, 0x48, 0xAE, 0x3E, 0x75, 0xC6, 0x47, 0x45, 0x9E,
    0x0D, 0xAA, 0xD1, 0xE1, 0xBA, 0x35, 0x6A, 0x04, 0x80, 0x19, 0x12, 0xD3, 0x29, 0x4B, 0xCF, 0xF8
  };
  XBYTE pk[CIPHERMLDSA65_PUBLICKEYSIZE];
  XBYTE sk[CIPHERMLDSA65_PRIVATEKEYSIZE];
  XBYTE rnd[CIPHERMLDSA65_RNDSIZE];
  XBYTE sig[CIPHERMLDSA65_SIGNATURESIZE];
  XBYTE message[] = { 'G', 'E', 'N' };

  memset(rnd, 0, sizeof(rnd));

  ASSERT_TRUE(CIPHERMLDSA65CORE::KeyPair(seed, pk, sk));
  EXPECT_TRUE(DigestIs(pk, sizeof(pk), _L("b1a7d0d2f0d7a04b9d5ffccd9bd578864dab4a01cdd7f70a05cd1f4f0672e43a")));
  EXPECT_TRUE(DigestIs(sk, sizeof(sk), _L("56c53ac82fbff7d81b7a8cfbbc73011ceccad677e16dc53f2ece66d49aa11edd")));

  ASSERT_TRUE(CIPHERMLDSA65CORE::Sign(rnd, sk, message, sizeof(message), NULL, 0, sig));
  EXPECT_TRUE(CIPHERMLDSA65CORE::Verify(pk, message, sizeof(message), NULL, 0, sig));
  EXPECT_TRUE(DigestIs(sig, sizeof(sig), _L("3db34d35504b678e8b0b481714118063fde3777c60c90e0412f17ca522900d63")));

  sig[16] ^= 0x80;
  EXPECT_FALSE(CIPHERMLDSA65CORE::Verify(pk, message, sizeof(message), NULL, 0, sig));
}


}
#endif
