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
// $Header:\LenovoPkg\Universal\LEMDeviceGuard\Sample\LEMDeviceGuardSample.c  2017/07/01 11:00:11  $
//
// $Revision: 1 $
//
// $Date:2012/12/4 11:00:17  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\LEMDeviceGuard\Sample\LEMDeviceGuardSample.c $
//
// 1. 2017/07/01 11:00:11  $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: LEMDeviceGuardSample.c
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "token.h"
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <AMIVfr.h>
#include <GenericVar.h>
#include <Setup.h>
#include <CpuSetupFeature.h>
#include <Library/PciLib.h>


//----------------------------------------------------------------------
// External Function/Variable Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Internal Function Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Global Variable Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Function Definitions
//----------------------------------------------------------------------

/**
  Kabylake LEMDeviceGuard Supported ?
  
  @param[in] None

  @retval BOOLEAN
            TRUE  - 
            FALSE - 
**/
BOOLEAN
LEMDeviceGuardSupported(
)
{
    //NOTE2: Device Guard should be disabled and hidden when 
    //Virtualization Extensions and IOMMU feature are not supported. 
    
    //NEED OEM+ODM Porting!!!
    //"OEM need to update them according to different platform."
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINTN                       VarSize = 0;
    AMICPU_SETUP_FEATURES       SetupCpuFeatures;
    EFI_GUID                    SetupGuid = SETUP_GUID;
    UINT8                       VTAvailable = 0;
    UINT8                       VTdAvailable = 0;
    
    VarSize = sizeof(AMICPU_SETUP_FEATURES);
    Status = pRS->GetVariable (L"AmiCpuSetupFeatures",
            &SetupGuid,
            NULL,
            &VarSize,
            &SetupCpuFeatures
            );
    if(!EFI_ERROR(Status)) VTAvailable = SetupCpuFeatures.VTAvailable;
    VTdAvailable = (READ_PCI32_NB(0xe4) & BIT23) ? 0 : 1;
    
    if(VTAvailable && VTdAvailable) return TRUE;
    else return FALSE;
}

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
//**                     (C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                               All Rights Reserved                           **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                            Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************
