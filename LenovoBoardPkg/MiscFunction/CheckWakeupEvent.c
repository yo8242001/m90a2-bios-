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
#include <EFI.h>
#include <AmiLib.h>
#include <AmiPeiLib.h>
#include <Token.h>
#include <LEMWakeUp.h>
#include <Library\AmiChipsetIoLib.h>	//EIP567016 [USI][Lenovo-AIO][M90a-2][Internal]LEM OEM porting - PART3.
//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
EFI_STATUS CheckWakeOnLanRoutine(
  IN  EFI_PEI_SERVICES **PeiServices,
  IN  WAKEUP_DEVICE_TYPE  DevType, 
  IN  OUT  BOOLEAN  *WakeUpStatus
);
EFI_STATUS CheckWakeOnRingRoutine(
  IN  EFI_PEI_SERVICES **PeiServices,
  IN  WAKEUP_DEVICE_TYPE  DevType, 
  IN  OUT  BOOLEAN  *WakeUpStatus
);
EFI_STATUS CheckWakeOnPciModemRoutine(
  IN  EFI_PEI_SERVICES **PeiServices,
  IN  WAKEUP_DEVICE_TYPE  DevType, 
  IN  OUT  BOOLEAN  *WakeUpStatus
);
EFI_STATUS CheckWakeOnPciDeviceRoutine(
  IN  EFI_PEI_SERVICES **PeiServices,
  IN  WAKEUP_DEVICE_TYPE  DevType, 
  IN  OUT  BOOLEAN  *WakeUpStatus
);
//EIP567016 [USI][Lenovo-AIO][M90a-2][Internal]LEM OEM porting - PART3. >>
extern
VOID 
GetValueWithIO (
    IN UINT8    PageNo,
    IN UINT8    Register,
    OUT UINT8*Value
    );
