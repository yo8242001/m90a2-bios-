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
#include <Protocol/LenovoGamingFunctionProtocol.h>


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
 Procedure:   GetRAMValue
    
 Description: Get the latest value of "RAM" radio item from BIOS to update the item display on the screen.
          
 @param   UINT16 *Val   ---- For passing the value of the specified radio item. 
                              Value starts from 0. 
                              If radio item count is 2, value of each option would be 0 or 1. 
                              If radio item count is 5, option values would be 0 1 2 3 or 4.
    
 @return  EFI_STATUS ---- ERROR STATUS if failed or the value can't be provided.
                          EFI_SUCCESS if the latest value obtained successfully.
**/

EFI_STATUS
GetRAMValue(
    IN LENOVO_GAMING_FUNCTION_PROTOCOL      *This,
    IN OUT UINT16 *Val
)
{
    EFI_STATUS                      Status = EFI_NOT_READY;
    
    
    LEM_DEBUG((DEBUG_VERBOSE,"[LEM][Gaming] GetRAMValue start, Need Project Porting \n"));
    
    return Status;
}

/**
 Procedure:   GetRAMDataSrcStruct
    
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
GetRAMDataSrcStruct(
    IN LENOVO_GAMING_FUNCTION_PROTOCOL      *This,
    IN OUT UINT16 *OptionCount,
    IN OUT UINT16 **OptionStrToken
)
{
    EFI_STATUS                      Status = EFI_NOT_READY;
    
    
    LEM_DEBUG((DEBUG_VERBOSE,"[LEM][Gaming] GetRAMDataSrcStruct start, Need Project Porting \n"));
    
    return Status;
}

/**
 Procedure:   SetRAMValue

 Description: Receive and store the selection of "RAM" radio item chosen by user. Expect to do the corresponding action of the chosen option here.
          
 @param   UINT16 Val   ---- For passing the value of the selected radio item. 
                              Value starts from 0. 
                              If radio item count is 2, value of each option would be 0 or 1. 
                              If radio item count is 5, option values would be 0 1 2 3 or 4.
    
 @return  EFI_STATUS ---- ERROR STATUS if failed or the value can't be provided.
                          EFI_SUCCESS if the value is stored successfully.
**/

EFI_STATUS
SetRAMValue(
    IN LENOVO_GAMING_FUNCTION_PROTOCOL      *This,
    IN UINT16 Value
)
{
    EFI_STATUS                      Status = EFI_NOT_READY;
    
    
    LEM_DEBUG((DEBUG_VERBOSE,"[LEM][Gaming] SetRAMValue start, Need Project Porting \n"));
    
    return Status;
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
