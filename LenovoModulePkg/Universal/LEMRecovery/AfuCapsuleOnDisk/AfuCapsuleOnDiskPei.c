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

//******************************************************************************
// $Header:\LenovoPkg\Universal\AfuCapsuleOnDisk\AfuCapsuleOnDiskPei.c  2018/04/12 17:50:40 $
//
// $Revision: 1 $
//
// $Date: 2018/04/12 15:18:33 $
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: AfuCapsuleOnDiskPei.c
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "Efi.h"
#include "token.h"
#include <AmiLib.h>
#include <AmiPeiLib.h>
#include <GenericVar.h>
#include <Library/LEMPOSTFlagLib.h>
#include <Setup.h>
#include <Library/LEMBSPLib.h>
#include <Ppi/EndOfPeiPhase.h>
#include <Ppi/ReadOnlyVariable2.h>
#include <Library/OEMEMLib.h>
#include <LEMBootMode.h>
#include "AfuCapsuleOnDisk.h"


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
EFI_STATUS
AfuCapsuleOnDiskPeiFunction(
    IN EFI_PEI_SERVICES  **PeiServices,
    IN EFI_PEI_NOTIFY_DESCRIPTOR *NotifyDescriptor,
    IN VOID                         *Ppi
);

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

// Notify list that are installed
static EFI_PEI_NOTIFY_DESCRIPTOR AfuCapsuleOnDiskPeiNotify[] =
{
    {
        EFI_PEI_PPI_DESCRIPTOR_NOTIFY_CALLBACK | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST,
        &gEfiEndOfPeiSignalPpiGuid,
        AfuCapsuleOnDiskPeiFunction
    }
};

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    Procedure:   AfuCapsuleOnDiskPeiFunction
    Description:  PPI Notify
    
    @param[in] EFI_PEI_SERVICES  **PeiServices,
    @param[in] EFI_PEI_NOTIFY_DESCRIPTOR *NotifyDescriptor,
    @param[in] VOID      *Ppi
    
    @retval  EFI_STATUS
**/
EFI_STATUS 
AfuCapsuleOnDiskPeiFunction(
    IN EFI_PEI_SERVICES  **PeiServices,
    IN EFI_PEI_NOTIFY_DESCRIPTOR *NotifyDescriptor,
    IN VOID                         *Ppi
){
    EFI_STATUS                      Status = EFI_SUCCESS;
    EFI_BOOT_MODE                   BootMode = 0;
    VOID                            *FirstHob = NULL;
    EFI_HOB_UEFI_CAPSULE            *EfiHobUefiCapsule;
    EFI_CAPSULE_HEADER              *EfiCapsuleHeader = NULL;
    EFI_HOB_GUID_TYPE               *AfuCapsuleOnDiskHob = NULL;
    EFI_GUID                        gCapsuleOnDiskDummyHobGuid = CAPSULE_ON_DISK_DUMMY_HOB_GUID;
    EFI_GUID                        gCapsuleOnDiskCapsuleUpdateHobGuid = CAPSULE_ON_DISK_CAPSULE_UPDATE_HOB_GUID;
//    EFI_GUID                        gCapsuleOnDiskBootModeHobGuid = CAPSULE_ON_DISK_BOOT_MODE_HOB_GUID;
    EFI_GUID                        gCapsuleOnDiskUpdateImageCapsuleGuid = CAPSULE_ON_DISK_UPDATE_IMAGE_CAPSULE_GUID;
    
    
    LEM_DEBUG (( DEBUG_INFO, "[Afu Capsule on disk] AfuCapsuleOnDiskPeiFunction entry \n"));
    
    Status = (*PeiServices)->CreateHob(PeiServices,
            EFI_HOB_TYPE_GUID_EXTENSION,
            sizeof(EFI_HOB_GUID_TYPE),
            &AfuCapsuleOnDiskHob);
    LEM_DEBUG (( DEBUG_INFO, "[Afu Capsule on disk] Create AfuCapsuleOnDiskHob %r \n",Status));
    if(EFI_ERROR(Status)) return Status;
    AfuCapsuleOnDiskHob->Name = gCapsuleOnDiskDummyHobGuid; //init
    
    (*PeiServices)->GetHobList(PeiServices, &FirstHob);
    if(FirstHob){
        EfiHobUefiCapsule = (EFI_HOB_UEFI_CAPSULE *)FirstHob;
        while (!EFI_ERROR(Status = FindNextHobByType(EFI_HOB_TYPE_UEFI_CAPSULE, &EfiHobUefiCapsule))) {
            EfiCapsuleHeader = (EFI_CAPSULE_HEADER *)(VOID *)(UINTN)EfiHobUefiCapsule->BaseAddress;
            if (!MemCmp(&EfiCapsuleHeader->CapsuleGuid, &gCapsuleOnDiskUpdateImageCapsuleGuid, sizeof(EFI_GUID))){
                if(AfuCapsuleOnDiskHob != NULL){
                    AfuCapsuleOnDiskHob->Name = gCapsuleOnDiskCapsuleUpdateHobGuid;
                    LEM_DEBUG (( DEBUG_INFO, "[Afu Capsule on disk] is gCapsuleOnDiskCapsuleUpdateHobGuid \n"));
                    return Status;
                }
            }
        }
    }
    
    if(!AmiCapsuleUpdateOnEsp(PeiServices)){
        LEM_DEBUG (( DEBUG_INFO, "[Afu Capsule on disk] NOT AmiCapsuleUpdateOnEsp \n"));
        return Status;
    }
    
    // Get current Boot Mode.
    Status = (*PeiServices)->GetBootMode(PeiServices, &BootMode);
    LEM_DEBUG (( DEBUG_INFO, "[Afu Capsule on disk] BootMode = %x \n",BootMode));
    if(EFI_ERROR(Status)) return Status;
    switch(BootMode){
        case BOOT_ON_S3_RESUME:
        case BOOT_ON_S4_RESUME:
        case BOOT_ON_S5_RESUME:
        case BOOT_ON_FLASH_UPDATE:
        case BOOT_IN_RECOVERY_MODE:
            break;
            
        default:
            if(AfuCapsuleOnDiskHob != NULL){
//                AfuCapsuleOnDiskHob->Name = gCapsuleOnDiskBootModeHobGuid;
                SetLEMBootOnSccmPhyRestart(1);
                LEM_DEBUG (( DEBUG_INFO, "[Afu Capsule on disk] is LEMBootOnSccmPhyRestart \n"));
                
                //    BootMode = BOOT_ON_FLASH_UPDATE;   //BOOT_ON_FLASH_UPDATE;
                //    Status = (*PeiServices)->SetBootMode(PeiServices, BootMode);
                //    LEM_DEBUG (( DEBUG_INFO, "[Afu Capsule on disk] SetBootMode BOOT_ON_FLASH_UPDATE %r \n",Status));
            }
            break;
    }
    
    return Status;
}
 
/**
    Procedure:   AfuCapsuleOnDiskPeiEntryPoint
    Description: This Function will store the 
    
    @param [in]EFI_FFS_FILE_HEADER       *FfsHeader, 
    @param [in]EFI_PEI_SERVICES          **PeiServices
    
    @retval EFI_STATUS
**/
EFI_STATUS
AfuCapsuleOnDiskPeiEntryPoint(
  IN EFI_FFS_FILE_HEADER       *FfsHeader,
  IN EFI_PEI_SERVICES          **PeiServices
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    
    
    Status = (*PeiServices)->NotifyPpi(PeiServices, AfuCapsuleOnDiskPeiNotify);
    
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
