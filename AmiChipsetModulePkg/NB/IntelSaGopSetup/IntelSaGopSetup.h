//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file IntelSaGopSetup.h
    GOP Specific Setup Variables and Structures

**/

#ifndef _NB_GOP_PLATFORM_DATA_H_
#define _NB_GOP_PLATFORM_DATA_H_
#ifdef __cplusplus
extern "C" {
#endif

#pragma pack(1)

  typedef struct _NB_GOP_PLATFORM_DATA
  {
    UINT8   BrightnessAvailable;
    UINT8   GopBistAvailable;
  } NB_GOP_PLATFORM_DATA;

#pragma pack()

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif

