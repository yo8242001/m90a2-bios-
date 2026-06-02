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
#include <LEMWakeupLibSample.h>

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
EFI_STATUS LEMCheckWakeEventRoutine(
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
    EFI_STATUS  Status = EFI_UNSUPPORTED;
    
/*
    This routine will be invoked by Wakeup module, Project owner need return the right
    state that which wakup system.
    please update the *WakeUpStatus = TRUE OR FALSE.
*/
    PEI_TRACE((-1,PeiServices,"CheckWakeOnLanRoutine\n"));        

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
