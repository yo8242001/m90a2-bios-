//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file MultipleVBiosVbtLib.h
    This header file define multiple VBIOS and VBT library
    functions and the necessary structures

*/
#ifndef  __MULTIPLE_VBIOS_VBT_LIB_H__   //To Avoid this header get compiled twice
#define  __MULTIPLE_VBIOS_VBT_LIB_H__

EFI_STATUS
UpdatePcdIntelVBiosVbtFileGuid (
  IN EFI_GUID   VbiosFileGuid,
  IN EFI_GUID   VbtFileGuid
);

#endif // __MULTIPLE_VBIOS_VBT_LIB_H__

