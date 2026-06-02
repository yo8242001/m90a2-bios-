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
//[Sample Code] >>>
//#include <Library/MemoryAllocationLib.h>
//[Sample Code] <<<


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
//[Sample Code] >>>
////For example, to create a 2-option radio item: Count is 2. Value is 0 or 1.
////             To create create a 3-option radio item: Count is 3. Value is 0 or 1 or 2.
//UINT16 gSampleCPUCount = 2; 
//UINT16 gSampleCPUValue = 0; //For example, set 0 as default value.
//[Sample Code] <<<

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
GetBiosInfoCPUInfo(
    IN LENOVO_GAMING_FUNCTION_PROTOCOL      *This,
    IN OUT CHAR16 **TitleStr,
    IN OUT CHAR16 **InfoStr
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    
    
    LEM_DEBUG((DEBUG_VERBOSE,"[LEM][Gaming] GetBiosInfoCPUInfo start \n"));
    
    *TitleStr = HiiGetString (gHiiHandle, STRING_TOKEN (STR_LENOVO_GAMING_CPU));
    *InfoStr = HiiGetString (gHiiHandle, STRING_TOKEN (STR_LENOVO_GAMING_CPU_BRAND_VALUE));
    
    return Status;
}

/**
 Procedure:   GetCPUValue
    
 Description: Get the latest value of "CPU" radio item from BIOS to update the item display on the screen.
          
 @param   UINT16 *Val   ---- For passing the value of the specified radio item. 
                              Value starts from 0. 
                              If radio item count is 2, value of each option would be 0 or 1. 
                              If radio item count is 5, option values would be 0 1 2 3 or 4.
    
 @return  EFI_STATUS ---- ERROR STATUS if failed or the value can't be provided.
                          EFI_SUCCESS if the latest value obtained successfully.
**/

EFI_STATUS GetCPUValue(
    IN LENOVO_GAMING_FUNCTION_PROTOCOL      *This,
    IN OUT UINT16 *Val
)
{
    EFI_STATUS                      Status = EFI_NOT_READY;
//[Sample Code] >>>
//    EFI_STATUS                      Status = EFI_SUCCESS;
//    //UINT16 LatestValue = GetCPUValueFromSomeFunction(); //Get the latest value first and update the storage variable. The value should be 0 or 1 for 2-option radio item.
//    //if(LatestValue < gSampleCPUCount) //The value must be 0 or 1 for 2-option radio item.
//    //    gSampleCPUValue = LatestValue; //Update to the latest value. 
//    *Val = gSampleCPUValue; //Output the latest value.
//[Sample Code] <<<
    
    LEM_DEBUG((DEBUG_VERBOSE,"[LEM][Gaming] GetCPUValue start, Need Project Porting \n"));
    
    return Status;
}

/**
 Procedure:   GetCPUDataSrcStruct
    
 Description: Get the data for setting the radio items' data structure. What it needs is the option count and the
              text description of each option.
          
 @param   UINT16 *OptionCount ---- Option count. For example, if the radio item has 2 options, set it to 2 --- *OptionCount = 2;
          UINT16 **OptionStrToken ---- The string token of each option's description. For example:
                                      UINT16 *OptionStr = (UINT16*)AllocateZeroPool(2 *sizeof(UINT16));
                                      OptionStr[0] = HiiAddString( gHiiHandle, (CHAR16 *)L"Str0" );
                                      OptionStr[1] = HiiAddString( gHiiHandle, (CHAR16 *)L"Str1" );
									  or
                                      OptionStr[0] = STRING_TOKEN(STR_000);
                                      OptionStr[1] = STRING_TOKEN(STR_111);

                                      *OptionStrToken = OptionStr; 
    
 @return  EFI_STATUS ---- ERROR STATUS if failed or the value can't be provided.
                          EFI_SUCCESS if both count and strings are obtained successfully.
**/

