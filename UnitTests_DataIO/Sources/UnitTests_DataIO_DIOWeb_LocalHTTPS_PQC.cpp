/**-------------------------------------------------------------------------------------------------------------------
*
* @file       UnitTests_DataIO_DIOWeb_LocalHTTPS_PQC.cpp
*
* @brief      Local DIOWebClient↔DIOWebServer HTTPS stability under hybrid PQC (repeated GET / Connection: close)
* @ingroup    TESTS
*
* @copyright  EndoraSoft. All rights reserved.
*
* --------------------------------------------------------------------------------------------------------------------*/
#include "GEN_Defines.h"

#ifdef GOOGLETEST_ACTIVE
#include "gtest/gtest.h"
#endif

#if defined(DIO_STREAMTLS_ACTIVE) && defined(DIO_WEBSERVER_ACTIVE) && defined(DIO_WEBCLIENT_ACTIVE) && \
    defined(CIPHER_ASYMMETRIC_MLDSA65_ACTIVE) && \
    (defined(CIPHER_ASYMMETRIC_MLKEM768_ACTIVE) || defined(CIPHER_ASYMMETRIC_MLKEM1024_ACTIVE))

#include "DIOWebServer.h"
#include "DIOWebServer_XEvent.h"
#include "DIOWebClient.h"
#include "DIOStreamTLSConfig.h"
#include "DIOStreamTLSMessages.h"
#include "CipherMLDSA65.h"
#include "CipherKeySymmetrical.h"
#include "CipherCertificateX509.h"
#include "XBuffer.h"
#include "XObserver.h"
#include "XSleep.h"

#endif

#include "GEN_Control.h"

#ifdef GOOGLETEST_ACTIVE
#if defined(DIO_STREAMTLS_ACTIVE) && defined(DIO_WEBSERVER_ACTIVE) && defined(DIO_WEBCLIENT_ACTIVE) && \
    defined(CIPHER_ASYMMETRIC_MLDSA65_ACTIVE) && \
    (defined(CIPHER_ASYMMETRIC_MLKEM768_ACTIVE) || defined(CIPHER_ASYMMETRIC_MLKEM1024_ACTIVE))
namespace TEST_DIOWEB_LOCALHTTPS_PQC
{

static const int kGetCount = 10;
static const int kGetTimeoutSeconds = 20;


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool MintMLDSA65SelfSigned(XBUFFER& certder, CIPHERKEYSYMMETRICAL& privatekey, CIPHERKEYSYMMETRICAL& publickey, XCHAR* commonname)
* @brief      Create an ML-DSA-65 self-signed certificate for localhost HTTPS tests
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


/**-------------------------------------------------------------------------------------------------------------------
*
* @class      LOCALHTTPS_PQC_HANDLER
* @brief      Minimal request handler: HTTP 200 + fixed body with Content-Length
* @ingroup    TESTS
*
* --------------------------------------------------------------------------------------------------------------------*/
class LOCALHTTPS_PQC_HANDLER : public XOBSERVER
{
  public:

