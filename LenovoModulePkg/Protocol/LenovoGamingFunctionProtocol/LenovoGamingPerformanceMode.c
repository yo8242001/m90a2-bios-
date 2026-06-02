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
//[Sample code] >>>
//UINT8 gSamplePerformanceMode = GAMING_PERORMANCE_MODE_PERFORMANCE;
//[Sample code] <<<

// Function Definitions
//------------------------------------------------------------------------------

/**
 Procedure:   GetPerformanceMode

 Description: Get the value of current performance mode
          
 @param   UINT8 *Val   ---- For passing the address of performance mode value. Value range: 1 to 4 as the following defines:
                              #define GAMING_PERORMANCE_MODE_PERFORMANCE     1
                              #define GAMING_PERORMANCE_MODE_BALANCE         2
                              #define GAMING_PERORMANCE_MODE_QUIET           3
                              #define GAMING_PERORMANCE_MODE_FULLSPEED       4
    
 @return  EFI_STATUS ---- EFI_UNSUPPORTED if failed or the value can't be provided. Val would keep as 0.
                          EFI_SUCCESS if both strings are obtained successfully.
**/

EFI_STATUS
GetPerformanceMode(
    IN LENOVO_GAMING_FUNCTION_PROTOCOL      *This,
    IN OUT UINT8 *Val
)
{
    EFI_STATUS                      Status = EFI_NOT_READY;
    
    
    LEM_DEBUG((DEBUG_VERBOSE,"[LEM][Gaming] GetPerformanceMode start, Need Project Porting \n"));
//[Sample code] >>>
//    *Val = gSamplePerformanceMode;
//    Status = EFI_SUCCESS;
//[Sample code] <<<
    
    return Status;
}

/**
 Procedure:   SetPerformanceMode

 Description: Set the value of current performance mode .
              Add one to the current Performance Mode value each time this 
              function is called . 
              If 4 is the current mode value ,  1 will be the next value 
              once SetPerformanceMode is called.
              
              Value range: 1 to 4 as the following defines:
                           #define GAMING_PERORMANCE_MODE_PERFORMANCE     1
                           #define GAMING_PERORMANCE_MODE_BALANCE         2
                           #define GAMING_PERORMANCE_MODE_QUIET           3
                           #define GAMING_PERORMANCE_MODE_FULLSPEED       4
          
 @param   * This
    
 @return  EFI_STATUS    EFI_UNSUPPORTED  if failed or the value can't be provided. 
                        EFI_SUCCESS      if both strings are obtained successfully.
**/
EFI_STATUS
SetPerformanceMode(
    IN LENOVO_GAMING_FUNCTION_PROTOCOL      *This
)
{
    EFI_STATUS                      Status = EFI_NOT_READY;
    
    
    LEM_DEBUG((DEBUG_VERBOSE,"[LEM][Gaming] SetPerformanceMode start, Need Project Porting \n"));
    
//[Sample code] >>>
//    if(gSamplePerformanceMode >= GAMING_PERORMANCE_MODE_FULLSPEED)
//        gSamplePerformanceMode = GAMING_PERORMANCE_MODE_PERFORMANCE;
//    else
//        gSamplePerformanceMode++;
//    Status = EFI_SUCCESS;
//[Sample code] <<<
    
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
