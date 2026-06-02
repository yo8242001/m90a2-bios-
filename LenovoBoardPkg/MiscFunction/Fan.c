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
#include <EFI.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Protocol\LEMDeviceInfoProtocol.h>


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

//EIP575624 CPU Bus Speed & System Fan BIOS item need to close. >>*
/**
  This function will return the cpu fan 1 status.
  
  @param[in] FanType     Type of the fan.
  @param[in] Operating   Pointer to the Operating.

  @retval  EFI_STATUS
**/
EFI_STATUS
CheckCpuFan1OperatingStatus(
    IN      UINT8     FanType,
    IN OUT  BOOLEAN   *Operating
)
{
    EFI_STATUS              Status = EFI_NOT_READY;
    
    
    if(FanType != LEM_CPU_FAN_1) return Status;
    *Operating = FALSE; //init
    
//NEED OEM+ODM Porting!!!
//"OEM need to update them according to different platform."
//set *Operating to TRUE / FALSE
//-----------------------------------------------------------------------------------------
    
    //after OEM Porting done, set Status to EFI_SUCCESS
    //sample
    
    
    return Status;
}

/**
  This function will check if system fan 1 error.
  
  @param[in] FanType     Type of the fan.
  @param[in] Operating   Pointer to the Operating.

  @retval  EFI_STATUS
**/
EFI_STATUS
CheckSysFan1OperatingStatus(
    IN      UINT8     FanType,
    IN OUT  BOOLEAN   *Operating
)
{
    EFI_STATUS              Status = EFI_NOT_READY;
    
//EIP567022 [USI][Lenovo-AIO][M90a-2] LEM OEM porting - PART4(End). >>
#if defined IT8638_SUPPORT && IT8638_SUPPORT==1
    UINT8                   SysFanData = 0;
    UINT8                   SysFanData2 = 0;
    BOOLEAN                 SysFanFail = FALSE;
    UINT16                  HHM_BASE = IT8638_HWM_BASE_ADDRESS;
    UINTN                   i;   
#endif      
//EIP567022 [USI][Lenovo-AIO][M90a-2] LEM OEM porting - PART4(End). <<
    
    if(FanType != LEM_SYSTEM_FAN_1) return Status;
    *Operating = FALSE; //init
    
//NEED OEM+ODM Porting!!!
//"OEM need to update them according to different platform."
//set *Operating to TRUE / FALSE
//-----------------------------------------------------------------------------------------
    
    //after OEM Porting done, set Status to EFI_SUCCESS
    //sample
    
    //*Operating = TRUE;
    //Status = EFI_SUCCESS;
//EIP567022 [USI][Lenovo-AIO][M90a-2] LEM OEM porting - PART4(End). >>
    *Operating = TRUE;
    Status = EFI_SUCCESS;
        
#if defined IT8638_SUPPORT && IT8638_SUPPORT==1
        for(i=0; i<3; i++) 
        {   
            IoWrite8(HHM_BASE+5, 0x0D);  // Sys FAN->Sys
            SysFanData = IoRead8(HHM_BASE+6);
                            
            IoWrite8(HHM_BASE+5, 0x18);  // Sys FAN->Sys
            SysFanData2 = IoRead8(HHM_BASE+6);  
                               
            if((SysFanData == 0xFF && SysFanData2 == 0xFF) || (SysFanData == 0 && SysFanData2 == 0)) 
            {
                SysFanFail = TRUE;
                        continue;
            } 
            else 
            {
                SysFanFail = FALSE;
                        break;
            } 
        }
        if(SysFanFail)
            *Operating = FALSE;
#endif
//EIP567022 [USI][Lenovo-AIO][M90a-2] LEM OEM porting - PART4(End). <<           
    return Status;
}
//EIP575624 CPU Bus Speed & System Fan BIOS item need to close. <<*

/**
  This function will check if Aux fan 1 has error.
  
  @param[in] FanType     Type of the fan.
  @param[in] Operating   Pointer to the Operating.

  @retval  EFI_STATUS
**/
EFI_STATUS
CheckAuxFan1OperatingStatus(
    IN      UINT8     FanType,
    IN OUT  BOOLEAN   *Operating
)
{
    EFI_STATUS              Status = EFI_NOT_READY;
    
    
    if(FanType != LEM_AUX_FAN_1) return Status;
    *Operating = FALSE; //init
    
//NEED OEM+ODM Porting!!!
//"OEM need to update them according to different platform."
//set *Operating to TRUE / FALSE
//-----------------------------------------------------------------------------------------
    
    //after OEM Porting done, set Status to EFI_SUCCESS
    //sample
    
    //*Operating = TRUE;
    //Status = EFI_SUCCESS;
    
    return Status;
}

/**
  This function will check if Aux fan 2 has error.
  
  @param[in] FanType     Type of the fan.
  @param[in] Operating   Pointer to the Operating.

  @retval  EFI_STATUS
**/
EFI_STATUS
CheckAuxFan2OperatingStatus(
    IN      UINT8     FanType,
    IN OUT  BOOLEAN   *Operating
)
{
    EFI_STATUS              Status = EFI_NOT_READY;
    
    
    if(FanType != LEM_AUX_FAN_2) return Status;
    *Operating = FALSE; //init
    
//NEED OEM+ODM Porting!!!
//"OEM need to update them according to different platform."
//set *Operating to TRUE / FALSE
//-----------------------------------------------------------------------------------------
    
    //after OEM Porting done, set Status to EFI_SUCCESS
    //sample
    
    //*Operating = TRUE;
    //Status = EFI_SUCCESS;
    
    return Status;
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
