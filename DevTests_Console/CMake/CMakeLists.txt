# --------------------------------------------------------------------
# DevTests_Console : Develped Tests (Console mode)
# GEN FrameWork.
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

project(devtests_console)

# --------------------------------------------------------------------
# Activate features/Defines

option(DEBUG_FEATURE                                            "Debug mode"                                              ON )
option(XMEMORY_CONTROL_FEATURE                                  "XMemory Control"                                         ON )
option(XTRACE_FEATURE                                           "XTrace"                                                  ON )
option(XTRACE_NOINTERNET_FEATURE                                "No need for trace dependencies with the Internet"        ON )
option(XTRACE_SERVER_UDP_FEATURE                                "XTrace receive server UDP"                               ON )
option(XTRACE_SERVER_UART_FEATURE                               "XTrace receive server UART"                              ON )
option(XTRACE_SERVER_WINDOWSMSG_FEATURE                         "XTrace receive server Windows WM_COPYDATA"                ON )
option(XFEEDBACK_CONTROL_FEATURE                                "XFeedback Control"                                       ON )  


option(LINUX_X11_FEATURE                                        "Linux X11"                                               ON )

option(XTHREADCOLLECTED_FEATURE                                 "Thread Collected"                                        ON )

option(ANONYMOUS_MODE_FEATURE                                   "Activate Anonymous mode"                                 false )
    
option(XSHAREDMEMORYMANAGER_FEATURE                             "Shared Memory Manager"                                   ON )
option(XPROCESSMANAGER_FEATURE                                  "Process Manager"                                         ON )
option(XLICENSE_FEATURE                                         "License functions"                                       ON )
    
option(XSERIALIZABLE_BINARY_FEATURE                             "Serializable Binary"                                     ON )
option(XSERIALIZABLE_MSGPACK_FEATURE                            "Serializable MessagePack"                                ON )
option(XSERIALIZABLE_JSON_FEATURE                               "Serializable JSON"                                       ON )
option(XSERIALIZABLE_XML_FEATURE                                "Serializable XML"                                        ON )
option(XASN1_FEATURE                                            "ANS.1 / XBER support"                                    ON )
    
option(XFILE_HEX_FEATURE                                        "XFile HEX format"                                        ON )  
option(XFILE_DFU_FEATURE                                        "XFile DFU format"                                        ON )  
option(XFILE_RIFF_FEATURE                                       "XFile RIFF format"                                       ON ) 
option(XFILE_ZIP_FEATURE                                        "XFile Zip format"                                        ON )
option(XFILE_XML_FEATURE                                        "XFile Zip format"                                        ON )
    
option(HASH_FEATURE                                             "Hash"                                                    ON )
option(HASH_CRC16_FEATURE                                       "Hash CRC16"                                              ON )  
option(HASH_CKS16_FEATURE                                       "Hash CKS16"                                              ON )  
option(HASH_CRC32_FEATURE                                       "Hash CRC32"                                              ON )
option(HASH_MD5_FEATURE                                         "Hash MD5"                                                ON )
option(HASH_SHA1_FEATURE                                        "Hash SHA1"                                               ON )    
option(HASH_SHA2_FEATURE                                        "Hash SHA2"                                               ON )
option(HASH_COMP128V1_FEATURE                                   "Hash COMP128V1"                                          ON )
option(HASH_WHIRLPOOL_FEATURE                                   "Hash Whirlpool"                                          ON )  

option(HASH_HMAC_FEATURE                                        "Hash HMAC"                                               ON )

option(CIPHER_SYMMETRIC_FEATURE                                 "Cipher Symetric"                                         ON )
option(CIPHER_SYMMETRIC_DES_FEATURE                             "Cipher Symetric DES"                                     ON )
option(CIPHER_SYMMETRIC_AES_FEATURE                             "Cipher Symetric AES"                                     ON )
option(CIPHER_SYMMETRIC_AESGCM_FEATURE                          "Cipher Symetric AES GCM"                                 ON )
option(CIPHER_SYMMETRIC_BLOWFISH_FEATURE                        "Cipher Symetric BlowFish"                                ON )

option(CIPHER_HKDF_FEATURE                                      "Cipher Symetric HKDF"                                    ON )

