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

#ifndef _LENOVO_GAMING_PERFORMANCE_MODE_INTERNAL_H_
#define _LENOVO_GAMING_PERFORMANCE_MODE_INTERNAL_H_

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
 Procedure:   GetPerformanceMode

 Description: Get the value of current performance mode
          
 @param   UINT16 *Val   ---- For passing the address of performance mode value. Value range: 1 to 4 as the following defines:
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
);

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
