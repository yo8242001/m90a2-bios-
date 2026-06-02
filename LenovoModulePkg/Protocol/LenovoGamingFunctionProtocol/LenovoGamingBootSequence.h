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

#ifndef _LENOVO_GAMING_BOOTSEQUENCE_INTERNAL_H_
#define _LENOVO_GAMING_BOOTSEQUENCE_INTERNAL_H_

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
 Procedure:   Get Lenovo Boot Device Type
 
 @param   UINT8 *BootDeviceType
    
 @return  EFI_STATUS ---- EFI_UNSUPPORTED if failed or the value can't be provided.
                          EFI_SUCCESS if both strings are obtained successfully.
**/

EFI_STATUS
GamingGetBootDeviceType(
    IN LENOVO_GAMING_FUNCTION_PROTOCOL      *This,
    IN OUT UINT8 *BootDeviceType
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
