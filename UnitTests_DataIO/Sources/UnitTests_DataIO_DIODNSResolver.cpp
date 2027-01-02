/**-------------------------------------------------------------------------------------------------------------------
*
* @file       UnitTests_DataIO_DIODNSResolver.cpp
*
* @class      UNITTESTS_DATAIO_DIODNSRESOLVER
* @brief      DataIO unit tests for the GEN DNS resolver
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

#include <stdlib.h>

#include "XBuffer.h"
#include "XString.h"
#include "XFactory.h"
#include "XThread.h"
#include "XThreadCollected.h"
#include "XSleep.h"

#include "DIOIP.h"
#include "DIOURL.h"
#include "DIOFactory.h"
#include "DIOStreamUDPConfig.h"
#include "DIOStreamUDP.h"
#include "DIOStreamTCPIPConfig.h"
#include "DIOStreamTCPIP.h"
#include "DIODNSProtocol.h"
#include "DIODNSProtocol_Client.h"
#include "DIODNSResolver.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/

#ifdef GOOGLETEST_ACTIVE
#ifdef DIO_ACTIVE
#ifdef DIO_DNSRESOLVER_ACTIVE
namespace TEST_DIODNSRESOLVER
{

static const XWORD  kDNSTestPortUDP     = 24553;
static const XWORD  kDNSTestPortTCP     = 24553;
static const XDWORD kDNSTestTimeout     = 3;


typedef struct
{
  volatile bool stop;
  volatile bool truncated;
  volatile bool wrongidfirst;
  XWORD         port;
  XBYTE         ip[4];

} TEST_DIODNSRESOLVER_FAKE;


static bool QuestionLength(XBUFFER& query, XDWORD& length)
{
  XDWORD offset = DIODNSPROTOCOL_HEADERSIZE;

  length = 0;
  if(query.GetSize() < (DIODNSPROTOCOL_HEADERSIZE + 5)) return false;

  while(offset < query.GetSize())
    {
      XBYTE label = query.Get()[offset];
      if(!label)
        {
          offset++;
          break;
        }

      if((label & 0xC0) == 0xC0)
        {
          offset += 2;
          break;
        }

      offset += (1 + label);
    }

  if((offset + 4) > query.GetSize()) return false;

  length = (offset + 4) - DIODNSPROTOCOL_HEADERSIZE;
  return true;
}


static bool BuildAnswer(XBUFFER& query, XBUFFER& answer, bool truncated, XBYTE* ip)
{
  XDWORD questionlength = 0;

  answer.Delete();
  if(query.GetSize() < DIODNSPROTOCOL_HEADERSIZE) return false;
  if(!QuestionLength(query, questionlength)) return false;

  answer.Add(query.Get()[0]);
  answer.Add(query.Get()[1]);
  answer.Add((XBYTE)(truncated ? 0x83 : 0x81));
  answer.Add((XBYTE)0x80);
  answer.Add((XBYTE)0x00);
  answer.Add((XBYTE)0x01);
  answer.Add((XBYTE)0x00);
  answer.Add((XBYTE)(truncated ? 0x00 : 0x01));
  answer.Add((XBYTE)0x00);
  answer.Add((XBYTE)0x00);
  answer.Add((XBYTE)0x00);
  answer.Add((XBYTE)0x00);
  answer.Add(&query.Get()[DIODNSPROTOCOL_HEADERSIZE], questionlength);

  if(!truncated)
    {
      answer.Add((XBYTE)0xC0);
      answer.Add((XBYTE)0x0C);
      answer.Add((XBYTE)0x00);
      answer.Add((XBYTE)DIODNSPROTOCOL_TYPEQUERY_A);
      answer.Add((XBYTE)0x00);
      answer.Add((XBYTE)DIODNSPROTOCOL_CLASS_IN);
      answer.Add((XBYTE)0x00);
      answer.Add((XBYTE)0x00);
      answer.Add((XBYTE)0x00);
      answer.Add((XBYTE)0x3C);
      answer.Add((XBYTE)0x00);
      answer.Add((XBYTE)0x04);
      answer.Add(ip, 4);
    }

  return true;
}


static void FakeUDPServer(void* data)
{
  TEST_DIODNSRESOLVER_FAKE* fake = (TEST_DIODNSRESOLVER_FAKE*)data;
  DIOSTREAMUDPCONFIG*       config = NULL;
  DIOSTREAMUDP*             stream = NULL;

  if(!fake) return;

  config = GEN_NEW DIOSTREAMUDPCONFIG();
  if(!config) return;

  config->SetMode(DIOSTREAMMODE_SERVER);
  config->SetIsUsedDatagrams(true);
  config->GetLocalIP()->Set(_L("127.0.0.1"));
  config->SetRemotePort(fake->port);

  stream = (DIOSTREAMUDP*)GEN_DIOFACTORY.CreateStreamIO(config);
  if(stream && stream->Open() && stream->WaitToConnected(2))
    {
      while(!fake->stop)
        {
          XSTRING address;
          XWORD   port = 0;
          XBUFFER query;
          XBUFFER answer;

          stream->WaitToGetFirstDatagram(false, 1);
          if(!stream->ReadDatagram(address, port, query)) continue;
          if(!BuildAnswer(query, answer, fake->truncated, fake->ip)) continue;

          if(fake->wrongidfirst && (answer.GetSize() >= 2))
            {
              XBUFFER badanswer;
              badanswer.Add(answer);
              badanswer.Get()[0] = (XBYTE)(answer.Get()[0] ^ 0xFF);
              badanswer.Get()[1] = (XBYTE)(answer.Get()[1] ^ 0xFF);
              stream->WriteDatagram(address, port, badanswer);
              stream->WaitToWriteDatagramsEmpty(2);
            }

          stream->WriteDatagram(address, port, answer);
          stream->WaitToWriteDatagramsEmpty(2);
        }

      stream->Close();
    }

  if(stream) GEN_DIOFACTORY.DeleteStreamIO(stream);
  GEN_DELETE config;
}


static void FakeTCPServer(void* data)
{
  TEST_DIODNSRESOLVER_FAKE* fake = (TEST_DIODNSRESOLVER_FAKE*)data;
  DIOSTREAMTCPIPCONFIG*     config = NULL;
  DIOSTREAM*                stream = NULL;

  if(!fake) return;

  config = GEN_NEW DIOSTREAMTCPIPCONFIG();
  if(!config) return;

  config->SetMode(DIOSTREAMMODE_SERVER);
  config->GetLocalIP()->Set(_L("127.0.0.1"));
  config->SetRemotePort(fake->port);

  stream = GEN_DIOFACTORY.CreateStreamIO(config);
  if(stream && stream->Open() && stream->WaitToConnected(2))
    {
      while(!fake->stop)
        {
          XBYTE  lengthbytes[2];
          XDWORD length = 0;
          XBUFFER query;
          XBUFFER answer;

          if(!stream->WaitToFilledReadingBuffer(2, 1)) continue;
          if(stream->Read(lengthbytes, 2) != 2) continue;

          length = (XDWORD)((((XWORD)lengthbytes[0]) << 8) | ((XWORD)lengthbytes[1]));
          if((!length) || (length > DIODNSPROTOCOL_MAXMESSAGESIZE)) continue;
          if(!stream->WaitToFilledReadingBuffer((int)length, 2)) continue;
          if(!query.Resize(length, false)) continue;
          if(stream->Read(query.Get(), length) != length) continue;
          query.SetSize(length);

          if(!BuildAnswer(query, answer, false, fake->ip)) continue;

          lengthbytes[0] = (XBYTE)(answer.GetSize() >> 8);
          lengthbytes[1] = (XBYTE)(answer.GetSize() & 0xFF);
          stream->Write(lengthbytes, 2);
          stream->Write(answer);
          stream->WaitToFlushOutXBuffer(2);
          break;
        }

      stream->Close();
    }

  if(stream) GEN_DIOFACTORY.DeleteStreamIO(stream);
  GEN_DELETE config;
}


static void ResetResolver(void)
{
  GEN_DIODNSRESOLVER.DNSServer_DeleteAllList();
  GEN_DIODNSRESOLVER.Host_DeleteAllList();
}


TEST(DIODNSPROTOCOLCLIENT, EncodeDecodeAndRejectBadNames)
{
  XSTRING url(_L("members.dyndns.org"));
  XSTRING decoded;
  XBUFFER encoded;
  XSTRING empty;
  XBUFFER emptyencoded;
  XSTRING bad(_L("bad..name"));
  XBUFFER badencoded;

  ASSERT_TRUE(DIODNSPROTOCOLCLIENT::EncodeDNSFormat(url, encoded));
  ASSERT_TRUE(DIODNSPROTOCOLCLIENT::DecodeDNSFormat(encoded, decoded));
  EXPECT_EQ(decoded.Compare(_L("members.dyndns.org"), true), 0);

  EXPECT_FALSE(DIODNSPROTOCOLCLIENT::EncodeDNSFormat(empty, emptyencoded));
  EXPECT_FALSE(DIODNSPROTOCOLCLIENT::EncodeDNSFormat(bad, badencoded));
}


TEST(DIODNSPROTOCOLCLIENT, GetBufferNameRejectsLoopsAndOverflow)
{
  XBYTE  message[16];
  XBYTE* reader = NULL;
  int    count  = 0;
  XBYTE* name   = NULL;

  message[0] = 3;
  message[1] = 'w';
  message[2] = 'w';
  message[3] = 'w';
  message[4] = 0;
  message[5] = 0xC0;
  message[6] = 0x05;
  message[7] = 0xC0;
  message[8] = 0x07;

  reader = &message[0];
  name = DIODNSPROTOCOLCLIENT::GetBufferName(reader, message, &count, 5);
  ASSERT_NE(name, (XBYTE*)NULL);
  EXPECT_STREQ((char*)name, "www");
  EXPECT_EQ(count, 5);
  GEN_DELETE_ARRAY name;

  name = DIODNSPROTOCOLCLIENT::GetBufferName(&message[7], message, &count, 9);
  EXPECT_EQ(name, (XBYTE*)NULL);

  name = DIODNSPROTOCOLCLIENT::GetBufferName(&message[0], message, &count, 3);
  EXPECT_EQ(name, (XBYTE*)NULL);
}


TEST(DIODNSRESOLVER, LiteralIPDoesNotQueryAndFailedQueryReturnsFalse)
{
  DIOIP ip;
  bool  status = false;

  ResetResolver();

  status = GEN_DIODNSRESOLVER.ResolveURL(_L("127.0.0.1"), ip);
  EXPECT_TRUE(status);
  EXPECT_FALSE(ip.IsEmpty());

  ASSERT_TRUE(GEN_DIODNSRESOLVER.DNSServer_AddDNSServer(_L("127.0.0.1"), 1));
  status = GEN_DIODNSRESOLVER.ResolveURL(_L("no-such-gen-dns.test"), ip, DIODNSPROTOCOL_TYPEQUERY_A, 1);
  EXPECT_FALSE(status);

  ResetResolver();
}


TEST(DIODNSRESOLVER, DoTRequiresCertificateName)
{
  DIOIP ip;

  ResetResolver();

  EXPECT_FALSE(GEN_DIODNSRESOLVER.DNSServer_AddDNSServer(_L("1.1.1.1"), 0, _L("1.1.1.1")));
  ASSERT_TRUE(GEN_DIODNSRESOLVER.DNSServer_AddDNSServer(_L("1.1.1.1"), 0, _L("cloudflare-dns.com")));
  ASSERT_EQ(GEN_DIODNSRESOLVER.DNSServer_GetList()->GetSize(), (XDWORD)1);
  EXPECT_TRUE(GEN_DIODNSRESOLVER.DNSServer_GetList()->Get(0)->IsDoT());
  EXPECT_EQ(GEN_DIODNSRESOLVER.DNSServer_GetList()->Get(0)->GetPort(), (XWORD)DIODNSPROTOCOL_DEFAULTTLSPORT);
  EXPECT_EQ(GEN_DIODNSRESOLVER.DNSServer_GetList()->Get(0)->GetTLSName()->Compare(_L("cloudflare-dns.com"), true), 0);

  ResetResolver();
}


#ifdef DIO_STREAMUDP_ACTIVE
TEST(DIODNSPROTOCOLCLIENT, LocalUDPIgnoresWrongQueryID)
{
  TEST_DIODNSRESOLVER_FAKE fake;
  XTHREADCOLLECTED*        thread = NULL;
  DIODNSPROTOCOLCLIENT     client;
  DIOIP                    ip;
  XSTRING                  ipstring;

  fake.stop = false;
  fake.truncated = false;
  fake.wrongidfirst = true;
  fake.port = kDNSTestPortUDP;
  fake.ip[0] = 5;
  fake.ip[1] = 6;
  fake.ip[2] = 7;
  fake.ip[3] = 8;

  thread = CREATEXTHREAD(XTHREADGROUPID_DIOSTREAMUDP, _L("DNSFAKEUDPID"), FakeUDPServer, &fake);
  ASSERT_NE(thread, (XTHREADCOLLECTED*)NULL);
  ASSERT_TRUE(thread->Ini(true));
  GEN_XSLEEP.MilliSeconds(300);

  ASSERT_TRUE(client.SetServer(_L("127.0.0.1"), fake.port));
  EXPECT_TRUE(client.ResolveURL(_L("unit.dns.test"), ip, DIODNSPROTOCOL_TYPEQUERY_A, kDNSTestTimeout));
  ip.GetXString(ipstring);
  EXPECT_EQ(ipstring.Compare(_L("5.6.7.8")), 0);

  fake.stop = true;
  GEN_XSLEEP.MilliSeconds(1200);
  thread->End();
  DELETEXTHREAD(XTHREADGROUPID_DIOSTREAMUDP, thread);
}


TEST(DIODNSPROTOCOLCLIENT, LocalUDPAnswerIsAccepted)
{
  TEST_DIODNSRESOLVER_FAKE fake;
  XTHREADCOLLECTED*        thread = NULL;
  DIODNSPROTOCOLCLIENT     client;
  DIOIP                    ip;
  XSTRING                  ipstring;

  fake.stop = false;
  fake.truncated = false;
  fake.wrongidfirst = false;
  fake.port = kDNSTestPortUDP;
  fake.ip[0] = 9;
  fake.ip[1] = 8;
  fake.ip[2] = 7;
  fake.ip[3] = 6;

  thread = CREATEXTHREAD(XTHREADGROUPID_DIOSTREAMUDP, _L("DNSFAKEUDP"), FakeUDPServer, &fake);
  ASSERT_NE(thread, (XTHREADCOLLECTED*)NULL);
  ASSERT_TRUE(thread->Ini(true));
  GEN_XSLEEP.MilliSeconds(300);

  ASSERT_TRUE(client.SetServer(_L("127.0.0.1"), fake.port));
  EXPECT_TRUE(client.ResolveURL(_L("unit.dns.test"), ip, DIODNSPROTOCOL_TYPEQUERY_A, kDNSTestTimeout));
  ip.GetXString(ipstring);
  EXPECT_EQ(ipstring.Compare(_L("9.8.7.6")), 0);

  fake.stop = true;
  GEN_XSLEEP.MilliSeconds(1200);
  thread->End();
  DELETEXTHREAD(XTHREADGROUPID_DIOSTREAMUDP, thread);
}
#endif


TEST(DIODNSRESOLVER, LiveUDPAndDoTWhenRequested)
{
  char* live = getenv("GEN_DNS_LIVE");
  DIOIP ip;
  XSTRING ipstring;

  if(!live || !live[0])
    {
      GTEST_SKIP() << "GEN_DNS_LIVE is not set";
    }

  ResetResolver();
  ASSERT_TRUE(GEN_DIODNSRESOLVER.ResolveURL(_L("members.dyndns.org"), ip, DIODNSPROTOCOL_TYPEQUERY_A, 5));
  ASSERT_FALSE(ip.IsEmpty());
  ip.GetXString(ipstring);
  EXPECT_FALSE(ipstring.IsEmpty());

#ifdef DIO_STREAMTLS_ACTIVE
  ResetResolver();
  ASSERT_TRUE(GEN_DIODNSRESOLVER.DNSServer_AddDNSServer(_L("1.1.1.1"), 0, _L("cloudflare-dns.com")));
  ip.Set((XBYTE)0, (XBYTE)0, (XBYTE)0, (XBYTE)0);
  ASSERT_TRUE(GEN_DIODNSRESOLVER.ResolveURL(_L("members.dyndns.org"), ip, DIODNSPROTOCOL_TYPEQUERY_A, 8));
  ASSERT_FALSE(ip.IsEmpty());
#endif

  ResetResolver();
}


#ifdef DIO_STREAMTCPIP_ACTIVE
TEST(DIODNSPROTOCOLCLIENT, TruncatedUDPRetriesOverTCP)
{
  TEST_DIODNSRESOLVER_FAKE fakeudp;
  TEST_DIODNSRESOLVER_FAKE faketcp;
  XTHREADCOLLECTED*        udpthread = NULL;
  XTHREADCOLLECTED*        tcpthread = NULL;
  DIODNSPROTOCOLCLIENT     client;
  DIOIP                    ip;
  XSTRING                  ipstring;

  fakeudp.stop = false;
  fakeudp.truncated = true;
  fakeudp.wrongidfirst = false;
  fakeudp.port = kDNSTestPortUDP;
  fakeudp.ip[0] = 1;
  fakeudp.ip[1] = 2;
  fakeudp.ip[2] = 3;
  fakeudp.ip[3] = 4;

  faketcp.stop = false;
  faketcp.truncated = false;
  faketcp.wrongidfirst = false;
  faketcp.port = kDNSTestPortTCP;
  faketcp.ip[0] = 1;
  faketcp.ip[1] = 2;
  faketcp.ip[2] = 3;
  faketcp.ip[3] = 4;

  udpthread = CREATEXTHREAD(XTHREADGROUPID_DIOSTREAMUDP, _L("DNSFAKEUDPTC"), FakeUDPServer, &fakeudp);
  tcpthread = CREATEXTHREAD(XTHREADGROUPID_DIOSTREAMTCPIP, _L("DNSFAKETCP"), FakeTCPServer, &faketcp);
  ASSERT_NE(udpthread, (XTHREADCOLLECTED*)NULL);
  ASSERT_NE(tcpthread, (XTHREADCOLLECTED*)NULL);
  ASSERT_TRUE(udpthread->Ini(true));
  ASSERT_TRUE(tcpthread->Ini(true));
  GEN_XSLEEP.MilliSeconds(400);

  ASSERT_TRUE(client.SetServer(_L("127.0.0.1"), fakeudp.port));
  EXPECT_TRUE(client.ResolveURL(_L("unit.dns.test"), ip, DIODNSPROTOCOL_TYPEQUERY_A, kDNSTestTimeout));
  ip.GetXString(ipstring);
  EXPECT_EQ(ipstring.Compare(_L("1.2.3.4")), 0);

  fakeudp.stop = true;
  faketcp.stop = true;
  GEN_XSLEEP.MilliSeconds(1200);
  udpthread->End();
  tcpthread->End();
  DELETEXTHREAD(XTHREADGROUPID_DIOSTREAMUDP, udpthread);
  DELETEXTHREAD(XTHREADGROUPID_DIOSTREAMTCPIP, tcpthread);
}
#endif


}
#endif
#endif
#endif