    void HandleEvent(XEVENT* xevent)
    {
      if(!xevent) return;
      if(xevent->GetEventFamily() != XEVENT_TYPE_WEBSERVER) return;
      if(xevent->GetEventType() != DIOWEBSERVER_XEVENT_TYPE_REQUEST) return;

      DIOWEBSERVER_XEVENT* serverevent = (DIOWEBSERVER_XEVENT*)xevent;
      DIOWEBSERVER_CONNECTION* connection = serverevent->GetConnection();
      if(!connection || !connection->GetDIOStream() || !connection->GetRequest()) return;

      static const XBYTE kBodyBytes[] = { 'G','E','N','P','Q','C' };
      XBUFFER body;

      if(!body.Add((XBYTE*)kBodyBytes, (XDWORD)sizeof(kBodyBytes))) return;

      DIOWEBSERVER_HEADER header;
      bool connectionkeepalive = (connection->GetMode() == DIOWEBSERVER_CONNECTION_MODE_KEEPALIVE);

      if(!header.Create(connection->GetRequest()->GetResource(), 1, 1, DIOWEBHEADER_RESULT_OK, (int)body.GetSize(), NULL, true, false, connectionkeepalive)) return;
      if(!header.Write(connection->GetDIOStream(), 5)) return;
      connection->Send(body, 5);
    }
};


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool ConfigureHybridTLS(DIOSTREAMTLSCONFIG* config, XWORD group, XBUFFER& certder, CIPHERKEYSYMMETRICAL* privatekey, bool isserver, int handshaketimeout)
* @brief      Pin TLS 1.3 + REQUIRE_HYBRID + one group (+ server credentials when isserver)
* @note       Server configs must stay unfrozen: DIOWEBSERVER::Ini sets timeouts then Freezes.
* @ingroup    TESTS
*
* --------------------------------------------------------------------------------------------------------------------*/
static bool ConfigureHybridTLS(DIOSTREAMTLSCONFIG* config, XWORD group, XBUFFER& certder, CIPHERKEYSYMMETRICAL* privatekey, bool isserver, int handshaketimeout)
{
  if(!config) return false;

  if(!config->SetMinVersion(DIOSTREAMTLS_MSG_VERSION_TLS_1_3)) return false;
  if(!config->SetMaxVersion(DIOSTREAMTLS_MSG_VERSION_TLS_1_3)) return false;
  if(!config->SupportedGroups_Delete()) return false;
  if(!config->SupportedGroup_Add(group)) return false;
  if(!config->SetKeyExchangePolicy(DIOSTREAMTLS_KEYEXCHANGEPOLICY_REQUIRE_HYBRID_PQC)) return false;
  if(!config->SetHandshakeTimeout(handshaketimeout)) return false;

  config->SessionResumption_Activate(false);

  if(config->GetApplicationProtocolsCount() == 0)
    {
      if(!config->ApplicationProtocol_Add(DIOSTREAMTLS_ALPN_TYPE_HTTP_1_1)) return false;
    }

  if(isserver)
    {
      if(!privatekey) return false;
      if(!config->LocalCertificate_Add(certder)) return false;
      if(!config->SetLocalPrivateKey(privatekey)) return false;
      if(!config->HasLocalCredentials()) return false;
      if(!config->LocalCredentials_Validate()) return false;
      return true;
    }

  if(!config->TrustedRoot_Add(certder)) return false;
  return config->Freeze();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void RunConsecutiveGetsForGroup(XWORD group, int listenport)
* @brief      Start local HTTPS server and issue kGetCount consecutive GETs reusing one client
* @ingroup    TESTS
*
* --------------------------------------------------------------------------------------------------------------------*/
static void RunConsecutiveGetsForGroup(XWORD group, int listenport)
{
  CIPHERKEYSYMMETRICAL serverprivate;
  CIPHERKEYSYMMETRICAL serverpublic;
  XBUFFER servercertder;

  ASSERT_TRUE(MintMLDSA65SelfSigned(servercertder, serverprivate, serverpublic, _L("localhost")));

  DIOSTREAMTLSCONFIG* servertls = GEN_NEW DIOSTREAMTLSCONFIG();
  ASSERT_NE(servertls, (DIOSTREAMTLSCONFIG*)NULL);
  ASSERT_TRUE(ConfigureHybridTLS(servertls, group, servercertder, &serverprivate, true, kGetTimeoutSeconds));

  LOCALHTTPS_PQC_HANDLER handler;
  DIOWEBSERVER server;
  XSTRING addrlocal(_L("127.0.0.1"));
  DIOWEBSERVER_TIMEOUTS servertimeouts;

  // DIOWEBSERVER::Ini replaces the TLS handshake timeout with timeouts.tlshandshake.
  servertimeouts.connectaccept = kGetTimeoutSeconds;
  servertimeouts.tlshandshake  = kGetTimeoutSeconds;
  ASSERT_TRUE(server.SetTimeouts(servertimeouts));

  // RegisterEvent(REQUEST) happens inside Ini; subscribe only after that.
  ASSERT_TRUE(server.Ini(servertls, listenport, DIOWEBSERVER_DEFAULTTIMEOUTSERVERPAGE, &addrlocal));
  ASSERT_TRUE(handler.SubscribeEvent(DIOWEBSERVER_XEVENT_TYPE_REQUEST, &server));

  DIOWEBCLIENT client;
  DIOSTREAMTLSCONFIG* clienttls = client.GetStreamTLSCFG();
  ASSERT_NE(clienttls, (DIOSTREAMTLSCONFIG*)NULL);
  ASSERT_TRUE(ConfigureHybridTLS(clienttls, group, servercertder, NULL, false, kGetTimeoutSeconds));

  XSTRING url;
  url.Format(_L("https://localhost:%d/"), listenport);

  static const XBYTE kBodyBytes[] = { 'G','E','N','P','Q','C' };
  XBUFFER expected;

  ASSERT_TRUE(expected.Add((XBYTE*)kBodyBytes, (XDWORD)sizeof(kBodyBytes)));

  // Ini returns before the first listener is accepting. Wait until one GET succeeds, then require every measured GET to succeed on the first attempt.
  bool serverready = false;
  for(int attempt=0; attempt<(kGetTimeoutSeconds * 10); attempt++)
    {
      XBUFFER readybody;
      if(client.Get(url.Get(), readybody, NULL, kGetTimeoutSeconds) && (readybody.GetSize() == expected.GetSize()) && (memcmp(readybody.Get(), expected.Get(), expected.GetSize()) == 0))
        {
          serverready = true;
          break;
        }

      GEN_XSLEEP.MilliSeconds(100);
    }

  ASSERT_TRUE(serverready) << "HTTPS server did not accept a GET before the readiness deadline";

  for(int i=0; i<kGetCount; i++)
    {
      XBUFFER body;

      bool ok = client.Get(url.Get(), body, NULL, kGetTimeoutSeconds);
      DIOWEBCLIENT_OPERATIONERROR* operror = client.GetLastOperationError();

      ASSERT_TRUE(ok) << "GET #" << (i + 1) << " failed error="
                      << (operror ? (int)operror->GetError() : -1)
                      << " http=" << (operror ? operror->GetHTTPStatus() : -1);
      ASSERT_NE(operror, (DIOWEBCLIENT_OPERATIONERROR*)NULL);
      EXPECT_EQ(operror->GetError(), DIOWEBCLIENT_ERROR_NONE);
      EXPECT_NE(operror->GetError(), DIOWEBCLIENT_ERROR_HTTPRESPONSE);
      EXPECT_EQ(body.GetSize(), expected.GetSize());
      ASSERT_EQ(body.GetSize(), expected.GetSize());
      EXPECT_EQ(memcmp(body.Get(), expected.Get(), expected.GetSize()), 0);
    }

  handler.UnSubscribeEvent(DIOWEBSERVER_XEVENT_TYPE_REQUEST, &server);
  server.End();
  GEN_XSLEEP.MilliSeconds(300);
}


#ifdef CIPHER_ASYMMETRIC_MLKEM768_ACTIVE
#ifdef CIPHER_ASYMMETRIC_X25519_ACTIVE
TEST(DIOWEB_LOCALHTTPS_PQC, ConsecutiveGets_X25519MLKEM768)
{
  RunConsecutiveGetsForGroup(DIOSTREAMTLS_MSG_CURVEID_X25519MLKEM768, 18443);
}
#endif

TEST(DIOWEB_LOCALHTTPS_PQC, ConsecutiveGets_SecP256r1MLKEM768)
{
  RunConsecutiveGetsForGroup(DIOSTREAMTLS_MSG_CURVEID_SECP256R1MLKEM768, 18444);
}
#endif

#ifdef CIPHER_ASYMMETRIC_MLKEM1024_ACTIVE
TEST(DIOWEB_LOCALHTTPS_PQC, ConsecutiveGets_SecP384r1MLKEM1024)
{
  RunConsecutiveGetsForGroup(DIOSTREAMTLS_MSG_CURVEID_SECP384R1MLKEM1024, 18445);
}
#endif

} // namespace
#endif
#endif