//EIP567016 [USI][Lenovo-AIO][M90a-2][Internal]LEM OEM porting - PART3. <<

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
/**
  This function will check if system wakeup by onboard lan..            
  This Hook will be used by wakeup module.
  
  @param[in]      EFI_PEI_SERVICES    Pointer to the PEI services table.
  @param[in]      WAKEUP_DEVICE_TYPE  The type of device that users want to wake up.
  @param[in][out] WakeUpStatus        Pointer to the WakeUpStatus.

  @retval EFI_STATUS         
**/
EFI_STATUS CheckWakeEventRoutine(
  IN  EFI_PEI_SERVICES **PeiServices,
  IN  WAKEUP_DEVICE_TYPE  DevType, 
  IN  OUT  BOOLEAN  *WakeUpStatus
)
{
  EFI_STATUS  Status;
    
  switch(DevType)
  {
     case  Lan:
         Status = CheckWakeOnLanRoutine(PeiServices,DevType,WakeUpStatus);
         break;
     case  PciModem:
         Status = CheckWakeOnPciModemRoutine(PeiServices,DevType,WakeUpStatus);
         break;
     case  Ring:
         Status = CheckWakeOnRingRoutine(PeiServices,DevType,WakeUpStatus);
         break;        
     case  PciDevice: 
         Status = CheckWakeOnPciDeviceRoutine(PeiServices,DevType,WakeUpStatus);
         break;
         
     default :
         Status = EFI_UNSUPPORTED;
  }
  
  return  Status;
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
////////////Below hooks need to be porting by project owner ////////////////////
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
//EIP567016 [USI][Lenovo-AIO][M90a-2][Internal]LEM OEM porting - PART3. >>
//<AMI_PHDR_START>
//------------------------------------------------------------------------------
// Procedure:  		CheckPmeStatus
//
// Description: 

// Input:
//
// Output:
//------------------------------------------------------------------------------
//<AMI_PHDR_END>
BOOLEAN 
CheckPmeStatus(UINT8 Bus, UINT8 Dev, UINT8 Fun) 
{
    BOOLEAN WakeEvent = FALSE;
    UINT32 ClassCode;
    UINT8 CapPointer;
    UINT8 BusNum;
    UINT8 i = 0x1f;
  
    if(READ_PCI8(Bus, Dev, Fun, 0x00) == 0xFF) 
    {
		return WakeEvent;
    }
  
    BusNum = READ_PCI8(Bus, Dev, Fun, 0x19);
    if(BusNum == 0x00) 
    {
		return WakeEvent;
    }
  
    WRITE_PCI32(BusNum, Dev, Fun, 0x00, 0x12345678);
    if(READ_PCI32(BusNum, 0, 0, 0) == 0xFFFFFFFF) 
    {
		return WakeEvent;
    }
  
    ClassCode = READ_PCI32(BusNum, 0, 0, 0x08) & 0xFFFF0000;
    if(ClassCode != 0x02000000) 
    {
		return WakeEvent;
    }
    if(0x06000000 == (ClassCode & 0xFF000000)) 
    {
		return WakeEvent;
    }
  
    //Get CapPointer
    //get PM 0xA4>
    CapPointer = READ_PCI8(BusNum, 0, 0, 0x34);
    if(CapPointer == 0xFF || CapPointer == 0x00) 
    {
		return WakeEvent;
    }
  
    for( ; i > 0x01; i--) 
	{
        if(READ_PCI8(BusNum, 0, 0, CapPointer) == 0x01)
		{
            break;
        }
		else 
		{
            CapPointer = READ_PCI8(BusNum, 0, 0, CapPointer+1);
        }

		if(READ_PCI8(BusNum, 0, 0, CapPointer) == 0x00 || READ_PCI8(BusNum, 0, 0, CapPointer) >= 0xFF)
		{
            return WakeEvent;
		}
    }
  
    if((READ_PCI16(BusNum, 0, 0, CapPointer+4) & 0x8000) == 0x8000) 
	{
        WakeEvent = TRUE;
        WRITE_PCI16(BusNum, 0, 0, CapPointer+4, READ_PCI16(BusNum, 0, 0, CapPointer+4) | 0x8000);
    }

    return WakeEvent;
}

//<AMI_PHDR_START>
//------------------------------------------------------------------------------
// Procedure:  		CheckOnBoardPmeStatus
//
// Description: 

// Input:
//
// Output:
//------------------------------------------------------------------------------
//<AMI_PHDR_END>
BOOLEAN 
CheckOnBoardPmeStatus(UINT8 Bus, UINT8 Dev, UINT8 Fun) 
{
    BOOLEAN WakeEvent = FALSE;
    UINT8 CapPointer;
    UINT8 i = 0x1f;
  
    CapPointer = READ_PCI8(Bus, Dev, Fun, 0x34);

    if(CapPointer == 0xFF || CapPointer == 0x00) 
    {
		return WakeEvent;
    }
  
    for( ; i > 0x01; i--) 
	{
        if(READ_PCI8(Bus, Dev, Fun, CapPointer) == 0x01)
		{
            break;
        }
		else 
		{
            CapPointer = READ_PCI8(Bus, Dev, Fun, CapPointer+1);
        }

		if(READ_PCI8(Bus, Dev, Fun, CapPointer) == 0x00 || READ_PCI8(Bus, Dev, Fun, CapPointer) >= 0xFF)
		{
            return WakeEvent;
		}
    }
  
    if((READ_PCI16(Bus, Dev, Fun, CapPointer+4) & 0x8000) == 0x8000) 
	{
        WakeEvent = TRUE;
        WRITE_PCI16(Bus, Dev, Fun, CapPointer+4, READ_PCI16(Bus, Dev, Fun, CapPointer+4) | 0x8000);
    }

    return WakeEvent;
}
//EIP567016 [USI][Lenovo-AIO][M90a-2][Internal]LEM OEM porting - PART3. <<

/**
  This function will check if system wakeup by onboard lan..
  This Hook will be used by wakeup module.
  
  @param[in]      EFI_PEI_SERVICES    Pointer to the PEI services table.
  @param[in]      WAKEUP_DEVICE_TYPE  The type of device that users want to wake up.
  @param[in][out] WakeUpStatus        Pointer to the WakeUpStatus.

  @retval EFI_STATUS         
**/
EFI_STATUS CheckWakeOnLanRoutine(
  IN  EFI_PEI_SERVICES **PeiServices,
  IN  WAKEUP_DEVICE_TYPE  DevType, 
  IN  OUT  BOOLEAN  *WakeUpStatus
)
{
//EIP567016 [USI][Lenovo-AIO][M90a-2][Internal]LEM OEM porting - PART3. >>
	UINT32  Back0 = 0; 
	UINT32 	Back1 = 0; 
	UINT32 	Back2 = 0; 
    EFI_STATUS  Status = EFI_UNSUPPORTED;
    
/*
    This routine will be invoked by Wakeup module, Project owner need return the right
    state that which wakup system.
    please update the *WakeUpStatus = TRUE OR FALSE.
*/
    PEI_TRACE((-1,PeiServices,"CheckWakeOnLanRoutine\n"));        

	*WakeUpStatus = FALSE;
    *WakeUpStatus = CheckOnBoardPmeStatus(0x00, 0x1F, 0x06); //hard code 
    if(*WakeUpStatus != TRUE) {
        
        Back0 = READ_PCI32(0x00, 0x1C, 0x00, 0x18);
        Back1 = READ_PCI32(0x00, 0x1C, 0x07, 0x18);
        Back2 = READ_PCI32(0x00, 0x1D, 0x00, 0x18);
    
        //Config Slot 
        WRITE_PCI8(0x00, 0x1C, 0x00, 0x19, 0x20);
        WRITE_PCI8(0x00, 0x1C, 0x00, 0x1A, 0x20);

        WRITE_PCI8(0x00, 0x1C, 0x07, 0x19, 0x21);
        WRITE_PCI8(0x00, 0x1C, 0x07, 0x1A, 0x21);
        
        WRITE_PCI8(0x00, 0x1D, 0x00, 0x19, 0x22);
        WRITE_PCI8(0x00, 0x1D, 0x00, 0x1A, 0x22);
    
        if(*WakeUpStatus != TRUE ) 
		{ 
            *WakeUpStatus = CheckPmeStatus(0x00, 0x1C, 0x00);
        }
        if(*WakeUpStatus != TRUE ) 
		{ 
            *WakeUpStatus = CheckPmeStatus(0x00, 0x1C, 0x07);
        }
        if(*WakeUpStatus != TRUE ) 
		{
            *WakeUpStatus = CheckPmeStatus(0x00, 0x1D, 0x00);
        }
        
        WRITE_PCI32(0x00, 0x1C, 0x00, 0x18, Back0);
        WRITE_PCI32(0x00, 0x1C, 0x07, 0x18, Back1);
        WRITE_PCI32(0x00, 0x1D, 0x00, 0x18, Back2);
    }

	if(*WakeUpStatus != TRUE) 
	{
		*WakeUpStatus = CheckOnBoardPmeStatus(0x00, 0x14, 0x03); //hard code for CNVI
	}
//EIP567016 [USI][Lenovo-AIO][M90a-2][Internal]LEM OEM porting - PART3. <<
    return (*WakeUpStatus) ? EFI_SUCCESS : EFI_UNSUPPORTED;
}

/**
  This function will check if system wakeup by ring..
  This Hook will be used by wakeup module.
  
  @param[in]      EFI_PEI_SERVICES    Pointer to the PEI services table.
  @param[in]      WAKEUP_DEVICE_TYPE  The type of device that users want to wake up.
  @param[in][out] WakeUpStatus        Pointer to the WakeUpStatus.

  @retval EFI_STATUS         
**/
EFI_STATUS CheckWakeOnRingRoutine(
  IN  EFI_PEI_SERVICES **PeiServices,
  IN  WAKEUP_DEVICE_TYPE  DevType, 
  IN  OUT  BOOLEAN  *WakeUpStatus
)
{
    EFI_STATUS  Status = EFI_UNSUPPORTED;
/*
    This routine will be invoked by Wakeup module, Project owner need return the right
    state that which wakup system.
    please update the *WakeUpStatus = TRUE OR FALSE.
*/
    PEI_TRACE((-1,PeiServices,"CheckWakeOnRingRoutine\n"));        

    return (*WakeUpStatus) ? EFI_SUCCESS : EFI_UNSUPPORTED;
}

/**
  This function will check if system wakeup by pci device..
  This Hook will be used by wakeup module.
  
  @param[in]      EFI_PEI_SERVICES    Pointer to the PEI services table.
  @param[in]      WAKEUP_DEVICE_TYPE  The type of device that users want to wake up.
  @param[in][out] WakeUpStatus        Pointer to the WakeUpStatus.

  @retval EFI_STATUS         
**/
EFI_STATUS CheckWakeOnPciDeviceRoutine(
  IN  EFI_PEI_SERVICES **PeiServices,
  IN  WAKEUP_DEVICE_TYPE  DevType, 
  IN  OUT  BOOLEAN  *WakeUpStatus
)
{
    EFI_STATUS  Status = EFI_UNSUPPORTED;
/*
    This routine will be invoked by Wakeup module, Project owner need return the right
    state that which wakup system.
    please update the *WakeUpStatus = TRUE OR FALSE.
*/
    PEI_TRACE((-1,PeiServices,"CheckWakeOnPciDeviceRoutine\n"));        

    return (*WakeUpStatus) ? EFI_SUCCESS : EFI_UNSUPPORTED;
}

/**
  This function will check if system wakeup by pci modem...
  This Hook will be used by wakeup module.
  
  @param[in]      EFI_PEI_SERVICES    Pointer to the PEI services table.
  @param[in]      WAKEUP_DEVICE_TYPE  The type of device that users want to wake up.
  @param[in][out] WakeUpStatus        Pointer to the WakeUpStatus.

  @retval EFI_STATUS         
**/
EFI_STATUS CheckWakeOnPciModemRoutine(
  IN  EFI_PEI_SERVICES **PeiServices,
  IN  WAKEUP_DEVICE_TYPE  DevType, 
  IN  OUT  BOOLEAN  *WakeUpStatus
)
{
    EFI_STATUS  Status = EFI_UNSUPPORTED;
/*
    This routine will be invoked by Wakeup module, Project owner need return the right
    state that which wakup system.
    please update the *WakeUpStatus = TRUE OR FALSE.
*/
    PEI_TRACE((-1,PeiServices,"CheckWakeOnPciModemRoutine\n"));        

    return (*WakeUpStatus) ? EFI_SUCCESS : EFI_UNSUPPORTED;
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
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
