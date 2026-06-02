//*****************************************************************************
//*****************************************************************************
//**                                                                         **
//**  (C)Copyright 1985-2019, American Megatrends Software(KunShan) Co.,Ltd  **
//**                                                                         **
//**                           All Rights Reserved.                          **
//**                                                                         **
//**  Room 2101, Building 1, No. 198, Changjiang Middle Road, Kunshan City,  **
//**                          Jiangsu, China 215301                          **
//**                                                                         **
//**                         Phone (86)-512-57360204                         **
//**                                                                         **
//*****************************************************************************
//*****************************************************************************

/** @file
  Interfaces for LENOVO SMI Flash
**/

#ifndef __LENOVO_SMI_FLASH_H__
#define __LENOVO_SMI_FLASH_H__

#ifdef __cplusplus
extern "C" {
#endif
/****** DO NOT WRITE UPON THIS LINE *******/

//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------


//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------
#pragma pack (1)


#pragma pack()

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
EFI_STATUS
LibBeforeEnableFlashWrite(
  IN OUT FUNC_BLOCK    *pFuncBlock
);

EFI_STATUS
LibBeforeEraseFlash(
  IN OUT FUNC_BLOCK    *pFuncBlock
);



//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern VOID EnableUSBKBD (VOID);
extern VOID EnablePowerButton (VOID);

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif

#endif // __LENOVO_SMI_FLASH_H__

//*****************************************************************************
//*****************************************************************************
//**                                                                         **
//**  (C)Copyright 1985-2019, American Megatrends Software(KunShan) Co.,Ltd  **
//**                                                                         **
//**                           All Rights Reserved.                          **
//**                                                                         **
//**  Room 2101, Building 1, No. 198, Changjiang Middle Road, Kunshan City,  **
//**                          Jiangsu, China 215301                          **
//**                                                                         **
//**                         Phone (86)-512-57360204                         **
//**                                                                         **
//*****************************************************************************
//*****************************************************************************
