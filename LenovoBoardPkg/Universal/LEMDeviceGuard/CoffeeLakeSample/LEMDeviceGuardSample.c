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
#include <OemSetup.h>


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
    SETUP_CPU_FEATURES          SetupCpuFeatures;
    SETUP_VOLATILE_DATA         SetupVolatileData;
    EFI_GUID                    SetupGuid = SETUP_GUID;
    UINT8                       VTAvailable = 0;
    UINT8                       VTdAvailable = 0;
    
    
    VarSize = sizeof(SETUP_CPU_FEATURES);
    Status = pRS->GetVariable (L"SetupCpuFeatures",
                    &SetupGuid,
                    NULL,
                    &VarSize,
                    &SetupCpuFeatures
                );
    if(!EFI_ERROR(Status)) VTAvailable = SetupCpuFeatures.VTAvailable;
    
    VarSize = sizeof (SETUP_VOLATILE_DATA);
    Status = pRS->GetVariable (L"SetupVolatileData",
                    &SetupGuid,
                    NULL,
                    &VarSize,
                    &SetupVolatileData
                );
    if(!EFI_ERROR(Status)) VTdAvailable = SetupVolatileData.VTdAvailable;
    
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
