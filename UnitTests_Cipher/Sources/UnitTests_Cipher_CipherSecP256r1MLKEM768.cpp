/**-------------------------------------------------------------------------------------------------------------------
*
* @file       UnitTests_Cipher_CipherSecP256r1MLKEM768.cpp
*
* @class      UNITTESTS_CIPHER_CIPHERSECP256R1MLKEM768
* @brief      Cipher unit tests for CIPHERSECP256R1MLKEM768 class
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

#include "UnitTests_Cipher_CipherSecP256r1MLKEM768.h"

#ifdef GOOGLETEST_ACTIVE
#include "gtest/gtest.h"
#endif

#include "CipherSecP256r1MLKEM768.h"
#include "CipherECDSA.h"
#include "CipherMLKEM768.h"
#include "XBuffer.h"

#include <string.h>


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


#ifdef GOOGLETEST_ACTIVE
namespace TEST_CIPHERSECP256R1MLKEM768
{


TEST(UNITTESTS_CIPHERSECP256R1MLKEM768_CLASSNAME, ClientKeyShareCreateProducesExpectedSize)
{
  CIPHERSECP256R1MLKEM768 client;

  XBUFFER clientshare;
  EXPECT_TRUE(client.ClientKeyShare_Create(clientshare));
  EXPECT_EQ(clientshare.GetSize(), (XDWORD)CIPHERSECP256R1MLKEM768_CLIENTSHARESIZE);
}


TEST(UNITTESTS_CIPHERSECP256R1MLKEM768_CLASSNAME, ClientServerHandshakeSharedSecretsMatch)
{
  // Hybrid TLS 1.3-style handshake: client sends its share, server derives its own share plus
  // the shared secret from it, client then derives the same shared secret from the server's
  // share -- both sides must agree.
  CIPHERSECP256R1MLKEM768 client;
  XBUFFER clientshare;
  ASSERT_TRUE(client.ClientKeyShare_Create(clientshare));

  CIPHERSECP256R1MLKEM768 server;
  XBUFFER servershare;
  XBUFFER serversecret;
  bool serverinvalid = false;
  ASSERT_TRUE(server.ServerKeyShare_Create(clientshare, servershare, serversecret, &serverinvalid));
  EXPECT_FALSE(serverinvalid);
  EXPECT_EQ(servershare.GetSize(), (XDWORD)CIPHERSECP256R1MLKEM768_SERVERSHARESIZE);
  EXPECT_EQ(serversecret.GetSize(), (XDWORD)CIPHERSECP256R1MLKEM768_SHAREDSECRETSIZE);

  XBUFFER clientsecret;
  bool clientinvalid = false;
  ASSERT_TRUE(client.ClientSharedSecret_Create(servershare, clientsecret, &clientinvalid));
  EXPECT_FALSE(clientinvalid);

  ASSERT_EQ(clientsecret.GetSize(), serversecret.GetSize());
  EXPECT_EQ(0, memcmp(clientsecret.Get(), serversecret.Get(), clientsecret.GetSize()));
}


TEST(UNITTESTS_CIPHERSECP256R1MLKEM768_CLASSNAME, ClientSharedSecretRejectsGarbageServerShare)
{
  CIPHERSECP256R1MLKEM768 client;
  XBUFFER clientshare;
  ASSERT_TRUE(client.ClientKeyShare_Create(clientshare));

  XBUFFER garbage;
  for(XDWORD c=0; c<CIPHERSECP256R1MLKEM768_SERVERSHARESIZE; c++) garbage.Add((XBYTE)0xAB);

  XBUFFER clientsecret;
  bool invalid = false;
  client.ClientSharedSecret_Create(garbage, clientsecret, &invalid);
  EXPECT_TRUE(invalid);
}


TEST(UNITTESTS_CIPHERSECP256R1MLKEM768_CLASSNAME, RFC10024_ClientShareOrderIsECDHThenMLKEM)
{
  CIPHERSECP256R1MLKEM768 client;
  XBUFFER clientshare;
  ASSERT_TRUE(client.ClientKeyShare_Create(clientshare));
  ASSERT_EQ(clientshare.GetSize(), (XDWORD)CIPHERSECP256R1MLKEM768_CLIENTSHARESIZE);
  EXPECT_EQ(CIPHERECDSA_P256_PUBLICKEY_SIZE + CIPHERMLKEM768_PUBLICKEYSIZE, (int)CIPHERSECP256R1MLKEM768_CLIENTSHARESIZE);

  XBUFFER ecdhpublic;
  XBUFFER mlkempublic;
  ASSERT_TRUE(ecdhpublic.Add(clientshare.Get(), CIPHERECDSA_P256_PUBLICKEY_SIZE));
  ASSERT_TRUE(mlkempublic.Add(clientshare.Get() + CIPHERECDSA_P256_PUBLICKEY_SIZE, CIPHERMLKEM768_PUBLICKEYSIZE));

  CIPHERECDSA ecdsa(CIPHERTYPE_ECDSA_SECP256R1);
  EXPECT_TRUE(ecdsa.PublicKey_Check(ecdhpublic));

  CIPHERMLKEM768 mlkem;
  EXPECT_TRUE(mlkem.PublicKey_Check(mlkempublic));
}


}
#endif
