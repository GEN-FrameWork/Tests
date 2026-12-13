/**-------------------------------------------------------------------------------------------------------------------
*
* @file       UnitTests_DataIO_DIOStreamTLSSignature_MLDSA.cpp
*
* @brief      TLS SignatureScheme ML-DSA tests for server and client CertificateVerify paths
* @ingroup    TESTS
*
* @copyright  EndoraSoft. All rights reserved.
*
* --------------------------------------------------------------------------------------------------------------------*/
#include "GEN_Defines.h"

#ifdef GOOGLETEST_ACTIVE
#include "gtest/gtest.h"
#endif

#if defined(DIO_STREAMTLS_ACTIVE) && defined(CIPHER_ASYMMETRIC_MLDSA65_ACTIVE)
#include "DIOStreamTLSSignature.h"
#include "DIOStreamTLSMessages.h"
#include "DIOStreamTLSConfig.h"
#include "CipherMLDSA65.h"
#include "CipherKeySymmetrical.h"
#include "XBuffer.h"
#endif

#include "GEN_Control.h"

#ifdef GOOGLETEST_ACTIVE
#if defined(DIO_STREAMTLS_ACTIVE) && defined(CIPHER_ASYMMETRIC_MLDSA65_ACTIVE)
namespace TEST_DIOSTREAMTLSSIGNATURE_MLDSA
{


TEST(DIOSTREAMTLSSIGNATURE_MLDSA, ServerAndClientCertificateVerifyShareSameSignVerifyAPI)
{
  // Both DIOSTREAMTLS13HANDSHAKESERVER and DIOSTREAMTLS13HANDSHAKECLIENT call
  // DIOSTREAMTLSSIGNATURE::Sign / ::Verify for CertificateVerify.
  CIPHERMLDSA65 mldsa;
  XBUFFER publicraw;
  XBUFFER privateraw;
  ASSERT_TRUE(mldsa.KeyPair_Create(publicraw, privateraw));

  CIPHERKEYSYMMETRICAL publickey;
  CIPHERKEYSYMMETRICAL privatekey;
  publickey.SetType(CIPHERKEYTYPE_MLDSA65_PUBLIC);
  privatekey.SetType(CIPHERKEYTYPE_MLDSA65_PRIVATE);
  ASSERT_TRUE(publickey.Set(publicraw));
  ASSERT_TRUE(privatekey.Set(privateraw));

  EXPECT_TRUE(DIOSTREAMTLSSIGNATURE::IsSupported(DIOSTREAMTLS_MSG_SIGNATURESCHEME_MLDSA65, &publickey));

  XBUFFER content;
  ASSERT_TRUE(content.Add((XBYTE*)"TLS 1.3 CertificateVerify transcript hash context", 49));

  XBUFFER serversignature;
  ASSERT_TRUE(DIOSTREAMTLSSIGNATURE::Sign(DIOSTREAMTLS_MSG_SIGNATURESCHEME_MLDSA65, &privatekey, &publickey, content, serversignature));
  EXPECT_TRUE(DIOSTREAMTLSSIGNATURE::Verify(DIOSTREAMTLS_MSG_SIGNATURESCHEME_MLDSA65, &publickey, content, serversignature));

  // Mutual auth: client CertificateVerify uses the same Sign/Verify entry points.
  XBUFFER clientsignature;
  ASSERT_TRUE(DIOSTREAMTLSSIGNATURE::Sign(DIOSTREAMTLS_MSG_SIGNATURESCHEME_MLDSA65, &privatekey, &publickey, content, clientsignature));
  EXPECT_TRUE(DIOSTREAMTLSSIGNATURE::Verify(DIOSTREAMTLS_MSG_SIGNATURESCHEME_MLDSA65, &publickey, content, clientsignature));
}


TEST(DIOSTREAMTLSSIGNATURE_MLDSA, ConfigAcceptsMLDSA65PrivateKeyForServerAndClient)
{
  CIPHERMLDSA65 mldsa;
  XBUFFER publicraw;
  XBUFFER privateraw;
  ASSERT_TRUE(mldsa.KeyPair_Create(publicraw, privateraw));

  CIPHERKEYSYMMETRICAL privatekey;
  privatekey.SetType(CIPHERKEYTYPE_MLDSA65_PRIVATE);
  ASSERT_TRUE(privatekey.Set(privateraw));

  DIOSTREAMTLSCONFIG config;
  EXPECT_TRUE(config.SetLocalPrivateKey(&privatekey));
  EXPECT_FALSE(config.HasLocalCredentials()); // chain still required for a usable profile

  DIOSTREAMTLSSERVERCREDENTIALS snicredentials;
  EXPECT_TRUE(snicredentials.SetPrivateKey(&privatekey));
  ASSERT_TRUE(snicredentials.GetPrivateKey() != NULL);
  EXPECT_EQ(snicredentials.GetPrivateKey()->GetType(), CIPHERKEYTYPE_MLDSA65_PRIVATE);
}


}
#endif
#endif
