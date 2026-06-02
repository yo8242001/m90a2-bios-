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
OemPwdCk.h

Header file for the OemPwdCk

*/

#ifndef _EFI_OEMPWDCK_H_
#define _EFI_OEMPWDCK_H_
#ifdef __cplusplus
extern "C" {
#endif
//Type code 52
//Lenovo_eModule_Files_Override Start
//#define OFBD_TC_DEV_OPC_GET     BIT02
//#define OFBD_TC_DEV_OPC_CHECK   BIT03
//Lenovo_eModule_Files_Override End

//Type code 52  Get Check Status 
//EIP498056:Add check function about MFGdone and password end
#define OFBD_TC_SCE_GET         BIT02
#define OFBD_TC_SCE_CHECK       BIT03
#define OFBD_TC_SCE_GET_MFG_FLAG BIT04      //(Inv)(EIP515715)+
//EIP498056:Add check function about MFGdone and password end

/// Type Code 52 Return Status
#define OEM_RS_PC_MFG_FLAG          BIT03   //(Inv)(EIP515715)+


VOID OEMPWDCKEntry (IN VOID *Buffer, IN OUT UINT8 *pOFBDDataHandled);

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
