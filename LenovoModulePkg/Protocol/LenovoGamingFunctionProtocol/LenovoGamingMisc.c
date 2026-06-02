//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                     (C)Copyright 1984-2009  Lenovo Group                 **
//**                                                                          **
//**                               All Rights Reserved                        **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
//**                                                                          **
//**                            Phone: 86-10-58868888                         **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Protocol/AmiSmbios.h>
#include <Protocol/LenovoGamingFunctionProtocol.h>
#include "minisetup.h"


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
#define LNV_DMI_TYPE1_SERIAL_NUMBER_STRING_INDEX    4  //start from 1

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

// Function Definitions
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
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    
    
    LEM_DEBUG((DEBUG_VERBOSE,"[LEM][Gaming] GetBiosInfoBiosVersionInfo start \n"));
    
    *TitleStr = HiiGetString (gHiiHandle, STRING_TOKEN (STR_LENOVO_GAMING_BIOS_VERSION));
    *InfoStr = HiiGetString (gHiiHandle, STRING_TOKEN (STR_LENOVO_GAMING_BIOS_VERSION_INFO));
    
    return Status;
}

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
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    
    
    LEM_DEBUG((DEBUG_VERBOSE,"[LEM][Gaming] GetBiosInfoSNInfo start \n"));
    
    *TitleStr = HiiGetString (gHiiHandle, STRING_TOKEN (STR_LENOVO_GAMING_SN));
    *InfoStr = HiiGetString (gHiiHandle, STRING_TOKEN (STR_LENOVO_GAMING_SN_INFO));
    
    return Status;
}

/**
    LenovoGamingInitMiscStrings

    @param 
    
    @retval VOID
    
**/
VOID
LenovoGamingInitMiscStrings(
    VOID
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    CHAR16                          BiosVersionInfo[LenovoGamingStrMaxSize];
    CHAR16                          SerialNumberInfo[LenovoGamingStrMaxSize];
    AMI_SMBIOS_PROTOCOL             *AmiSmbiosProtocol = NULL;
    UINT8                           *StructureFoundPtr = NULL, *DataPtr = NULL;
    UINT16                          StructureSize = 0;
    UINT8                           StringSize = 0, strLenLimit = 0, i = 0;
    
    
    LEM_DEBUG((DEBUG_VERBOSE,"[LEM][Gaming] LenovoGamingInitMiscStrings start \n"));
    
    MemSet(BiosVersionInfo, sizeof(BiosVersionInfo), 0);
    Swprintf(BiosVersionInfo, L"%s", CONVERT_TO_WSTRING(LENOVO_BIOS_Version));
    Status = HiiLibSetString(gHiiHandle, STRING_TOKEN(STR_LENOVO_GAMING_BIOS_VERSION_INFO), BiosVersionInfo);
    
    // Smbios Type 1 String 4 (Offset 07h)
    MemSet(SerialNumberInfo, sizeof(SerialNumberInfo), 0);  //init
    
    Status = pBS->LocateProtocol (&gAmiSmbiosProtocolGuid, NULL, &AmiSmbiosProtocol);
    if(!EFI_ERROR(Status))
    {
        Status = AmiSmbiosProtocol->SmbiosUpdateHeader();
        if(!EFI_ERROR(Status))
        {
            if (!EFI_ERROR(AmiSmbiosProtocol->SmbiosReadStrucByType(1, 1, &StructureFoundPtr, &StructureSize))){
                DataPtr = StructureFoundPtr + ((SMBIOS_STRUCTURE_HEADER *)StructureFoundPtr)->Length;
                
                for (i = 1; i < LNV_DMI_TYPE1_SERIAL_NUMBER_STRING_INDEX; i++) {
                    StringSize = (UINT8)(Strlen(DataPtr) + 1);       // Size including string NULL terminator
                    
                    DataPtr += StringSize;
                }
                
                i = 0;
                while(DataPtr[i] != 0) {
                    SerialNumberInfo[i] = (CHAR16)DataPtr[i];
                    i++;
                }
                
                Status = HiiLibSetString(gHiiHandle, STRING_TOKEN(STR_LENOVO_GAMING_SN_INFO), SerialNumberInfo);
                LEM_DEBUG((DEBUG_VERBOSE,"  SerialNumberInfo %s \n",SerialNumberInfo));
            }
        }
    }
    
    return;
}

//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                    (C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                            All Rights Reserved                           **
//**                                                                          **
//**        No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                         Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
