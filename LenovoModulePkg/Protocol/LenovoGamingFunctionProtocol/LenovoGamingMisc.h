//**********************************************************************//
//**********************************************************************//
//**                                                                  **//
//**        (C)Copyright 1985-2017, American Megatrends, Inc.         **//
//**                                                                  **//
//**                       All Rights Reserved.                       **//
//**                                                                  **//
//**        5555 Oakbrook Pkwy, Suite 200, Norcross, GA 30093         **//
//**                                                                  **//
//**                       Phone: (770)-246-8600                      **//
//**                                                                  **//
//**********************************************************************//
//**********************************************************************//

#ifndef _LENOVO_GAMING_MISC_INTERNAL_H_
#define _LENOVO_GAMING_MISC_INTERNAL_H_

#ifdef __cplusplus
extern "C" {
#endif

//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------ 

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
/**
 Procedure:   GetBiosInfoCPUInfo/GetBiosInfoGPUInfo/GetBiosInfoBiosVersionInfo/GetBiosInfoSNInfo
    
 Description: Get the title string and value string of 4 BIOS info items to be displayed on CustomFrontPage.
          
 @param   CHAR16 **TitleStr   ---- For passing the address of title string. For example: CPU
 @param   CHAR16 **InfoStr   ---- For passing the address of info content string. For example: CLCN12WW.dgpu
    
          For example:    *TitleStr = HiiGetString(INVALID_HANDLE, STR_CUSTOMFRONTPAGE_BIOSINFO_GPU_TEXT);
                          *InfoStr = (CHAR16 *)L"CLCN12WW.dgpuGPU";
 @return  EFI_STATUS ---- EFI_UNSUPPORTED if failed or either one of strings can't be provided. 
                          EFI_SUCCESS if both strings are obtained successfully.
**/

EFI_STATUS
GetBiosInfoBiosVersionInfo(
    IN LENOVO_GAMING_FUNCTION_PROTOCOL      *This,
    IN OUT CHAR16 **TitleStr,
    IN OUT CHAR16 **InfoStr
);

/**
 Procedure:   GetBiosInfoCPUInfo/GetBiosInfoGPUInfo/GetBiosInfoBiosVersionInfo/GetBiosInfoSNInfo
    
 Description: Get the title string and value string of 4 BIOS info items to be displayed on CustomFrontPage.
          
 @param   CHAR16 **TitleStr   ---- For passing the address of title string. For example: CPU
 @param   CHAR16 **InfoStr   ---- For passing the address of info content string. For example: CLCN12WW.dgpu
    
          For example:    *TitleStr = HiiGetString(INVALID_HANDLE, STR_CUSTOMFRONTPAGE_BIOSINFO_GPU_TEXT);
                          *InfoStr = (CHAR16 *)L"CLCN12WW.dgpuGPU";
 @return  EFI_STATUS ---- EFI_UNSUPPORTED if failed or either one of strings can't be provided. 
                          EFI_SUCCESS if both strings are obtained successfully.
**/

EFI_STATUS
GetBiosInfoSNInfo(
    IN LENOVO_GAMING_FUNCTION_PROTOCOL      *This,
    IN OUT CHAR16 **TitleStr,
    IN OUT CHAR16 **InfoStr
);

/**
    LenovoGamingInitMiscStrings

    @param 
    
    @retval VOID
    
**/
VOID
LenovoGamingInitMiscStrings(
    VOID
);

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif

//**********************************************************************//
//**********************************************************************//
//**                                                                  **//
//**        (C)Copyright 1985-2017, American Megatrends, Inc.         **//
//**                                                                  **//
//**                       All Rights Reserved.                       **//
//**                                                                  **//
//**        5555 Oakbrook Pkwy, Suite 200, Norcross, GA 30093         **//
//**                                                                  **//
//**                       Phone: (770)-246-8600                      **//
//**                                                                  **//
//**********************************************************************//
//**********************************************************************//
