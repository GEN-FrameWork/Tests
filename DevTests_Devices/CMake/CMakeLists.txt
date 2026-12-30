# --------------------------------------------------------------------
# DevTests_Devices : Developed Test Devices (include micros)
# GEN FrameWork
# --------------------------------------------------------------------

cmake_minimum_required(VERSION 3.16.0)

# --------------------------------------------------------------------
# PreProject

set(GEN_DIRECTORY "../../..") 

option(USE_CLANG_COMPILER_FEATURE                               "Use Clang Compiler"                                      ON)
include("${GEN_DIRECTORY}/Common/CMake/GEN_PreProject.cmake")

project(devtests_devices)

# --------------------------------------------------------------------
# features/Defines

option(DEBUG_FEATURE                                            "Debug mode"                                              ON )
option(XTRACE_FEATURE                                           "XTrace"                                                  ON )
option(XTRACE_NOINTERNET_FEATURE                                "No need for trace dependencies with Internet"            ON )
option(XMEMORY_CONTROL_FEATURE                                  "XMemory Control"                                         ON )

                                                                                                                        
option(LINUX_VISUALSTUDIO_CP1252_FEATURE                        "Linux CodePage Editor Visual Studio CP1252"              ON )   
                                        
option(DIO_FEATURE                                              "Data Input/Output"                                       ON ) 
option(DIO_STREAM_FEATURE                                       "Data Input/Output Stream"                                ON )
if("${TARGET}" STREQUAL "ESP32")
  option(DIO_STREAMTLS_FEATURE                                  "Stream TLS"                                              OFF)
else()
  option(DIO_STREAMTLS_FEATURE                                  "Stream TLS"                                              ON )
endif()
option(DIO_STREAMUART_FEATURE                                   "Data Input/Output Stream UART"                           ON )
option(DIO_STREAMUSB_FEATURE                                    "Data Input/Output Stream USB"                            ON )
option(DIO_GPIO_FEATURE                                         "GPIO"                                                    ON )

#option(DIO_GPIO_PCPARALLEL_FEATURE                              "Data Input/Output GPIO PC Parallel"                      ON )
    
option(DIO_STREAMI2C_FEATURE                                    "Stream I2C"                                              ON )
option(DIO_STREAMI2C_6AXISTRACKING_LSM303DLHC_FEATURE           "Stream I2C 6 axis tracking LSM303DLHC"                   ON )
option(DIO_STREAMI2C_6AXISTRACKING_BMI270_FEATURE               "Stream I2C 6 axis tracking BMI270"                       ON )
option(DIO_STREAMI2C_9AXISTRACKING_MPU9150_FEATURE              "Stream I2C 9 axis tracking MPU9150"                      ON )
option(DIO_STREAMI2C_ADDACONVERTER_PCF8591_FEATURE              "Stream I2C ADDA converter PCF8591"                       ON )
option(DIO_STREAMI2C_AIRQUALITY_CCS811_FEATURE                  "Stream I2C Air quality CCS811"                           ON )
option(DIO_STREAMI2C_EEPROM_24XXX_FEATURE                       "Stream I2C EEPROM 24XXX"                                 ON )
option(DIO_STREAMI2C_GPIO_MCP2317_FEATURE                       "Stream I2C GPIO MCP2317"                                 ON )
option(DIO_STREAMI2C_GPIO_PCF8574_FEATURE                       "Stream I2C GPIO PCF8574"                                 ON )
option(DIO_STREAMI2C_LIGHTSENSOR_TSL2561_FEATURE                "Stream I2C Light sensor TSL2561"                         ON )
option(DIO_STREAMI2C_OLEDDISPLAY_SSD1306_FEATURE                "Stream I2C OLED Display SSD1306"                         ON )
option(DIO_STREAMI2C_PWMCONTROLER_PCA9685_FEATURE               "Stream I2C PWM Controler PCA9685"                        ON )
option(DIO_STREAMI2C_TEMHUMSENSOR_AM2315_FEATURE                "Stream I2C Temperature Humidity Sensor AM2315"           ON )
option(DIO_STREAMI2C_TEMHUMSENSOR_SHT20_FEATURE                 "Stream I2C Temperature Humidity Sensor SHT20"            ON )
option(DIO_STREAMI2C_MONITORGAUGE_LTC2942_FEATURE               "Stream I2C Monitor Gauge LTC2942"                        ON )
option(DIO_STREAMI2C_BATTERYCHARGER_BQ24295_FEATURE             "Stream I2C Battery Charger BQ24295"                      ON )  
option(DIO_STREAMI2C_TOUCHSENSOR_AT42QT1060_FEATURE             "Stream I2C Touch Sensor AT42QT1060"                      ON )   
    
option(DIO_STREAMSPI_FEATURE                                    "Stream SPI"                                              ON )
option(DIO_STREAMSPI_GPIO_MCP23S17_FEATURE                      "Stream SPI GPIO MCP23S17"                                ON )
option(DIO_STREAMSPI_LCDDISPLAY_PCF8833_FEATURE                 "Stream SPI LCD Display PCF8833"                          ON )  
option(DIO_STREAMSPI_OLEDDISPLAY_SSD1306_FEATURE                "Stream SPI OLED Display SSD1306"                         ON )
option(DIO_STREAMSPI_OLEDDISPLAY_SSD1331_FEATURE                "Stream SPI OLED Display SSD1331"                         ON )
option(DIO_STREAMSPI_TFTDISPLAY_ILI9341_FEATURE                 "Stream SPI TFT Display ILI9341"                          ON )
option(DIO_STREAMSPI_TFTDISPLAY_ST7789_FEATURE                  "Stream SPI TFT Display ST7789"                           ON )
option(DIO_STREAMSPI_EPAPERDISPLAY_SSD1681_FEATURE              "Stream SPI e-Paper Display SSD1681"                      ON )
option(DIO_STREAMSPI_TOUCHSCREEN_STMPE610_FEATURE               "Stream SPI Touch Screen STMPE610"                        ON )
                                                                                                                          
