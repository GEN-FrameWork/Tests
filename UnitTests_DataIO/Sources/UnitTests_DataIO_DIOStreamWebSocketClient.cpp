/**-------------------------------------------------------------------------------------------------------------------
*
* @file       UnitTests_DataIO_DIOStreamWebSocketClient.cpp
*
* @brief      DataIO unit tests for DIOSTREAMWEBSOCKETCLIENT
* @ingroup    TESTS
*
* @copyright  EndoraSoft. All rights reserved.
*
* --------------------------------------------------------------------------------------------------------------------*/
/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Defines.h"


/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#ifdef GOOGLETEST_ACTIVE
#include "gtest/gtest.h"
#endif

#if defined(DIO_STREAMWEBSOCKET_ACTIVE) && defined(DIO_WEBSERVER_ACTIVE)

#include "DIOStreamWebSocketClient.h"
#include "DIOWebServer.h"
#include "DIOWebServer_XEvent.h"
#include "XBuffer.h"
#include "XObserver.h"
#include "XSleep.h"
#include "XString.h"

#if defined(DIO_STREAMTLS_ACTIVE) && defined(CIPHER_ASYMMETRIC_MLDSA65_ACTIVE)
#include "DIOStreamTLSConfig.h"
#include "CipherMLDSA65.h"
#include "CipherKeySymmetrical.h"
#include "CipherCertificateX509.h"
#endif

#endif


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/

#ifdef GOOGLETEST_ACTIVE
#if defined(DIO_STREAMWEBSOCKET_ACTIVE) && defined(DIO_WEBSERVER_ACTIVE)
namespace TEST_DIOSTREAMWEBSOCKETCLIENT
{

static const int kWebSocketPort = 18081;
static const int kWebSocketTLSPort = 18082;


/**-------------------------------------------------------------------------------------------------------------------
*
* @class      WEBSOCKET_ECHO_HANDLER
* @brief      Accepts the WebSocket upgrade and echoes received frames
* @ingroup    TESTS
*
* --------------------------------------------------------------------------------------------------------------------*/
class WEBSOCKET_ECHO_HANDLER : public XOBSERVER
{
  public:

    void HandleEvent(XEVENT* xevent)
    {
      if(!xevent) return;
      if(xevent->GetEventFamily() != XEVENT_TYPE_WEBSERVER) return;

      DIOWEBSERVER_XEVENT* serverevent = (DIOWEBSERVER_XEVENT*)xevent;

      if(serverevent->GetEventType() == DIOWEBSERVER_XEVENT_TYPE_WEBSOCKET_CONNECTED)
        {
          serverevent->SetStatus(true);
          return;
        }

      if(serverevent->GetEventType() != DIOWEBSERVER_XEVENT_TYPE_WEBSOCKET_READDATA) return;

      DIOWEBSERVER* server = serverevent->GetServer();
      XBUFFER*      data   = serverevent->GetReadDataWebSocket();

      if(!server || !data || data->IsEmpty()) return;

      server->Websocket_Write((*data));
    }
};


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool ReadEcho(DIOSTREAMWEBSOCKETCLIENT& client, XBUFFER& expected, XBUFFER& received)
* @brief      Read until the echoed payload arrives or the wait expires
* @ingroup    TESTS
*
* --------------------------------------------------------------------------------------------------------------------*/
static bool ReadEcho(DIOSTREAMWEBSOCKETCLIENT& client, XBUFFER& expected, XBUFFER& received)
{
  received.Delete();

  for(int attempt=0; attempt<40; attempt++)
    {
      XBYTE  buffer[128];
      XDWORD size = client.Read(buffer, sizeof(buffer));

      if(size) received.Add(buffer, size);
      if(received.GetSize() >= expected.GetSize()) break;

      GEN_XSLEEP.MilliSeconds(50);
    }

  if(received.GetSize() != expected.GetSize()) return false;

  return received.Compare(expected);
}


TEST(DIOSTREAMWEBSOCKETCLIENT, URLSetParsesWsAndWss)
{
  DIOSTREAMWEBSOCKETCLIENTCONFIG config;

  ASSERT_TRUE(config.URL_Set(_L("ws://127.0.0.1:18081/echo")));
  EXPECT_EQ(config.GetHost()->Compare(_L("127.0.0.1")), 0);
  EXPECT_EQ(config.GetResource()->Compare(_L("/echo")), 0);
  EXPECT_EQ(config.GetPort(), 18081);
  EXPECT_FALSE(config.IsTLS());

  ASSERT_TRUE(config.URL_Set(_L("wss://example.com/socket")));
  EXPECT_EQ(config.GetHost()->Compare(_L("example.com")), 0);
  EXPECT_EQ(config.GetResource()->Compare(_L("/socket")), 0);
  EXPECT_EQ(config.GetPort(), 443);
  EXPECT_TRUE(config.IsTLS());

  EXPECT_FALSE(config.URL_Set(_L("")));
}


TEST(DIOSTREAMWEBSOCKETCLIENT, LocalEcho)
{
  WEBSOCKET_ECHO_HANDLER           handler;
  DIOWEBSERVER                     server;
  DIOSTREAMWEBSOCKETCLIENTCONFIG   config;
  DIOSTREAMWEBSOCKETCLIENT         client(&config);
  XSTRING                          url;
  XBUFFER                          payload;
  XBUFFER                          received;
  XSTRING                          addrlocal(_L("127.0.0.1"));
  static const XBYTE               kPayload[] = { 'G','E','N','W','S' };

  ASSERT_TRUE(server.Ini(kWebSocketPort, true, DIOWEBSERVER_DEFAULTTIMEOUTSERVERPAGE, &addrlocal));
  ASSERT_TRUE(handler.SubscribeEvent(DIOWEBSERVER_XEVENT_TYPE_WEBSOCKET_CONNECTED, &server));
  ASSERT_TRUE(handler.SubscribeEvent(DIOWEBSERVER_XEVENT_TYPE_WEBSOCKET_READDATA, &server));

  GEN_XSLEEP.MilliSeconds(1200);

  url.Format(_L("ws://127.0.0.1:%d/echo"), kWebSocketPort);
  ASSERT_TRUE(config.URL_Set(url));
  config.SetTimeout(8);

  ASSERT_TRUE(client.Open()) << "websocket error=" << (int)client.GetLastWebSocketError();
  ASSERT_TRUE(payload.Add((XBYTE*)kPayload, (XDWORD)sizeof(kPayload)));
  ASSERT_EQ(client.Write(payload.Get(), payload.GetSize()), payload.GetSize());
  ASSERT_TRUE(ReadEcho(client, payload, received));

  EXPECT_TRUE(client.Close());

  handler.UnSubscribeEvent(DIOWEBSERVER_XEVENT_TYPE_WEBSOCKET_READDATA, &server);
  handler.UnSubscribeEvent(DIOWEBSERVER_XEVENT_TYPE_WEBSOCKET_CONNECTED, &server);
  server.End();
  GEN_XSLEEP.MilliSeconds(300);
}


#if defined(DIO_STREAMTLS_ACTIVE) && defined(CIPHER_ASYMMETRIC_MLDSA65_ACTIVE)

static bool MintMLDSA65SelfSigned(XBUFFER& certder, CIPHERKEYSYMMETRICAL& privatekey, CIPHERKEYSYMMETRICAL& publickey, XCHAR* commonname)
{
  CIPHERMLDSA65         mldsa;
  XBUFFER               publicraw;
  XBUFFER               privateraw;
  CIPHERCERTIFICATEX509 encoder;

  certder.Delete();
  if(!mldsa.KeyPair_Create(publicraw, privateraw)) return false;

  publickey.SetType(CIPHERKEYTYPE_MLDSA65_PUBLIC);
  privatekey.SetType(CIPHERKEYTYPE_MLDSA65_PRIVATE);
  if(!publickey.Set(publicraw) || !privatekey.Set(privateraw)) return false;

  return encoder.EncodeSelfSigned(&privatekey, &publickey, commonname, certder);
}


TEST(DIOSTREAMWEBSOCKETCLIENT, LocalSecureEcho)
{
  CIPHERKEYSYMMETRICAL             serverprivate;
  CIPHERKEYSYMMETRICAL             serverpublic;
  XBUFFER                          servercertder;
  DIOSTREAMTLSCONFIG*              servertls;
  WEBSOCKET_ECHO_HANDLER           handler;
  DIOWEBSERVER                     server;
  DIOSTREAMWEBSOCKETCLIENTCONFIG   config;
  DIOSTREAMWEBSOCKETCLIENT         client(&config);
  DIOSTREAMTLSCONFIG*              clienttls;
  XSTRING                          url;
  XBUFFER                          payload;
  XBUFFER                          received;
  XSTRING                          addrlocal(_L("127.0.0.1"));
  static const XBYTE               kPayload[] = { 'G','E','N','W','S','S' };

  ASSERT_TRUE(MintMLDSA65SelfSigned(servercertder, serverprivate, serverpublic, _L("localhost")));

  servertls = GEN_NEW DIOSTREAMTLSCONFIG();
  ASSERT_NE(servertls, (DIOSTREAMTLSCONFIG*)NULL);
  ASSERT_TRUE(servertls->LocalCertificate_Add(servercertder));
  ASSERT_TRUE(servertls->SetLocalPrivateKey(&serverprivate));
  ASSERT_TRUE(servertls->ApplicationProtocol_Add(DIOSTREAMTLS_ALPN_TYPE_HTTP_1_1));

  ASSERT_TRUE(server.Ini(servertls, kWebSocketTLSPort, DIOWEBSERVER_DEFAULTTIMEOUTSERVERPAGE, &addrlocal));
  ASSERT_TRUE(handler.SubscribeEvent(DIOWEBSERVER_XEVENT_TYPE_WEBSOCKET_CONNECTED, &server));
  ASSERT_TRUE(handler.SubscribeEvent(DIOWEBSERVER_XEVENT_TYPE_WEBSOCKET_READDATA, &server));

  GEN_XSLEEP.MilliSeconds(1200);

  url.Format(_L("wss://localhost:%d/echo"), kWebSocketTLSPort);
  ASSERT_TRUE(config.URL_Set(url));
  config.SetTimeout(12);

  clienttls = config.GetStreamTLSCFG();
  ASSERT_NE(clienttls, (DIOSTREAMTLSCONFIG*)NULL);
  ASSERT_TRUE(clienttls->TrustedRoot_Add(servercertder));

  ASSERT_TRUE(payload.Add((XBYTE*)kPayload, (XDWORD)sizeof(kPayload)));
  ASSERT_TRUE(client.Open()) << "websocket error=" << (int)client.GetLastWebSocketError();
  ASSERT_EQ(client.Write(payload.Get(), payload.GetSize()), payload.GetSize());
  ASSERT_TRUE(ReadEcho(client, payload, received));

  EXPECT_TRUE(client.Close());

  handler.UnSubscribeEvent(DIOWEBSERVER_XEVENT_TYPE_WEBSOCKET_READDATA, &server);
  handler.UnSubscribeEvent(DIOWEBSERVER_XEVENT_TYPE_WEBSOCKET_CONNECTED, &server);
  server.End();
  GEN_XSLEEP.MilliSeconds(300);
}

#endif

}
#endif
#endif
