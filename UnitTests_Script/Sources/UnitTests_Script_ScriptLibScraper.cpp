/**-------------------------------------------------------------------------------------------------------------------
*
* @file       UnitTests_Script_ScriptLibScraper.cpp
*
* @class      UNITTESTS_SCRIPT_SCRIPTLIBSCRAPER
* @brief      Unit tests for SCRIPT_LIB_SCRAPER / DIOSCRAPERSCRIPT / typed PublicIP + Geo + StaticMap facades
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

#include "GEN_Defines.h"
#include "UnitTests_Script_ScriptLibScraper.h"
#include "UnitTests_Script_TestHelpers.h"

#if defined(SCRIPT_LIB_SCRAPER_ACTIVE) && defined(DIO_SCRAPERWEB_ACTIVE)
#include "Script_Lib_Scraper.h"
#include "DIOScraperScript.h"
#include "DIOIP.h"
#ifdef DIO_SCRAPERWEB_PUBLICIP_ACTIVE
#include "DIOScraperWebPublicIP.h"
#endif
#ifdef DIO_SCRAPERWEB_GEOLOCATIONIP_ACTIVE
#include "DIOScraperWebGeolocationIP.h"
#endif
#ifdef DIO_SCRAPERWEB_STATICMAP_ACTIVE
#include "DIOScraperWebStaticMap.h"
#include "XFactory.h"
#include "XFile.h"
#include "XPath.h"
#include "XPathsManager.h"
#endif
#ifdef DIO_SCRAPERWEB_WEATHER_ACTIVE
#include "DIOScraperWebWeather.h"
#endif
#ifdef DIO_SCRAPERWEB_TRANSLATION_ACTIVE
#include "DIOScraperWebTranslation.h"
#endif
#ifdef DIO_SCRAPERWEB_MACMANUFACTURER_ACTIVE
#include "DIOScraperWebMACManufacturer.h"
#endif
#ifdef DIO_SCRAPERWEB_USERAGENTID_ACTIVE
#include "DIOURL.h"
#include "DIOScraperWebUserAgentID.h"
#endif
#endif

#include "GEN_Control.h"

#if defined(GOOGLETEST_ACTIVE) && defined(SCRIPT_LIB_SCRAPER_ACTIVE) && defined(DIO_SCRAPERWEB_ACTIVE)
UNITTESTS_SCRIPT_LIBRARY_REGISTRATION_TEST(TEST_SCRIPTLIBSCRAPER, UNITTESTS_SCRIPTLIBSCRAPER_CLASSNAME, SCRIPT_LIB_SCRAPER, SCRIPT_LIB_NAME_SCRAPER, _L("Scraper_SetResult"))

namespace TEST_SCRIPTLIBSCRAPER
{

TEST(UNITTESTS_SCRIPTLIBSCRAPER_CLASSNAME, RegistersAllScraperHelpers)
{
  SCRIPT_LIB_SCRAPER library;
  SCRIPT             script;

  ASSERT_TRUE(library.AddLibraryFunctions(&script));
  EXPECT_NE(script.GetLibraryFunction(_L("Scraper_GetArg")), (SCRIPT_LIB_FUNCTION*)NULL);
  EXPECT_NE(script.GetLibraryFunction(_L("Scraper_GetArgInt")), (SCRIPT_LIB_FUNCTION*)NULL);
  EXPECT_NE(script.GetLibraryFunction(_L("Scraper_SetResult")), (SCRIPT_LIB_FUNCTION*)NULL);
  EXPECT_NE(script.GetLibraryFunction(_L("Scraper_GetResult")), (SCRIPT_LIB_FUNCTION*)NULL);
}


TEST(UNITTESTS_SCRIPTLIBSCRAPER_CLASSNAME, ArgResultRoundTripViaBridge)
{
  DIOSCRAPERSCRIPT   runner;
  SCRIPT_LIB_SCRAPER library;
  SCRIPT             script;
  XVARIANT           name(_L("timeout"));
  XVARIANT           result;
  XVECTOR<XVARIANT*> params;
  XSTRING            value;
  int                timeout = 0;

  runner.SetArgInt(_L("timeout"), 7);
  library.SetContext(&runner);
  ASSERT_TRUE(library.AddLibraryFunctions(&script));

  params.Add(&name);
  Call_Scraper_GetArgInt(&library, &script, &params, &result);
  EXPECT_EQ((int)result, 7);

  params.DeleteAll();
  XVARIANT key(_L("ip"));
  XVARIANT ipvalue(_L("203.0.113.10"));
  params.Add(&key);
  params.Add(&ipvalue);
  Call_Scraper_SetResult(&library, &script, &params, &result);
  EXPECT_TRUE((bool)result);

  ASSERT_TRUE(runner.GetResult(_L("ip"), value));
  EXPECT_EQ(value.Compare(_L("203.0.113.10")), 0);

  ASSERT_TRUE(runner.GetArgInt(_L("timeout"), timeout));
  EXPECT_EQ(timeout, 7);
}


TEST(UNITTESTS_SCRIPTLIBSCRAPER_CLASSNAME, RunnerExecutesMockPublicIPScript)
{
  DIOSCRAPERSCRIPT runner;
  XSTRING          ok;
  XSTRING          ip;

  runner.SetArgInt(_L("timeout"), 5);
  ASSERT_TRUE(runner.Run(_L("scrapers/publicip_mock.g")));
  ASSERT_TRUE(runner.GetResult(_L("ok"), ok));
  ASSERT_TRUE(runner.GetResult(_L("ip"), ip));
  EXPECT_EQ(ok.Compare(_L("1")), 0);
  EXPECT_EQ(ip.Compare(_L("203.0.113.10")), 0);
}


#ifdef DIO_SCRAPERWEB_PUBLICIP_ACTIVE
TEST(UNITTESTS_SCRIPTLIBSCRAPER_CLASSNAME, PublicIPFacadeUsesMockScriptAndCache)
{
  DIOSCRAPERWEBPUBLICIP scraper;
  DIOIP                 ip;
  DIOIP                 ipcached;
  XSTRING               text;

  ASSERT_TRUE(scraper.SetScriptPath(_L("scrapers/publicip_mock.g")));
  ASSERT_TRUE(scraper.Get(ip, 5, NULL, true));
  ip.GetXString(text);
  EXPECT_EQ(text.Compare(_L("203.0.113.10")), 0);

  // Second call must hit cache (same ask key) without needing the script again.
  ASSERT_TRUE(scraper.Get(ipcached, 5, NULL, true));
  text.Empty();
  ipcached.GetXString(text);
  EXPECT_EQ(text.Compare(_L("203.0.113.10")), 0);
}
#endif


#ifdef DIO_SCRAPERWEB_GEOLOCATIONIP_ACTIVE
TEST(UNITTESTS_SCRIPTLIBSCRAPER_CLASSNAME, GeolocationFacadeUsesMockScript)
{
  DIOSCRAPERWEBGEOLOCATIONIP scraper;
  DIOGEOLOCATIONIP_RESULT    geo;
  DIOIP                      ip;

  ip.Set(_L("203.0.113.10"));
  ASSERT_TRUE(scraper.SetScriptPath(_L("scrapers/geolocationip_mock.g")));
  ASSERT_TRUE(scraper.Get(ip, geo, 5, NULL, true));
  EXPECT_EQ(XSTRING(geo.GetCountry()).Compare(_L("Testland")), 0);
  EXPECT_EQ(XSTRING(geo.GetCity()).Compare(_L("City")), 0);
  EXPECT_FLOAT_EQ(geo.GetLatitude(), 1.5f);
  EXPECT_FLOAT_EQ(geo.GetLongitude(), 2.5f);
}


UNITTESTS_SCRIPT_LIVE_TEST(UNITTESTS_SCRIPTLIBSCRAPER_CLASSNAME, LiveGeolocationScriptParsesIpApiJson)
{
  DIOSCRAPERSCRIPT runner;
  XSTRING          ok;
  XSTRING          country;
  XSTRING          city;

  runner.SetArg(_L("ip"), _L("8.8.8.8"));
  runner.SetArgInt(_L("timeout"), 15);
  ASSERT_TRUE(runner.Run(_L("scrapers/geolocationip.g")));
  ASSERT_TRUE(runner.GetResult(_L("ok"), ok));
  ASSERT_TRUE(runner.GetResult(_L("country"), country));
  ASSERT_TRUE(runner.GetResult(_L("city"), city));
  EXPECT_EQ(ok.Compare(_L("1")), 0);
  EXPECT_FALSE(country.IsEmpty());
  EXPECT_FALSE(city.IsEmpty());
}


#ifdef SCRIPT_JAVASCRIPT_ACTIVE
UNITTESTS_SCRIPT_LIVE_TEST(UNITTESTS_SCRIPTLIBSCRAPER_CLASSNAME, LivePublicIPAndGeoScriptsInJavascript)
{
  DIOSCRAPERSCRIPT pubrunner;
  DIOSCRAPERSCRIPT georunner;
  XSTRING          ok;
  XSTRING          ip;
  XSTRING          country;

  pubrunner.SetArgInt(_L("timeout"), 15);
  ASSERT_TRUE(pubrunner.Run(_L("scrapers/publicip.js")));
  ASSERT_TRUE(pubrunner.GetResult(_L("ok"), ok));
  ASSERT_TRUE(pubrunner.GetResult(_L("ip"), ip));
  EXPECT_EQ(ok.Compare(_L("1")), 0);
  EXPECT_FALSE(ip.IsEmpty());

  georunner.SetArg(_L("ip"), ip);
  georunner.SetArgInt(_L("timeout"), 15);
  ASSERT_TRUE(georunner.Run(_L("scrapers/geolocationip.js")));
  ok.Empty();
  ASSERT_TRUE(georunner.GetResult(_L("ok"), ok));
  ASSERT_TRUE(georunner.GetResult(_L("country"), country));
  EXPECT_EQ(ok.Compare(_L("1")), 0);
  EXPECT_FALSE(country.IsEmpty());
}
#endif


#ifdef SCRIPT_LUA_ACTIVE
UNITTESTS_SCRIPT_LIVE_TEST(UNITTESTS_SCRIPTLIBSCRAPER_CLASSNAME, LivePublicIPAndGeoScriptsInLua)
{
  DIOSCRAPERSCRIPT pubrunner;
  DIOSCRAPERSCRIPT georunner;
  XSTRING          ok;
  XSTRING          ip;
  XSTRING          country;

  pubrunner.SetArgInt(_L("timeout"), 15);
  ASSERT_TRUE(pubrunner.Run(_L("scrapers/publicip.lua")));
  ASSERT_TRUE(pubrunner.GetResult(_L("ok"), ok));
  ASSERT_TRUE(pubrunner.GetResult(_L("ip"), ip));
  EXPECT_EQ(ok.Compare(_L("1")), 0);
  EXPECT_FALSE(ip.IsEmpty());

  georunner.SetArg(_L("ip"), ip);
  georunner.SetArgInt(_L("timeout"), 15);
  ASSERT_TRUE(georunner.Run(_L("scrapers/geolocationip.lua")));
  ok.Empty();
  ASSERT_TRUE(georunner.GetResult(_L("ok"), ok));
  ASSERT_TRUE(georunner.GetResult(_L("country"), country));
  EXPECT_EQ(ok.Compare(_L("1")), 0);
  EXPECT_FALSE(country.IsEmpty());
}
#endif

#endif


#ifdef DIO_SCRAPERWEB_STATICMAP_ACTIVE
TEST(UNITTESTS_SCRIPTLIBSCRAPER_CLASSNAME, RunnerExecutesMockStaticMapScript)
{
  DIOSCRAPERSCRIPT runner;
  XSTRING          ok;
  XSTRING          path;
  XSTRING          provider;

  runner.SetArg(_L("latitude") , _L("40.416800"));
  runner.SetArg(_L("longitude"), _L("-3.703800"));
  runner.SetArg(_L("outpath")  , _L("scrapers/staticmap_mock_out.bin"));
  runner.SetArgInt(_L("width")  , 64);
  runner.SetArgInt(_L("height") , 48);
  runner.SetArgInt(_L("zoom")   , 10);
  runner.SetArgInt(_L("timeout"), 5);
  ASSERT_TRUE(runner.Run(_L("scrapers/staticmap_mock.g")));
  ASSERT_TRUE(runner.GetResult(_L("ok"), ok));
  ASSERT_TRUE(runner.GetResult(_L("path"), path));
  ASSERT_TRUE(runner.GetResult(_L("provider"), provider));
  EXPECT_EQ(ok.Compare(_L("1")), 0);
  EXPECT_EQ(path.Compare(_L("scrapers/staticmap_mock_out.bin")), 0);
  EXPECT_EQ(provider.Compare(_L("mock")), 0);
}


static bool UnitTests_Script_WriteStubMapFile(XPATH& outpath)
{
  XFILE* file = GEN_XFACTORY.Create_File();
  if(!file) return false;

  if(file->Exist(outpath)) file->Erase(outpath);

  bool ok = false;
  if(file->Create(outpath))
    {
      XBYTE stub[] = { 'P', 'N', 'G', 'M', 'O', 'C', 'K', 0 };
      ok = file->Write(stub, (XDWORD)sizeof(stub));
      file->Close();
    }

  GEN_XFACTORY.Delete_File(file);
  return ok;
}


TEST(UNITTESTS_SCRIPTLIBSCRAPER_CLASSNAME, StaticMapFacadeUsesMockScriptAndCache)
{
  DIOSCRAPERWEBSTATICMAP scraper;
  DIOSTATICMAP_RESULT    map;
  DIOSTATICMAP_RESULT    cached;
  XPATH                  outpath;

  ASSERT_TRUE(GEN_XPATHSMANAGER.GetPathOfSection(XPATHSMANAGERSECTIONTYPE_SCRIPTS, outpath));
  outpath.Slash_Add();
  outpath += _L("scrapers");
  outpath.Slash_Add();
  outpath += _L("staticmap_mock_out.bin");

  ASSERT_TRUE(UnitTests_Script_WriteStubMapFile(outpath));
  ASSERT_TRUE(scraper.SetScriptPath(_L("scrapers/staticmap_mock.g")));
  ASSERT_TRUE(scraper.Get(40.4168f, -3.7038f, outpath, map, 64, 48, 10, NULL, 5, true));
  EXPECT_FALSE(map.IsEmpty());
  EXPECT_EQ(XSTRING(map.GetProvider()).Compare(_L("mock")), 0);
  EXPECT_FALSE(XSTRING(map.GetPath()).IsEmpty());

  ASSERT_TRUE(scraper.Get(40.4168f, -3.7038f, outpath, cached, 64, 48, 10, NULL, 5, true));
  EXPECT_EQ(XSTRING(cached.GetProvider()).Compare(_L("mock")), 0);
  EXPECT_EQ(XSTRING(cached.GetPath()).Compare(map.GetPath()), 0);
}


UNITTESTS_SCRIPT_LIVE_TEST(UNITTESTS_SCRIPTLIBSCRAPER_CLASSNAME, LiveStaticMapScriptDownloadsPng)
{
  DIOSCRAPERSCRIPT runner;
  XSTRING          ok;
  XSTRING          path;
  XSTRING          provider;
  XPATH            outpath;

  ASSERT_TRUE(GEN_XPATHSMANAGER.GetPathOfSection(XPATHSMANAGERSECTIONTYPE_SCRIPTS, outpath));
  outpath.Slash_Add();
  outpath += _L("scrapers");
  outpath.Slash_Add();
  outpath += _L("staticmap_live_out.png");

  // Ensure parent dir exists; wipe any previous download so Exist+size is meaningful.
  {
    XFILE* file = GEN_XFACTORY.Create_File();
    if(file)
      {
        if(file->Exist(outpath.Get())) file->Erase(outpath.Get());
        GEN_XFACTORY.Delete_File(file);
      }
  }

  runner.SetArg(_L("latitude") , _L("40.416800"));
  runner.SetArg(_L("longitude"), _L("-3.703800"));
  runner.SetArg(_L("outpath")  , outpath.Get());
  runner.SetArgInt(_L("width")  , 120);
  runner.SetArgInt(_L("height") , 80);
  runner.SetArgInt(_L("zoom")   , 11);
  runner.SetArgInt(_L("timeout"), 20);
  ASSERT_TRUE(runner.Run(_L("scrapers/staticmap.g")));
  ASSERT_TRUE(runner.GetResult(_L("ok"), ok));
  ASSERT_TRUE(runner.GetResult(_L("path"), path));
  ASSERT_TRUE(runner.GetResult(_L("provider"), provider));
  EXPECT_EQ(ok.Compare(_L("1")), 0);
  EXPECT_FALSE(path.IsEmpty());
  EXPECT_FALSE(provider.IsEmpty());

  XFILE* file = GEN_XFACTORY.Create_File();
  ASSERT_NE(file, (XFILE*)NULL);
  ASSERT_TRUE(file->Exist(path.Get()));
  ASSERT_TRUE(file->Open(path.Get()));
  EXPECT_GT(file->GetSize(), (XDWORD)0);
  file->Close();
  GEN_XFACTORY.Delete_File(file);
}


#ifdef SCRIPT_JAVASCRIPT_ACTIVE
UNITTESTS_SCRIPT_LIVE_TEST(UNITTESTS_SCRIPTLIBSCRAPER_CLASSNAME, LiveStaticMapScriptInJavascript)
{
  DIOSCRAPERSCRIPT runner;
  XSTRING          ok;
  XSTRING          provider;
  XPATH            outpath;

  ASSERT_TRUE(GEN_XPATHSMANAGER.GetPathOfSection(XPATHSMANAGERSECTIONTYPE_SCRIPTS, outpath));
  outpath.Slash_Add();
  outpath += _L("scrapers");
  outpath.Slash_Add();
  outpath += _L("staticmap_live_js.png");

  runner.SetArg(_L("latitude") , _L("40.416800"));
  runner.SetArg(_L("longitude"), _L("-3.703800"));
  runner.SetArg(_L("outpath")  , outpath.Get());
  runner.SetArgInt(_L("width")  , 120);
  runner.SetArgInt(_L("height") , 80);
  runner.SetArgInt(_L("zoom")   , 11);
  runner.SetArgInt(_L("timeout"), 20);
  ASSERT_TRUE(runner.Run(_L("scrapers/staticmap.js")));
  ASSERT_TRUE(runner.GetResult(_L("ok"), ok));
  ASSERT_TRUE(runner.GetResult(_L("provider"), provider));
  EXPECT_EQ(ok.Compare(_L("1")), 0);
  EXPECT_FALSE(provider.IsEmpty());
}
#endif


#ifdef SCRIPT_LUA_ACTIVE
UNITTESTS_SCRIPT_LIVE_TEST(UNITTESTS_SCRIPTLIBSCRAPER_CLASSNAME, LiveStaticMapScriptInLua)
{
  DIOSCRAPERSCRIPT runner;
  XSTRING          ok;
  XSTRING          provider;
  XPATH            outpath;

  ASSERT_TRUE(GEN_XPATHSMANAGER.GetPathOfSection(XPATHSMANAGERSECTIONTYPE_SCRIPTS, outpath));
  outpath.Slash_Add();
  outpath += _L("scrapers");
  outpath.Slash_Add();
  outpath += _L("staticmap_live_lua.png");

  runner.SetArg(_L("latitude") , _L("40.416800"));
  runner.SetArg(_L("longitude"), _L("-3.703800"));
  runner.SetArg(_L("outpath")  , outpath.Get());
  runner.SetArgInt(_L("width")  , 120);
  runner.SetArgInt(_L("height") , 80);
  runner.SetArgInt(_L("zoom")   , 11);
  runner.SetArgInt(_L("timeout"), 20);
  ASSERT_TRUE(runner.Run(_L("scrapers/staticmap.lua")));
  ASSERT_TRUE(runner.GetResult(_L("ok"), ok));
  ASSERT_TRUE(runner.GetResult(_L("provider"), provider));
  EXPECT_EQ(ok.Compare(_L("1")), 0);
  EXPECT_FALSE(provider.IsEmpty());
}
#endif

#endif


#ifdef DIO_SCRAPERWEB_WEATHER_ACTIVE
TEST(UNITTESTS_SCRIPTLIBSCRAPER_CLASSNAME, WeatherFacadeUsesMockScriptAndCache)
{
  DIOSCRAPERWEBWEATHER scraper;
  DIOWEATHER_RESULT    weather;
  DIOWEATHER_RESULT    cached;
  XSTRING              location(_L("Madrid"));

  ASSERT_TRUE(scraper.SetScriptPath(_L("scrapers/weather_mock.g")));
  ASSERT_TRUE(scraper.Get(location, true, weather, 5, NULL, true));
  EXPECT_EQ(XSTRING(weather.GetCondition()).Compare(_L("Clear")), 0);
  EXPECT_FLOAT_EQ(weather.GetTemperature(), 21.5f);
  EXPECT_FLOAT_EQ(weather.GetHumidity(), 55.0f);

  ASSERT_TRUE(scraper.Get(location, true, cached, 5, NULL, true));
  EXPECT_EQ(XSTRING(cached.GetCondition()).Compare(_L("Clear")), 0);
  EXPECT_FLOAT_EQ(cached.GetTemperature(), 21.5f);
}


UNITTESTS_SCRIPT_LIVE_TEST(UNITTESTS_SCRIPTLIBSCRAPER_CLASSNAME, LiveWeatherScriptParsesOpenMeteo)
{
  DIOSCRAPERSCRIPT runner;
  XSTRING          ok;
  XSTRING          condition;
  XSTRING          temperature;
  XSTRING          humidity;

  runner.SetArg(_L("location"), _L("Madrid"));
  runner.SetArgInt(_L("celsius"), 1);
  runner.SetArgInt(_L("timeout"), 15);
  ASSERT_TRUE(runner.Run(_L("scrapers/weather.g")));
  ASSERT_TRUE(runner.GetResult(_L("ok"), ok));
  ASSERT_TRUE(runner.GetResult(_L("condition"), condition));
  ASSERT_TRUE(runner.GetResult(_L("temperature"), temperature));
  ASSERT_TRUE(runner.GetResult(_L("humidity"), humidity));
  EXPECT_EQ(ok.Compare(_L("1")), 0);
  EXPECT_FALSE(condition.IsEmpty());
  EXPECT_FALSE(temperature.IsEmpty());
  EXPECT_FALSE(humidity.IsEmpty());
}


#ifdef SCRIPT_JAVASCRIPT_ACTIVE
UNITTESTS_SCRIPT_LIVE_TEST(UNITTESTS_SCRIPTLIBSCRAPER_CLASSNAME, LiveWeatherScriptInJavascript)
{
  DIOSCRAPERSCRIPT runner;
  XSTRING          ok;
  XSTRING          temperature;

  runner.SetArg(_L("location"), _L("Madrid"));
  runner.SetArgInt(_L("celsius"), 1);
  runner.SetArgInt(_L("timeout"), 15);
  ASSERT_TRUE(runner.Run(_L("scrapers/weather.js")));
  ASSERT_TRUE(runner.GetResult(_L("ok"), ok));
  ASSERT_TRUE(runner.GetResult(_L("temperature"), temperature));
  EXPECT_EQ(ok.Compare(_L("1")), 0);
  EXPECT_FALSE(temperature.IsEmpty());
}
#endif


#ifdef SCRIPT_LUA_ACTIVE
UNITTESTS_SCRIPT_LIVE_TEST(UNITTESTS_SCRIPTLIBSCRAPER_CLASSNAME, LiveWeatherScriptInLua)
{
  DIOSCRAPERSCRIPT runner;
  XSTRING          ok;
  XSTRING          temperature;

  runner.SetArg(_L("location"), _L("Madrid"));
  runner.SetArgInt(_L("celsius"), 1);
  runner.SetArgInt(_L("timeout"), 15);
  ASSERT_TRUE(runner.Run(_L("scrapers/weather.lua")));
  ASSERT_TRUE(runner.GetResult(_L("ok"), ok));
  ASSERT_TRUE(runner.GetResult(_L("temperature"), temperature));
  EXPECT_EQ(ok.Compare(_L("1")), 0);
  EXPECT_FALSE(temperature.IsEmpty());
}
#endif
#endif


#ifdef DIO_SCRAPERWEB_TRANSLATION_ACTIVE
TEST(UNITTESTS_SCRIPTLIBSCRAPER_CLASSNAME, TranslationFacadeUsesMockScriptAndCache)
{
  DIOSCRAPERWEBTRANSLATION scraper;
  DIOTRANSLATION_RESULT    result;
  DIOTRANSLATION_RESULT    cached;
  XSTRING                  text(_L("Hello world"));
  XSTRING                  sl(_L("en"));
  XSTRING                  tl(_L("es"));

  ASSERT_TRUE(scraper.SetScriptPath(_L("scrapers/translation_mock.g")));
  ASSERT_TRUE(scraper.Get(text, sl, tl, result, 5, NULL, true));
  EXPECT_EQ(XSTRING(result.GetTranslation()).Compare(_L("Hola Mundo")), 0);
  EXPECT_EQ(XSTRING(result.GetSourceLanguage()).Compare(_L("en")), 0);

  ASSERT_TRUE(scraper.Get(text, sl, tl, cached, 5, NULL, true));
  EXPECT_EQ(XSTRING(cached.GetTranslation()).Compare(_L("Hola Mundo")), 0);
}


TEST(UNITTESTS_SCRIPTLIBSCRAPER_CLASSNAME, TranslationFacadeDecodesUrlEncodingKeepsPrintfMasks)
{
  DIOSCRAPERWEBTRANSLATION scraper;
  DIOTRANSLATION_RESULT    result;
  XSTRING                  text(_L("Error %2d of %08X at: %s"));
  XSTRING                  sl(_L("en"));
  XSTRING                  tl(_L("es"));

  ASSERT_TRUE(scraper.SetScriptPath(_L("scrapers/translation_mock_urlencoded.g")));
  ASSERT_TRUE(scraper.Get(text, sl, tl, result, 5, NULL, false));
  EXPECT_EQ(XSTRING(result.GetTranslation()).Compare(_L("Error %2d of %08X at: %s")), 0);
}


TEST(UNITTESTS_SCRIPTLIBSCRAPER_CLASSNAME, TranslationFacadeDecodesSpaceAroundPrintfMask)
{
  DIOSCRAPERWEBTRANSLATION scraper;
  DIOTRANSLATION_RESULT    result;
  XSTRING                  text(_L("Hello %d world"));
  XSTRING                  sl(_L("en"));
  XSTRING                  tl(_L("es"));

  ASSERT_TRUE(scraper.SetScriptPath(_L("scrapers/translation_mock_urlencoded_mask.g")));
  ASSERT_TRUE(scraper.Get(text, sl, tl, result, 5, NULL, false));
  // Must not treat "%20%d" as printf "%20%" + leftover "d"
  EXPECT_EQ(XSTRING(result.GetTranslation()).Compare(_L("Hola %d world")), 0);
}


UNITTESTS_SCRIPT_LIVE_TEST(UNITTESTS_SCRIPTLIBSCRAPER_CLASSNAME, LiveTranslationScriptUsesGoogleFree)
{
  DIOSCRAPERSCRIPT runner;
  XSTRING          ok;
  XSTRING          translation;

  runner.SetArg(_L("text"), _L("Hello world"));
  runner.SetArg(_L("sl"), _L("auto"));
  runner.SetArg(_L("tl"), _L("es"));
  runner.SetArgInt(_L("timeout"), 15);
  ASSERT_TRUE(runner.Run(_L("scrapers/translation.g")));
  ASSERT_TRUE(runner.GetResult(_L("ok"), ok));
  ASSERT_TRUE(runner.GetResult(_L("translation"), translation));
  EXPECT_EQ(ok.Compare(_L("1")), 0);
  EXPECT_FALSE(translation.IsEmpty());
}


UNITTESTS_SCRIPT_LIVE_TEST(UNITTESTS_SCRIPTLIBSCRAPER_CLASSNAME, LiveTranslationScriptEncodesReservedCharsInG)
{
  DIOSCRAPERSCRIPT runner;
  XSTRING          ok;
  XSTRING          translation;

  // Must percent-encode %, &, #, +, ?, =, quotes and braces without breaking the URL.
  runner.SetArg(_L("text"), _L("Error 50% & {code}=1? #tag + \"x\""));
  runner.SetArg(_L("sl"), _L("en"));
  runner.SetArg(_L("tl"), _L("es"));
  runner.SetArgInt(_L("timeout"), 15);
  ASSERT_TRUE(runner.Run(_L("scrapers/translation.g")));
  ASSERT_TRUE(runner.GetResult(_L("ok"), ok));
  ASSERT_TRUE(runner.GetResult(_L("translation"), translation));
  EXPECT_EQ(ok.Compare(_L("1")), 0);
  EXPECT_FALSE(translation.IsEmpty());
}


#ifdef SCRIPT_JAVASCRIPT_ACTIVE
UNITTESTS_SCRIPT_LIVE_TEST(UNITTESTS_SCRIPTLIBSCRAPER_CLASSNAME, LiveTranslationScriptInJavascript)
{
  DIOSCRAPERSCRIPT runner;
  XSTRING          ok;
  XSTRING          translation;

  runner.SetArg(_L("text"), _L("Hello world"));
  runner.SetArg(_L("sl"), _L("auto"));
  runner.SetArg(_L("tl"), _L("es"));
  runner.SetArgInt(_L("timeout"), 15);
  ASSERT_TRUE(runner.Run(_L("scrapers/translation.js")));
  ASSERT_TRUE(runner.GetResult(_L("ok"), ok));
  ASSERT_TRUE(runner.GetResult(_L("translation"), translation));
  EXPECT_EQ(ok.Compare(_L("1")), 0);
  EXPECT_FALSE(translation.IsEmpty());
}


UNITTESTS_SCRIPT_LIVE_TEST(UNITTESTS_SCRIPTLIBSCRAPER_CLASSNAME, LiveTranslationScriptEncodesReservedCharsInJavascript)
{
  DIOSCRAPERSCRIPT runner;
  XSTRING          ok;
  XSTRING          translation;

  runner.SetArg(_L("text"), _L("Error 50% & {code}=1? #tag + \"x\""));
  runner.SetArg(_L("sl"), _L("en"));
  runner.SetArg(_L("tl"), _L("es"));
  runner.SetArgInt(_L("timeout"), 15);
  ASSERT_TRUE(runner.Run(_L("scrapers/translation.js")));
  ASSERT_TRUE(runner.GetResult(_L("ok"), ok));
  ASSERT_TRUE(runner.GetResult(_L("translation"), translation));
  EXPECT_EQ(ok.Compare(_L("1")), 0);
  EXPECT_FALSE(translation.IsEmpty());
}
#endif


#ifdef SCRIPT_LUA_ACTIVE
UNITTESTS_SCRIPT_LIVE_TEST(UNITTESTS_SCRIPTLIBSCRAPER_CLASSNAME, LiveTranslationScriptInLua)
{
  DIOSCRAPERSCRIPT runner;
  XSTRING          ok;
  XSTRING          translation;

  runner.SetArg(_L("text"), _L("Hello world"));
  runner.SetArg(_L("sl"), _L("auto"));
  runner.SetArg(_L("tl"), _L("es"));
  runner.SetArgInt(_L("timeout"), 15);
  ASSERT_TRUE(runner.Run(_L("scrapers/translation.lua")));
  ASSERT_TRUE(runner.GetResult(_L("ok"), ok));
  ASSERT_TRUE(runner.GetResult(_L("translation"), translation));
  EXPECT_EQ(ok.Compare(_L("1")), 0);
  EXPECT_FALSE(translation.IsEmpty());
}


UNITTESTS_SCRIPT_LIVE_TEST(UNITTESTS_SCRIPTLIBSCRAPER_CLASSNAME, LiveTranslationScriptEncodesReservedCharsInLua)
{
  DIOSCRAPERSCRIPT runner;
  XSTRING          ok;
  XSTRING          translation;

  runner.SetArg(_L("text"), _L("Error 50% & {code}=1? #tag + \"x\""));
  runner.SetArg(_L("sl"), _L("en"));
  runner.SetArg(_L("tl"), _L("es"));
  runner.SetArgInt(_L("timeout"), 15);
  ASSERT_TRUE(runner.Run(_L("scrapers/translation.lua")));
  ASSERT_TRUE(runner.GetResult(_L("ok"), ok));
  ASSERT_TRUE(runner.GetResult(_L("translation"), translation));
  EXPECT_EQ(ok.Compare(_L("1")), 0);
  EXPECT_FALSE(translation.IsEmpty());
}
#endif
#endif


#ifdef DIO_SCRAPERWEB_MACMANUFACTURER_ACTIVE
TEST(UNITTESTS_SCRIPTLIBSCRAPER_CLASSNAME, MACManufacturerFacadeUsesMockScriptAndCache)
{
  DIOSCRAPERWEBMACMANUFACTURER scraper;
  DIOMACMANUFACTURED_RESULT    result;
  DIOMACMANUFACTURED_RESULT    cached;
  DIOMAC                       mac;
  XSTRING                      macstring(_L("00:1B:63:84:45:E6"));

  mac.Set(macstring);
  ASSERT_TRUE(scraper.SetScriptPath(_L("scrapers/macmanufacturer_mock.g")));
  ASSERT_TRUE(scraper.Get(mac, result, 5, NULL, true));
  EXPECT_EQ(XSTRING(result.GetManufacturer()).Compare(_L("Apple, Inc.")), 0);

  ASSERT_TRUE(scraper.Get(mac, cached, 5, NULL, true));
  EXPECT_EQ(XSTRING(cached.GetManufacturer()).Compare(_L("Apple, Inc.")), 0);
}


UNITTESTS_SCRIPT_LIVE_TEST(UNITTESTS_SCRIPTLIBSCRAPER_CLASSNAME, LiveMACManufacturerScriptParsesVendor)
{
  DIOSCRAPERSCRIPT runner;
  XSTRING          ok;
  XSTRING          manufacturer;

  runner.SetArg(_L("mac"), _L("00:1B:63:84:45:E6"));
  runner.SetArgInt(_L("timeout"), 15);
  ASSERT_TRUE(runner.Run(_L("scrapers/macmanufacturer.g")));
  ASSERT_TRUE(runner.GetResult(_L("ok"), ok));
  ASSERT_TRUE(runner.GetResult(_L("manufacturer"), manufacturer));
  EXPECT_EQ(ok.Compare(_L("1")), 0);
  EXPECT_FALSE(manufacturer.IsEmpty());
}


#ifdef SCRIPT_JAVASCRIPT_ACTIVE
UNITTESTS_SCRIPT_LIVE_TEST(UNITTESTS_SCRIPTLIBSCRAPER_CLASSNAME, LiveMACManufacturerScriptInJavascript)
{
  DIOSCRAPERSCRIPT runner;
  XSTRING          ok;
  XSTRING          manufacturer;

  runner.SetArg(_L("mac"), _L("00:1B:63:84:45:E6"));
  runner.SetArgInt(_L("timeout"), 15);
  ASSERT_TRUE(runner.Run(_L("scrapers/macmanufacturer.js")));
  ASSERT_TRUE(runner.GetResult(_L("ok"), ok));
  ASSERT_TRUE(runner.GetResult(_L("manufacturer"), manufacturer));
  EXPECT_EQ(ok.Compare(_L("1")), 0);
  EXPECT_FALSE(manufacturer.IsEmpty());
}
#endif


#ifdef SCRIPT_LUA_ACTIVE
UNITTESTS_SCRIPT_LIVE_TEST(UNITTESTS_SCRIPTLIBSCRAPER_CLASSNAME, LiveMACManufacturerScriptInLua)
{
  DIOSCRAPERSCRIPT runner;
  XSTRING          ok;
  XSTRING          manufacturer;

  runner.SetArg(_L("mac"), _L("00:1B:63:84:45:E6"));
  runner.SetArgInt(_L("timeout"), 15);
  ASSERT_TRUE(runner.Run(_L("scrapers/macmanufacturer.lua")));
  ASSERT_TRUE(runner.GetResult(_L("ok"), ok));
  ASSERT_TRUE(runner.GetResult(_L("manufacturer"), manufacturer));
  EXPECT_EQ(ok.Compare(_L("1")), 0);
  EXPECT_FALSE(manufacturer.IsEmpty());
}
#endif
#endif


#ifdef DIO_SCRAPERWEB_USERAGENTID_ACTIVE
TEST(UNITTESTS_SCRIPTLIBSCRAPER_CLASSNAME, UserAgentIDFacadeUsesMockScriptAndCache)
{
  DIOSCRAPERWEBUSERAGENTID scraper;
  DIOUSERAGENTID_RESULT    result;
  DIOUSERAGENTID_RESULT    cached;
  XSTRING                  ua(_L("Mozilla/5.0 (Windows NT 10.0; Win64; x64) Chrome/120.0.0.0"));

  ASSERT_TRUE(scraper.SetScriptPath(_L("scrapers/useragentid_mock.g")));
  ASSERT_TRUE(scraper.Get(ua, result, 5, NULL, true));
  EXPECT_EQ(XSTRING(result.GetBrowser()).Compare(_L("Chrome")), 0);
  EXPECT_EQ(XSTRING(result.GetSO()).Compare(_L("Windows 10")), 0);

  ASSERT_TRUE(scraper.Get(ua, cached, 5, NULL, true));
  EXPECT_EQ(XSTRING(cached.GetBrowser()).Compare(_L("Chrome")), 0);
}


UNITTESTS_SCRIPT_LIVE_TEST(UNITTESTS_SCRIPTLIBSCRAPER_CLASSNAME, LiveUserAgentIDScriptParsesBrowser)
{
  DIOSCRAPERSCRIPT runner;
  DIOURL           uaencoded;
  XSTRING          ok;
  XSTRING          browser;

  uaencoded.EncodeUnsafeCharsFromString(_L("Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/120.0.0.0 Safari/537.36"));
  runner.SetArg(_L("ua"), uaencoded.Get());
  runner.SetArgInt(_L("timeout"), 15);
  ASSERT_TRUE(runner.Run(_L("scrapers/useragentid.g")));
  ASSERT_TRUE(runner.GetResult(_L("ok"), ok));
  ASSERT_TRUE(runner.GetResult(_L("browser"), browser));
  EXPECT_EQ(ok.Compare(_L("1")), 0);
  EXPECT_FALSE(browser.IsEmpty());
}


#ifdef SCRIPT_JAVASCRIPT_ACTIVE
UNITTESTS_SCRIPT_LIVE_TEST(UNITTESTS_SCRIPTLIBSCRAPER_CLASSNAME, LiveUserAgentIDScriptInJavascript)
{
  DIOSCRAPERSCRIPT runner;
  DIOURL           uaencoded;
  XSTRING          ok;
  XSTRING          browser;

  uaencoded.EncodeUnsafeCharsFromString(_L("Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/120.0.0.0 Safari/537.36"));
  runner.SetArg(_L("ua"), uaencoded.Get());
  runner.SetArgInt(_L("timeout"), 15);
  ASSERT_TRUE(runner.Run(_L("scrapers/useragentid.js")));
  ASSERT_TRUE(runner.GetResult(_L("ok"), ok));
  ASSERT_TRUE(runner.GetResult(_L("browser"), browser));
  EXPECT_EQ(ok.Compare(_L("1")), 0);
  EXPECT_FALSE(browser.IsEmpty());
}
#endif


#ifdef SCRIPT_LUA_ACTIVE
UNITTESTS_SCRIPT_LIVE_TEST(UNITTESTS_SCRIPTLIBSCRAPER_CLASSNAME, LiveUserAgentIDScriptInLua)
{
  DIOSCRAPERSCRIPT runner;
  DIOURL           uaencoded;
  XSTRING          ok;
  XSTRING          browser;

  uaencoded.EncodeUnsafeCharsFromString(_L("Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/120.0.0.0 Safari/537.36"));
  runner.SetArg(_L("ua"), uaencoded.Get());
  runner.SetArgInt(_L("timeout"), 15);
  ASSERT_TRUE(runner.Run(_L("scrapers/useragentid.lua")));
  ASSERT_TRUE(runner.GetResult(_L("ok"), ok));
  ASSERT_TRUE(runner.GetResult(_L("browser"), browser));
  EXPECT_EQ(ok.Compare(_L("1")), 0);
  EXPECT_FALSE(browser.IsEmpty());
}
#endif
#endif


TEST(UNITTESTS_SCRIPTLIBSCRAPER_CLASSNAME, NotAutoRegisteredOnScript)
{
  SCRIPT script;

  ASSERT_TRUE(script.AddInternalLibraries());
  EXPECT_EQ(script.GetLibraryFunction(_L("Scraper_SetResult")), (SCRIPT_LIB_FUNCTION*)NULL);
}

}
#endif