option(DIO_LEDNEOPIXELWS2812B_FEATURE                           "Led Neopixel WS2812B"                                    ON )
                                                                                                                          
option(XEEPROMMEMORYMANAGER_FEATURE                             "EEPROM Memory Manager"                                   ON )
                                                                                                                          
option(APPFLOW_FEATURE                                          "Application Flow modules"                                ON )

# On PC the I2C and SPI tests can be assisted by an MPSSE cable.
if(WIN32 OR CMAKE_SYSTEM_NAME STREQUAL "Linux")
  option(DIO_MPSSE_FEATURE                                      "Data Input/Output MPSSE"                                 ON )
  option(DIO_STREAMMPSSEI2C_FEATURE                             "Data Input/Output Stream MPSSE I2C"                      ON )
  option(DIO_STREAMMPSSESPI_FEATURE                             "Data Input/Output Stream MPSSE SPI"                      ON )
endif()

# The classic ESP32 has no USB peripheral.
if("${TARGET}" STREQUAL "ESP32" AND ESP32_MCU_ESP32_FEATURE)
  set(DIO_STREAMUSB_FEATURE                                     OFF CACHE BOOL "Data Input/Output Stream USB"                FORCE)
endif()

# These tests use the NUCLEO-WB55 pin map and USB CDC. Select that board
# when no STM32 MCU was chosen.
if("${TARGET}" STREQUAL "STM32" AND DIO_STREAMUSB_FEATURE)
  if(NOT DEFINED STM32WB55_FEATURE AND NOT DEFINED STM32F072_FEATURE)
    set(STM32F072_FEATURE                                       OFF CACHE BOOL "MCU STM32F072"                               FORCE)
    set(STM32WB55_FEATURE                                       ON  CACHE BOOL "MCU STM32WB55"                               FORCE)
    set(STM32_BOARD_F072B_DISCO_FEATURE                         OFF CACHE BOOL "Board STM32F072B-DISCO"                      FORCE)
    set(STM32_BOARD_NUCLEO_WB55_FEATURE                         ON  CACHE BOOL "Board NUCLEO-WB55"                           FORCE)
  endif()
endif()

# ESP32 network and radio tests.
if("${TARGET}" STREQUAL "ESP32")
  option(DIO_WIFIMANAGERMODE_FEATURE                            "WiFi Manager Mode"                                       ON )
  option(DIO_STREAMWIFI_FEATURE                                 "Stream WiFi"                                             ON )
  option(DIO_STREAMTCPIP_FEATURE                                "Stream TCPIP"                                            ON )
  option(DIO_STREAMUDP_FEATURE                                  "Stream UDP"                                              ON )
  option(DIO_STREAMICMP_FEATURE                                 "Stream ICMP"                                             ON )
  option(DIO_PING_FEATURE                                       "Ping"                                                    ON )
  option(DIO_STREAMBLUETOOTHLE_FEATURE                          "Stream Bluetooth LE"                                     ON )
  if(ESP32_MCU_ESP32_FEATURE)
    option(DIO_STREAMBLUETOOTH_FEATURE                          "Stream Bluetooth"                                        ON )
  endif()
endif()


# --------------------------------------------------------------------
# Main CMakeList of GEN

include("${GEN_DIRECTORY}/Common/CMake/GEN_Main.cmake")

if(COMPILE_FOR_STM32 AND NOT STM32_BOARD_NUCLEO_WB55_FEATURE)
  message(FATAL_ERROR "[ GEN STM32 ] DevTests_Devices uses NUCLEO-WB55.")
endif()

                     
# --------------------------------------------------------------------
# Directorys of the Application

set(APP_DIRECTORY_APPLICATION   "../Sources")
list(APPEND GEN_INCLUDES_DIR_LIST ${APP_DIRECTORY_APPLICATION})


# --------------------------------------------------------------------
# Source code of the Application

list(APPEND GEN_SOURCES_MODULES_LIST "${APP_DIRECTORY_APPLICATION}/DevTests_Devices.cpp")

if(${CMAKE_SYSTEM_NAME} MATCHES "Windows")

  list(APPEND GEN_SOURCES_MODULES_LIST "${APP_DIRECTORY_APPLICATION}/DevTests_Devices_WindowsPlatform.cpp")

endif()

if(${CMAKE_SYSTEM_NAME} MATCHES "Linux")  

  list(APPEND GEN_SOURCES_MODULES_LIST "${APP_DIRECTORY_APPLICATION}/DevTests_Devices_LinuxPlatform.cpp")

endif()

if(COMPILE_FOR_STM32)

  list(APPEND GEN_SOURCES_MODULES_LIST "${APP_DIRECTORY_APPLICATION}/DevTests_Devices_STM32Platform.cpp")

endif()

if(COMPILE_FOR_ESP32)

  list(APPEND GEN_SOURCES_MODULES_LIST "${APP_DIRECTORY_APPLICATION}/DevTests_Devices_ESP32Platform.cpp")

endif()


# --------------------------------------------------------------------
# End Proyect 

include("${GEN_DIRECTORY}/Common/CMake/GEN_End.cmake")


