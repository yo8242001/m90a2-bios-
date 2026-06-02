//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
/** @file 
MeInterface.c

This is the fake ME flash function file for AARCH64.

*/
//---------------------------------------------------------------------------
// Include Files
//---------------------------------------------------------------------------

#include <Efi.h>

#include <Protocol/AmiAfuProtocol.h>

#include "../basictypes.h"

/**
    MERF_Check()
    
    This function checks if ME is supported.
    
    @param VOID
    
    @retval EFI_STATUS
*/
EFI_STATUS MERF_Check()
{
    return ERROR_ME_UNSUPPORT;
}

BOOLEAN MER_GetBlkInfo(BYTE Type, DWORD* pStartAddress, DWORD* pBlockSize)
{
    return FALSE;
}
//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
