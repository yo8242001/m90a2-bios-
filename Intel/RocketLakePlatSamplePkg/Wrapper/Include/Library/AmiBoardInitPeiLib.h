//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2016, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************

//*************************************************************************
// $Header:
//
// $Revision:
//
// $Date:
//*************************************************************************
/** @file AmiBoardInitPeiLib.h
    This file contains code for Board initialization library function 
    header file, define all AMI Board initialization Function prototype in this file.
**/
//*************************************************************************

#ifndef __AMI_BOARDINIT_PEI_LIB_H__ // To Avoid this header get compiled twice
#define __AMI_BOARDINIT_PEI_LIB_H__

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
  STYLE_1 = 0x1,
  STYLE_2 = 0x2,
  STYLE_UNKNOWN = 0xFF
} AMI_GPIO_PROGRAM_STYLE;

EFI_STATUS AmiBoardInitPreMem (
    VOID
);

EFI_STATUS AmiAdjustOemGpioConfig (
    VOID
);

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif // End of __AMI_BOARDINIT_PEI_LIB_H__

//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2016, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
