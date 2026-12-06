/**-------------------------------------------------------------------------------------------------------------------
*
* @file       UnitTests_XUtils_XClipboard.cpp
*
* @class      UNITTESTS_XUTILS_XCLIPBOARD
* @brief      XUtils unit tests for XClipboard class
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

#include "UnitTests_XUtils_XClipboard.h"

#ifdef GOOGLETEST_ACTIVE
#include "gtest/gtest.h"
#endif

#include "XClipboard.h"
#include "XString.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


#ifdef GOOGLETEST_ACTIVE
#ifdef XCLIPBOARD_ACTIVE
namespace TEST_XCLIPBOARD
{


/**-------------------------------------------------------------------------------------------------------------------
*
* @class      UNITTESTS_XCLIPBOARD_MOCK
* @brief      In-memory clipboard so unit tests never touch the OS clipboard (avoids flaky OpenClipboard races).
* @ingroup    UNIT TEST
*
* --------------------------------------------------------------------------------------------------------------------*/
class UNITTESTS_XCLIPBOARD_MOCK : public XCLIPBOARD
{
  public:

    bool SetText(XSTRING& text) override
      {
        buffer = text;
        hastext = !buffer.IsEmpty();
        return true;
      }

    bool GetText(XSTRING& text) override
      {
        text = buffer;
        return hastext;
      }

    bool Clear() override
      {
        buffer.Empty();
        hastext = false;
        return true;
      }

    bool HasText() override
      {
        return hastext;
      }

  private:

    XSTRING buffer;
    bool    hastext = false;
};


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         static void EnsureXClipboardInstance()
* @brief      Asserts the XCLIPBOARD singleton is already installed by application bootstrap.
* @ingroup    UNIT TEST
*
* --------------------------------------------------------------------------------------------------------------------*/
static void EnsureXClipboardInstance()
{
  ASSERT_TRUE(XCLIPBOARD::GetIsInstanced()) << "XCLIPBOARD must already be installed by "
                                                "this application's own bootstrap before any "
                                                "test runs (XCLIPBOARD_ACTIVE is defined "
                                                "for this build) -- tests must not construct a "
                                                "platform-specific XCLIPBOARD subclass "
                                                "directly.";
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @class      UNITTESTS_XCLIPBOARD_SCOPEDMOCK
* @brief      Installs the in-memory mock for the lifetime of a functional clipboard test.
* @ingroup    UNIT TEST
*
* --------------------------------------------------------------------------------------------------------------------*/
class UNITTESTS_XCLIPBOARD_SCOPEDMOCK
{
  public:

    UNITTESTS_XCLIPBOARD_SCOPEDMOCK()
      {
        EnsureXClipboardInstance();
        original = &XCLIPBOARD::GetInstance();
        mock     = GEN_NEW UNITTESTS_XCLIPBOARD_MOCK();
        EXPECT_NE(mock, nullptr);
        if(mock) EXPECT_TRUE(XCLIPBOARD::SetInstance(mock));
      }

   ~UNITTESTS_XCLIPBOARD_SCOPEDMOCK()
      {
        if(original) XCLIPBOARD::SetInstance(original);
        if(mock)
          {
            GEN_DELETE mock;
            mock = NULL;
          }
      }

    bool Ok() const { return mock != NULL; }

  private:

    XCLIPBOARD*                 original = NULL;
    UNITTESTS_XCLIPBOARD_MOCK*  mock     = NULL;
};


TEST(UNITTESTS_XCLIPBOARD_CLASSNAME, SetInstanceNull)
{
  EXPECT_FALSE(XCLIPBOARD::SetInstance(NULL));
}


TEST(UNITTESTS_XCLIPBOARD_CLASSNAME, InstanceLifecycle)
{
  EnsureXClipboardInstance();

  XCLIPBOARD* originalinstance = &XCLIPBOARD::GetInstance();

  XCLIPBOARD* testinstance = GEN_NEW XCLIPBOARD();
  EXPECT_NE(testinstance, nullptr);

  EXPECT_TRUE(XCLIPBOARD::SetInstance(testinstance));
  EXPECT_TRUE(XCLIPBOARD::GetIsInstanced());
  EXPECT_EQ(&XCLIPBOARD::GetInstance(), testinstance);

  // Base class stubs return false (platform backends are required for real clipboard I/O).
  XSTRING text;
  text = _L("base");
  EXPECT_FALSE(GEN_XCLIPBOARD.SetText(text));
  EXPECT_FALSE(GEN_XCLIPBOARD.GetText(text));
  EXPECT_FALSE(GEN_XCLIPBOARD.Clear());
  EXPECT_FALSE(GEN_XCLIPBOARD.HasText());

  EXPECT_TRUE(XCLIPBOARD::SetInstance(originalinstance));
  GEN_DELETE testinstance;
}


TEST(UNITTESTS_XCLIPBOARD_CLASSNAME, DelInstanceTwice)
{
  EnsureXClipboardInstance();

  XCLIPBOARD* originalinstance = &XCLIPBOARD::GetInstance();

  XCLIPBOARD* testinstance = GEN_NEW XCLIPBOARD();
  EXPECT_NE(testinstance, nullptr);

  EXPECT_TRUE(XCLIPBOARD::SetInstance(testinstance));

  EXPECT_TRUE(XCLIPBOARD::DelInstance());
  EXPECT_FALSE(XCLIPBOARD::DelInstance());

  EXPECT_TRUE(XCLIPBOARD::SetInstance(originalinstance));
}


TEST(UNITTESTS_XCLIPBOARD_CLASSNAME, SetGetTextRoundTrip)
{
  UNITTESTS_XCLIPBOARD_SCOPEDMOCK scope;
  ASSERT_TRUE(scope.Ok());

  XSTRING text;
  text = _L("GEN XClipboard unit test");

  EXPECT_TRUE(GEN_XCLIPBOARD.SetText(text));
  EXPECT_TRUE(GEN_XCLIPBOARD.HasText());

  XSTRING got;
  EXPECT_TRUE(GEN_XCLIPBOARD.GetText(got));
  EXPECT_STREQ(got.Get(), text.Get());
}


TEST(UNITTESTS_XCLIPBOARD_CLASSNAME, SetGetTextUnicode)
{
  UNITTESTS_XCLIPBOARD_SCOPEDMOCK scope;
  ASSERT_TRUE(scope.Ok());

  XSTRING text;
  text = _L("áéíóú ñ © 日本語");

  EXPECT_TRUE(GEN_XCLIPBOARD.SetText(text));

  XSTRING got;
  EXPECT_TRUE(GEN_XCLIPBOARD.GetText(got));
  EXPECT_STREQ(got.Get(), text.Get());
}


TEST(UNITTESTS_XCLIPBOARD_CLASSNAME, SetTextEmpty)
{
  UNITTESTS_XCLIPBOARD_SCOPEDMOCK scope;
  ASSERT_TRUE(scope.Ok());

  XSTRING marker;
  marker = _L("before-empty");
  EXPECT_TRUE(GEN_XCLIPBOARD.SetText(marker));

  XSTRING empty;
  EXPECT_TRUE(GEN_XCLIPBOARD.SetText(empty));

  XSTRING got;
  if(GEN_XCLIPBOARD.GetText(got))
    {
      EXPECT_TRUE(got.IsEmpty());
    }
  else
    {
      // Mock treats empty clipboard as "no text" (GetText returns false).
      EXPECT_FALSE(GEN_XCLIPBOARD.HasText());
    }
}


TEST(UNITTESTS_XCLIPBOARD_CLASSNAME, Clear)
{
  UNITTESTS_XCLIPBOARD_SCOPEDMOCK scope;
  ASSERT_TRUE(scope.Ok());

  XSTRING text;
  text = _L("clear-me");

  EXPECT_TRUE(GEN_XCLIPBOARD.SetText(text));
  EXPECT_TRUE(GEN_XCLIPBOARD.Clear());

  XSTRING got;
  EXPECT_FALSE(GEN_XCLIPBOARD.GetText(got));
  EXPECT_TRUE(got.IsEmpty());
  EXPECT_FALSE(GEN_XCLIPBOARD.HasText());
}


TEST(UNITTESTS_XCLIPBOARD_CLASSNAME, HasTextAfterSet)
{
  UNITTESTS_XCLIPBOARD_SCOPEDMOCK scope;
  ASSERT_TRUE(scope.Ok());

  XSTRING text;
  text = _L("has-text");

  EXPECT_TRUE(GEN_XCLIPBOARD.SetText(text));
  EXPECT_TRUE(GEN_XCLIPBOARD.HasText());
}


}
#endif // XCLIPBOARD_ACTIVE
#endif // GOOGLETEST_ACTIVE