EFI_STATUS
GetCPUDataSrcStruct(
    IN LENOVO_GAMING_FUNCTION_PROTOCOL      *This,
    IN OUT UINT16 *OptionCount,
    IN OUT UINT16 **OptionStrToken
)
{
    EFI_STATUS                      Status = EFI_NOT_READY;
//[Sample Code] >>>
//    EFI_STATUS                      Status = EFI_SUCCESS;
//    UINT16 *OptionStr = (UINT16 *)NULL;
//    CHAR16 *Str0 = (CHAR16 *)L"CPU Option0";
//    CHAR16 *Str1 = (CHAR16 *)L"CPU Option1";
//    *OptionCount = gSampleCPUCount; //Set the count to 2 if you want to have a 2-option radio item.
//    OptionStr = (UINT16*)AllocateZeroPool(gSampleCPUCount *sizeof(UINT16));
//    OptionStr[0] = HiiAddString( gHiiHandle, Str0 );
//    OptionStr[1] = HiiAddString( gHiiHandle, Str1 );
//    *OptionStrToken = OptionStr;
//[Sample Code] <<<
    
    LEM_DEBUG((DEBUG_VERBOSE,"[LEM][Gaming] GetCPUDataSrcStruct start, Need Project Porting \n"));
    
    return Status;
}

/**
 Procedure:   SetCPUValue

 Description: Receive and store the selection of "CPU" radio item chosen by user. Expect to do the corresponding action of the chosen option here.
          
 @param   UINT16 Val   ---- For passing the value of the selected radio item. 
                              Value starts from 0. 
                              If radio item count is 2, value of each option would be 0 or 1. 
                              If radio item count is 5, option values would be 0 1 2 3 or 4.
    
 @return  EFI_STATUS ---- ERROR STATUS if failed or the value can't be provided.
                          EFI_SUCCESS if the value is stored successfully.
**/

EFI_STATUS
SetCPUValue(
    IN LENOVO_GAMING_FUNCTION_PROTOCOL      *This,
    IN UINT16 Value
)
{
    EFI_STATUS                      Status = EFI_NOT_READY;
//[Sample Code] >>>
//    EFI_STATUS                      Status = EFI_SUCCESS;
//    if(Value < gSampleCPUCount) //The value must be 0 or 1 for 2-option radio item.
//    {
//        gSampleCPUValue = Value; //Receive user's selection with Value and store it in a variable first. 
//        //Save CPU Value with some function here.
//    }
//    else
//        return EFI_INVALID_PARAMETER;
//    //if(gSampleCPUValue == 0)
//        //Do the action for "CPU Option0" here.
//    //else if(gSampleCPUValue == 1)
//        //Do the action for "CPU Option1" here.
//[Sample Code] <<<
    
    LEM_DEBUG((DEBUG_VERBOSE,"[LEM][Gaming] SetCPUValue start, Need Project Porting \n"));
    
    return Status;
}

/**
    LenovoGamingInitCpuStrings

    @param 
    
    @retval VOID
    
**/
VOID
LenovoGamingInitCpuStrings(
    VOID
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    AMI_CPU_INFO_PROTOCOL           *Cpu = NULL;
    AMI_CPU_INFO                    *GetCpuInfo = NULL;
    CHAR16                          String[LenovoGamingStrMaxSize];
    
    
    LEM_DEBUG((DEBUG_VERBOSE,"[LEM][Gaming] LenovoGamingInitCpuStrings start \n"));
    
    Status = pBS->LocateProtocol (&gAmiCpuInfoProtocolGuid, NULL, &Cpu);
    LEM_DEBUG(( DEBUG_VERBOSE,"  Locate gAmiCpuInfoProtocolGuid %r \n",Status ));
    if (EFI_ERROR(Status)) return;
    
    Status = Cpu->GetCpuInfo(Cpu, 0, &GetCpuInfo);
    if (EFI_ERROR(Status)) return;
    
    MemSet(String, sizeof(String), 0);
    Swprintf(String, L"%a", GetCpuInfo->BrandString);
    Status = HiiLibSetString(gHiiHandle, STRING_TOKEN(STR_LENOVO_GAMING_CPU_BRAND_VALUE), String);
    
    LEM_DEBUG((DEBUG_VERBOSE,"[LEM][Gaming] LenovoGamingInitCpuStrings end \n"));
    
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
