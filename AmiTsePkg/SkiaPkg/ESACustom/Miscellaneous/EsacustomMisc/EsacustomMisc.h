//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
//**                                                             **//
//**         (C)Copyright 2018, American Megatrends, Inc.        **//
//**                                                             **//
//**                     All Rights Reserved.                    **//
//**                                                             **//
//**   5555 Oakbrook Pkwy, Building 200,Norcross, 	             **//
//**					Georgia 30093  					         **//
//**                                                             **//
//**                     Phone (770)-246-8600                    **//
//**                                                             **//
//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
//<AMI_FHDR_START>
//----------------------------------------------------------------------------
//
// Name:		ESACustomMisc.h
//
// Description:	
//
//----------------------------------------------------------------------------
//<AMI_FHDR_END>
#ifndef __ESACUSTOMMISC_H__
#define __ESACUSTOMMISC_H__



#if defined(__cplusplus)
extern "C"
{
#endif


UINT8 GetESABootOrderLayoutType();
BOOLEAN IsLEMKeyboardLayoutProtocolSupport();
UINTN ESACustom_GetKeyboardLayoutPlacedPageId();
UINTN ESACustom_GetKeyboardLayoutQuestionId();
EFI_STATUS ESACustom_LEMKBLProtocolLenovoGetSetupKeyboardLayout(UINT16 *SetupKeyboardSelection);
EFI_STATUS ESACustom_LEMKBLProtocolSetKeyboardLayout(UINT16 NewSelection, UINT16 *OldSelection);

int GetSystemSummaryFormId(void); //Returns SYSTEM_SUMMARY_FORM_ID value from AutoId.h

UINT8 ESACustom_GetLenovoDiagnosticsOptionState();  //Return Normal=0, Disabled=1, Hidden=2
UINT8 ESACustom_GetAssetInformationOptionState();  // Return Normal=0, Disabled=1, Hidden=2
UINT8 ESACustom_GetSecureWipeOptionState();  // Return Normal=0, Disabled=1, Hidden=2
EFI_STATUS ESACustom_LaunchLenovoDiagnostics();
EFI_STATUS ESACustom_LaunchAssetInformation();
EFI_STATUS ESACustom_LaunchSecureWipe();

UINT8 ESACustom_IsPauseKeySupported();
UINT8 ESACustom_IsPauseMsgSuppressed();
UINT32 ESACustom_GetPOSTErrorTimeoutSec();
#if defined(__cplusplus)
} /* extern "C" */
#endif

#endif //__ESACUSTOMMISC_H__
//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
//**                                                             **//
//**         (C)Copyright 2018, American Megatrends, Inc.        **//
//**                                                             **//
//**                     All Rights Reserved.                    **//
//**                                                             **//
//**   5555 Oakbrook Pkwy, Building 200,Norcross, 	             **//
//**					Georgia 30093  					         **//
//**                                                             **//
//**                     Phone (770)-246-8600                    **//
//**                                                             **//
//*****************************************************************//
//*****************************************************************//
//*****************************************************************//

