/**-------------------------------------------------------------------------------------------------------------------
*
* @file       UnitTests_DataIO_DIOStreamTLS13_PQCHandshake.cpp
*
* @brief      End-to-end TLS 1.3 handshake with hybrid KEM and ML-DSA-65 CertificateVerify
* @ingroup    TESTS
*
* @copyright  EndoraSoft. All rights reserved.
*
* --------------------------------------------------------------------------------------------------------------------*/
#include "GEN_Defines.h"

#ifdef GOOGLETEST_ACTIVE
#include "gtest/gtest.h"
#endif

#if defined(DIO_STREAMTLS_ACTIVE) && defined(CIPHER_ASYMMETRIC_MLDSA65_ACTIVE) && \
    defined(CIPHER_ASYMMETRIC_X25519_ACTIVE) && defined(CIPHER_ASYMMETRIC_MLKEM768_ACTIVE)

#include "DIOStreamTLSConfig.h"
#include "DIOStreamTLS13Session.h"
#include "DIOStreamTLS13HandshakeClient.h"
#include "DIOStreamTLS13HandshakeServer.h"
#include "DIOStreamTLSMessages.h"
#include "CipherMLDSA65.h"
#include "CipherKeySymmetrical.h"
#include "CipherCertificateX509.h"
#include "XBuffer.h"

#endif

#include "GEN_Control.h"

#ifdef GOOGLETEST_ACTIVE
#if defined(DIO_STREAMTLS_ACTIVE) && defined(CIPHER_ASYMMETRIC_MLDSA65_ACTIVE) && \
    defined(CIPHER_ASYMMETRIC_X25519_ACTIVE) && defined(CIPHER_ASYMMETRIC_MLKEM768_ACTIVE)
