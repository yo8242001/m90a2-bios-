//***********************************************************************
//***********************************************************************
//**                                                                   **
//**        (C)Copyright 1985-2014, American Megatrends, Inc.          **
//**                                                                   **
//**                       All Rights Reserved.                        **
//**                                                                   **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093         **
//**                                                                   **
//**                       Phone: (770)-246-8600                       **
//**                                                                   **
//***********************************************************************
//***********************************************************************

/** @file 
OemSetup.h

Header file for the OemSetup

*/

#ifndef _EFI_OEMSETUP_H_
#define _EFI_OEMSETUP_H_
#ifdef __cplusplus
extern "C" {
#endif

VOID OEMSETUPEntry (IN VOID *Buffer, IN OUT UINT8 *pOFBDDataHandled);

//Lenovo_eModule_Files_Override Start
EFI_STATUS
LemOfbdStoreSetupFunction();

EFI_STATUS
LemOfbdReStoreSetupFunction();
//Lenovo_eModule_Files_Override End

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif

//**********************************************************************//
//**********************************************************************//
//**                                                                  **//
//**        (C)Copyright 1985-2014, American Megatrends, Inc.         **//
//**                                                                  **//
//**                       All Rights Reserved.                       **//
//**                                                                  **//
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **//
//**                                                                  **//
//**                       Phone: (770)-246-8600                      **//
//**                                                                  **//
//**********************************************************************//
//**********************************************************************//
