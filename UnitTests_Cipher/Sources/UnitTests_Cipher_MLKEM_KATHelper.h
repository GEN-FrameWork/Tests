/**-------------------------------------------------------------------------------------------------------------------
*
* @file       UnitTests_Cipher_MLKEM_KATHelper.h
*
* @brief      Hex helpers for FIPS 203 ML-KEM known-answer tests
* @ingroup    TESTS
*
* @copyright  EndoraSoft. All rights reserved.
*
* --------------------------------------------------------------------------------------------------------------------*/
#pragma once

#include "XBuffer.h"

#include <string.h>

static inline int UNITTESTS_CIPHER_MLKEM_HexNibble(char c)
{
  if((c >= '0') && (c <= '9')) return c - '0';
  if((c >= 'A') && (c <= 'F')) return c - 'A' + 10;
  if((c >= 'a') && (c <= 'f')) return c - 'a' + 10;
  return -1;
}


static inline bool UNITTESTS_CIPHER_MLKEM_HexToBuffer(const char* hex, XBUFFER& out)
{
  out.Delete();
  if(!hex) return false;

  XDWORD length = (XDWORD)strlen(hex);
  if(length & 1) return false;

  for(XDWORD c=0; c<length; c+=2)
    {
      int high = UNITTESTS_CIPHER_MLKEM_HexNibble(hex[c]);
      int low  = UNITTESTS_CIPHER_MLKEM_HexNibble(hex[c+1]);
      if((high < 0) || (low < 0)) return false;
      if(!out.Add((XBYTE)((high << 4) | low))) return false;
    }

  return true;
}
