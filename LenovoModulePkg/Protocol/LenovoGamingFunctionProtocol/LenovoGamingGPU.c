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
#include <Protocol/AmiCpuInfo.h>
#include <Protocol/LenovoGamingFunctionProtocol.h>
#include "minisetup.h"


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------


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
GetBiosInfoGPUInfo(
    IN LENOVO_GAMING_FUNCTION_PROTOCOL      *This,
    IN OUT CHAR16 **TitleStr,
    IN OUT CHAR16 **InfoStr
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    
    
    LEM_DEBUG((DEBUG_VERBOSE,"[LEM][Gaming] GetBiosInfoGPUInfo start \n"));
    
    *TitleStr = HiiGetString (gHiiHandle, STRING_TOKEN (STR_LENOVO_GAMING_GPU));
    *InfoStr = HiiGetString (gHiiHandle, STRING_TOKEN (STR_LENOVO_GAMING_GPU_INFO));
    
    return Status;
}

/**
    LenovoGamingInitGpuStrings

    @param 
    
    @retval VOID
    
**/
VOID
LenovoGamingInitGpuStrings(
    VOID
)
{
    EFI_STATUS                      Status = EFI_NOT_READY;
    
    
    LEM_DEBUG((DEBUG_VERBOSE,"[LEM][Gaming] LenovoGamingInitCpuStrings start, Need Project Porting \n"));
    
    
    LEM_DEBUG((DEBUG_VERBOSE,"[LEM][Gaming] LenovoGamingInitGpuStrings end \n"));
    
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
