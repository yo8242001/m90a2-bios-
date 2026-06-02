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
//**********************************************************************

/** @file GuncFmpUpdFw.h
    Header file of the Cusotmer or Generic FMP Device Update
**/

#ifndef __GNC_FMP_UPD_FW_INFO_H__
#define __GNC_FMP_UPD_FW_INFO_H__

/**
  The porting E-Link function of EZFMPUPD_OEM_FUNCTIONS.
  This function that OEM/Customer can add their device FMP update

  @param   ImageBuf                 Pointer of Setup file browser choose file data buffer
  @param   ImageSize                File data buffer size
  @param   LoadIntBindFmpDrv        The flag, it indicate load the internal FMP UEFI driver.

  @retval  EFI_SUCCESS              Function Success.
  @retval  others                   Status of function { LocateHandleBuffer(), HandleProtocol(), {EFI_FIRMWARE_MANAGEMENT_PROTOCOL}, ShowSetupMsgBox() }
 */
EFI_STATUS
EFIAPI
SetFmpFmpFwUpdProc(
    UINT8*      ImageBuf,
    UINTN       ImageSize,
    BOOLEAN     LoadIntBindFmpDrv
);

#endif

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
//**********************************************************************