option(CIPHER_ASYMMETRIC_FEATURE                                "Cipher Asymetric"                                        ON ) 
option(CIPHER_ASYMMETRIC_FILEKEY_GFK                            "Cipher Asymetric File Key (.Gen Key File)"               ON ) 
option(CIPHER_ASYMMETRIC_FILEKEY_PEM                            "Cipher Asymetric File Key (.PEM)"                        ON ) 
option(CIPHER_ASYMMETRIC_RSA_FEATURE                            "Cipher Asymetric RSA"                                    ON ) 
option(CIPHER_ASYMMETRIC_ED25519_FEATURE                        "Cipher Asimetric Ed25519"                                ON )
option(CIPHER_ASYMMETRIC_MLKEM768_FEATURE                       "Cipher Asimetric ML-KEM-768"                             ON )
option(CIPHER_ASYMMETRIC_MLKEM1024_FEATURE                      "Cipher Asimetric ML-KEM-1024"                            ON )
option(CIPHER_ASYMMETRIC_MLDSA44_FEATURE                        "Cipher Asimetric ML-DSA-44"                              ON )
option(CIPHER_ASYMMETRIC_MLDSA65_FEATURE                        "Cipher Asimetric ML-DSA-65"                              ON )
option(CIPHER_ASYMMETRIC_MLDSA87_FEATURE                        "Cipher Asimetric ML-DSA-87"                              ON )
option(CIPHER_ASYMMETRIC_SLHDSA_FEATURE                         "Cipher Asimetric SLH-DSA-SHA2-128s"                      ON )
option(CIPHER_ASYMMETRIC_X25519_FEATURE                         "Cipher Asimetric ECDSA X25519"                           ON ) 

        
option(DIO_FEATURE                                              "Data Input/Output"                                       ON ) 
option(DIO_STREAMUART_FEATURE                                   "Data Input/Output Stream UART"                           ON )
option(DIO_STREAMBLUETOOTH_FEATURE                              "Data Input/Output Stream Bluetooth"                      ON )
option(DIO_STREAMBLUETOOTHLE_FEATURE                            "Data Input/Output Stream Bluetooth LE"                   ON )
option(DIO_STREAMTCPIP_FEATURE                                  "Stream TCPIP"                                            ON )
option(DIO_STREAMWIFI_FEATURE                                   "Data Input/Output Stream Wifi"                           ON )
option(DIO_CHECKCONNECTIONS_FEATURE                             "Check Connections"                                       ON )
option(DIO_NETWORKTIMEPROTOCOL_FEATURE                          "Network Time Protocol"                                   ON )
option(DIO_DYNDNS_FEATURE                                       "DynDNS"                                                  ON )
option(DIO_SCRAPERWEB_PUBLICIP_FEATURE                          "Scraper Web Public IP"                                   ON )
option(DIO_SCRAPERWEB_GEOLOCATIONIP_FEATURE                     "Scraper Web Geolocation IP"                              ON )
option(DIO_SCRAPERWEB_WEATHER_FEATURE                           "Scraper Web Weather"                                     ON )
option(DIO_SCRAPERWEB_TRANSLATION_FEATURE                       "Scraper Web Translation"                                 ON )
option(DIO_SCRAPERWEB_MACMANUFACTURER_FEATURE                   "Scraper Web MAC Manufacturer"                            ON )
option(DIO_SCRAPERWEB_USERAGENTID_FEATURE                       "Scraper Web User Agent ID"                                ON )
option(SCRIPT_LUA_FEATURE                                       "Lua script interpreter"                                  ON )
option(SCRIPT_JAVASCRIPT_FEATURE                                "JavaScript interpreter"                                  ON )
option(DIO_GPIO_FEATURE                                         "Data Input/Output GPIO"                                  ON )
option(DIO_STREAMI2C_FEATURE                                    "Data Input/Output Stream I2C"                            ON )
option(DIO_STREAMI2C_GPIO_MCP2317_FEATURE                       "Data I2C GPIO MCP2317"                                   ON )
option(DIO_STREAMI2C_TEMHUMSENSOR_AM2315_FEATURE                "Stream I2C Temperature Humidity Sensor AM2315"           ON )
option(DIO_STREAMSPI_FEATURE                                    "Data Input/Output Stream SPI"                            ON )
option(DIO_STREAMSPI_GPIO_MCP23S17_FEATURE                      "Data SPI GPIO MCP23S17"                                  ON )
option(DIO_SPI_GPIO_MCP23S17_FEATURE                            "Data SPI GPIO MCP23S17"                                  ON )   
option(DIO_ATCMD_FEATURE                                        "AT Commands"                                             ON )
option(DIO_WAKEONLAN_FEATURE                                    "Data Input/Output WakeON Lan"                            ON )
option(DIO_MPSSE_FEATURE                                        "Data Input/Output MPSSE"                                 ON )     
option(DIO_STREAMMPSSEI2C_FEATURE                               "Data Input/Output Stream MPSSE I2C"                      ON )
option(DIO_STREAMMPSSESPI_FEATURE                               "Data Input/Output Stream MPSSE SPI"                      ON )
option(DIO_ALERTS_FEATURE                                       "Data Input/Output Alerts"                                ON )  
option(DIO_ONOTIFICATIONS_MANAGER_FEATURE                       "Notifications Nanager"                                   ON )
option(DIO_WIFIMANAGERMODE_FEATURE                              "Data Input/Output Wifi Manager Mode"                     ON ) 
option(DIO_SNMP_FEATURE                                         "SNMP (Simple Network Management Protocol)"               ON )
option(DIO_MODBUSCLIENT_FEATURE                                 "Data Input/Output ModBus Client (UART/TCPIP)"            ON )
option(DIO_IEC60870_5_FEATURE                                   "DIO IEC 60870-5"                                         ON )
option(DIO_BUSPIRATE_FEATURE                                    "Data Input/Output Bus Pirate 4.0"                        ON )
option(DIO_LEDNEOPIXELWS2812B_FEATURE                           "Led Neopixel WS2812B"                                    ON )
option(DIO_CAMERA_FEATURE                                       "Data Input/Output Camera"                                ON )