namespace TEST_DIOSTREAMTLS13_PQCHANDSHAKE
{


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool TakeFirstHandshakeRecord(XBUFFER& records, XBUFFER& handshake, XBUFFER& rest)
* @brief      Split the leading cleartext TLS handshake record from a record flight
* @ingroup    TESTS
*
* --------------------------------------------------------------------------------------------------------------------*/
static bool TakeFirstHandshakeRecord(XBUFFER& records, XBUFFER& handshake, XBUFFER& rest)
{
  handshake.Delete();
  rest.Delete();

  if(records.GetSize() < 5) return false;

  XBYTE* data = records.Get();
  XBYTE  type = data[0];
  XWORD  length = (XWORD)((((XWORD)data[3]) << 8) | data[4]);

  if(type != DIOSTREAMTLS_MSG_CONTENTTYPE_HANDSHAKE) return false;
  if(records.GetSize() < (XDWORD)(5 + length)) return false;

  if(!handshake.Add(data + 5, length)) return false;
  if(records.GetSize() > (XDWORD)(5 + length))
    {
      if(!rest.Add(data + 5 + length, records.GetSize() - 5 - length)) return false;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool MintMLDSA65SelfSigned(XBUFFER& certder, CIPHERKEYSYMMETRICAL& privatekey, CIPHERKEYSYMMETRICAL& publickey, XCHAR* commonname)
* @brief      Create an ML-DSA-65 key pair and a Decode-compatible self-signed certificate
* @ingroup    TESTS
*
* --------------------------------------------------------------------------------------------------------------------*/
static bool MintMLDSA65SelfSigned(XBUFFER& certder, CIPHERKEYSYMMETRICAL& privatekey, CIPHERKEYSYMMETRICAL& publickey, XCHAR* commonname)
{
  CIPHERMLDSA65 mldsa;
  XBUFFER publicraw;
  XBUFFER privateraw;
  CIPHERCERTIFICATEX509 encoder;

  certder.Delete();
  if(!mldsa.KeyPair_Create(publicraw, privateraw)) return false;

  publickey.SetType(CIPHERKEYTYPE_MLDSA65_PUBLIC);
  privatekey.SetType(CIPHERKEYTYPE_MLDSA65_PRIVATE);
  if(!publickey.Set(publicraw) || !privatekey.Set(privateraw)) return false;

  return encoder.EncodeSelfSigned(&privatekey, &publickey, commonname, certder);
}


TEST(DIOSTREAMTLS13_PQCHANDSHAKE, EncodeSelfSignedMLDSA65RoundTripsDecodeAndVerify)
{
  CIPHERKEYSYMMETRICAL privatekey;
  CIPHERKEYSYMMETRICAL publickey;
  XBUFFER certder;
  ASSERT_TRUE(MintMLDSA65SelfSigned(certder, privatekey, publickey, _L("localhost")));

  CIPHERCERTIFICATEX509 decoded;
  ASSERT_TRUE(decoded.Decode(certder));
  EXPECT_EQ(decoded.GetAlgorithmType(), CIPHERCERTIFICATEX509_ALGORITHM_TYPE_MLDSA65);
  EXPECT_TRUE(decoded.IsPublicCipherKeyValid());
  EXPECT_TRUE(decoded.IsValidDates());
  EXPECT_TRUE(decoded.VerifySignature(decoded.GetPublicCipherKey()));
}


TEST(DIOSTREAMTLS13_PQCHANDSHAKE, ClientServerHandshakeHybridKEMAndMLDSA65)
{
  CIPHERKEYSYMMETRICAL serverprivate;
  CIPHERKEYSYMMETRICAL serverpublic;
  XBUFFER servercertder;
  ASSERT_TRUE(MintMLDSA65SelfSigned(servercertder, serverprivate, serverpublic, _L("localhost")));

  DIOSTREAMTLSCONFIG serverconfig;
  DIOSTREAMTLSCONFIG clientconfig;

  ASSERT_TRUE(serverconfig.LocalCertificate_Add(servercertder));
  ASSERT_TRUE(serverconfig.SetLocalPrivateKey(&serverprivate));
  ASSERT_TRUE(serverconfig.HasLocalCredentials());
  ASSERT_TRUE(serverconfig.LocalCredentials_Validate());

  ASSERT_TRUE(clientconfig.TrustedRoot_Add(servercertder));
  ASSERT_TRUE(clientconfig.ApplicationProtocol_Add(DIOSTREAMTLS_ALPN_TYPE_HTTP_1_1));
  ASSERT_TRUE(serverconfig.ApplicationProtocol_Add(DIOSTREAMTLS_ALPN_TYPE_HTTP_1_1));

  // Prefer hybrid + ML-DSA (already default when features are ON); pin first group explicitly.
  ASSERT_TRUE(clientconfig.SupportedGroups_Delete());
  ASSERT_TRUE(clientconfig.SupportedGroup_Add(DIOSTREAMTLS_MSG_CURVEID_X25519MLKEM768));
  ASSERT_TRUE(clientconfig.SupportedGroup_Add(DIOSTREAMTLS_MSG_CURVEID_X25519));
  ASSERT_TRUE(serverconfig.SupportedGroups_Delete());
  ASSERT_TRUE(serverconfig.SupportedGroup_Add(DIOSTREAMTLS_MSG_CURVEID_X25519MLKEM768));
  ASSERT_TRUE(serverconfig.SupportedGroup_Add(DIOSTREAMTLS_MSG_CURVEID_X25519));

  DIOSTREAMTLS13SESSION clientsession;
  DIOSTREAMTLS13SESSION serversession;
  DIOSTREAMTLS13HANDSHAKECLIENT client;
  DIOSTREAMTLS13HANDSHAKESERVER server;

  ASSERT_TRUE(clientsession.Ini(DIOSTREAMTLS_MSG_CIPHER_AES_128_GCM_SHA256, DIOSTREAMTLSKEYSCHEDULE_ROLE_CLIENT));
  ASSERT_TRUE(serversession.Ini(DIOSTREAMTLS_MSG_CIPHER_AES_128_GCM_SHA256, DIOSTREAMTLSKEYSCHEDULE_ROLE_SERVER));
  ASSERT_TRUE(client.Ini(&clientsession));
  ASSERT_TRUE(server.Ini(&serversession, &serverconfig));
  ASSERT_TRUE(client.Capabilities_Set(&clientconfig));
  ASSERT_TRUE(client.Authentication_Set(_L("localhost"), clientconfig.GetTrustedRoots()));

  XBUFFER clienthello;
  XBUFFER clienthellorecords;
  ASSERT_TRUE(client.ClientHello_Create(_L("localhost"), clienthello, clienthellorecords));

  XBUFFER serverflight;
  ASSERT_TRUE(server.ClientHello_Process(clienthello, serverflight));

  XBUFFER serverhello;
  XBUFFER encryptedflight;
  ASSERT_TRUE(TakeFirstHandshakeRecord(serverflight, serverhello, encryptedflight));
  ASSERT_TRUE(client.ServerHello_Process(serverhello));
  ASSERT_TRUE(client.RecordInput_Add(encryptedflight));
  ASSERT_TRUE(client.Process());
  EXPECT_EQ(client.GetState(), DIOSTREAMTLS13HANDSHAKECLIENT_STATE_SERVERFINISHED_VERIFIED);
  EXPECT_EQ(client.GetAuthenticationError(), DIOSTREAMTLS13HANDSHAKECLIENT_AUTHENTICATIONERROR_NONE);

  XBUFFER clientfinished;
  XBUFFER clientfinishedrecords;
  ASSERT_TRUE(client.ClientFinished_Create(clientfinished, clientfinishedrecords));
  ASSERT_TRUE(server.RecordInput_Add(clientfinishedrecords));
  ASSERT_TRUE(server.Process());
  EXPECT_TRUE(server.IsHandshakeCompleted());
  EXPECT_TRUE(client.IsHandshakeCompleted());

  EXPECT_EQ(client.GetNegotiatedVersion(), (XWORD)DIOSTREAMTLS_MSG_VERSION_TLS_1_3);
  EXPECT_EQ(server.GetNegotiatedVersion(), (XWORD)DIOSTREAMTLS_MSG_VERSION_TLS_1_3);
  EXPECT_EQ(client.GetNegotiatedGroup(), (XWORD)DIOSTREAMTLS_MSG_CURVEID_X25519MLKEM768);
  EXPECT_EQ(server.GetNegotiatedGroup(), (XWORD)DIOSTREAMTLS_MSG_CURVEID_X25519MLKEM768);
  EXPECT_EQ(client.GetNegotiatedCipherSuite(), (XWORD)DIOSTREAMTLS_MSG_CIPHER_AES_128_GCM_SHA256);
  EXPECT_EQ(server.GetNegotiatedCipherSuite(), (XWORD)DIOSTREAMTLS_MSG_CIPHER_AES_128_GCM_SHA256);
  EXPECT_EQ(client.GetNegotiatedSignatureScheme(), (XWORD)DIOSTREAMTLS_MSG_SIGNATURESCHEME_MLDSA65);
  EXPECT_EQ(server.GetNegotiatedSignatureScheme(), (XWORD)DIOSTREAMTLS_MSG_SIGNATURESCHEME_MLDSA65);
}


TEST(DIOSTREAMTLS13_PQCHANDSHAKE, MutualTLSHybridKEMAndMLDSA65)
{
  CIPHERKEYSYMMETRICAL serverprivate;
  CIPHERKEYSYMMETRICAL serverpublic;
  CIPHERKEYSYMMETRICAL clientprivate;
  CIPHERKEYSYMMETRICAL clientpublic;
  XBUFFER servercertder;
  XBUFFER clientcertder;

  ASSERT_TRUE(MintMLDSA65SelfSigned(servercertder, serverprivate, serverpublic, _L("localhost")));
  ASSERT_TRUE(MintMLDSA65SelfSigned(clientcertder, clientprivate, clientpublic, _L("client.example")));

  DIOSTREAMTLSCONFIG serverconfig;
  DIOSTREAMTLSCONFIG clientconfig;

  ASSERT_TRUE(serverconfig.LocalCertificate_Add(servercertder));
  ASSERT_TRUE(serverconfig.SetLocalPrivateKey(&serverprivate));
  ASSERT_TRUE(serverconfig.ClientTrustedRoot_Add(clientcertder));
  serverconfig.SetClientAuthenticationMode(DIOSTREAMTLS_CLIENTAUTHENTICATION_MODE_REQUIRED);

  ASSERT_TRUE(clientconfig.LocalCertificate_Add(clientcertder));
  ASSERT_TRUE(clientconfig.SetLocalPrivateKey(&clientprivate));
  ASSERT_TRUE(clientconfig.TrustedRoot_Add(servercertder));
  ASSERT_TRUE(clientconfig.ApplicationProtocol_Add(DIOSTREAMTLS_ALPN_TYPE_HTTP_1_1));
  ASSERT_TRUE(serverconfig.ApplicationProtocol_Add(DIOSTREAMTLS_ALPN_TYPE_HTTP_1_1));

  ASSERT_TRUE(clientconfig.SupportedGroups_Delete());
  ASSERT_TRUE(clientconfig.SupportedGroup_Add(DIOSTREAMTLS_MSG_CURVEID_X25519MLKEM768));
  ASSERT_TRUE(serverconfig.SupportedGroups_Delete());
  ASSERT_TRUE(serverconfig.SupportedGroup_Add(DIOSTREAMTLS_MSG_CURVEID_X25519MLKEM768));

  DIOSTREAMTLS13SESSION clientsession;
  DIOSTREAMTLS13SESSION serversession;
  DIOSTREAMTLS13HANDSHAKECLIENT client;
  DIOSTREAMTLS13HANDSHAKESERVER server;

  ASSERT_TRUE(clientsession.Ini(DIOSTREAMTLS_MSG_CIPHER_AES_128_GCM_SHA256, DIOSTREAMTLSKEYSCHEDULE_ROLE_CLIENT));
  ASSERT_TRUE(serversession.Ini(DIOSTREAMTLS_MSG_CIPHER_AES_128_GCM_SHA256, DIOSTREAMTLSKEYSCHEDULE_ROLE_SERVER));
  ASSERT_TRUE(client.Ini(&clientsession));
  ASSERT_TRUE(server.Ini(&serversession, &serverconfig));
  ASSERT_TRUE(client.Capabilities_Set(&clientconfig));
  ASSERT_TRUE(client.Authentication_Set(_L("localhost"), clientconfig.GetTrustedRoots()));

  XBUFFER clienthello;
  XBUFFER clienthellorecords;
  ASSERT_TRUE(client.ClientHello_Create(_L("localhost"), clienthello, clienthellorecords));

  XBUFFER serverflight;
  ASSERT_TRUE(server.ClientHello_Process(clienthello, serverflight));

  XBUFFER serverhello;
  XBUFFER encryptedflight;
  ASSERT_TRUE(TakeFirstHandshakeRecord(serverflight, serverhello, encryptedflight));
  ASSERT_TRUE(client.ServerHello_Process(serverhello));
  ASSERT_TRUE(client.RecordInput_Add(encryptedflight));
  ASSERT_TRUE(client.Process());
  EXPECT_EQ(client.GetState(), DIOSTREAMTLS13HANDSHAKECLIENT_STATE_SERVERFINISHED_VERIFIED);
  EXPECT_TRUE(client.IsCertificateRequested());

  XBUFFER clientfinished;
  XBUFFER clientfinishedrecords;
  ASSERT_TRUE(client.ClientFinished_Create(clientfinished, clientfinishedrecords));
  ASSERT_TRUE(server.RecordInput_Add(clientfinishedrecords));
  ASSERT_TRUE(server.Process());
  EXPECT_TRUE(server.IsHandshakeCompleted());
  EXPECT_TRUE(server.IsClientAuthenticated());
  EXPECT_TRUE(client.IsHandshakeCompleted());
}


TEST(DIOSTREAMTLS13_PQCHANDSHAKE, WrongServerNameFailsAuthentication)
{
  // Portable auth check (all platforms): SAN/CN must match Authentication_Set name.
  CIPHERKEYSYMMETRICAL serverprivate;
  CIPHERKEYSYMMETRICAL serverpublic;
  XBUFFER servercertder;
  ASSERT_TRUE(MintMLDSA65SelfSigned(servercertder, serverprivate, serverpublic, _L("localhost")));

  DIOSTREAMTLSCONFIG serverconfig;
  DIOSTREAMTLSCONFIG clientconfig;

  ASSERT_TRUE(serverconfig.LocalCertificate_Add(servercertder));
  ASSERT_TRUE(serverconfig.SetLocalPrivateKey(&serverprivate));
  ASSERT_TRUE(clientconfig.TrustedRoot_Add(servercertder));
  ASSERT_TRUE(clientconfig.ApplicationProtocol_Add(DIOSTREAMTLS_ALPN_TYPE_HTTP_1_1));
  ASSERT_TRUE(serverconfig.ApplicationProtocol_Add(DIOSTREAMTLS_ALPN_TYPE_HTTP_1_1));
  ASSERT_TRUE(clientconfig.SupportedGroups_Delete());
  ASSERT_TRUE(clientconfig.SupportedGroup_Add(DIOSTREAMTLS_MSG_CURVEID_X25519MLKEM768));
  ASSERT_TRUE(serverconfig.SupportedGroups_Delete());
  ASSERT_TRUE(serverconfig.SupportedGroup_Add(DIOSTREAMTLS_MSG_CURVEID_X25519MLKEM768));

  DIOSTREAMTLS13SESSION clientsession;
  DIOSTREAMTLS13SESSION serversession;
  DIOSTREAMTLS13HANDSHAKECLIENT client;
  DIOSTREAMTLS13HANDSHAKESERVER server;

  ASSERT_TRUE(clientsession.Ini(DIOSTREAMTLS_MSG_CIPHER_AES_128_GCM_SHA256, DIOSTREAMTLSKEYSCHEDULE_ROLE_CLIENT));
  ASSERT_TRUE(serversession.Ini(DIOSTREAMTLS_MSG_CIPHER_AES_128_GCM_SHA256, DIOSTREAMTLSKEYSCHEDULE_ROLE_SERVER));
  ASSERT_TRUE(client.Ini(&clientsession));
  ASSERT_TRUE(server.Ini(&serversession, &serverconfig));
  ASSERT_TRUE(client.Capabilities_Set(&clientconfig));
  ASSERT_TRUE(client.Authentication_Set(_L("evil.example"), clientconfig.GetTrustedRoots()));

  XBUFFER clienthello;
  XBUFFER clienthellorecords;
  ASSERT_TRUE(client.ClientHello_Create(_L("evil.example"), clienthello, clienthellorecords));

  XBUFFER serverflight;
  ASSERT_TRUE(server.ClientHello_Process(clienthello, serverflight));

  XBUFFER serverhello;
  XBUFFER encryptedflight;
  ASSERT_TRUE(TakeFirstHandshakeRecord(serverflight, serverhello, encryptedflight));
  ASSERT_TRUE(client.ServerHello_Process(serverhello));
  EXPECT_FALSE(client.RecordInput_Add(encryptedflight) && client.Process() &&
               (client.GetAuthenticationError() == DIOSTREAMTLS13HANDSHAKECLIENT_AUTHENTICATIONERROR_NONE));
  EXPECT_NE(client.GetAuthenticationError(), DIOSTREAMTLS13HANDSHAKECLIENT_AUTHENTICATIONERROR_NONE);
  EXPECT_FALSE(client.IsHandshakeCompleted());
}


TEST(DIOSTREAMTLS13_PQCHANDSHAKE, UntrustedRootFailsAuthentication)
{
  // Portable auth check: leaf not anchored in the client trust store.
  CIPHERKEYSYMMETRICAL serverprivate;
  CIPHERKEYSYMMETRICAL serverpublic;
  CIPHERKEYSYMMETRICAL otherprivate;
  CIPHERKEYSYMMETRICAL otherpublic;
  XBUFFER servercertder;
  XBUFFER othercertder;
  ASSERT_TRUE(MintMLDSA65SelfSigned(servercertder, serverprivate, serverpublic, _L("localhost")));
  ASSERT_TRUE(MintMLDSA65SelfSigned(othercertder, otherprivate, otherpublic, _L("unrelated-ca")));

  DIOSTREAMTLSCONFIG serverconfig;
  DIOSTREAMTLSCONFIG clientconfig;

  ASSERT_TRUE(serverconfig.LocalCertificate_Add(servercertder));
  ASSERT_TRUE(serverconfig.SetLocalPrivateKey(&serverprivate));
  ASSERT_TRUE(clientconfig.TrustedRoot_Add(othercertder));
  ASSERT_TRUE(clientconfig.ApplicationProtocol_Add(DIOSTREAMTLS_ALPN_TYPE_HTTP_1_1));
  ASSERT_TRUE(serverconfig.ApplicationProtocol_Add(DIOSTREAMTLS_ALPN_TYPE_HTTP_1_1));
  ASSERT_TRUE(clientconfig.SupportedGroups_Delete());
  ASSERT_TRUE(clientconfig.SupportedGroup_Add(DIOSTREAMTLS_MSG_CURVEID_X25519MLKEM768));
  ASSERT_TRUE(serverconfig.SupportedGroups_Delete());
  ASSERT_TRUE(serverconfig.SupportedGroup_Add(DIOSTREAMTLS_MSG_CURVEID_X25519MLKEM768));

  DIOSTREAMTLS13SESSION clientsession;
  DIOSTREAMTLS13SESSION serversession;
  DIOSTREAMTLS13HANDSHAKECLIENT client;
  DIOSTREAMTLS13HANDSHAKESERVER server;

  ASSERT_TRUE(clientsession.Ini(DIOSTREAMTLS_MSG_CIPHER_AES_128_GCM_SHA256, DIOSTREAMTLSKEYSCHEDULE_ROLE_CLIENT));
  ASSERT_TRUE(serversession.Ini(DIOSTREAMTLS_MSG_CIPHER_AES_128_GCM_SHA256, DIOSTREAMTLSKEYSCHEDULE_ROLE_SERVER));
  ASSERT_TRUE(client.Ini(&clientsession));
  ASSERT_TRUE(server.Ini(&serversession, &serverconfig));
  ASSERT_TRUE(client.Capabilities_Set(&clientconfig));
  ASSERT_TRUE(client.Authentication_Set(_L("localhost"), clientconfig.GetTrustedRoots()));

  XBUFFER clienthello;
  XBUFFER clienthellorecords;
  ASSERT_TRUE(client.ClientHello_Create(_L("localhost"), clienthello, clienthellorecords));

  XBUFFER serverflight;
  ASSERT_TRUE(server.ClientHello_Process(clienthello, serverflight));

  XBUFFER serverhello;
  XBUFFER encryptedflight;
  ASSERT_TRUE(TakeFirstHandshakeRecord(serverflight, serverhello, encryptedflight));
  ASSERT_TRUE(client.ServerHello_Process(serverhello));
  EXPECT_FALSE(client.RecordInput_Add(encryptedflight) && client.Process() &&
               (client.GetAuthenticationError() == DIOSTREAMTLS13HANDSHAKECLIENT_AUTHENTICATIONERROR_NONE));
  EXPECT_NE(client.GetAuthenticationError(), DIOSTREAMTLS13HANDSHAKECLIENT_AUTHENTICATIONERROR_NONE);
  EXPECT_FALSE(client.IsHandshakeCompleted());
}


TEST(DIOSTREAMTLS13_PQCHANDSHAKE, RequireHybridServerRejectsClassicalOnlyClient)
{
  // All platforms: REQUIRE on server + classical-only ClientHello must fail before application data.
  CIPHERKEYSYMMETRICAL serverprivate;
  CIPHERKEYSYMMETRICAL serverpublic;
  XBUFFER servercertder;
  ASSERT_TRUE(MintMLDSA65SelfSigned(servercertder, serverprivate, serverpublic, _L("localhost")));

  DIOSTREAMTLSCONFIG serverconfig;
  DIOSTREAMTLSCONFIG clientconfig;

  ASSERT_TRUE(serverconfig.LocalCertificate_Add(servercertder));
  ASSERT_TRUE(serverconfig.SetLocalPrivateKey(&serverprivate));
  ASSERT_TRUE(serverconfig.SetMinVersion(DIOSTREAMTLS_MSG_VERSION_TLS_1_3));
  ASSERT_TRUE(serverconfig.SetMaxVersion(DIOSTREAMTLS_MSG_VERSION_TLS_1_3));
  ASSERT_TRUE(serverconfig.SetKeyExchangePolicy(DIOSTREAMTLS_KEYEXCHANGEPOLICY_REQUIRE_HYBRID_PQC));
  ASSERT_TRUE(serverconfig.SupportedGroups_Delete());
  ASSERT_TRUE(serverconfig.SupportedGroup_Add(DIOSTREAMTLS_MSG_CURVEID_X25519MLKEM768));

  ASSERT_TRUE(clientconfig.TrustedRoot_Add(servercertder));
  ASSERT_TRUE(clientconfig.ApplicationProtocol_Add(DIOSTREAMTLS_ALPN_TYPE_HTTP_1_1));
  ASSERT_TRUE(serverconfig.ApplicationProtocol_Add(DIOSTREAMTLS_ALPN_TYPE_HTTP_1_1));
  ASSERT_TRUE(clientconfig.SupportedGroups_Delete());
  ASSERT_TRUE(clientconfig.SupportedGroup_Add(DIOSTREAMTLS_MSG_CURVEID_X25519));

  DIOSTREAMTLS13SESSION clientsession;
  DIOSTREAMTLS13SESSION serversession;
  DIOSTREAMTLS13HANDSHAKECLIENT client;
  DIOSTREAMTLS13HANDSHAKESERVER server;

  ASSERT_TRUE(clientsession.Ini(DIOSTREAMTLS_MSG_CIPHER_AES_128_GCM_SHA256, DIOSTREAMTLSKEYSCHEDULE_ROLE_CLIENT));
  ASSERT_TRUE(serversession.Ini(DIOSTREAMTLS_MSG_CIPHER_AES_128_GCM_SHA256, DIOSTREAMTLSKEYSCHEDULE_ROLE_SERVER));
  ASSERT_TRUE(client.Ini(&clientsession));
  ASSERT_TRUE(server.Ini(&serversession, &serverconfig));
  ASSERT_TRUE(client.Capabilities_Set(&clientconfig));
  ASSERT_TRUE(client.Authentication_Set(_L("localhost"), clientconfig.GetTrustedRoots()));

  XBUFFER clienthello;
  XBUFFER clienthellorecords;
  ASSERT_TRUE(client.ClientHello_Create(_L("localhost"), clienthello, clienthellorecords));

  XBUFFER serverflight;
  EXPECT_FALSE(server.ClientHello_Process(clienthello, serverflight));
  EXPECT_FALSE(server.IsHandshakeCompleted());
}


TEST(DIOSTREAMTLS13_PQCHANDSHAKE, RequireHybridServerHRRThenCompletesWithHybridShare)
{
  // Portable HRR under REQUIRE: client offers classical key_share first but lists hybrid in
  // supported_groups; server REQUIRE selects hybrid via HelloRetryRequest, then completes.
  CIPHERKEYSYMMETRICAL serverprivate;
  CIPHERKEYSYMMETRICAL serverpublic;
  XBUFFER servercertder;
  ASSERT_TRUE(MintMLDSA65SelfSigned(servercertder, serverprivate, serverpublic, _L("localhost")));

  DIOSTREAMTLSCONFIG serverconfig;
  DIOSTREAMTLSCONFIG clientconfig;

  ASSERT_TRUE(serverconfig.LocalCertificate_Add(servercertder));
  ASSERT_TRUE(serverconfig.SetLocalPrivateKey(&serverprivate));
  ASSERT_TRUE(serverconfig.SetMinVersion(DIOSTREAMTLS_MSG_VERSION_TLS_1_3));
  ASSERT_TRUE(serverconfig.SetMaxVersion(DIOSTREAMTLS_MSG_VERSION_TLS_1_3));
  ASSERT_TRUE(serverconfig.SetKeyExchangePolicy(DIOSTREAMTLS_KEYEXCHANGEPOLICY_REQUIRE_HYBRID_PQC));
  ASSERT_TRUE(serverconfig.SupportedGroups_Delete());
  ASSERT_TRUE(serverconfig.SupportedGroup_Add(DIOSTREAMTLS_MSG_CURVEID_X25519MLKEM768));

  ASSERT_TRUE(clientconfig.TrustedRoot_Add(servercertder));
  ASSERT_TRUE(clientconfig.ApplicationProtocol_Add(DIOSTREAMTLS_ALPN_TYPE_HTTP_1_1));
  ASSERT_TRUE(serverconfig.ApplicationProtocol_Add(DIOSTREAMTLS_ALPN_TYPE_HTTP_1_1));
  // PREFER on client so classical may lead the key_share; hybrid remains advertised for HRR.
  ASSERT_TRUE(clientconfig.SetKeyExchangePolicy(DIOSTREAMTLS_KEYEXCHANGEPOLICY_PREFER_CONFIGURED));
  ASSERT_TRUE(clientconfig.SupportedGroups_Delete());
  ASSERT_TRUE(clientconfig.SupportedGroup_Add(DIOSTREAMTLS_MSG_CURVEID_X25519));
  ASSERT_TRUE(clientconfig.SupportedGroup_Add(DIOSTREAMTLS_MSG_CURVEID_X25519MLKEM768));

  DIOSTREAMTLS13SESSION clientsession;
  DIOSTREAMTLS13SESSION serversession;
  DIOSTREAMTLS13HANDSHAKECLIENT client;
  DIOSTREAMTLS13HANDSHAKESERVER server;

  ASSERT_TRUE(clientsession.Ini(DIOSTREAMTLS_MSG_CIPHER_AES_128_GCM_SHA256, DIOSTREAMTLSKEYSCHEDULE_ROLE_CLIENT));
  ASSERT_TRUE(serversession.Ini(DIOSTREAMTLS_MSG_CIPHER_AES_128_GCM_SHA256, DIOSTREAMTLSKEYSCHEDULE_ROLE_SERVER));
  ASSERT_TRUE(client.Ini(&clientsession));
  ASSERT_TRUE(server.Ini(&serversession, &serverconfig));
  ASSERT_TRUE(client.Capabilities_Set(&clientconfig));
  ASSERT_TRUE(client.Authentication_Set(_L("localhost"), clientconfig.GetTrustedRoots()));

  XBUFFER clienthello1;
  XBUFFER clienthellorecords1;
  ASSERT_TRUE(client.ClientHello_Create(_L("localhost"), clienthello1, clienthellorecords1));

  XBUFFER serverflight1;
  ASSERT_TRUE(server.ClientHello_Process(clienthello1, serverflight1));
  EXPECT_TRUE(server.IsWaitingClientHelloRetry());

  XBUFFER hrr;
  XBUFFER hrrrest;
  ASSERT_TRUE(TakeFirstHandshakeRecord(serverflight1, hrr, hrrrest));

  XBUFFER clienthello2;
  XBUFFER clienthellorecords2;
  ASSERT_TRUE(client.HelloRetryRequest_Process(hrr, clienthello2, clienthellorecords2));

  XBUFFER serverflight2;
  ASSERT_TRUE(server.ClientHello_Process(clienthello2, serverflight2));
  EXPECT_FALSE(server.IsWaitingClientHelloRetry());

  XBUFFER serverhello;
  XBUFFER encryptedflight;
  ASSERT_TRUE(TakeFirstHandshakeRecord(serverflight2, serverhello, encryptedflight));
  ASSERT_TRUE(client.ServerHello_Process(serverhello));
  ASSERT_TRUE(client.RecordInput_Add(encryptedflight));
  ASSERT_TRUE(client.Process());
  EXPECT_EQ(client.GetAuthenticationError(), DIOSTREAMTLS13HANDSHAKECLIENT_AUTHENTICATIONERROR_NONE);

  XBUFFER clientfinished;
  XBUFFER clientfinishedrecords;
  ASSERT_TRUE(client.ClientFinished_Create(clientfinished, clientfinishedrecords));
  ASSERT_TRUE(server.RecordInput_Add(clientfinishedrecords));
  ASSERT_TRUE(server.Process());
  EXPECT_TRUE(server.IsHandshakeCompleted());
  EXPECT_TRUE(client.IsHandshakeCompleted());
  EXPECT_EQ(client.GetNegotiatedGroup(), (XWORD)DIOSTREAMTLS_MSG_CURVEID_X25519MLKEM768);
  EXPECT_EQ(server.GetNegotiatedGroup(), (XWORD)DIOSTREAMTLS_MSG_CURVEID_X25519MLKEM768);
}


TEST(DIOSTREAMTLS13_PQCHANDSHAKE, RequireHybridAllowsEarlyDataConfigOnlyOnTLS13)
{
  // Resumption/0-RTT remain TLS 1.3 features: REQUIRE must still Freeze only with 1.3.
  DIOSTREAMTLSCONFIG cfg;
  ASSERT_TRUE(cfg.SetMinVersion(DIOSTREAMTLS_MSG_VERSION_TLS_1_3));
  ASSERT_TRUE(cfg.SetMaxVersion(DIOSTREAMTLS_MSG_VERSION_TLS_1_3));
  ASSERT_TRUE(cfg.SetKeyExchangePolicy(DIOSTREAMTLS_KEYEXCHANGEPOLICY_REQUIRE_HYBRID_PQC));
  cfg.EarlyData_Activate(true);
  ASSERT_TRUE(cfg.SetMaximumEarlyDataSize(1024));
  EXPECT_TRUE(cfg.Freeze());
  EXPECT_TRUE(cfg.IsEarlyDataActive());
}


}
#endif
#endif
