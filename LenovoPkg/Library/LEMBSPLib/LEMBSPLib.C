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
//**                     (C)Copyright 1984-2009  Lenovo Group                 **
//**                                                                          **
//**                               All Rights Reserved                        **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
//**                                                                          **
//**                            Phone: 86-10-58868888                         **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
// $Header:\LenovoPkg\Library\LEMBSPLib\LEMBSPLib.C   2012/12/4 11:00:11 lucifer $
//
// $Revision: 1 $
//
// $Date:2012/12/4 11:00:17  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Library\LEMBSPLib\LEMBSPLib.C $
//
// 1. 2012/12/4 11:00:11 lucifer $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: LEMBSPLib.c
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <EFI.h>
#include <token.h>
#include <AmiLib.h>
#include <AmiPeiLib.h>
#include <LEMBSPLibLinks.h>
#include <PPI/ReadOnlyVariable2.h>
#include <SetupLoadDefault.h>
#include <LemProductType.h>
#include <LEMWakeUp.h>
#include <LEMUsbLibSample.h>


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
typedef EFI_STATUS (OEM_FUNCTION2)(BOOLEAN *CheckFlag);
typedef EFI_STATUS (OEM_FUNCTION10)(UINT32 * ConnectStatus);

//Just be used in dxe module.
#if defined(BUILD_LEMBSP_DXE_LIB)
extern OEM_FUNCTION2 CHECK_AC_BATTERY_LOW_FUNC_LIST  EndOfCheckACBatteryLowFuncList;
extern OEM_FUNCTION10 CHECK_USB_PORT_STATE_LIST  EndOfCheckUsbPortStateList;
#endif

//Just be used in Pei code.
#if defined(BUILD_LEMBSP_PEI_LIB)
extern BOOLEAN IsRecovery(
    EFI_PEI_SERVICES  **PeiServices,
    EFI_PEI_PCI_CFG_PPI  *PciCfg,
    EFI_PEI_CPU_IO_PPI  *CpuIo
);
#endif


//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//Just be used in DXE module .
#if defined(BUILD_LEMBSP_DXE_LIB)
OEM_FUNCTION2 * CheckACBatteryLowFuncList[] = {CHECK_AC_BATTERY_LOW_FUNC_LIST NULL}; 
OEM_FUNCTION10 * CheckUsbPortConnectStateList[] = {CHECK_USB_PORT_STATE_LIST NULL};
#endif

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

#if defined(BUILD_LEMBSP_DXE_LIB)

/**
  Procedure:   CheckUsbPortConnectStateHook
  Description: This routine will loop the hook list and return the UsbPortConnectState.
               
  @param[in][out]BOOLEAN   *ConnectStatus 
  
  @retval EFI_STATUS
  
**/
EFI_STATUS
CheckUsbPortConnectStateHook(
    UINT32  *ConnectStatus 
)
{
    EFI_STATUS          Status = EFI_SUCCESS;
    UINTN i = 0;

    *ConnectStatus = 0;

#if defined LEM_OEM_PORTING_STYLE && LEM_OEM_PORTING_STYLE == 1
    Status = LEMCheckUSBConnectStatus(ConnectStatus);
#else
    for(i=0; CheckUsbPortConnectStateList[i]; i++)
        Status = CheckUsbPortConnectStateList[i](ConnectStatus);
#endif
    
    return Status;
}

/**
  Procedure:   CheckACBatteryLowHOOK
  Description: This routine will loop the hook list and return the AC Battery Low Status.
               
  @param[in][out]BOOLEAN   *CheckFlag 
  
  @retval EFI_STATUS
  
**/
EFI_STATUS
CheckACBatteryLowHOOK(
    BOOLEAN   *CheckFlag 
)
{
    EFI_STATUS          Status = EFI_SUCCESS;
    //UINTN i;

    //for(i=0; CheckACBatteryLowFuncList[i] && (*CheckFlag == FALSE); i++) {
    //    Status = CheckACBatteryLowFuncList[i](CheckFlag);
    //    if(EFI_ERROR(Status)) *CheckFlag = FALSE;
    //}
    
    return Status;
}
#endif ///BUILD_LEMBSP_DXE_LIB


//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
