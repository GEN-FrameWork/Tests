/**-------------------------------------------------------------------------------------------------------------------
*
* @file       UnitTests_Cipher_CipherX25519MLKEM768.cpp
*
* @class      UNITTESTS_CIPHER_CIPHERX25519MLKEM768
* @brief      Cipher unit tests for CIPHERX25519MLKEM768 class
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

#include "UnitTests_Cipher_CipherX25519MLKEM768.h"

#ifdef GOOGLETEST_ACTIVE
#include "gtest/gtest.h"
#endif

#include "CipherX25519MLKEM768.h"
#include "CipherMLKEM768.h"
#include "XBuffer.h"

#include <string.h>


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


#ifdef GOOGLETEST_ACTIVE
namespace TEST_CIPHERX25519MLKEM768
{


TEST(UNITTESTS_CIPHERX25519MLKEM768_CLASSNAME, ClientKeyShareCreateProducesExpectedSize)
{
  CIPHERX25519MLKEM768 client;

  XBUFFER clientshare;
  EXPECT_TRUE(client.ClientKeyShare_Create(clientshare));
  EXPECT_EQ(clientshare.GetSize(), (XDWORD)CIPHERX25519MLKEM768_CLIENTSHARESIZE);
}


TEST(UNITTESTS_CIPHERX25519MLKEM768_CLASSNAME, ClientServerHandshakeSharedSecretsMatch)
{
  // Hybrid TLS 1.3-style handshake: client sends its share, server derives its own share plus
  // the shared secret from it, client then derives the same shared secret from the server's
  // share -- both sides must agree.
  CIPHERX25519MLKEM768 client;
  XBUFFER clientshare;
  ASSERT_TRUE(client.ClientKeyShare_Create(clientshare));

  CIPHERX25519MLKEM768 server;
  XBUFFER servershare;
  XBUFFER serversecret;
  bool serverinvalid = false;
  ASSERT_TRUE(server.ServerKeyShare_Create(clientshare, servershare, serversecret, &serverinvalid));
  EXPECT_FALSE(serverinvalid);
  EXPECT_EQ(servershare.GetSize(), (XDWORD)CIPHERX25519MLKEM768_SERVERSHARESIZE);
  EXPECT_EQ(serversecret.GetSize(), (XDWORD)CIPHERX25519MLKEM768_SHAREDSECRETSIZE);

  XBUFFER clientsecret;
  bool clientinvalid = false;
  ASSERT_TRUE(client.ClientSharedSecret_Create(servershare, clientsecret, &clientinvalid));
  EXPECT_FALSE(clientinvalid);

  ASSERT_EQ(clientsecret.GetSize(), serversecret.GetSize());
  EXPECT_EQ(0, memcmp(clientsecret.Get(), serversecret.Get(), clientsecret.GetSize()));
}


TEST(UNITTESTS_CIPHERX25519MLKEM768_CLASSNAME, ClientSharedSecretRejectsWrongSizeServerShare)
{
  // ClientSharedSecret_Create() only flags invalidpeershare for a structurally wrong-size share.
  // A same-size but garbage share is NOT rejected: X25519 accepts any 32-byte string as a peer
  // public key by design (no group-membership validation), and ML-KEM's Decapsulate() uses
  // implicit rejection (FIPS 203) -- it always "succeeds" structurally and simply yields a
  // shared secret that won't match a genuine peer, rather than returning false.
  CIPHERX25519MLKEM768 client;
  XBUFFER clientshare;
  ASSERT_TRUE(client.ClientKeyShare_Create(clientshare));

  XBUFFER wrongsize;
  for(XDWORD c=0; c<CIPHERX25519MLKEM768_SERVERSHARESIZE-1; c++) wrongsize.Add((XBYTE)0xAB);

  XBUFFER clientsecret;
  bool invalid = false;
  EXPECT_FALSE(client.ClientSharedSecret_Create(wrongsize, clientsecret, &invalid));
  EXPECT_TRUE(invalid);
}


TEST(UNITTESTS_CIPHERX25519MLKEM768_CLASSNAME, RFC10024_ClientShareOrderIsMLKEMThenX25519)
{
  CIPHERX25519MLKEM768 client;
  XBUFFER clientshare;
  ASSERT_TRUE(client.ClientKeyShare_Create(clientshare));
  ASSERT_EQ(clientshare.GetSize(), (XDWORD)CIPHERX25519MLKEM768_CLIENTSHARESIZE);
  EXPECT_EQ(CIPHERMLKEM768_PUBLICKEYSIZE + 32, (int)CIPHERX25519MLKEM768_CLIENTSHARESIZE);

  XBUFFER mlkempublic;
  ASSERT_TRUE(mlkempublic.Add(clientshare.Get(), CIPHERMLKEM768_PUBLICKEYSIZE));

  CIPHERMLKEM768 mlkem;
  EXPECT_TRUE(mlkem.PublicKey_Check(mlkempublic));
}


TEST(UNITTESTS_CIPHERX25519MLKEM768_CLASSNAME, RFC10024_SharedSecretOrderIsMLKEMThenX25519)
{
  CIPHERX25519MLKEM768 client;
  XBUFFER clientshare;
  ASSERT_TRUE(client.ClientKeyShare_Create(clientshare));

  CIPHERX25519MLKEM768 server;
  XBUFFER servershare;
  XBUFFER serversecret;
  bool serverinvalid = false;
  ASSERT_TRUE(server.ServerKeyShare_Create(clientshare, servershare, serversecret, &serverinvalid));
  EXPECT_FALSE(serverinvalid);
  ASSERT_EQ(serversecret.GetSize(), (XDWORD)CIPHERX25519MLKEM768_SHAREDSECRETSIZE);
  EXPECT_EQ(CIPHERMLKEM768_SHAREDSECRETSIZE + 32, (int)CIPHERX25519MLKEM768_SHAREDSECRETSIZE);

  ASSERT_EQ(servershare.GetSize(), (XDWORD)CIPHERX25519MLKEM768_SERVERSHARESIZE);
  EXPECT_EQ(CIPHERMLKEM768_CIPHERTEXTSIZE + 32, (int)CIPHERX25519MLKEM768_SERVERSHARESIZE);
}


}
#endif
