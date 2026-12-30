# --------------------------------------------------------------------
# DevTest_Canvas2D : Develped Tests (Canvas 2D mode)
# GEN FrameWork 
# --------------------------------------------------------------------

cmake_minimum_required(VERSION 3.16.0)

# --------------------------------------------------------------------
# PreProject

set(GEN_DIRECTORY "../../..") 

option(USE_CLANG_COMPILER_FEATURE                               "Use Clang Compiler"                                      ON)
# Default micro of each platform. Declared before GEN_PreProject.cmake and project().
option(STM32_F072_FEATURE                                       "MCU STM32F072"                                           ON )
option(ESP32_CLASSIC_FEATURE                                    "MCU ESP32"                                               ON )
set(GEN_PROJECT_MCU_OPTIONS_DECLARED TRUE)

include("${GEN_DIRECTORY}/Common/CMake/GEN_PreProject.cmake")

project(devtests_canvas2d)

# --------------------------------------------------------------------
# features/Defines

option(DEBUG_FEATURE                                            "Debug mode"                                              ON )
option(XTRACE_FEATURE                                           "XTrace"                                                  ON )
option(XTRACE_NOINTERNET_FEATURE                                "No need for trace dependencies with Internet"            ON )
option(XMEMORY_CONTROL_FEATURE                                  "XMemory Control"                                         ON )


option(LINUX_X11_FEATURE                                        "Linux X11"                                               ON )
 
option(APPFLOW_FEATURE                                          "Application modules"                                     ON )
option(APPFLOW_EXTENDED_FEATURE                                 "Application Extended"                                    ON )  
option(APPFLOW_EXTENDED_APPLICATIONHEADER_FEATURE               "Application Extended Aplication Header"                  ON )  
option(APPFLOW_EXTENDED_APPLICATIONSTATUS_FEATURE               "Application Extended Aplication Status"                  ON )  
option(APPFLOW_EXTENDED_INTERNETSTATUS_FEATURE                  "Application Extended Internet Status"                    ON )  
option(APPFLOW_CHECKRESOURCESHARDWARE_FEATURE                   "Application Check Resources Hardware"                    ON )
option(APPFLOW_GRAPHICS_FEATURE                                 "Application Graphics"                                    ON )
option(APPFLOW_CONSOLE_FEATURE                                  "Application Console"                                     ON )  
option(APPFLOW_INTERNETSERVICES_FEATURE                         "Application Internet Services"                           ON )
option(APPFLOW_LOG_FEATURE                                      "Application Log"                                         ON )


option(APPFLOW_CFG_GENERAL_FEATURE                              "Application Flow CFG General"                            ON )  
option(APPFLOW_CFG_LOG_FEATURE                                  "Application Flow CFG LOG"                                ON )
option(APPFLOW_CFG_SCRIPTS_FEATURE                              "Application Flow Scripts List"                           ON )  

option(GRP_FEATURE                                              "Graphics"                                                ON )
option(GRP_BITMAP_FILE_BMP_FEATURE                              "Graphics Bitmap File BMP"                                ON )
option(GRP_BITMAP_FILE_JPG_FEATURE                              "Graphics Bitmap File JPG"                                ON )
option(GRP_BITMAP_FILE_PNG_FEATURE                              "Graphics Bitmap File PNG"                                ON )
option(GRP_BITMAP_FILE_TGA_FEATURE                              "Graphics Bitmap File TGA"                                ON )
option(GRP_VECTOR_FILE_DXF_FEATURE                              "Graphics Vector File DXF"                                ON )   
option(GRP_VECTOR_FILE_SVG_FEATURE                              "Graphics Vector File SVG"                                ON ) 
option(GRP_2D_FEATURE                                           "Graphics 2D"                                             ON )

option(INP_FEATURE                                              "Inputs"                                                  ON )

option(DIO_STREAMTLS_FEATURE                                    "Stream TLS"                                              ON )    
option(DIO_CAMERA_FEATURE                                       "Data Input/Output Camera"                                ON )
option(DIO_LOCATION_FEATURE                                     "Location API"                                            ON )
option(DIO_GPIO_FEATURE                                         "Data Input/Output GPIO"                                  ON )
option(DIO_STREAMUSB_FEATURE                                    "Stream USB"                                              ON )
option(DIO_MPSSE_FEATURE                                        "Data Input/Output MPSSE"                                 ON )
option(DIO_STREAMSPI_FEATURE                                    "Data Input/Output Stream SPI"                            ON )
option(DIO_STREAMMPSSESPI_FEATURE                               "Data Input/Output Stream MPSSE SPI"                      ON )
option(DIO_STREAMSPI_OLEDDISPLAY_SSD1306_FEATURE                "Data SPI OLED Display SSD1306"                           ON )
option(DIO_STREAMSPI_OLEDDISPLAY_SSD1331_FEATURE                "Data SPI OLED Display SSD1331"                           ON )
option(DIO_STREAMSPI_TFTDISPLAY_ST7789_FEATURE                  "Data SPI TFT Display ST7789"                             ON )
option(DIO_STREAMSPI_EPAPERDISPLAY_SSD1681_FEATURE              "Data SPI e-Paper Display SSD1681"                        ON ) 

option(SCRIPT_FEATURE                                           "Scripts"                                                 ON )
option(SCRIPT_G_FEATURE                                         "Script G Language"                                       ON )
option(SCRIPT_LUA_FEATURE                                       "Script LUA Language"                                     ON )
option(SCRIPT_JAVASCRIPT_FEATURE                                "Script Javascript Language"                              ON )
option(SCRIPT_LIB_SYSTEM_FEATURE                                "Script Lib System"                                       ON )    
option(SCRIPT_LIB_PROCESS_FEATURE                               "Script Lib Process"                                      ON )    
option(SCRIPT_LIB_LOG_FEATURE                                   "Script Lib Log"                                          ON )    
option(SCRIPT_LIB_CONSOLE_FEATURE                               "Script Lib Console"                                      ON ) 
option(SCRIPT_LIB_SCREEN_FEATURE                                "Script Lib Screen"                                       ON ) 
option(SCRIPT_LIB_INPUTSIMULATE_FEATURE                         "Script Lib Input Simulated"                              ON ) 

option(USERINTERFACE_FEATURE                                    "User Interace"                                           ON )
#option(USERINTERFACE_DEBUG_FEATURE                              "Debug User Interace"                                     ON )


# --------------------------------------------------------------------
# Config Application Macro

set(APP_CFG_DEVTESTS_CANVAS2D "-DAPPFLOW_CFG=DEVTESTS_CANVAS2D_CFG::GetInstance()")
add_definitions(${APP_CFG_DEVTESTS_CANVAS2D})


# --------------------------------------------------------------------
# Main CMakeList of GEN

include("${GEN_DIRECTORY}/Common/CMake/GEN_Main.cmake") 
                   
                   
# --------------------------------------------------------------------
# Directorys of the Application

set(APP_DIRECTORY_APPLICATION   "../Sources")
list(APPEND GEN_INCLUDES_DIR_LIST ${APP_DIRECTORY_APPLICATION})


# --------------------------------------------------------------------
# Source code of the Application

list(APPEND GEN_SOURCES_MODULES_LIST "${APP_DIRECTORY_APPLICATION}/DevTests_Canvas2D.cpp")
list(APPEND GEN_SOURCES_MODULES_LIST "${APP_DIRECTORY_APPLICATION}/DevTests_Canvas2D_CFG.cpp")


# --------------------------------------------------------------------
# End Proyect 

include("${GEN_DIRECTORY}/Common/CMake/GEN_End.cmake")
