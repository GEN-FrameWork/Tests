/**-------------------------------------------------------------------------------------------------------------------
*
* @file       UnitTests_DataIO_DIOStreamTLSConfig.cpp
*
* @class      UNITTESTS_DATAIO_DIOSTREAMTLSCONFIG
* @brief      DataIO unit tests for DIOSTREAMTLSCONFIG hybrid PQC policy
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

#include "UnitTests_DataIO_DIOStreamTLSConfig.h"

#ifdef GOOGLETEST_ACTIVE
#include "gtest/gtest.h"
#endif

#ifdef DIO_STREAMTLS_ACTIVE
#include "DIOStreamTLSConfig.h"
#include "DIOStreamTLSMessages.h"
#endif


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/

#ifdef GOOGLETEST_ACTIVE
#ifdef DIO_ACTIVE
#ifdef DIO_STREAMTLS_ACTIVE
namespace TEST_DIOSTREAMTLSCONFIG_PQC
{


TEST(DIOSTREAMTLSCONFIG, KeyExchangePolicyDefaultsToPreferConfigured)
{
  DIOSTREAMTLSCONFIG cfg;
  EXPECT_EQ(cfg.GetKeyExchangePolicy(), DIOSTREAMTLS_KEYEXCHANGEPOLICY_PREFER_CONFIGURED);

  EXPECT_TRUE(cfg.SetKeyExchangePolicy(DIOSTREAMTLS_KEYEXCHANGEPOLICY_REQUIRE_HYBRID_PQC));
  EXPECT_EQ(cfg.GetKeyExchangePolicy(), DIOSTREAMTLS_KEYEXCHANGEPOLICY_REQUIRE_HYBRID_PQC);
}


TEST(DIOSTREAMTLSCONFIG, SetKeyExchangePolicyRejectsWhenFrozen)
{
  DIOSTREAMTLSCONFIG cfg;

  ASSERT_TRUE(cfg.Freeze());
  EXPECT_FALSE(cfg.SetKeyExchangePolicy(DIOSTREAMTLS_KEYEXCHANGEPOLICY_REQUIRE_HYBRID_PQC));
  EXPECT_EQ(cfg.GetKeyExchangePolicy(), DIOSTREAMTLS_KEYEXCHANGEPOLICY_PREFER_CONFIGURED);
}


TEST(DIOSTREAMTLSCONFIG, IsHybridPQCGroupRecognizesRFC10024IDs)
{
  DIOSTREAMTLSCONFIG cfg;

  EXPECT_FALSE(cfg.IsHybridPQCGroup(DIOSTREAMTLS_MSG_CURVEID_X25519));
  EXPECT_FALSE(cfg.IsHybridPQCGroup(DIOSTREAMTLS_MSG_CURVEID_SECP256R1));
  EXPECT_FALSE(cfg.IsHybridPQCGroup(DIOSTREAMTLS_MSG_CURVEID_SECP384R1));

  #if defined(CIPHER_ASYMMETRIC_X25519_ACTIVE) && defined(CIPHER_ASYMMETRIC_MLKEM768_ACTIVE)
  EXPECT_TRUE(cfg.IsHybridPQCGroup(DIOSTREAMTLS_MSG_CURVEID_X25519MLKEM768));
  #endif

  #ifdef CIPHER_ASYMMETRIC_MLKEM768_ACTIVE
  EXPECT_TRUE(cfg.IsHybridPQCGroup(DIOSTREAMTLS_MSG_CURVEID_SECP256R1MLKEM768));
  #endif

  #ifdef CIPHER_ASYMMETRIC_MLKEM1024_ACTIVE
  EXPECT_TRUE(cfg.IsHybridPQCGroup(DIOSTREAMTLS_MSG_CURVEID_SECP384R1MLKEM1024));
  #endif
}


TEST(DIOSTREAMTLSCONFIG, RecommendedGroupsLeadWithHybridWhenAvailable)
{
  DIOSTREAMTLSCONFIG cfg;

  #if defined(CIPHER_ASYMMETRIC_X25519_ACTIVE) && defined(CIPHER_ASYMMETRIC_MLKEM768_ACTIVE)
  ASSERT_NE(cfg.GetSupportedGroups(), (XVECTOR<XWORD>*)NULL);
  ASSERT_FALSE(cfg.GetSupportedGroups()->IsEmpty());
  EXPECT_EQ(cfg.GetSupportedGroups()->Get(0), (XWORD)DIOSTREAMTLS_MSG_CURVEID_X25519MLKEM768);
  #endif
}


TEST(DIOSTREAMTLSCONFIG, RequireHybridPQCFreezesOnlyWithTLS13AndHybridGroup)
{
  #if defined(CIPHER_ASYMMETRIC_X25519_ACTIVE) && defined(CIPHER_ASYMMETRIC_MLKEM768_ACTIVE)
  {
    DIOSTREAMTLSCONFIG cfg;
    ASSERT_TRUE(cfg.SetMinVersion(DIOSTREAMTLS_MSG_VERSION_TLS_1_3));
    ASSERT_TRUE(cfg.SetMaxVersion(DIOSTREAMTLS_MSG_VERSION_TLS_1_3));
    ASSERT_TRUE(cfg.SetKeyExchangePolicy(DIOSTREAMTLS_KEYEXCHANGEPOLICY_REQUIRE_HYBRID_PQC));
    EXPECT_TRUE(cfg.Freeze());
  }

  {
    DIOSTREAMTLSCONFIG cfg;
    ASSERT_TRUE(cfg.SetMinVersion(DIOSTREAMTLS_MSG_VERSION_TLS_1_2));
    ASSERT_TRUE(cfg.SetMaxVersion(DIOSTREAMTLS_MSG_VERSION_TLS_1_3));
    ASSERT_TRUE(cfg.SetKeyExchangePolicy(DIOSTREAMTLS_KEYEXCHANGEPOLICY_REQUIRE_HYBRID_PQC));
    EXPECT_FALSE(cfg.Freeze());
  }

  {
    DIOSTREAMTLSCONFIG cfg;
    ASSERT_TRUE(cfg.SupportedGroups_Delete());
    ASSERT_TRUE(cfg.SupportedGroup_Add(DIOSTREAMTLS_MSG_CURVEID_X25519));
    ASSERT_TRUE(cfg.SetMinVersion(DIOSTREAMTLS_MSG_VERSION_TLS_1_3));
    ASSERT_TRUE(cfg.SetMaxVersion(DIOSTREAMTLS_MSG_VERSION_TLS_1_3));
    ASSERT_TRUE(cfg.SetKeyExchangePolicy(DIOSTREAMTLS_KEYEXCHANGEPOLICY_REQUIRE_HYBRID_PQC));
    EXPECT_FALSE(cfg.Freeze());
  }
  #endif
}


}
#endif
#endif
#endif
