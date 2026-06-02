//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                 	(C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                       	    All Rights Reserved                           **
//**                                                                          **
//**   	    No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                       	 Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <Token.h>
#include <AmiLib.h>
#include <LEMChassisIntrusionLibSample.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
  This function check ChassisIntrusion.
  
  @param[in][out] CheckFlag    Pointer to the CheckFlag.

  @retval EFI_STATUS         
**/
EFI_STATUS
LEMCheckChassisIntrusionRoutine(
  IN OUT BOOLEAN   *CheckFlag 
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    
//NEED OEM+ODM Porting!!!
//"OEM need to update them according to different platform."
/*
    UINT8                   ChassisIntrusionData = 0;
    
    ChassisIntrusionData = IoRead8(PM_BASE_ADDRESS + 0x66);
    
    ChassisIntrusionData &= 0x01;
    
    if(ChassisIntrusionData == 1) 
        *CheckFlag = TRUE;
    
//After Porting Done, return EFI_SUCCESS; !!!
    return EFI_SUCCESS;
*/
    
    return EFI_NOT_READY;
}

/**
    This function check ChassisIntrusion.

    @param    None.

    @retval   EFI_STATUS         
**/
EFI_STATUS
LEMClearChassisIntrusionRoutine(
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    
//NEED OEM+ODM Porting!!!
//"OEM need to update them according to different platform."
/*
    UINT8                   ChassisIntrusionData = 0;
    
    ChassisIntrusionData = IoRead8(PM_BASE_ADDRESS + 0x66);
    ChassisIntrusionData = (ChassisIntrusionData & 0x00) | 0x01;
    IoWrite8(PM_BASE_ADDRESS + 0x66, ChassisIntrusionData);
    
//After Porting Done, return EFI_SUCCESS; !!!
    return EFI_SUCCESS;
*/
    
    return EFI_NOT_READY;
}

//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                 	(C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                       	    All Rights Reserved                           **
//**                                                                          **
//**   	    No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                       	 Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
