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
#include <AmiPeiLib.h>
//#include <Include/Ppi/ReadOnlyVariable2.h>
//#include <Setup.h>
//EIP563088 [USI][Lenovo-AIO][M90a-2]Clear CMOS jump does not have funtion. >>
#include <Library\GpioLib.h>

#define  LOW  0
#define  HIGH 1
#define  GPIO_VER2_H_GPP_C11              0x0805000B
//EIP563088 [USI][Lenovo-AIO][M90a-2]Clear CMOS jump does not have funtion. <<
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
//EIP563088 [USI][Lenovo-AIO][M90a-2]Clear CMOS jump does not have funtion. >>
static GPIO_INIT_CONFIG mGpioTableCoffeelakeGPIOC11[] =
{
  {GPIO_VER2_H_GPP_C11,  { GpioPadModeGpio, GpioHostOwnGpio, GpioDirIn , GpioIntDis    , GpioIntDefault, GpioPlatformReset, GpioTermNone }}
};
//EIP563088 [USI][Lenovo-AIO][M90a-2]Clear CMOS jump does not have funtion. <<
/**
  This function will check if is the recovery mode.
  
  @param[in] EFI_PEI_SERVICES   Pointer to the PEI services table.

  @retval False   Fail.
  @retval True    Success.        
**/
BOOLEAN 
LEMCheckRecovery (
    EFI_PEI_SERVICES		**PeiServices
)
{
    BOOLEAN     RecoveryMode = FALSE;
/*
  Lenovo request short the jumper to do the recovery function, 
  base on general HW design ,they will use GPIO to achieve it. 
  so it need project owner to porting it.
*/
    
    //NEED OEM+ODM Porting!!!
    //case by case porting, set RecoveryMode to TRUE
    //RecoveryMode = TRUE;
//EIP563088 [USI][Lenovo-AIO][M90a-2]Clear CMOS jump does not have funtion. >>   
	UINT32  GpioC11Value = HIGH;
    
    GpioConfigurePads(1, mGpioTableCoffeelakeGPIOC11) ; 
    GpioGetInputValue(GPIO_VER2_H_GPP_C11, &GpioC11Value ) ;
	
	if (GpioC11Value == LOW) 
    {
      RecoveryMode = TRUE;
    }else{
      RecoveryMode = FALSE;
    }
//EIP563088 [USI][Lenovo-AIO][M90a-2]Clear CMOS jump does not have funtion. <<
    
    //Set CMOS Flag for later use
    if(RecoveryMode){
        IoWrite8(0x72, CMOS_LOAD_DEFAULT_FLAG);
        IoWrite8(0x73, CMOS_LOAD_DEFAULT_FLAG);
    }
    return RecoveryMode;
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
