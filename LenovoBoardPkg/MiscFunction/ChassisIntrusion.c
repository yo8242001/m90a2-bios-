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
#include <token.h>
#include <AmiLib.h>
//EIP567016 [USI][Lenovo-AIO][M90a-2][Internal]LEM OEM porting - PART3. >>
#include <Library/HobLib.h>
#include <ChassisIntrDetHob.h>
#include <AmiPchRegsPmc.h>
//EIP567016 [USI][Lenovo-AIO][M90a-2][Internal]LEM OEM porting - PART3. <<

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
CheckChassisIntrusionRoutine(
  IN OUT BOOLEAN   *CheckFlag 
)
{
//    EFI_STATUS              Status = EFI_SUCCESS;
    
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
//EIP567016 [USI][Lenovo-AIO][M90a-2][Internal]LEM OEM porting - PART3. >>
    UINT16                  Tco2Status;
    UINT16                  TcoBase;

    TcoBase = (UINT16)TCO_BASE_ADDRESS;
    Tco2Status = IoRead16 (TcoBase + R_TCO_IO_TCO2_STS);
    *CheckFlag = (BOOLEAN)(Tco2Status & B_TCO_IO_TCO2_STS_INTRD_DET);
    
    return EFI_SUCCESS;
//EIP567016 [USI][Lenovo-AIO][M90a-2][Internal]LEM OEM porting - PART3. <<	
}

/**
    This function check ChassisIntrusion.

    @param    None.

    @retval   EFI_STATUS         
**/
EFI_STATUS
ClearChassisIntrusionRoutine(
)
{
//    EFI_STATUS              Status = EFI_SUCCESS;
    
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
//EIP567016 [USI][Lenovo-AIO][M90a-2][Internal]LEM OEM porting - PART3. >>
    UINT16                  Tco2Status;
    UINT16                  TcoBase;

    CHASSIS_INTR_DET_HOB            *ChassisIntrDetHob;
    ChassisIntrDetHob = GetFirstGuidHob (&gChassisIntrudeDetHobGuid);

    if (ChassisIntrDetHob == NULL) {
      DEBUG (( DEBUG_INFO , "ClearChassisIntrusionRoutine: cannot fetch CHASSIS_INTR_DET_HOB" ));
      return EFI_NOT_READY;
    }
    ChassisIntrDetHob->Status = 0;
    
    TcoBase = (UINT16)TCO_BASE_ADDRESS;
    Tco2Status |= B_TCO_IO_TCO2_STS_INTRD_DET;
    IoWrite16 (TcoBase + R_TCO_IO_TCO2_STS, Tco2Status);

    return EFI_SUCCESS;
//EIP567016 [USI][Lenovo-AIO][M90a-2][Internal]LEM OEM porting - PART3. <<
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
