/**-------------------------------------------------------------------------------------------------------------------
*
* @file       APP_GEN_Defines.h
*
* @class      APP_GEN_DEFINES
* @brief      GEN defines of the test application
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
#pragma once

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/


/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

#ifdef HW_STM32

  #ifndef MICROCONTROLLER
  #define MICROCONTROLLER
  #endif

  #ifndef XTRACE_ACTIVE
  #define XTRACE_ACTIVE
  #endif
  //#define XMEMORY_CONTROL_ACTIVE

  #ifndef XEEPROMMEMORYMANAGER_ACTIVE
  #define XEEPROMMEMORYMANAGER_ACTIVE
  #endif

  #ifndef DIO_ACTIVE
  #define DIO_ACTIVE
  #endif
  #define DIOGPIO_ACTIVE
  #define DIOUART_ACTIVE
  //#define DIOUSB_ACTIVE
  #define DIOI2C_ACTIVE
  #define DIOSPI_ACTIVE

  #define DIOLEDNEOPIXELWS2812B_ACTIVE

  #ifndef APPFLOW_ACTIVE
  #define APPFLOW_ACTIVE
  #endif

#endif


/*---- CLASS ---------------------------------------------------------------------------------------------------------*/


/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/


