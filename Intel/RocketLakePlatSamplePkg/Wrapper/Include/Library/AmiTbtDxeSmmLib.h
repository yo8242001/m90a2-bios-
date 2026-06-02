//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.            **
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

/** @file AmiTbtDxeSmmLib.h
  Provide function to resource adjustment and update PCI_DEV_INFO after PCI Bus assigning resource.

**/

#include <Efi.h>
#include <Token.h>
#include <AmiLib.h>
#include <PciBus.h>
#include <AmiDxeLib.h>
#include <AmiCspLib.h>
#include <Library/TbtCommonLib.h>
#include <Library/DTbtCommonLib.h>


#ifndef __AMITBTDXESMMLIB_H__
#define __AMITBTDXESMMLIB_H__

#ifdef __cplusplus
extern "C" {
#endif


VOID TbtDxeInvokeSmiHandler();

#ifdef __cplusplus
}
#endif

#endif
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
