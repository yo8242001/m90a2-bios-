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

#include <Library/BaseMemoryLib.h>

/**
  Redefinition intrinsic instruction for compiling.
  It is need by AmiCryptLib.
**/
VOID*
memcpy (
    VOID    *dest ,
    VOID    *source ,
    UINTN   count
)
{
    return CopyMem(dest,source,(UINTN)(count)) ;
}

/**
  Redefinition intrinsic instruction for compiling.
  It is need by AmiCryptLib.
**/
VOID*
memset (
    VOID    *dest ,
    UINT8   ch ,
    UINTN   count
)
{
    return SetMem(dest,(UINTN)(count),(UINT8)(ch)) ;
}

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