option(GRP_FEATURE                                              "Graphics (needed for MP4 camera record)"                 ON )
option(GRP_DIRECTBUFFER_FEATURE                                 "Graphics: force direct buffer (no ANGLE/GLES)"            ON )
option(GRP_2D_FEATURE                                           "Graphics 2D (AGG bitmaps)"                               ON )
option(APPFLOW_GRAPHICS_FEATURE                                 "Application Flow Graphics (screen link)"                 ON )
option(GRP_BITMAP_FILE_BMP_FEATURE                              "Graphics Bitmap File BMP"                                ON )
option(GRP_BITMAP_FILE_JPG_FEATURE                              "Graphics Bitmap File JPG"                                ON )
option(GRP_BITMAP_FILE_PNG_FEATURE                              "Graphics Bitmap File PNG"                                ON )
option(GRP_BITMAP_FILE_TGA_FEATURE                              "Graphics Bitmap File TGA"                                ON )
option(GRP_VIDEO_FILE_AVI_FEATURE                               "Graphics Video File AVI"                                 ON )
option(GRP_VIDEO_FILE_MP4_FEATURE                               "Graphics Video File MP4 (requires FFmpeg)"               ON )
option(THIRDPARTYLIBRARIES_AGG_FEATURE                          "AGG Anti-Grain Geometry Graphics 2D library"             ON )
option(DIO_PROTOCOL_CLI_BUS_FEATURE                             "Data Input/Output Protocol in CLI Bus"                   ON )
#option(DIO_PCAP_FEATURE                                         "Data Input/Output Cap"                                   ON )
#option(DIO_IEC60870_5_FEATURE                                   "IEC60870_5 Protocol"                                     ON ) 
option(DIO_DNSPROTOCOL_MITM_SERVER                              "DNS Protocol Man in the Middle Server"                   ON )
option(DIO_DYNDNS_FEATURE                                       "DynDNS"                                                  ON )
option(DIO_WEBSERVER_RESOLVEENDPOINT_FEATURE                    "Web Server Resolved End Point"                           ON )
option(DIO_SCRAPERWEB_PUBLICIP_FEATURE                          "Scraper Web Public IP"                                   ON )
option(DIO_SCRAPERWEB_GEOLOCATIONIP_FEATURE                     "Scraper Web Geolocation IP"                              ON )
option(DIO_SCRAPERWEB_WEATHER_FEATURE                           "Scraper Web Weather"                                     ON )
option(DIO_SCRAPERWEB_TRANSLATION_FEATURE                       "Scraper Web Translation"                                 ON )
option(DIO_SCRAPERWEB_MACMANUFACTURER_FEATURE                   "Scraper Web MAC Manufacturer"                            ON )
option(DIO_SCRAPERWEB_USERAGENTID_FEATURE                       "Scraper Web User Agent ID"                                ON )
option(DIO_COREPROTOCOL_FEATURE                                 "Core Protocol"                                           ON )

