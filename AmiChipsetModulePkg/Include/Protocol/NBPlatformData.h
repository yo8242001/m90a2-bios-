//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file NBPlatformData.h
    NB Specific Setup Variables and Structures

**/

#ifndef _NB_PLATFORM_DATA_H_
#define _NB_PLATFORM_DATA_H_
#ifdef __cplusplus
extern "C" {
#endif

#pragma pack(1)

typedef struct _NB_PLATFORM_DATA
{
  UINT8  PlatformFlavor;
  UINT8  PlatformType;
  UINT8  BoardType;
  UINT8  IGFXCapability;
  UINT8  IGFXAvailable;
  UINT8  IGFXGopAvailable;
  UINT8  PegAvailable;
  UINT8  VTdAvailable;
  UINT8  UserBoard;
  UINT16 CpuFamilyModel;
  UINT16 CpuExtendedFamilyModel;
  UINT8  CpuStepping;
} NB_PLATFORM_DATA;

#pragma pack()

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif

