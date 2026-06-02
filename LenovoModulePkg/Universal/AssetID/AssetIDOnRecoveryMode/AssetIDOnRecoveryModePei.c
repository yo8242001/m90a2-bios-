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
// $Header:\LenovoPkg\Universal\AssetID\AssetIDOnRecovery\AssetIDOnRecoveryModePei.c   2012/12/4 11:00:11 lucifer $
//
// $Revision: 1 $
//
// $Date:2012/12/4 11:00:17  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\AssetID\AssetIDOnRecovery\AssetIDOnRecoveryModePei.c $
//
// 3. 2017/09/13 15:53:12 IvanHu $
//   Get boot mode by NotifyPpi.
//
// 2. 2016/09/29 16:00:00 IvanHu $
//   Clear AssetID behavior remove to Dxe.
//
// 1. 2012/12/4 11:00:11 lucifer $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: AssetIDOnRecoveryModePei.c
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
#include <PEI.h>
#include <AmiLib.h>
#include <AmiPeiLib.h>
#include <Ppi\Stall.h>
#include <LEMCommonDef.h>
#include <AssetIDLib.h>
#include <Library\OEMEMLib.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

EFI_STATUS
SetRecoveryModeFlag(
    IN EFI_PEI_SERVICES  **PeiServices,
    IN EFI_PEI_NOTIFY_DESCRIPTOR *NotifyDescriptor,
    IN VOID *Ppi
);

// Notify list that are installed
static EFI_PEI_NOTIFY_DESCRIPTOR NotifySetRecoveryModeFlag[] =
{
    {
        EFI_PEI_PPI_DESCRIPTOR_NOTIFY_CALLBACK,
        &gEfiPeiMasterBootModePpiGuid,
        SetRecoveryModeFlag
    },
    {
        EFI_PEI_PPI_DESCRIPTOR_NOTIFY_CALLBACK | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST,
        &gEfiPeiBootInRecoveryModePpiGuid,
        SetRecoveryModeFlag
    }
};

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    Procedure:    PeiDelay
    Description:  Delay in PEI(use PEI stall serveice)
        
    @param EFI_PEI_SERVICES **PeiServices,
    @param UINT32 Microseconds
    
    @retval VOID
    
**/
VOID PeiDelay(
    EFI_PEI_SERVICES **PeiServices,
    UINT32 Microseconds)
{
    EFI_STATUS Status;
    EFI_PEI_STALL_PPI *pStall = NULL;

    Status = (*PeiServices)->LocatePpi(PeiServices, &gEfiPeiStallPpiGuid, 0, NULL, &pStall);
    if(EFI_ERROR(Status)) return ;
    pStall->Stall(PeiServices, pStall, Microseconds);
}

/**
    Procedure:    SetRecoveryModeFlag
    Description:   
        
    @param [in]EFI_PEI_SERVICES **PeiServices,
    @param [in]EFI_PEI_NOTIFY_DESCRIPTOR *NotifyDescriptor,
    @param [in]VOID *Ppi
    @retval EFI_STATUS
    
**/
EFI_STATUS
SetRecoveryModeFlag(
    IN EFI_PEI_SERVICES **PeiServices,
    IN EFI_PEI_NOTIFY_DESCRIPTOR *NotifyDescriptor,
    IN VOID *Ppi
)
{
    EFI_STATUS Status = EFI_SUCCESS;
    BOOLEAN RecoveryOnLastBoot = FALSE;
    EFI_GUID RecoveryModeHobGuid = GUID_ASSETID_ON_RECOVERY_HOB;
    UINT8 RecoveryFlag = 0;
    UINT32 BootMode = 0;
    ASSETID_RECOVERYMODE_HOB *RecoveryModeHob;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[assetid] SetRecoveryModeFlag entry \n"));
    
    //If this boot is recovery, skip record the recovery flag for clear PAP/POP
    Status = (*PeiServices)->GetBootMode (PeiServices, &BootMode);
    if(EFI_ERROR(Status)) return Status;
    LEM_DEBUG (( DEBUG_VERBOSE, "  GetBootMode BootMode = %x \n",BootMode));
    //If recovery mode, set cmos flag
    if(BootMode == BOOT_IN_RECOVERY_MODE) {
        RtcWriteLib(ASSETID_ON_RECOVERY_FLAG_REG , ASSETID_ON_RECOVERY_FLAG_VALUE);
        PeiDelay(PeiServices, 100);
        return Status;
    }

    // If not recovery mode, check the recovery flag in CMOS
    // User may do recovery by recovery jumper, but recovery not finished
    // PAP&POP still need to be cleared if normal boot.
    RecoveryFlag = RtcReadLib(ASSETID_ON_RECOVERY_FLAG_REG);
    if(RecoveryFlag == ASSETID_ON_RECOVERY_FLAG_VALUE) {
        RecoveryOnLastBoot = TRUE;
    }

    Status=(*PeiServices)->CreateHob(PeiServices,
                                     EFI_HOB_TYPE_GUID_EXTENSION, 
                                     sizeof(ASSETID_RECOVERYMODE_HOB),
                                     &RecoveryModeHob);

    if (!EFI_ERROR(Status)) {
        RecoveryModeHob->Header.Name = RecoveryModeHobGuid;
        RecoveryModeHob->RecoveryOnLastBoot = RecoveryOnLastBoot;
        LEM_DEBUG (( DEBUG_VERBOSE, "  RecoveryOnLastBoot = %x \n",RecoveryOnLastBoot));
    }

    return Status;
}

/**
    Procedure:    AssetIDRecoveryModePeiEntry
    Description:  Clear system password invalid error when save&exit.  
        
    @param[in]EFI_FFS_FILE_HEADER *FfsHeader,
    @param[in]EFI_PEI_SERVICES **PeiServices
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
AssetIDRecoveryModePeiEntry(
  IN EFI_FFS_FILE_HEADER *FfsHeader,
  IN EFI_PEI_SERVICES **PeiServices
)
{
    EFI_STATUS Status = EFI_SUCCESS;
    
    Status = (*PeiServices)->NotifyPpi(PeiServices, &NotifySetRecoveryModeFlag[0]);
    
    return Status;
}

//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                    (C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                            All Rights Reserved                           **
//**                                                                          **
//**        No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                         Phone: 86-10-58868888                            **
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