option(SCRIPT_G_FEATURE                                         "G script interpreter"                                    ON )
option(SCRIPT_LUA_FEATURE                                       "Lua script interpreter"                                  ON )
option(SCRIPT_JAVASCRIPT_FEATURE                                "JavaScript interpreter"                                  ON )
    

#option(DIO_STREAMSPI_LCDDISPLAY_PCF8833_FEATURE                 "Data SPI LCD Display PCF8833"                            ON )  
#option(DIO_STREAMSPI_OLEDDISPLAY_SSD1306_FEATURE                "Data SPI OLED Display SSD1306"                           ON )
option(DIO_STREAMSPI_OLEDDISPLAY_SSD1331_FEATURE                "Data SPI OLED Display SSD1331"                           ON )
#option(DIO_STREAMSPI_TFTDISPLAY_ILI9341_FEATURE                 "Data SPI TFT Display ILI9341"                            ON )
#option(DIO_STREAMSPI_TFTDISPLAY_ST7789_FEATURE                  "Data SPI TFT Display ST7789"                             ON )
#option(DIO_STREAMSPI_TOUCHSCREEN_STMPE610_FEATURE               "Data SPI Touch Screen STMPE610"                          ON )
    
#option(INP_FEATURE                                              "Inputs"                                                  ON )
#option(INP_SIMULATE_FEATURE                                     "Inputs Simulate"                                         ON )
#option(INP_CAPTURE_FEATURE                                      "Inputs Capture"                                          ON )
    
#option(SND_FEATURE                                              "Sound"                                                   ON )
#option(SND_FILE_WAV_FEATURE                                     "Sound WAV file"                                          ON )
#option(SND_FILE_OGG_FEATURE                                     "Sound OGG file"                                          ON )
    
option(APPFLOW_FEATURE                                          "Application Flow modules"                                ON )
option(APPFLOW_EXTENDED_FEATURE                                 "Application Flow Extended"                               ON )  
option(APPFLOW_EXTENDED_APPLICATIONHEADER_FEATURE               "Application Flow Extended Aplication Header"             ON )
option(APPFLOW_EXTENDED_APPLICATIONSTATUS_FEATURE               "Application Flow Extended Aplication Status"             ON )  
option(APPFLOW_CONSOLE_FEATURE                                  "Application Flow Console"                                ON )
option(APPFLOW_LOG_FEATURE                                      "Application Flow Log"                                    ON )
option(APPFLOW_INTERNETSERVICES_FEATURE                         "Application Flow Internet Services"                      ON )
option(APPFLOW_EXTENDED_INTERNETSTATUS_FEATURE                  "Application Flow Extended Internet Status"               ON )  
option(APPFLOW_CHECKRESOURCESHARDWARE_FEATURE                   "Application Flow Check Resources Hardwar"                ON )
option(APPFLOW_ALERTS_FEATURE                                   "Application Flow Alerts"                                 ON )
                                                                             
option(APPFLOW_CFG_GENERAL_FEATURE                              "Application Flow CFG General"                            ON )  
option(APPFLOW_CFG_LOG_FEATURE                                  "Application Flow CFG LOG"                                ON )
option(APPFLOW_CFG_INTERNETSERVICES_FEATURE                     "Application Flow CFG Internet services"                  ON )      
option(APPFLOW_CFG_DYNDNSMANAGER_FEATURE                        "Application Flow CFG DynDNS Manager"                     ON )
option(APPFLOW_CFG_CHECKRESOURCESHARDWARE_FEATURE               "Application Flow CFG Check Resorces HW"                  ON )  
option(APPFLOW_CFG_DNSRESOLVER_FEATURE                          "Application Flow CFG DNS "                               ON )  
option(APPFLOW_CFG_ALERTS_FEATURE                               "Application Flow CFG Alerts"                             ON )  
option(APPFLOW_CFG_DIOLOCATION_FEATURE                          "Application Flow CFG Location"                           ON )  

