/**-------------------------------------------------------------------------------------------------------------------
*
* @file       UnitTests_Cipher_CipherSLHDSA_SHA2_128s.cpp
* @brief      Unit tests for SLH-DSA-SHA2-128s file signing
* @ingroup    TESTS
* @copyright  EndoraSoft. All rights reserved.
* --------------------------------------------------------------------------------------------------------------------*/
#include "GEN_Defines.h"
#include "UnitTests_Cipher_CipherSLHDSA_SHA2_128s.h"
#ifdef GOOGLETEST_ACTIVE
#include "gtest/gtest.h"
#endif
#ifdef CIPHER_ASYMMETRIC_SLHDSA_ACTIVE
#include "CipherSLHDSA_SHA2_128s.h"
#include "CipherSLHDSA_SHA2_128sCore.h"
#include "CipherMLDSA_Random.h"
#include "XBuffer.h"
#endif
#include "GEN_Control.h"

#ifdef GOOGLETEST_ACTIVE
#ifdef CIPHER_ASYMMETRIC_SLHDSA_ACTIVE
namespace TEST_CIPHERSLHDSA_SHA2_128S
{
TEST(UNITTESTS_CIPHERSLHDSA_SHA2_128S_CLASSNAME, FileSignVerifyRoundTrip)
{
  CIPHERSLHDSASHA2128S slhdsa;
  XBUFFER publickey;
  XBUFFER privatekey;
  ASSERT_TRUE(slhdsa.KeyPair_Create(publickey, privatekey));
  EXPECT_EQ(publickey.GetSize(), (XDWORD)CIPHERSLHDSA_SHA2_128S_PUBLICKEYSIZE);
  EXPECT_EQ(privatekey.GetSize(), (XDWORD)CIPHERSLHDSA_SHA2_128S_PRIVATEKEYSIZE);

  XBUFFER filebytes;
  ASSERT_TRUE(filebytes.Add((XBYTE*)"GEN framework software package payload", 39));

  XBUFFER signature;
  ASSERT_TRUE(slhdsa.Sign(filebytes, privatekey, signature));
  EXPECT_EQ(signature.GetSize(), (XDWORD)CIPHERSLHDSA_SHA2_128S_SIGNATURESIZE);
  EXPECT_TRUE(slhdsa.Verify(filebytes, publickey, signature));
}


TEST(UNITTESTS_CIPHERSLHDSA_SHA2_128S_CLASSNAME, KeyPairFailsWithoutRandomHook)
{
  uint8_t pk[CIPHERSLHDSA_SHA2_128S_PUBLICKEYSIZE];
  uint8_t sk[CIPHERSLHDSA_SHA2_128S_PRIVATEKEYSIZE];

  CIPHERMLDSA_SetRandomHook(0);
  EXPECT_FALSE(CIPHERSLHDSA_SHA2_128SCORE::KeyPair(pk, sk));

  // Constructor reinstalls the XRAND hook for any later SLH use in this process.
  CIPHERSLHDSASHA2128S restore;
  XBUFFER publickey;
  XBUFFER privatekey;
  EXPECT_TRUE(restore.KeyPair_Create(publickey, privatekey));
}
}
#endif
#endif
