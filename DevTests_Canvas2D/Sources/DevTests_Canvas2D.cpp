/**-------------------------------------------------------------------------------------------------------------------
*
* @file       DevTests_Canvas2D.cpp
*
* @class      DEVTESTS_CANVAS2D
* @brief      Developed tests Canvas 2D class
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

#include "DevTests_Canvas2D.h"

#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <math.h>

#include "VersionFrameWork.h"

#include "XPath.h"
#include "XDateTime.h"
#include "XTimer.h"
#include "XFactory.h"
#include "XRand.h"
#include "XDir.h"
#include "XString.h"
#include "XSystem.h"
#include "XLog.h"
#include "XConsole.h"
#include "XFileTXT.h"
#include "XFileCSV.h"
#include "XFileXML.h"
#include "XTranslation.h"
#include "XTranslation_GEN.h"
#include "XScheduler.h"
#include "XScheduler_XEvent.h"
#include "XConsole.h"
#include "XThread.h"
#include "XTrace.h"

#include "HashMD5.h"

#include "DIOFactory.h"
#include "DIOGPIO.h"
#include "DIOMPSSE.h"
#include "DIOSPI_Devices.h"
#include "DIOStreamDeviceIP.h"
#include "DIOStreamIPLocalEnumDevices.h"
#include "DIOStreamTCPIPConfig.h"
#include "DIOStreamTCPIP.h"

#include "DIOWebClient_XEvent.h"
#include "DIOWebClient.h"

#include "DIOCheckTCPIPConnections.h"
#include "DIOCheckInternetConnection.h"

#include "DIOScraperWeb.h"
#include "DIOScraperWebPublicIP.h"
#include "DIOScraperWebGeolocationIP.h"
#include "DIOScraperWebUserAgentID.h"

#include "GRPVectorFile_XEvent.h"
#include "GRPVectorFile.h"

#include "GRP2DCanvas.h"
#include "GRPScreen.h"
#include "GRPViewPort.h"
#include "GRPBitmapFile.h"
#include "GRPXEvent.h"

#include "INPManager.h"

#include "APPFlowLog.h"
#include "APPFlowExtended.h"

#ifdef SCRIPT_LIB_SCREEN_ACTIVE  
#include "Script_Lib_Screen.h"
#endif
#include "Script_Language_G.h"
#include "Script_Language_Lua.h"
#include "Script_Language_Javascript.h"


#include "DevTests_Canvas2D_CFG.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/

APPLICATIONCREATEINSTANCE(DEVTESTS_CANVAS2D, devtests_canvas2d)

GRP2DCOLOR_RGBA8  colorblack(0, 0, 0);
GRP2DCOLOR_RGBA8  colorwhite(255, 255, 255);
GRP2DCOLOR_RGBA8  colorred(255, 0, 0);
GRP2DCOLOR_RGBA8  colorgreen(0, 255, 0);
GRP2DCOLOR_RGBA8  colorblue(0, 0, 255);
GRP2DCOLOR_RGBA8  colorgray(10, 10, 10, 150);


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DEVTESTS_CANVAS2D::DEVTESTS_CANVAS2D()
* @brief      Constructor of class.
* @ingroup    TESTS
*
* @return     Does not return anything.
*
* --------------------------------------------------------------------------------------------------------------------*/
DEVTESTS_CANVAS2D::DEVTESTS_CANVAS2D() :  XFSMACHINE(0)
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DEVTESTS_CANVAS2D::~DEVTESTS_CANVAS2D()
* @brief      Destructor of class.
* @ingroup    TESTS
*
* @return     Does not return anything.
*
* --------------------------------------------------------------------------------------------------------------------*/
DEVTESTS_CANVAS2D::~DEVTESTS_CANVAS2D()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DEVTESTS_CANVAS2D::IniFSMachine()
* @brief      Initializes the finite state machine.
* @ingroup    TESTS
*
* @return     bool : true if it is successful.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DEVTESTS_CANVAS2D::IniFSMachine()
{
  if(!AddState( DEVTESTS_CANVAS2D_XFSMSTATE_NONE            ,
                DEVTESTS_CANVAS2D_XFSMEVENT_INI             , DEVTESTS_CANVAS2D_XFSMSTATE_INI           ,
                DEVTESTS_CANVAS2D_XFSMEVENT_END             , DEVTESTS_CANVAS2D_XFSMSTATE_END           ,
                XFSMACHINESTATE_EVENTDEFEND)) return false;


  if(!AddState( DEVTESTS_CANVAS2D_XFSMSTATE_INI             ,
                DEVTESTS_CANVAS2D_XFSMEVENT_UPDATE          , DEVTESTS_CANVAS2D_XFSMSTATE_UPDATE        ,                
                DEVTESTS_CANVAS2D_XFSMEVENT_END             , DEVTESTS_CANVAS2D_XFSMSTATE_END           ,
                XFSMACHINESTATE_EVENTDEFEND)) return false;


  if(!AddState( DEVTESTS_CANVAS2D_XFSMSTATE_UPDATE          ,               
                DEVTESTS_CANVAS2D_XFSMEVENT_END             , DEVTESTS_CANVAS2D_XFSMSTATE_END           ,                 
                XFSMACHINESTATE_EVENTDEFEND)) return false;


  if(!AddState( DEVTESTS_CANVAS2D_XFSMSTATE_END             ,
                DEVTESTS_CANVAS2D_XFSMEVENT_NONE            , DEVTESTS_CANVAS2D_XFSMSTATE_NONE          ,
                XFSMACHINESTATE_EVENTDEFEND)) return false;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DEVTESTS_CANVAS2D::AppProc_Ini()
* @brief      Initializes the application process.
* @ingroup    TESTS
*
* @return     bool : true if it is successful.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DEVTESTS_CANVAS2D::AppProc_Ini()
{
  XSTRING   string;
  XSTRING   stringresult;

  //-------------------------------------------------------------------------------------------------
  
  GEN_SET_VERSION(APPLICATION_NAMEAPP, APPLICATION_NAMEFILE, APPLICATION_VERSION, APPLICATION_SUBVERSION, APPLICATION_SUBVERSIONERR, APPLICATION_OWNER, APPLICATION_YEAROFCREATION)

  Application_GetName()->Set(APPLICATION_NAMEAPP);

  #ifdef APPFLOW_GRAPHICS_ACTIVE
  SetInitOptions(APPFLOWGRAPHICS_INIOPTION_CREATEMAINSCREEN | APPFLOWGRAPHICS_INIOPTION_SHOWMAINSCREEN | APPFLOWGRAPHICS_INIOPTION_INPUT);
  #endif

  //-------------------------------------------------------------------------------------------------

  XTRACE_SETAPPLICATIONNAME((*Application_GetName()));
  XTRACE_SETAPPLICATIONVERSION(APPLICATION_VERSION, APPLICATION_SUBVERSION, APPLICATION_SUBVERSIONERR);
  XTRACE_SETAPPLICATIONID(string);

  //-------------------------------------------------------------------------------------------------

  GEN_XPATHSMANAGER.AdjustRootPathDefault(APPLICATION_DIRECTORYMAIN);

  GEN_XPATHSMANAGER.AddPathSection(XPATHSMANAGERSECTIONTYPE_GRAPHICS, APPFLOW_DEFAULT_DIRECTORY_GRAPHICS);
  GEN_XPATHSMANAGER.AddPathSection(XPATHSMANAGERSECTIONTYPE_FONTS, APPFLOW_DEFAULT_DIRECTORY_FONTS);
  GEN_XPATHSMANAGER.AddPathSection(XPATHSMANAGERSECTIONTYPE_UI_LAYOUTS, APPFLOW_DEFAULT_DIRECTORY_UI_LAYOUTS);
  GEN_XPATHSMANAGER.AddPathSection(XPATHSMANAGERSECTIONTYPE_SCRIPTS , APPFLOW_DEFAULT_DIRECTORY_SCRIPTS);
  
  GEN_XPATHSMANAGER.CreateAllPathSectionOnDisk();


  //-------------------------------------------------------------------------------------------------

  IniFSMachine();

  //--------------------------------------------------------------------------------------

  //Test_DIOWifiManagerMode(this);

  XTRACE_SETAPPLICATIONNAME((*Application_GetName()));
  XTRACE_SETAPPLICATIONVERSION(APPLICATION_VERSION, APPLICATION_SUBVERSION, APPLICATION_SUBVERSIONERR);
  XTRACE_SETAPPLICATIONID(string);
  //XTRACE_SETLOCALIPFILTER(172);

  
  //--------------------------------------------------------------------------------------

  
  // GEN_XPATHSMANAGER.GetPathOfSection(XPATHSMANAGERSECTIONTYPE_ROOT, xpathsection);
  // xpath.Create(3 , xpathsection.Get(), DEVTESTSCONSOLE_LNG_NAMEFILE, XTRANSLATION_NAMEFILEEXT);

  // if(!GEN_XTRANSLATION.Ini(xpath))
  //  {
  //    return false;
  //  }


  GEN_XTRANSLATION.SetActual(XLANGUAGE_ISO_639_3_CODE_SPA); 

  //--------------------------------------------------------------------------------------------------

  APPFLOW_CFG_SETAUTOMATICTRACETARGETS

  //--------------------------------------------------------------------------------------------------
  
  #ifdef APPFLOW_CFG_DNSRESOLVER_ACTIVE

  APPFLOW_CFG.SetAutomaticDNSResolver();

  #endif

  //--------------------------------------------------------------------------------------------------

  XTRACE_CLEARSCREEN;
  XTRACE_CLEARMSGSSTATUS;
  
  //--------------------------------------------------------------------------------------------------

  
  // GEN_XPATHSMANAGER.GetPathOfSection(XPATHSMANAGERSECTIONTYPE_ROOT, xpathsection);
  // xpath.Create(3 , xpathsection.Get(), MINIWEBSERVER_LNG_NAMEFILE, XTRANSLATION_NAMEFILEEXT);

  // if(!GEN_XTRANSLATION.Ini(xpath))
  //  {
  //    return false;
  //  }
  

  GEN_XTRANSLATION.SetActual(XLANGUAGE_ISO_639_3_CODE_ENG);

  //--------------------------------------------------------------------------------------------------
  
  APPFLOW_EXTENDED.APPStart(&APPFLOW_CFG, this);
  
  //--------------------------------------------------------------------------------------

  SetEvent(DEVTESTS_CANVAS2D_XFSMEVENT_INI);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DEVTESTS_CANVAS2D::AppProc_FirstUpdate()
* @brief      Executes the first application update.
* @ingroup    TESTS
*
* @return     bool : true if it is successful.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DEVTESTS_CANVAS2D::AppProc_FirstUpdate()
{

  //--------------------------------------------------------------------------------------------------

  xtimerupdateconsole = GEN_XFACTORY.CreateTimer();
  if(!xtimerupdateconsole) return false;

  xmutexshowallstatus = GEN_XFACTORY.Create_Mutex();
  if(!xmutexshowallstatus) return false;

  //--------------------------------------------------------------------------------------

  INPDEVICE* inpdevice;

  inpdevice = GEN_INPMANAGER.GetDevice(INPDEVICE_TYPE_KEYBOARD);
  if(inpdevice)
    {
      button[DEVTESTS_CANVAS2D_BUTTON_UP]      = inpdevice->GetButton(INPBUTTON_ID_UP);
      button[DEVTESTS_CANVAS2D_BUTTON_DOWN]    = inpdevice->GetButton(INPBUTTON_ID_DOWN);
      button[DEVTESTS_CANVAS2D_BUTTON_LEFT]    = inpdevice->GetButton(INPBUTTON_ID_LEFT);
      button[DEVTESTS_CANVAS2D_BUTTON_RIGHT]   = inpdevice->GetButton(INPBUTTON_ID_RIGHT);
      button[DEVTESTS_CANVAS2D_BUTTON_SPACE]   = inpdevice->GetButton(INPBUTTON_ID_SPACE);
      button[DEVTESTS_CANVAS2D_BUTTON_ESC]     = inpdevice->GetButton(INPBUTTON_ID_ESCAPE);
      button[DEVTESTS_CANVAS2D_BUTTON_MOUSE]   = inpdevice->GetButton(INPBUTTON_ID_MOUSE_RIGHT);
    }

  inpdevice = GEN_INPMANAGER.GetDevice(INPDEVICE_TYPE_MOUSE);
  if(inpdevice)
    {
      button[DEVTESTS_CANVAS2D_BUTTON_MOUSE] = inpdevice->GetButton(INPBUTTON_ID_MOUSE_LEFT);
      cursor = inpdevice->GetCursor(0);
    }

  inpdevice = GEN_INPMANAGER.GetDevice(INPDEVICE_TYPE_TOUCHSCREEN);
  if(inpdevice)
    {     
      button[DEVTESTS_CANVAS2D_BUTTON_TOUCHSCREEN] = inpdevice->GetButton(INPBUTTON_ID_TOUCHSCREEN);     
      cursor = inpdevice->GetCursor(0);
    }  

  //--------------------------------------------------------------------------------

  GRPVIEWPORT*  viewport = NULL;
  GRP2DCANVAS*  canvas   = NULL;

  viewport = GetMainScreen()->GetViewport(0);
  if(viewport) canvas =   viewport->GetCanvas();

  if(canvas)
    {
      canvas->Clear(&colorblack);  

      // if(backgroundbmp) canvas->PutBitmapNoAlpha(0, 0, backgroundbmp);

      canvas->RasterFont_Select(_L("verdana18"));
    }

  //--------------------------------------------------------------------------------

  Do_Tests();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DEVTESTS_CANVAS2D::AppProc_Update()
* @brief      Executes the application update cycle.
* @ingroup    TESTS
*
* @return     bool : true if it is successful.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DEVTESTS_CANVAS2D::AppProc_Update()
{
  if(GetEvent()==DEVTESTS_CANVAS2D_XFSMEVENT_NONE) // Not GEN_NEW event
    {
      switch(GetCurrentState())
        {
          case DEVTESTS_CANVAS2D_XFSMSTATE_NONE         : break;

          case DEVTESTS_CANVAS2D_XFSMSTATE_INI          : break;

          case DEVTESTS_CANVAS2D_XFSMSTATE_UPDATE       : if(GetExitType() == APPFLOWBASE_EXITTYPE_UNKNOWN)
                                                            {
                                                              if(xtimerupdateconsole)
                                                                {
                                                                  if(xtimerupdateconsole->GetMeasureSeconds() >= 1)
                                                                    {
                                                                      Show_AllStatus();
                                                                      xtimerupdateconsole->Reset();
                                                                    }

                                                                  if(console->KBHit())
                                                                    {
                                                                      int key = console->GetChar();
                                                                      KeyValidSecuences(key);
                                                                    }
                                                                }
                                                             
                                                              UpdateInput();

                                                              DrawFrame();

                                                              GetMainScreen()->UpdateViewports();
                                                            }
                                                            break;

          case DEVTESTS_CANVAS2D_XFSMSTATE_END            : break;

        }
    }
   else //  New event
    {
      if(GetEvent()<DEVTESTS_CANVAS2D_LASTEVENT)
        {
          CheckTransition();

          switch(GetCurrentState())
            {
              case DEVTESTS_CANVAS2D_XFSMSTATE_NONE       : break;

              case DEVTESTS_CANVAS2D_XFSMSTATE_INI        : SetEvent(DEVTESTS_CANVAS2D_XFSMEVENT_UPDATE);                                                       
                                                            break;

              case DEVTESTS_CANVAS2D_XFSMSTATE_UPDATE     : break;

              case DEVTESTS_CANVAS2D_XFSMSTATE_END        : break;
            }
        }
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DEVTESTS_CANVAS2D::AppProc_End()
* @brief      Ends the application process.
* @ingroup    TESTS
*
* @return     bool : true if it is successful.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DEVTESTS_CANVAS2D::AppProc_End()
{
  XSTRING string;
  XSTRING stringresult;

  //--------------------------------------------------------------------------------------

  SetCurrentState(DEVTESTS_CANVAS2D_XFSMSTATE_END);

  //--------------------------------------------------------------------------------------

  End_SSD1331();
  End_SSD1306();
  End_ST7789();
  End_ST7789V();
  End_SSD1681();

  if(backgroundbmp)
    {
      GEN_DELETE backgroundbmp;
      backgroundbmp = NULL;
    }

  //--------------------------------------------------------------------------------------

  if(xmutexshowallstatus)
    {
      GEN_XFACTORY.Delete_Mutex(xmutexshowallstatus);
      xmutexshowallstatus = NULL;
    }

  if(xtimerupdateconsole)
    {
      GEN_XFACTORY.DeleteTimer(xtimerupdateconsole);
      xtimerupdateconsole = NULL;
    }

  //--------------------------------------------------------------------------------------

  APPFLOW_EXTENDED.APPEnd();
  APPFLOW_EXTENDED.DelInstance();  
  APPFLOW_CFG.DelInstance();

  //--------------------------------------------------------------------------------------

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DEVTESTS_CANVAS2D::KeyValidSecuences(int key)
* @brief      Processes valid key sequences.
* @ingroup    EXAMPLES
*
* @param[in]  key : Key code to process.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool DEVTESTS_CANVAS2D::KeyValidSecuences(int key)
{
  XCHAR character = (XCHAR)key;

  if((character<32) || (character>127)) character = _C('?');
  APPFLOW_LOG_ENTRY(XLOGLEVEL_WARNING, APPFLOW_CFG_LOG_SECTIONID_STATUSAPP, false, _L("Key pressed: 0x%02X [%c]"), key, character);

  console->Printf(_L("\r \r"));

  switch(key)
    {
      case 0x1B : // ESC Exit application
                  SetExitType(APPFLOWBASE_EXITTYPE_BY_USER);
                  break;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DEVTESTS_CANVAS2D::UpdateInput()
* @brief      Updates the input state.
* @ingroup    TESTS
*
* @return     bool : true if it is successful.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DEVTESTS_CANVAS2D::UpdateInput()
{
  if(cursor)
    {     
      if(cursor->GetMotion()->IsReadyToTest())
        {
          INPCURSORMOTION_DIR motiondir = cursor->GetMotion()->GetDirectionByAngle(true);
          if(motiondir != INPCURSORMOTION_DIR_UNKNOWN)
            {
              switch(motiondir)
                {
                  case INPCURSORMOTION_DIR_DOWN       :
                  case INPCURSORMOTION_DIR_RIGHTUP    : makeaction = _L("WALK NORTH");
                                                        break;

                  case INPCURSORMOTION_DIR_RIGHT      :
                  case INPCURSORMOTION_DIR_LEFTUP     : makeaction = _L("WALK WEST" );
                                                        break;

                  case INPCURSORMOTION_DIR_LEFT       :
                  case INPCURSORMOTION_DIR_RIGHTDOWN  : makeaction = _L("WALK EAST" );
                                                        break;

                  case INPCURSORMOTION_DIR_UP         :
                  case INPCURSORMOTION_DIR_LEFTDOWN   : makeaction = _L("WALK SOUTH");
                                                        break;

                                          default     : break;
                }

              cursor->GetMotion()->Reset();
            }
        }
    }


  for(int c=0;c<DEVTESTS_CANVAS2D_BUTTON_MAX;c++)
    {
      if(button[c])
        {
          if(button[c]->IsPressedWithRelease())
            {
              switch(c)
                {
                  case DEVTESTS_CANVAS2D_BUTTON_ESC      : { int x = 0;
                                                             int y = 0;

                                                             GetMainScreen()->Get_Position(x, y);

                                                             APPFLOW_CFG.Screen_SetPosX(x);
                                                             APPFLOW_CFG.Screen_SetPosY(y);

                                                             APPFLOW_CFG.Save();

                                                             SetExitType(APPFLOWBASE_EXITTYPE_BY_USER);
                                                           }
                                                           break; 

                    case DEVTESTS_CANVAS2D_BUTTON_SPACE  : Do_Tests();
                                                           break;
                }
            }

          if(button[c]->IsPressed())
            {
              switch(c)
                {
                  case DEVTESTS_CANVAS2D_BUTTON_UP     : makeaction = _L("WALK NORTH");   break;
                  case DEVTESTS_CANVAS2D_BUTTON_DOWN   : makeaction = _L("WALK SOUTH");   break;
                  case DEVTESTS_CANVAS2D_BUTTON_LEFT   : makeaction = _L("WALK WEST" );   break;
                  case DEVTESTS_CANVAS2D_BUTTON_RIGHT  : makeaction = _L("WALK EAST" );   break;               
                }
            }

        }
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DEVTESTS_CANVAS2D::Ini_Graphics(GRPSCREEN* screen)
* @brief      Initializes the graphics subsystem.
* @ingroup    TESTS
*
* @param[in]  screen : screen where the graphics resources are initialized.
*
* @return     bool : true if it is successful.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DEVTESTS_CANVAS2D::Ini_Graphics(GRPSCREEN* screen)
{
  //--------------------------------------------------------------------------------------

  XPATH           xpath;
  GRPBITMAPFILE*  bitmapfile;

  bitmapfile = GEN_NEW GRPBITMAPFILE();
  if(!bitmapfile) return false;

  if(!backgroundbmp)
    {
      /*
      GEN_XPATHSMANAGER.GetPathOfSection(XPATHSMANAGERSECTIONTYPE_GRAPHICS, xpath);
      xpath.Slash_Add();
      xpath.Add(_L("background.png"));

      backgroundbmp = bitmapfile->Load(xpath, GetMainScreen()->GetMode());
      if(!backgroundbmp) return false;
      */
   

      /*
      int x = 0;
      int y = 0;

      XPATH xpathbitmapref;  
        
      GEN_XPATHSMANAGER.GetPathOfSection(XPATHSMANAGERSECTIONTYPE_GRAPHICS, xpathbitmapref);
      xpathbitmapref.Slash_Add();
      xpathbitmapref.Add(_L("ref.png"));

      GRPBITMAPFILE* bitmapfileref = GEN_NEW GRPBITMAPFILE(xpathbitmapref);
      if(bitmapfileref)
        {                                         
          GRPBITMAP* bitmapref = bitmapfileref->Load();         
          if(bitmapref)
            {                                      
              if(backgroundbmp->FindSubBitmap(bitmapref, x, y))
                {

                }
            }
        } 
      */

      /*
      GRPRECTINT  rect;
                  
      rect.x1 = 75;
      rect.x2 = rect.x1 + 100;

      rect.y1 = 310;
      rect.y2 = rect.y1 + 100;    

      GRPBITMAP* bitmapref = backgroundbmp->GetSubBitmap(rect);        
      if(bitmapref)
        { 
          if(backgroundbmp->FindSubBitmap(bitmapref, x, y))
            {

            }
        }         
      */
    }
  
  
  GEN_DELETE bitmapfile;
  

  screen->SetPosition(APPFLOW_CFG.Screen_GetPosX(), APPFLOW_CFG.Screen_GetPosY());
  screen->SetWidth(APPFLOW_CFG.Screen_GetWidth());
  screen->SetHeight(APPFLOW_CFG.Screen_GetHeight());

  GetMainScreen()->CreateViewport(GRPVIEWPORT_ID_MAIN, 0.0f, 0.0f, (float)screen->GetWidth(), (float)screen->GetHeight(), 0, 0, (APPFLOW_CFG.Screen_GetMaxWidth()), (APPFLOW_CFG.Screen_GetMaxHeight()));

  XTRACE_PRINTCOLOR(XTRACE_COLOR_BLUE, _L("[Main Screen] Width %d, height %d"), screen->GetWidth(), screen->GetHeight());

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DEVTESTS_CANVAS2D::DrawFrame()
* @brief      Draws the current frame.
* @ingroup    TESTS
*
* @return     bool : true if it is successful.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DEVTESTS_CANVAS2D::DrawFrame()
{
  GRPVIEWPORT*      viewport = NULL;
  GRP2DCANVAS*        canvas   = NULL;
  GRPRECTINT*       rect     = NULL;

  viewport = GetMainScreen()->GetViewport(0);
  if(viewport) canvas =   viewport->GetCanvas();
  if(!canvas) return false;

  int width  = GetMainScreen()->GetWidth();
  int height = GetMainScreen()->GetHeight();

  //canvas->ReleaseDrawFramerate();  

  int poscanvas_x = (int)viewport->GetCanvasPositionX();
  int poscanvas_y = (int)viewport->GetCanvasPositionX();

  if(makeaction.Compare(_L("WALK NORTH"), true))   { poscanvas_y++;  }
  if(makeaction.Compare(_L("WALK WEST" ), true))   { poscanvas_x++;  }
  if(makeaction.Compare(_L("WALK EAST" ), true))   { poscanvas_x--;  }
  if(makeaction.Compare(_L("WALK SOUTH"), true))   { poscanvas_y--;  }
  
  viewport->SetCanvasPosition((float)poscanvas_x, (float)poscanvas_y);

  //canvas->Clear(&colorwhite);  

  canvas->RebuildAllAreas();
  canvas->DeleteAllRebuildAreas();

  //canvas->DrawFramerate(GetMainScreen(), 2, 20);

  if(ssd1331active || ssd1331failed)           Draw_SSD1331();
   else if(ssd1306active || ssd1306failed)     Draw_SSD1306();
   else if(st7789active || st7789failed)       Draw_ST7789();
   else if(st7789vactive || st7789vfailed)     Draw_ST7789V();
   else if(ssd1681active || ssd1681failed)     Draw_SSD1681();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DEVTESTS_CANVAS2D::Do_Tests()
* @brief      Runs the configured tests.
* @ingroup    TESTS
*
* @return     bool : true if it is successful.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DEVTESTS_CANVAS2D::Do_Tests()
{
  DEVTESTS_CANVAS2D_LIST_FUNCTION listfunctions[] =  {   { false  , Test_ScriptLibInputSimulated     , _L("Test Script Lib Input Simulated")                    },
                                                         { false  , Test_LoadVectorFileDXF           , _L("Test Load Vector File DXF")                          },
                                                         { false  , Test_SPI_OLEDDisplaySSD1331      , _L("Test SPI OLED Display SSD1331")                      },
                                                         { false  , Test_SPI_OLEDDisplaySSD1306      , _L("Test SPI OLED Display SSD1306")                      },
                                                         { false  , Test_SPI_TFTDisplayST7789        , _L("Test SPI TFT Display ST7789")                        },
                                                         { true   , Test_SPI_TFTDisplayST7789V       , _L("Test SPI TFT Display ST7789V 2inch")                 },
                                                         { false  , Test_SPI_EPAPERDisplaySSD1681    , _L("Test SPI e-Paper Display SSD1681 1.54inch")          }
                                                     };

  for(int c=0; c<(sizeof(listfunctions)/sizeof(DEVTESTS_CANVAS2D_LIST_FUNCTION)); c++)
    {
       if(listfunctions[c].active)
         {
           bool status = listfunctions[c].function(this);           
         }
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DEVTESTS_CANVAS2D::Test_ScriptLibInputSimulated(DEVTESTS_CANVAS2D* tests)
* @brief      Runs the script lib input simulated test.
* @ingroup    TESTS
*
* @param[in]  tests : test application instance used by the test.
*
* @return     bool : true if it is successful.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DEVTESTS_CANVAS2D::Test_ScriptLibInputSimulated(DEVTESTS_CANVAS2D* tests)
{
  SCRIPT::LoadScriptAndRun(APPFLOW_CFG.Scripts_GetAll(), DEVTESTS_CANVAS2D::AdjustLibraries);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DEVTESTS_CANVAS2D::Test_LoadVectorFileDXF(DEVTESTS_CANVAS2D* tests)
* @brief      Runs the load vector file dxf test.
* @ingroup    TESTS
*
* @param[in]  tests : test application instance used by the test.
*
* @return     bool : true if it is successful.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DEVTESTS_CANVAS2D::Test_LoadVectorFileDXF(DEVTESTS_CANVAS2D* tests)
{
  XPATH                 pathfile;
  GRPVECTORFILERESULT   result  = GRPVECTORFILERESULT_ERRORUNKNOWN;

  GEN_XPATHSMANAGER.GetPathOfSection(XPATHSMANAGERSECTIONTYPE_GRAPHICS, pathfile);  
  pathfile.Slash_Add();
  pathfile.Add(_L("diamond.dxf"));    

  GRPVECTORFILE* vectorfile = GRPVECTORFILE::CreateInstance(pathfile);
  if(vectorfile)
    {  
      tests->SubscribeEvent(GRPVECTORFILE_XEVENTTYPE_PARTUNKNOWN, vectorfile);   

      XTRACE_PRINTCOLOR(XTRACE_COLOR_BLUE, _L("[Vector File Load] File [%s] "), pathfile.Get()); 
                
      result = vectorfile->Load(); 
      if(result != GRPVECTORFILERESULT_OK)
        {
          XTRACE_PRINTCOLOR(XTRACE_COLOR_RED, _L("[Vector File Load] Error %d "), result);
        }

      GEN_DELETE vectorfile;
    }

  return true;
}


class DEVTESTS_CANVAS2D_MPSSEGPIO : public DIOGPIO
{
  public:

    bool                    SetMode                       (DIOGPIO_ENTRY* entry, XWORD mode);
    bool                    GetValue                      (DIOGPIO_ENTRY* entry);
    bool                    SetValue                      (DIOGPIO_ENTRY* entry, bool value);
};


bool DEVTESTS_CANVAS2D_MPSSEGPIO::SetMode(DIOGPIO_ENTRY* entry, XWORD mode)
{
  if(!entry) return false;

  entry->SetMode(mode);

  if(!GEN_DIOMPSSE_SHARED) GEN_DIOMPSSE_SHARED = GEN_NEW DIOMPSSE();
  if(!GEN_DIOMPSSE_SHARED) return false;

  if(mode & DIOGPIO_MODE_INPUT) return GEN_DIOMPSSE_SHARED->SetADBUSGPIODirection((XBYTE)entry->GetPin(), false);

  return GEN_DIOMPSSE_SHARED->SetADBUSGPIODirection((XBYTE)entry->GetPin(), true);
}


bool DEVTESTS_CANVAS2D_MPSSEGPIO::GetValue(DIOGPIO_ENTRY* entry)
{
  if(!entry) return false;
  if(!GEN_DIOMPSSE_SHARED) return false;

  return GEN_DIOMPSSE_SHARED->GetADBUSGPIO((XBYTE)entry->GetPin());
}


bool DEVTESTS_CANVAS2D_MPSSEGPIO::SetValue(DIOGPIO_ENTRY* entry, bool value)
{
  if(!entry) return false;

  if(!GEN_DIOMPSSE_SHARED) GEN_DIOMPSSE_SHARED = GEN_NEW DIOMPSSE();
  if(!GEN_DIOMPSSE_SHARED) return false;

  return GEN_DIOMPSSE_SHARED->SetADBUSGPIO((XBYTE)entry->GetPin(), value);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DEVTESTS_CANVAS2D::Ini_SSD1331()
* @brief      Initializes the SSD1331 display on the MPSSE cable.
* @ingroup    TESTS
*
* @return     bool : true if it is successful.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DEVTESTS_CANVAS2D::Ini_SSD1331()
{
#if defined(DIO_STREAMMPSSESPI_ACTIVE) && defined(DIO_STREAMSPI_OLEDDISPLAY_SSD1331_ACTIVE)

  if(ssd1331active) return true;

  if(DIOGPIO::GetIsInstanced()) previousgpio = &GEN_DIOGPIO;

  mpssegpio = GEN_NEW DEVTESTS_CANVAS2D_MPSSEGPIO();
  if(!mpssegpio) return false;

  DIOGPIO::SetInstance(mpssegpio);

  mpssegpio->GPIOEntry_CreateByPin(DEVTESTS_CANVAS2D_GPIOENTRYID_SSD1331_DC, 4);
  mpssegpio->GPIOEntry_CreateByPin(DEVTESTS_CANVAS2D_GPIOENTRYID_SSD1331_RESET, 5);

  ssd1331 = GEN_NEW DIOSPIOLEDDISPLAYSSD1331();
  if(!ssd1331) return false;

  ssd1331->SetGPIOEntryID(DIODISPLAYDEVICE_INDEX_GPIOENTRYID_DC, DEVTESTS_CANVAS2D_GPIOENTRYID_SSD1331_DC);
  ssd1331->SetGPIOEntryID(DIODISPLAYDEVICE_INDEX_GPIOENTRYID_RESET, DEVTESTS_CANVAS2D_GPIOENTRYID_SSD1331_RESET);

      if(!ssd1331->Ini((XCHAR*)_L("C232HM-EDHSL-0"), 10))
    {
      XTRACE_PRINTCOLOR(XTRACE_COLOR_RED, _L("[SSD1331] Ini failed."));
      APPFLOW_LOG_ENTRY(XLOGLEVEL_ERROR, APPFLOW_CFG_LOG_SECTIONID_STATUSAPP, false, _L("[SSD1331] Ini failed."));
      ssd1331failed = true;
      return false;
    }

  ssd1331buffer = GEN_NEW XBYTE[ssd1331->GetSizeBuffer()];
  if(!ssd1331buffer)
    {
      ssd1331failed = true;
      return false;
    }

  ssd1331active = true;
  ssd1331failed = false;
  ssd1331frame  = 0;

  XTRACE_PRINTCOLOR(XTRACE_COLOR_BLUE, _L("[SSD1331] Ini OK. %d x %d."), ssd1331->GetWidth(), ssd1331->GetHeight());

  return true;
#else
  ssd1331failed = true;
  XTRACE_PRINTCOLOR(XTRACE_COLOR_RED, _L("[SSD1331] SPI MPSSE or SSD1331 is not active."));
  return false;
#endif
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DEVTESTS_CANVAS2D::End_SSD1331()
* @brief      Ends the SSD1331 display test.
* @ingroup    TESTS
*
* @return     bool : true if it is successful.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DEVTESTS_CANVAS2D::End_SSD1331()
{
  if(ssd1331)
    {
      if(ssd1331active) ssd1331->Clear(DIOSPIOLEDDISPLAYSSD1331_COLOR_BLACK);
      ssd1331->End();
      GEN_DELETE ssd1331;
    }

  if(ssd1331buffer) GEN_DELETE_ARRAY ssd1331buffer;

  if(previousgpio) DIOGPIO::SetInstance(previousgpio);

  if(mpssegpio) GEN_DELETE mpssegpio;

  DIOMPSSE::DestroySharedIfIdle();

  previousgpio  = NULL;
  mpssegpio     = NULL;
  ssd1331buffer = NULL;
  ssd1331active = false;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DEVTESTS_CANVAS2D::Draw_SSD1331()
* @brief      Draws the SSD1331 test frame on the window and on the display.
* @ingroup    TESTS
*
* @return     bool : true if it is successful.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DEVTESTS_CANVAS2D::Draw_SSD1331()
{
  GRPVIEWPORT*      viewport = NULL;
  GRP2DCANVAS*      canvas   = NULL;
  int               scale    = 6;
  int               originx  = 40;
  int               originy  = 80;
  int               width    = 96;
  int               height   = 64;
  int               box      = 0;

  viewport = GetMainScreen()->GetViewport(0);
  if(viewport) canvas = viewport->GetCanvas();
  if(!canvas) return false;

  canvas->Clear(&colorblack);
  canvas->RasterFont_SetColor(&colorwhite);
  canvas->RasterFont_Printf(40, 30, (XCHAR*)_L("SSD1331  C232HM-EDHSL-0"));

  if(ssd1331failed || !ssd1331active || !ssd1331 || !ssd1331buffer)
    {
      canvas->RasterFont_SetColor(&colorred);
      canvas->RasterFont_Printf(40, 60, (XCHAR*)_L("SSD1331 ini failed"));
      return false;
    }

  width  = ssd1331->GetWidth();
  height = ssd1331->GetHeight();
  box    = ssd1331frame % (width - 12);

  canvas->SetFillColor(&colorred);
  canvas->Rectangle(originx, originy, originx + ((width / 3) * scale), originy + (height * scale), true);
  canvas->SetFillColor(&colorgreen);
  canvas->Rectangle(originx + ((width / 3) * scale), originy, originx + (((width * 2) / 3) * scale), originy + (height * scale), true);
  canvas->SetFillColor(&colorblue);
  canvas->Rectangle(originx + (((width * 2) / 3) * scale), originy, originx + (width * scale), originy + (height * scale), true);
  canvas->SetFillColor(&colorwhite);
  canvas->Rectangle(originx + (box * scale), originy + (24 * scale), originx + ((box + 12) * scale), originy + (40 * scale), true);

  for(int y=0; y<height; y++)
    {
      for(int x=0; x<width; x++)
        {
          GRP2DCOLOR_RGBA8* pixel = (GRP2DCOLOR_RGBA8*)canvas->GetPixel(originx + (x * scale) + (scale / 2), originy + (y * scale) + (scale / 2));
          XBYTE             red   = pixel ? pixel->r : 0;
          XBYTE             green = pixel ? pixel->g : 0;
          XBYTE             blue  = pixel ? pixel->b : 0;
          XWORD             rgb565 = (XWORD)(((red & 0xF8) << 8) | ((green & 0xFC) << 3) | (blue >> 3));
          int               index  = ((y * width) + x) * 2;

          ssd1331buffer[index]     = (XBYTE)(rgb565 >> 8);
          ssd1331buffer[index + 1] = (XBYTE)(rgb565 & 0xFF);
        }
    }

  if(!ssd1331->Update(ssd1331buffer))
    {
      canvas->RasterFont_SetColor(&colorred);
      canvas->RasterFont_Printf(40, originy + (height * scale) + 20, (XCHAR*)_L("SSD1331 update failed"));
      return false;
    }

  canvas->RasterFont_SetColor(&colorwhite);
  canvas->RasterFont_Printf(40, originy + (height * scale) + 20, (XCHAR*)_L("ESC closes the test"));

  ssd1331frame++;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DEVTESTS_CANVAS2D::Test_SPI_OLEDDisplaySSD1331(DEVTESTS_CANVAS2D* tests)
* @brief      Runs the SPI OLED display SSD1331 test.
* @ingroup    TESTS
*
* @param[in]  tests : test application instance used by the test.
*
* @return     bool : true if it is successful.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DEVTESTS_CANVAS2D::Test_SPI_OLEDDisplaySSD1331(DEVTESTS_CANVAS2D* tests)
{
  if(!tests) return false;

  return tests->Ini_SSD1331();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DEVTESTS_CANVAS2D::Ini_SSD1306()
* @brief      Initializes the SSD1306 display on the MPSSE cable.
* @ingroup    TESTS
*
* @return     bool : true if it is successful.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DEVTESTS_CANVAS2D::Ini_SSD1306()
{
#if defined(DIO_STREAMMPSSESPI_ACTIVE) && defined(DIO_STREAMSPI_OLEDDISPLAY_SSD1306_ACTIVE)

  if(ssd1306active) return true;

  if(DIOGPIO::GetIsInstanced()) previousgpio = &GEN_DIOGPIO;

  mpssegpio = GEN_NEW DEVTESTS_CANVAS2D_MPSSEGPIO();
  if(!mpssegpio) return false;

  DIOGPIO::SetInstance(mpssegpio);

  mpssegpio->GPIOEntry_CreateByPin(DEVTESTS_CANVAS2D_GPIOENTRYID_SSD1306_DC, 4);
  mpssegpio->GPIOEntry_CreateByPin(DEVTESTS_CANVAS2D_GPIOENTRYID_SSD1306_RESET, 5);

  ssd1306 = GEN_NEW DIOSPIOLEDDISPLAYSSD1306(128, 64);
  if(!ssd1306)
    {
      ssd1306failed = true;
      return false;
    }

  ssd1306->SetGPIOEntryID(DIODISPLAYDEVICE_INDEX_GPIOENTRYID_DC, DEVTESTS_CANVAS2D_GPIOENTRYID_SSD1306_DC);
  ssd1306->SetGPIOEntryID(DIODISPLAYDEVICE_INDEX_GPIOENTRYID_RESET, DEVTESTS_CANVAS2D_GPIOENTRYID_SSD1306_RESET);

  if(!ssd1306->Ini((XCHAR*)_L("C232HM-EDHSL-0"), 10))
    {
      XTRACE_PRINTCOLOR(XTRACE_COLOR_RED, _L("[SSD1306] Ini failed."));
      APPFLOW_LOG_ENTRY(XLOGLEVEL_ERROR, APPFLOW_CFG_LOG_SECTIONID_STATUSAPP, false, _L("[SSD1306] Ini failed."));
      ssd1306failed = true;
      return false;
    }

  ssd1306buffer = GEN_NEW XBYTE[ssd1306->GetSizeBuffer()];
  if(!ssd1306buffer)
    {
      ssd1306failed = true;
      return false;
    }

  ssd1306active = true;
  ssd1306failed = false;
  ssd1306frame  = 0;

  XTRACE_PRINTCOLOR(XTRACE_COLOR_BLUE, _L("[SSD1306] Ini OK. %d x %d."), ssd1306->GetWidth(), ssd1306->GetHeight());

  return true;
#else
  ssd1306failed = true;
  XTRACE_PRINTCOLOR(XTRACE_COLOR_RED, _L("[SSD1306] SPI MPSSE or SSD1306 is not active."));
  return false;
#endif
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DEVTESTS_CANVAS2D::End_SSD1306()
* @brief      Ends the SSD1306 display test.
* @ingroup    TESTS
*
* @return     bool : true if it is successful.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DEVTESTS_CANVAS2D::End_SSD1306()
{
  if(ssd1306)
    {
      if(ssd1306active) ssd1306->Clear(0x00);
      ssd1306->End();
      GEN_DELETE ssd1306;
    }

  if(ssd1306buffer) GEN_DELETE_ARRAY ssd1306buffer;

  if(previousgpio) DIOGPIO::SetInstance(previousgpio);

  if(mpssegpio) GEN_DELETE mpssegpio;

  DIOMPSSE::DestroySharedIfIdle();

  previousgpio  = NULL;
  mpssegpio     = NULL;
  ssd1306       = NULL;
  ssd1306buffer = NULL;
  ssd1306active = false;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DEVTESTS_CANVAS2D::Draw_SSD1306()
* @brief      Draws the SSD1306 test frame on the window and on the display.
* @ingroup    TESTS
*
* @return     bool : true if it is successful.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DEVTESTS_CANVAS2D::Draw_SSD1306()
{
  GRPVIEWPORT*      viewport = NULL;
  GRP2DCANVAS*      canvas   = NULL;
  int               scale    = 4;
  int               originx  = 40;
  int               originy  = 80;
  int               width    = 128;
  int               height   = 64;
  int               box      = 0;

  viewport = GetMainScreen()->GetViewport(0);
  if(viewport) canvas = viewport->GetCanvas();
  if(!canvas) return false;

  canvas->Clear(&colorblack);
  canvas->RasterFont_SetColor(&colorwhite);
  canvas->RasterFont_Printf(40, 30, (XCHAR*)_L("SSD1306  C232HM-EDHSL-0"));

  if(ssd1306failed || !ssd1306active || !ssd1306 || !ssd1306buffer)
    {
      canvas->RasterFont_SetColor(&colorred);
      canvas->RasterFont_Printf(40, 60, (XCHAR*)_L("SSD1306 ini failed"));
      return false;
    }

  width  = ssd1306->GetWidth();
  height = ssd1306->GetHeight();
  box    = ssd1306frame % (width - 16);

  memset(ssd1306buffer, 0, ssd1306->GetSizeBuffer());

  for(int y=0; y<height; y++)
    {
      for(int x=0; x<width; x++)
        {
          bool on = false;

          if((y < 2) || (y >= (height - 2)) || (x < 2) || (x >= (width - 2))) on = true;
          if((x >= box) && (x < (box + 16)) && (y >= 24) && (y < 40))         on = true;

          if(on)
            {
              int index = x + ((y / 8) * width);
              ssd1306buffer[index] |= (XBYTE)(1 << (y % 8));
            }
        }
    }

  canvas->SetFillColor(&colorwhite);
  canvas->Rectangle(originx, originy, originx + (width * scale), originy + (2 * scale), true);
  canvas->Rectangle(originx, originy + ((height - 2) * scale), originx + (width * scale), originy + (height * scale), true);
  canvas->Rectangle(originx, originy, originx + (2 * scale), originy + (height * scale), true);
  canvas->Rectangle(originx + ((width - 2) * scale), originy, originx + (width * scale), originy + (height * scale), true);
  canvas->Rectangle(originx + (box * scale), originy + (24 * scale), originx + ((box + 16) * scale), originy + (40 * scale), true);

  if(!ssd1306->Update(ssd1306buffer))
    {
      canvas->RasterFont_SetColor(&colorred);
      canvas->RasterFont_Printf(40, originy + (height * scale) + 20, (XCHAR*)_L("SSD1306 update failed"));
      return false;
    }

  canvas->RasterFont_SetColor(&colorwhite);
  canvas->RasterFont_Printf(40, originy + (height * scale) + 20, (XCHAR*)_L("ESC closes the test"));

  ssd1306frame++;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DEVTESTS_CANVAS2D::Test_SPI_OLEDDisplaySSD1306(DEVTESTS_CANVAS2D* tests)
* @brief      Runs the SPI OLED display SSD1306 test.
* @ingroup    TESTS
*
* @param[in]  tests : test application instance used by the test.
*
* @return     bool : true if it is successful.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DEVTESTS_CANVAS2D::Test_SPI_OLEDDisplaySSD1306(DEVTESTS_CANVAS2D* tests)
{
  if(!tests) return false;

  return tests->Ini_SSD1306();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DEVTESTS_CANVAS2D::Ini_ST7789()
* @brief      Initializes the ST7789 display on the MPSSE cable.
* @ingroup    TESTS
*
* @return     bool : true if it is successful.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DEVTESTS_CANVAS2D::Ini_ST7789()
{
#if defined(DIO_STREAMMPSSESPI_ACTIVE) && defined(DIO_STREAMSPI_TFTDISPLAY_ST7789_ACTIVE)

  if(st7789active) return true;

  if(DIOGPIO::GetIsInstanced()) previousgpio = &GEN_DIOGPIO;

  mpssegpio = GEN_NEW DEVTESTS_CANVAS2D_MPSSEGPIO();
  if(!mpssegpio) return false;

  DIOGPIO::SetInstance(mpssegpio);

  mpssegpio->GPIOEntry_CreateByPin(DEVTESTS_CANVAS2D_GPIOENTRYID_ST7789_DC, 4);
  mpssegpio->GPIOEntry_CreateByPin(DEVTESTS_CANVAS2D_GPIOENTRYID_ST7789_RESET, 5);
  mpssegpio->GPIOEntry_CreateByPin(DEVTESTS_CANVAS2D_GPIOENTRYID_ST7789_BACKLIGHT, 6);

  st7789 = GEN_NEW DIOSPITFTDISPLAYST7789(240, 240);
  if(!st7789)
    {
      st7789failed = true;
      return false;
    }

  st7789->SetGPIOEntryID(DIODISPLAYDEVICE_INDEX_GPIOENTRYID_DC, DEVTESTS_CANVAS2D_GPIOENTRYID_ST7789_DC);
  st7789->SetGPIOEntryID(DIODISPLAYDEVICE_INDEX_GPIOENTRYID_RESET, DEVTESTS_CANVAS2D_GPIOENTRYID_ST7789_RESET);
  st7789->SetGPIOEntryID(DIODISPLAYDEVICE_INDEX_GPIOENTRYID_BACKLIGHT, DEVTESTS_CANVAS2D_GPIOENTRYID_ST7789_BACKLIGHT);

  if(!st7789->Ini((XCHAR*)_L("C232HM-EDHSL-0"), 10))
    {
      XTRACE_PRINTCOLOR(XTRACE_COLOR_RED, _L("[ST7789] Ini failed."));
      APPFLOW_LOG_ENTRY(XLOGLEVEL_ERROR, APPFLOW_CFG_LOG_SECTIONID_STATUSAPP, false, _L("[ST7789] Ini failed."));
      st7789failed = true;
      return false;
    }

  st7789buffer = GEN_NEW XBYTE[st7789->GetSizeBuffer()];
  if(!st7789buffer)
    {
      st7789failed = true;
      return false;
    }

  st7789active = true;
  st7789failed = false;
  st7789frame  = 0;

  XTRACE_PRINTCOLOR(XTRACE_COLOR_BLUE, _L("[ST7789] Ini OK. %d x %d."), st7789->GetWidth(), st7789->GetHeight());

  return true;

#else 

  st7789failed = true;
  XTRACE_PRINTCOLOR(XTRACE_COLOR_RED, _L("[ST7789] SPI MPSSE or ST7789 is not active."));
  return false;
#endif

}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DEVTESTS_CANVAS2D::End_ST7789()
* @brief      Ends the ST7789 display test.
* @ingroup    TESTS
*
* @return     bool : true if it is successful.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DEVTESTS_CANVAS2D::End_ST7789()
{
  if(st7789)
    {
      if(st7789active) st7789->Clear(DIOSPITFTDISPLAYST7789_COLOR_BLACK);
      st7789->End();
      GEN_DELETE st7789;
    }

  if(st7789buffer) GEN_DELETE_ARRAY st7789buffer;

  if(previousgpio) DIOGPIO::SetInstance(previousgpio);

  if(mpssegpio) GEN_DELETE mpssegpio;

  DIOMPSSE::DestroySharedIfIdle();

  previousgpio = NULL;
  mpssegpio    = NULL;
  st7789       = NULL;
  st7789buffer = NULL;
  st7789active = false;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DEVTESTS_CANVAS2D::Draw_ST7789()
* @brief      Draws the ST7789 test frame on the window and on the display.
* @ingroup    TESTS
*
* @return     bool : true if it is successful.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DEVTESTS_CANVAS2D::Draw_ST7789()
{
  GRPVIEWPORT*      viewport = NULL;
  GRP2DCANVAS*      canvas   = NULL;
  int               scale    = 2;
  int               originx  = 40;
  int               originy  = 80;
  int               width    = 240;
  int               height   = 240;
  int               box      = 0;

  viewport = GetMainScreen()->GetViewport(0);
  if(viewport) canvas = viewport->GetCanvas();
  if(!canvas) return false;

  canvas->Clear(&colorblack);
  canvas->RasterFont_SetColor(&colorwhite);
  canvas->RasterFont_Printf(40, 30, (XCHAR*)_L("ST7789  C232HM-EDHSL-0"));

  if(st7789failed || !st7789active || !st7789 || !st7789buffer)
    {
      canvas->RasterFont_SetColor(&colorred);
      canvas->RasterFont_Printf(40, 60, (XCHAR*)_L("ST7789 ini failed"));
      return false;
    }

  width  = st7789->GetWidth();
  height = st7789->GetHeight();
  box    = st7789frame % (width - 24);

  canvas->SetFillColor(&colorred);
  canvas->Rectangle(originx, originy, originx + ((width / 3) * scale), originy + (height * scale), true);
  canvas->SetFillColor(&colorgreen);
  canvas->Rectangle(originx + ((width / 3) * scale), originy, originx + (((width * 2) / 3) * scale), originy + (height * scale), true);
  canvas->SetFillColor(&colorblue);
  canvas->Rectangle(originx + (((width * 2) / 3) * scale), originy, originx + (width * scale), originy + (height * scale), true);
  canvas->SetFillColor(&colorwhite);
  canvas->Rectangle(originx + (box * scale), originy + (100 * scale), originx + ((box + 24) * scale), originy + (140 * scale), true);

  for(int y=0; y<height; y++)
    {
      for(int x=0; x<width; x++)
        {
          GRP2DCOLOR_RGBA8* pixel = (GRP2DCOLOR_RGBA8*)canvas->GetPixel(originx + (x * scale) + (scale / 2), originy + (y * scale) + (scale / 2));
          XBYTE             red   = pixel ? pixel->r : 0;
          XBYTE             green = pixel ? pixel->g : 0;
          XBYTE             blue  = pixel ? pixel->b : 0;
          XWORD             rgb565 = (XWORD)(((red & 0xF8) << 8) | ((green & 0xFC) << 3) | (blue >> 3));
          int               index  = ((y * width) + x) * 2;

          st7789buffer[index]     = (XBYTE)(rgb565 >> 8);
          st7789buffer[index + 1] = (XBYTE)(rgb565 & 0xFF);
        }
    }

  if(!st7789->Update(st7789buffer))
    {
      canvas->RasterFont_SetColor(&colorred);
      canvas->RasterFont_Printf(40, originy + (height * scale) + 20, (XCHAR*)_L("ST7789 update failed"));
      return false;
    }

  canvas->RasterFont_SetColor(&colorwhite);
  canvas->RasterFont_Printf(40, originy + (height * scale) + 20, (XCHAR*)_L("ESC closes the test"));

  st7789frame++;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DEVTESTS_CANVAS2D::Test_SPI_TFTDisplayST7789(DEVTESTS_CANVAS2D* tests)
* @brief      Runs the SPI TFT display ST7789 test.
* @ingroup    TESTS
*
* @param[in]  tests : test application instance used by the test.
*
* @return     bool : true if it is successful.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DEVTESTS_CANVAS2D::Test_SPI_TFTDisplayST7789(DEVTESTS_CANVAS2D* tests)
{
  if(!tests) return false;

  return tests->Ini_ST7789();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DEVTESTS_CANVAS2D::Ini_ST7789V()
* @brief      Initializes the ST7789V 2inch display on the MPSSE cable.
* @ingroup    TESTS
*
* @return     bool : true if it is successful.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DEVTESTS_CANVAS2D::Ini_ST7789V()
{
#if defined(DIO_STREAMMPSSESPI_ACTIVE) && defined(DIO_STREAMSPI_TFTDISPLAY_ST7789_ACTIVE)

  if(st7789vactive) return true;

  if(DIOGPIO::GetIsInstanced()) previousgpio = &GEN_DIOGPIO;

  mpssegpio = GEN_NEW DEVTESTS_CANVAS2D_MPSSEGPIO();
  if(!mpssegpio) return false;

  DIOGPIO::SetInstance(mpssegpio);

  mpssegpio->GPIOEntry_CreateByPin(DEVTESTS_CANVAS2D_GPIOENTRYID_ST7789V_DC, 4);
  mpssegpio->GPIOEntry_CreateByPin(DEVTESTS_CANVAS2D_GPIOENTRYID_ST7789V_RESET, 5);
  mpssegpio->GPIOEntry_CreateByPin(DEVTESTS_CANVAS2D_GPIOENTRYID_ST7789V_BACKLIGHT, 6);

  st7789v = GEN_NEW DIOSPITFTDISPLAYST7789(DIOSPITFTDISPLAYST7789_TFTWIDTH_240x320, DIOSPITFTDISPLAYST7789_TFTHEIGHT_240x320);
  if(!st7789v)
    {
      st7789vfailed = true;
      return false;
    }

  st7789v->SetGPIOEntryID(DIODISPLAYDEVICE_INDEX_GPIOENTRYID_DC, DEVTESTS_CANVAS2D_GPIOENTRYID_ST7789V_DC);
  st7789v->SetGPIOEntryID(DIODISPLAYDEVICE_INDEX_GPIOENTRYID_RESET, DEVTESTS_CANVAS2D_GPIOENTRYID_ST7789V_RESET);
  st7789v->SetGPIOEntryID(DIODISPLAYDEVICE_INDEX_GPIOENTRYID_BACKLIGHT, DEVTESTS_CANVAS2D_GPIOENTRYID_ST7789V_BACKLIGHT);

  if(!st7789v->Ini((XCHAR*)_L("C232HM-EDHSL-0"), 10))
    {
      XTRACE_PRINTCOLOR(XTRACE_COLOR_RED, _L("[ST7789V] Ini failed."));
      APPFLOW_LOG_ENTRY(XLOGLEVEL_ERROR, APPFLOW_CFG_LOG_SECTIONID_STATUSAPP, false, _L("[ST7789V] Ini failed."));
      st7789vfailed = true;
      return false;
    }

  if(!st7789v->SetRotation(DIODISPLAYDEVICE_ROTATION_90))
    {
      XTRACE_PRINTCOLOR(XTRACE_COLOR_RED, _L("[ST7789V] Rotation failed."));
      APPFLOW_LOG_ENTRY(XLOGLEVEL_ERROR, APPFLOW_CFG_LOG_SECTIONID_STATUSAPP, false, _L("[ST7789V] Rotation failed."));
      st7789vfailed = true;
      return false;
    }

  st7789vbuffer = GEN_NEW XBYTE[st7789v->GetSizeBuffer()];
  if(!st7789vbuffer)
    {
      st7789vfailed = true;
      return false;
    }

  st7789vactive = true;
  st7789vfailed = false;
  st7789vframe  = 0;

  XTRACE_PRINTCOLOR(XTRACE_COLOR_BLUE, _L("[ST7789V] Ini OK. %d x %d."), st7789v->GetWidth(), st7789v->GetHeight());

  return true;

#else 

  st7789vfailed = true;
  XTRACE_PRINTCOLOR(XTRACE_COLOR_RED, _L("[ST7789V] SPI MPSSE or ST7789 is not active."));
  return false;
#endif

}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DEVTESTS_CANVAS2D::End_ST7789V()
* @brief      Ends the ST7789V 2inch display test.
* @ingroup    TESTS
*
* @return     bool : true if it is successful.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DEVTESTS_CANVAS2D::End_ST7789V()
{
  if(st7789v)
    {
      if(st7789vactive) st7789v->Clear(DIOSPITFTDISPLAYST7789_COLOR_BLACK);
      st7789v->End();
      GEN_DELETE st7789v;
    }

  if(st7789vbuffer) GEN_DELETE_ARRAY st7789vbuffer;

  if(previousgpio) DIOGPIO::SetInstance(previousgpio);

  if(mpssegpio) GEN_DELETE mpssegpio;

  DIOMPSSE::DestroySharedIfIdle();

  previousgpio = NULL;
  mpssegpio    = NULL;
  st7789v      = NULL;
  st7789vbuffer = NULL;
  st7789vactive = false;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DEVTESTS_CANVAS2D::Draw_ST7789V()
* @brief      Draws the ST7789V 2inch test frame on the window and on the display.
* @ingroup    TESTS
*
* @return     bool : true if it is successful.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DEVTESTS_CANVAS2D::Draw_ST7789V()
{
  GRPVIEWPORT*      viewport = NULL;
  GRP2DCANVAS*      canvas   = NULL;
  int               scale    = 2;
  int               originx  = 40;
  int               originy  = 80;
  int               width    = DIOSPITFTDISPLAYST7789_TFTHEIGHT_240x320;
  int               height   = DIOSPITFTDISPLAYST7789_TFTWIDTH_240x320;
  int               box      = 0;

  viewport = GetMainScreen()->GetViewport(0);
  if(viewport) canvas = viewport->GetCanvas();
  if(!canvas) return false;

  canvas->Clear(&colorblack);
  canvas->RasterFont_SetColor(&colorwhite);
  canvas->RasterFont_Printf(40, 30, (XCHAR*)_L("ST7789V 2inch 320x240  C232HM-EDHSL-0"));

  if(st7789vfailed || !st7789vactive || !st7789v || !st7789vbuffer)
    {
      canvas->RasterFont_SetColor(&colorred);
      canvas->RasterFont_Printf(40, 60, (XCHAR*)_L("ST7789V ini failed"));
      return false;
    }

  width  = st7789v->GetWidth();
  height = st7789v->GetHeight();
  box    = st7789vframe % (width - 24);

  canvas->SetFillColor(&colorred);
  canvas->Rectangle(originx, originy, originx + ((width / 3) * scale), originy + (height * scale), true);
  canvas->SetFillColor(&colorgreen);
  canvas->Rectangle(originx + ((width / 3) * scale), originy, originx + (((width * 2) / 3) * scale), originy + (height * scale), true);
  canvas->SetFillColor(&colorblue);
  canvas->Rectangle(originx + (((width * 2) / 3) * scale), originy, originx + (width * scale), originy + (height * scale), true);
  canvas->SetFillColor(&colorwhite);
  canvas->Rectangle(originx + (box * scale), originy + (100 * scale), originx + ((box + 24) * scale), originy + (140 * scale), true);

  for(int y=0; y<height; y++)
    {
      for(int x=0; x<width; x++)
        {
          GRP2DCOLOR_RGBA8* pixel = (GRP2DCOLOR_RGBA8*)canvas->GetPixel(originx + (x * scale) + (scale / 2), originy + (y * scale) + (scale / 2));
          XBYTE             red   = pixel ? pixel->r : 0;
          XBYTE             green = pixel ? pixel->g : 0;
          XBYTE             blue  = pixel ? pixel->b : 0;
          XWORD             rgb565 = (XWORD)(((red & 0xF8) << 8) | ((green & 0xFC) << 3) | (blue >> 3));
          int               index  = ((y * width) + x) * 2;

          st7789vbuffer[index]     = (XBYTE)(rgb565 >> 8);
          st7789vbuffer[index + 1] = (XBYTE)(rgb565 & 0xFF);
        }
    }

  if(!st7789v->Update(st7789vbuffer))
    {
      canvas->RasterFont_SetColor(&colorred);
      canvas->RasterFont_Printf(40, originy + (height * scale) + 20, (XCHAR*)_L("ST7789V update failed"));
      return false;
    }

  canvas->RasterFont_SetColor(&colorwhite);
  canvas->RasterFont_Printf(40, originy + (height * scale) + 20, (XCHAR*)_L("ESC closes the test"));

  st7789vframe++;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DEVTESTS_CANVAS2D::Test_SPI_TFTDisplayST7789V(DEVTESTS_CANVAS2D* tests)
* @brief      Runs the SPI TFT display ST7789V 2inch test.
* @ingroup    TESTS
*
* @param[in]  tests : test application instance used by the test.
*
* @return     bool : true if it is successful.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DEVTESTS_CANVAS2D::Test_SPI_TFTDisplayST7789V(DEVTESTS_CANVAS2D* tests)
{
  if(!tests) return false;

  return tests->Ini_ST7789V();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DEVTESTS_CANVAS2D::Ini_SSD1681()
* @brief      Initializes the SSD1681 1.54inch e-Paper display on the MPSSE cable.
* @ingroup    TESTS
*
* @return     bool : true if it is successful.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DEVTESTS_CANVAS2D::Ini_SSD1681()
{
#if defined(DIO_STREAMMPSSESPI_ACTIVE) && defined(DIO_STREAMSPI_EPAPERDISPLAY_SSD1681_ACTIVE)

  if(ssd1681active) return true;

  if(DIOGPIO::GetIsInstanced()) previousgpio = &GEN_DIOGPIO;

  mpssegpio = GEN_NEW DEVTESTS_CANVAS2D_MPSSEGPIO();
  if(!mpssegpio) return false;

  DIOGPIO::SetInstance(mpssegpio);

  mpssegpio->GPIOEntry_CreateByPin(DEVTESTS_CANVAS2D_GPIOENTRYID_SSD1681_DC, 4);
  mpssegpio->GPIOEntry_CreateByPin(DEVTESTS_CANVAS2D_GPIOENTRYID_SSD1681_RESET, 5);
  mpssegpio->GPIOEntry_CreateByPin(DEVTESTS_CANVAS2D_GPIOENTRYID_SSD1681_BUSY, 6);

  ssd1681 = GEN_NEW DIOSPIEPAPERDISPLAYSSD1681(DIOSPIEPAPERDISPLAYSSD1681_WIDTH, DIOSPIEPAPERDISPLAYSSD1681_HEIGHT);
  if(!ssd1681)
    {
      ssd1681failed = true;
      return false;
    }

  ssd1681->SetGPIOEntryID(DIODISPLAYDEVICE_INDEX_GPIOENTRYID_DC, DEVTESTS_CANVAS2D_GPIOENTRYID_SSD1681_DC);
  ssd1681->SetGPIOEntryID(DIODISPLAYDEVICE_INDEX_GPIOENTRYID_RESET, DEVTESTS_CANVAS2D_GPIOENTRYID_SSD1681_RESET);
  ssd1681->SetGPIOEntryID(DIODISPLAYDEVICE_INDEX_GPIOENTRYID_BUSY, DEVTESTS_CANVAS2D_GPIOENTRYID_SSD1681_BUSY);

  {
    XTIMER timer;
    bool   busy = false;

    timer.Reset();

    if(!ssd1681->Ini((XCHAR*)_L("C232HM-EDHSL-0"), 10))
      {
        XTRACE_PRINTCOLOR(XTRACE_COLOR_RED, _L("[SSD1681] Ini failed."));
        APPFLOW_LOG_ENTRY(XLOGLEVEL_ERROR, APPFLOW_CFG_LOG_SECTIONID_STATUSAPP, false, _L("[SSD1681] Ini failed after %d ms."), (int)timer.GetMeasureMilliSeconds());
        ssd1681failed = true;
        return false;
      }

    busy = GEN_DIOGPIO.GetValue(DEVTESTS_CANVAS2D_GPIOENTRYID_SSD1681_BUSY);
    APPFLOW_LOG_ENTRY(XLOGLEVEL_INFO, APPFLOW_CFG_LOG_SECTIONID_STATUSAPP, false, _L("[SSD1681] Ini OK in %d ms. BUSY=%d DC=%d RST=%d. ResetLow=%d ResetBUSY=%d InitBUSY=%d HighSamples=%d."), (int)timer.GetMeasureMilliSeconds(), busy ? 1 : 0, GEN_DIOGPIO.GetValue(DEVTESTS_CANVAS2D_GPIOENTRYID_SSD1681_DC) ? 1 : 0, GEN_DIOGPIO.GetValue(DEVTESTS_CANVAS2D_GPIOENTRYID_SSD1681_RESET) ? 1 : 0, ssd1681->GetResetWentLow() ? 1 : 0, ssd1681->GetBusyRoseOnReset() ? 1 : 0, ssd1681->GetBusyRoseOnInit() ? 1 : 0, ssd1681->GetBusyHighSamples());
  }

  ssd1681buffer = GEN_NEW XBYTE[ssd1681->GetSizeBuffer()];
  if(!ssd1681buffer)
    {
      ssd1681failed = true;
      return false;
    }

  ssd1681active = true;
  ssd1681failed = false;
  ssd1681shown  = false;

  XTRACE_PRINTCOLOR(XTRACE_COLOR_BLUE, _L("[SSD1681] Ini OK. %d x %d."), ssd1681->GetWidth(), ssd1681->GetHeight());

  return true;

#else

  ssd1681failed = true;
  XTRACE_PRINTCOLOR(XTRACE_COLOR_RED, _L("[SSD1681] SPI MPSSE or SSD1681 is not active."));
  return false;
#endif
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DEVTESTS_CANVAS2D::End_SSD1681()
* @brief      Ends the SSD1681 1.54inch e-Paper display test.
* @ingroup    TESTS
*
* @return     bool : true if it is successful.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DEVTESTS_CANVAS2D::End_SSD1681()
{
  if(ssd1681)
    {
      ssd1681->End();
      GEN_DELETE ssd1681;
    }

  if(ssd1681buffer) GEN_DELETE_ARRAY ssd1681buffer;

  if(previousgpio) DIOGPIO::SetInstance(previousgpio);

  if(mpssegpio) GEN_DELETE mpssegpio;

  DIOMPSSE::DestroySharedIfIdle();

  previousgpio  = NULL;
  mpssegpio     = NULL;
  ssd1681       = NULL;
  ssd1681buffer = NULL;
  ssd1681active = false;
  ssd1681shown  = false;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DEVTESTS_CANVAS2D::Draw_SSD1681()
* @brief      Draws the SSD1681 1.54inch e-Paper test frame on the window and on the display.
* @ingroup    TESTS
*
* @return     bool : true if it is successful.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DEVTESTS_CANVAS2D::Draw_SSD1681()
{
  GRPVIEWPORT*      viewport = NULL;
  GRP2DCANVAS*      canvas   = NULL;
  int               scale    = 2;
  int               originx  = 40;
  int               originy  = 80;
  int               width    = DIOSPIEPAPERDISPLAYSSD1681_WIDTH;
  int               height   = DIOSPIEPAPERDISPLAYSSD1681_HEIGHT;
  int               bytesperrow;

  viewport = GetMainScreen()->GetViewport(0);
  if(viewport) canvas = viewport->GetCanvas();
  if(!canvas) return false;

  canvas->Clear(&colorblack);
  canvas->RasterFont_SetColor(&colorwhite);
  canvas->RasterFont_Printf(40, 30, (XCHAR*)_L("SSD1681 1.54 e-Paper 200x200  C232HM-EDHSL-0"));

  if(ssd1681failed || !ssd1681active || !ssd1681 || !ssd1681buffer)
    {
      canvas->RasterFont_SetColor(&colorred);
      canvas->RasterFont_Printf(40, 60, (XCHAR*)_L("SSD1681 ini failed"));
      return false;
    }

  width  = ssd1681->GetWidth();
  height = ssd1681->GetHeight();
  bytesperrow = (width + 7) / 8;

  canvas->SetFillColor(&colorblack);
  canvas->Rectangle(originx, originy, originx + (width * scale), originy + (height * scale), true);
  canvas->SetFillColor(&colorwhite);
  canvas->Rectangle(originx, originy, originx + (width * scale), originy + (4 * scale), true);
  canvas->Rectangle(originx, originy + ((height - 4) * scale), originx + (width * scale), originy + (height * scale), true);
  canvas->Rectangle(originx, originy, originx + (4 * scale), originy + (height * scale), true);
  canvas->Rectangle(originx + ((width - 4) * scale), originy, originx + (width * scale), originy + (height * scale), true);
  canvas->Rectangle(originx + (16 * scale), originy + (16 * scale), originx + (48 * scale), originy + (48 * scale), true);
  canvas->RasterFont_SetColor(&colorwhite);
  canvas->RasterFont_Printf(originx + (60 * scale), originy + (24 * scale), (XCHAR*)_L("SSD1681"));
  canvas->RasterFont_Printf(originx + (60 * scale), originy + (48 * scale), (XCHAR*)_L("200x200"));

  if(!ssd1681shown)
    {
      memset(ssd1681buffer, 0xFF, ssd1681->GetSizeBuffer());

      for(int y=0; y<height; y++)
        {
          for(int x=0; x<width; x++)
            {
              GRP2DCOLOR_RGBA8* pixel = (GRP2DCOLOR_RGBA8*)canvas->GetPixel(originx + (x * scale) + (scale / 2), originy + (y * scale) + (scale / 2));
              int               level = pixel ? ((int)pixel->r + (int)pixel->g + (int)pixel->b) : 765;
              int               index = (y * bytesperrow) + (x / 8);
              XBYTE             mask  = (XBYTE)(0x80 >> (x % 8));

              if(level < 384) ssd1681buffer[index] &= (XBYTE)~mask;
               else           ssd1681buffer[index] |= mask;
            }
        }

      {
        XTIMER timer;

        timer.Reset();

        if(!ssd1681->Update(ssd1681buffer))
          {
            APPFLOW_LOG_ENTRY(XLOGLEVEL_ERROR, APPFLOW_CFG_LOG_SECTIONID_STATUSAPP, false, _L("[SSD1681] Update failed after %d ms. BUSY=%d."), (int)timer.GetMeasureMilliSeconds(), GEN_DIOGPIO.GetValue(DEVTESTS_CANVAS2D_GPIOENTRYID_SSD1681_BUSY) ? 1 : 0);

            timer.Reset();
            if(ssd1681->Restart((XBYTE)DIOSTREAMSPI_MODE_3) && ssd1681->Update(ssd1681buffer))
              {
                APPFLOW_LOG_ENTRY(XLOGLEVEL_INFO, APPFLOW_CFG_LOG_SECTIONID_STATUSAPP, false, _L("[SSD1681] Mode 3 update OK in %d ms. ResetBUSY=%d InitBUSY=%d HighSamples=%d."), (int)timer.GetMeasureMilliSeconds(), ssd1681->GetBusyRoseOnReset() ? 1 : 0, ssd1681->GetBusyRoseOnInit() ? 1 : 0, ssd1681->GetBusyHighSamples());
              }
             else
              {
                APPFLOW_LOG_ENTRY(XLOGLEVEL_ERROR, APPFLOW_CFG_LOG_SECTIONID_STATUSAPP, false, _L("[SSD1681] Mode 3 update failed after %d ms. BUSY=%d ResetBUSY=%d InitBUSY=%d HighSamples=%d."), (int)timer.GetMeasureMilliSeconds(), GEN_DIOGPIO.GetValue(DEVTESTS_CANVAS2D_GPIOENTRYID_SSD1681_BUSY) ? 1 : 0, ssd1681->GetBusyRoseOnReset() ? 1 : 0, ssd1681->GetBusyRoseOnInit() ? 1 : 0, ssd1681->GetBusyHighSamples());

                timer.Reset();
                if(ssd1681->UpdateLegacy(ssd1681buffer))
                  {
                    APPFLOW_LOG_ENTRY(XLOGLEVEL_INFO, APPFLOW_CFG_LOG_SECTIONID_STATUSAPP, false, _L("[SSD1681] Legacy update OK in %d ms."), (int)timer.GetMeasureMilliSeconds());
                  }
                 else
                  {
                    APPFLOW_LOG_ENTRY(XLOGLEVEL_ERROR, APPFLOW_CFG_LOG_SECTIONID_STATUSAPP, false, _L("[SSD1681] Legacy update failed after %d ms. BUSY=%d."), (int)timer.GetMeasureMilliSeconds(), GEN_DIOGPIO.GetValue(DEVTESTS_CANVAS2D_GPIOENTRYID_SSD1681_BUSY) ? 1 : 0);
                    ssd1681shown = true;
                    canvas->RasterFont_SetColor(&colorred);
                    canvas->RasterFont_Printf(40, originy + (height * scale) + 20, (XCHAR*)_L("SSD1681 update failed"));
                    return false;
                  }
              }
          }

        APPFLOW_LOG_ENTRY(XLOGLEVEL_INFO, APPFLOW_CFG_LOG_SECTIONID_STATUSAPP, false, _L("[SSD1681] Update OK in %d ms."), (int)timer.GetMeasureMilliSeconds());
      }

      ssd1681shown = true;
    }

  canvas->RasterFont_SetColor(&colorwhite);
  canvas->RasterFont_Printf(40, originy + (height * scale) + 20, (XCHAR*)_L("ESC closes the test"));

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DEVTESTS_CANVAS2D::Test_SPI_EPAPERDisplaySSD1681(DEVTESTS_CANVAS2D* tests)
* @brief      Runs the SPI e-Paper display SSD1681 1.54inch test.
* @ingroup    TESTS
*
* @param[in]  tests : test application instance used by the test.
*
* @return     bool : true if it is successful.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DEVTESTS_CANVAS2D::Test_SPI_EPAPERDisplaySSD1681(DEVTESTS_CANVAS2D* tests)
{
  if(!tests) return false;

  return tests->Ini_SSD1681();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DEVTESTS_CANVAS2D::AdjustLibraries(SCRIPT* script)
* @brief      Adjusts the script libraries.
* @ingroup    TESTS
*
* @param[in]  script : script instance used to adjust the available libraries.
*
* @return     void : does not return anything.
*
* --------------------------------------------------------------------------------------------------------------------*/
void DEVTESTS_CANVAS2D::AdjustLibraries(SCRIPT* script)
{
  #ifdef SCRIPT_LIB_CFG_ACTIVE  
  SCRIPT_SET_LIB_CFG(script, APPFLOW_CFG);
  #endif

  #ifdef SCRIPT_LIB_SCREEN_DEBUG  
  SCRIPT_SET_LIB_APPFLOWGRAPHICS(script, devtests_canvas2d)
  #endif
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DEVTESTS_CANVAS2D::Show_AllStatus()
* @brief      Shows all status information.
* @ingroup    EXAMPLES
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool DEVTESTS_CANVAS2D::Show_AllStatus()
{
  console->Clear();

  if(xmutexshowallstatus) xmutexshowallstatus->Lock();

  APPFLOW_EXTENDED.ShowAll();

  if(xmutexshowallstatus) xmutexshowallstatus->UnLock();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DEVTESTS_CANVAS2D::HandleEvent_Script(SCRIPT_XEVENT* event)
* @brief      Handles script events.
* @ingroup    TESTS
*
* @param[in]  event : event information to process.
*
* @return     void : does not return anything.
*
* --------------------------------------------------------------------------------------------------------------------*/
void DEVTESTS_CANVAS2D::HandleEvent_Script(SCRIPT_XEVENT* event)
{
  switch(event->GetEventType())
    {
      case SCRIPT_XEVENT_TYPE_ERROR    : XTRACE_PRINTCOLOR(4, _L("Script ERROR [%d]: %s line %d -> \"%s\""), event->GetError(), event->GetErrorText()->Get(), event->GetNLine(), event->GetCurrentToken()->Get());
                                         break;

      case SCRIPT_XEVENT_TYPE_BREAK    : XTRACE_PRINTCOLOR(4, _L("Script BREAK: line %d -> \"%s\""), event->GetNLine(), event->GetCurrentToken()->Get());
                                         break;

    }
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DEVTESTS_CANVAS2D::HandleEvent_VectorFile(GRPVECTORFILE_XEVENT* event)
* @brief      Handles vector file events.
* @ingroup    TESTS
*
* @param[in]  event : event information to process.
*
* @return     void : does not return anything.
*
* --------------------------------------------------------------------------------------------------------------------*/
void DEVTESTS_CANVAS2D::HandleEvent_VectorFile(GRPVECTORFILE_XEVENT* event)
{
   switch(event->GetEventType())
   {
      case GRPVECTORFILE_XEVENTTYPE_UNKNOWN         :  break;

      case GRPVECTORFILE_XEVENTTYPE_PARTUNKNOWN     :  XTRACE_PRINTCOLOR(XTRACE_COLOR_WARNING, _L("[Vector File] Type %s \"%s\" -> [%s]"), GRPVECTORFILE::GetTypeText(event->GetType()), event->GetMsg()->Get(), event->GetPath()->Get());    
                                                       break;                                                                                
   }
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DEVTESTS_CANVAS2D::HandleEvent_Graphics(GRPXEVENT* event)
* @brief      Handles graphics events.
* @ingroup    TESTS
*
* @param[in]  event : event information to process.
*
* @return     void : does not return anything.
*
* --------------------------------------------------------------------------------------------------------------------*/
void DEVTESTS_CANVAS2D::HandleEvent_Graphics(GRPXEVENT* event)
{
  switch(event->GetEventType())
    {
      case GRPXEVENT_TYPE_SCREEN_CREATING   : { GRPSCREEN* screen  = event->GetScreen();
                                                if(!screen) break;

                                                Ini_Graphics(screen);                                            
                                              }
                                              break;
    }
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DEVTESTS_CANVAS2D::HandleEvent(XEVENT* xevent)
* @brief      Handles an event.
* @ingroup    TESTS
*
* @param[in]  xevent : event information to process.
*
* @return     void : does not return anything.
*
* --------------------------------------------------------------------------------------------------------------------*/
void DEVTESTS_CANVAS2D::HandleEvent(XEVENT* xevent)
{
  if(!xevent) return;

  switch(xevent->GetEventFamily())
    {
      case XEVENT_TYPE_GRAPHICS       : { GRPXEVENT* event = (GRPXEVENT*)xevent;
                                          if(!event) return;

                                          HandleEvent_Graphics(event);
                                        }
                                        break;

      case XEVENT_TYPE_VECTORFILE   :  {  GRPVECTORFILE_XEVENT* event = (GRPVECTORFILE_XEVENT*)xevent;
                                          if(!event) 
                                            {
                                              return;
                                            }

                                          HandleEvent_VectorFile(event);                                                    
                                       }
                                       break;


    }
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DEVTESTS_CANVAS2D::Clean()
* @brief      Cleans the object internal state.
* @ingroup    TESTS
*
* @return     void : does not return anything.
*
* --------------------------------------------------------------------------------------------------------------------*/
void DEVTESTS_CANVAS2D::Clean()
{
  xtimerupdateconsole         = NULL;
  xmutexshowallstatus         = NULL;

  for(int c=0; c<DEVTESTS_CANVAS2D_BUTTON_MAX; c++)
    {
      button[c] = NULL;
    }

  cursor                      = NULL;

  backgroundbmp               = NULL;

  previousgpio                = NULL;
  mpssegpio                   = NULL;
  ssd1331                     = NULL;
  ssd1331buffer               = NULL;
  ssd1331frame                = 0;
  ssd1331active               = false;
  ssd1331failed               = false;

  ssd1306                     = NULL;
  ssd1306buffer               = NULL;
  ssd1306frame                = 0;
  ssd1306active               = false;
  ssd1306failed               = false;

  st7789                      = NULL;
  st7789buffer                = NULL;
  st7789frame                 = 0;
  st7789active                = false;
  st7789failed                = false;

  st7789v                     = NULL;
  st7789vbuffer               = NULL;
  st7789vframe                = 0;
  st7789vactive               = false;
  st7789vfailed               = false;

  ssd1681                     = NULL;
  ssd1681buffer               = NULL;
  ssd1681active               = false;
  ssd1681failed               = false;
  ssd1681shown                = false;
}