option(XID_IBAN_FEATURE                                         "IBAN (International Bank Account Number)"                ON )
     

# --------------------------------------------------------------------
# Compile Selection
include("${GEN_DIRECTORY}/Common/CMake/Main/GEN_Main_Platform-Compiler.cmake") 


if(COMPILE_FOR_WINDOWS)   
    
  option(WINDOWS_XVIRTUALDESKTOPMANAGER_FEATURE                 "Windows Virtual Desktop Manager"                         ON )
  option(WINDOWS_XWINGET_FEATURE                                "Windows Winget API"                                      ON )
      
endif()   
    
    
if(COMPILE_FOR_LINUX)   
    
  #option(LINUX_DIO_DBUS_FEATURE                                 "Linux DBus"                                              ON ) 
  option(LINUX_DIO_NETWORKMANAGER_FEATURE                       "Linux Network Manager"                                   ON )
    
endif()


# --------------------------------------------------------------------
# Config Application Macro

set(APP_CFG_DEVTESTS_CONSOLE "-DAPPFLOW_CFG=DEVTESTS_CONSOLE_CFG::GetInstance()")
add_definitions(${APP_CFG_DEVTESTS_CONSOLE})


# --------------------------------------------------------------------
# Main CMakeList of GEN

include("${GEN_DIRECTORY}/Common/CMake/GEN_Main.cmake") 

                        
# --------------------------------------------------------------------
# Directorys of the Application

set(APP_DIRECTORY_APPLICATION   "../Sources")
list(APPEND GEN_INCLUDES_DIR_LIST ${APP_DIRECTORY_APPLICATION})


# --------------------------------------------------------------------
# Source code of the Application 

list(APPEND GEN_SOURCES_MODULES_LIST "${GEN_DIRECTORY_SOURCES_DATAIO_DRIVERS}/DIOPiFace.cpp")   
list(APPEND GEN_SOURCES_MODULES_LIST "${GEN_DIRECTORY_SOURCES_DATAIO_DRIVERS}/DIOTemHumSensorAM2301.cpp")  
list(APPEND GEN_SOURCES_MODULES_LIST "${GEN_DIRECTORY_SOURCES_DATAIO_STREAMS}/DIOStreamUDPAcknowledge.cpp") 
list(APPEND GEN_SOURCES_MODULES_LIST "${GEN_DIRECTORY_SOURCES_DATAIO_PROTOCOLS}/DIOModBusElectricMeter.cpp")      
list(APPEND GEN_SOURCES_MODULES_LIST "${GEN_DIRECTORY_SOURCES_DATAIO}/DIOXTraceInterStreams.cpp")
 
list(APPEND GEN_SOURCES_MODULES_LIST "${APP_DIRECTORY_APPLICATION}/DevTests_Console.cpp")
list(APPEND GEN_SOURCES_MODULES_LIST "${APP_DIRECTORY_APPLICATION}/DevTests_Console_CFG.cpp")

if(COMPILE_FOR_WINDOWS)

  list(APPEND GEN_SOURCES_MODULES_LIST "${APP_DIRECTORY_APPLICATION}/DevTests_Console_WindowsPlatform.cpp")

endif()

if(COMPILE_FOR_LINUX)  

  list(APPEND GEN_SOURCES_MODULES_LIST "${APP_DIRECTORY_APPLICATION}/DevTests_Console_LinuxPlatform.cpp")

endif()


# --------------------------------------------------------------------
# End Proyect 

include("${GEN_DIRECTORY}/Common/CMake/GEN_End.cmake")

if(MSVC)
  target_link_options(${CMAKE_PROJECT_NAME} PRIVATE "/ENTRY:wmainCRTStartup")
endif()

