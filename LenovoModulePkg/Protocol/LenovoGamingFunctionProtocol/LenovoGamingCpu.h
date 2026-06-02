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

#ifndef _LENOVO_GAMING_CPU_INTERNAL_H_
#define _LENOVO_GAMING_CPU_INTERNAL_H_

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
GetBiosInfoCPUInfo(
    IN LENOVO_GAMING_FUNCTION_PROTOCOL      *This,
    IN OUT CHAR16 **TitleStr,
    IN OUT CHAR16 **InfoStr
);

/**
 Procedure:   GetCPUValue/GetRAMValue/GetLEDValue
    
 Description: Get the value of 3 radio items CPU, RAM and LED.
          
 @param   UINT16 *Val   ---- For passing the value of the specified radio item. 
                              Value starts from 0. 
                              If radio item count is 2, value of each option would be 0 or 1. 
                              If radio item count is 5, option values would be 0 1 2 3 or 4.
    
 @return  EFI_STATUS ---- EFI_UNSUPPORTED if failed or the value can't be provided.
                          EFI_SUCCESS if both strings are obtained successfully.
**/

EFI_STATUS GetCPUValue(
    IN LENOVO_GAMING_FUNCTION_PROTOCOL      *This,
    IN OUT UINT16 *Val
);

/**
 Procedure:   GetCPUDataSrcStruct/GetRAMDataSrcStruct/GetLEDDataSrcStruct
    
 Description: Get the data for setting the radio items' data structure. What it needs is the option count and the
              text description of each option.
          
 @param   UINT16 *OptionCount ---- Option count. For example: 2
          UINT16 *OptionStrToken ---- The string token of each option's description. For example:
                                      OptionStrToken[0] = STRING_TOKEN(STR_000);
                                      OptionStrToken[1] = STRING_TOKEN(STR_111);
    
 @return  EFI_STATUS ---- EFI_UNSUPPORTED if failed or the value can't be provided.
                          EFI_SUCCESS if both strings are obtained successfully.
**/

EFI_STATUS
GetCPUDataSrcStruct(
    IN LENOVO_GAMING_FUNCTION_PROTOCOL      *This,
    IN OUT UINT16 *OptionCount,
    IN OUT UINT16 *OptionStrToken
);

/**
 Procedure:   SetCPUValue/SetRAMValue/SetLEDValue

 Description: Set the selection of 3 radio items CPU, RAM and LED chosen by user.
          
 @param   UINT16 Val   ---- For passing the value of the selected radio item. 
                              Value starts from 0. 
                              If radio item count is 2, value of each option would be 0 or 1. 
                              If radio item count is 5, option values would be 0 1 2 3 or 4.
    
 @return  EFI_STATUS ---- EFI_UNSUPPORTED if failed or the value can't be provided.
                          EFI_SUCCESS if both strings are obtained successfully.
**/

EFI_STATUS
SetCPUValue(
    IN LENOVO_GAMING_FUNCTION_PROTOCOL      *This,
    IN UINT16 Value
);

/**
    LenovoGamingInitCpuStrings

    @param 
    
    @retval VOID
    
**/
VOID
LenovoGamingInitCpuStrings(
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
