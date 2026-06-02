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
// $Header:\LenovoPkg\Library\OEMEMLib\OEMEMLibPei.c
//
// $Revision: 1 $
//
// $Date:2015/06/15 10:04:58     $
//*************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Library\OEMEMLib\OEMEMLibPei.c $
//
// 1. 2015/06/15 10:04:58	
//   Common Library for Lenovo/Think pkg&module
//*************************************************************************
//<AMI_FHDR_START>
//
// Name: OEMEMLibPei.c
//
// Description: 
//   This file include some library which are common for Lenovo/Think Pkg&modules
//
//<AMI_FHDR_END>
//************************************************************************


//------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------
#include <Efi.h>
#include <token.h>
#include <Dxe.h>
#include <Hob.h>
#include <AmiDxeLib.h>
#include <FFS.h>
#include <Library/OEMEMLib.h>
#include <Pei.h>
#include <Ppi\Stall.h>
#include <Library\HobLib.h>
#include <Ppi\ReadOnlyVariable2.h>


//------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------

//------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------
//#if defined AFU_CAPSULE_ON_DISK_SUPPORT && AFU_CAPSULE_ON_DISK_SUPPORT

#define AFU_CAPSULE_UPDATE_ON_DISK_GUID \
    {0x974231d5, 0xed4b, 0x44d1, 0x88, 0x70, 0xce, 0x51, 0x5c, 0xc1, 0x4d, 0x68}

#define CAPSULE_ON_DISK_UPDATE_IMAGE_CAPSULE_GUID \
    { 0x9438f8e8, 0x1bc5, 0x4610, 0x9f, 0xae, 0xa2, 0xa0, 0x59, 0xad, 0x47, 0x8b  }

//#endif    //#if defined AFU_CAPSULE_ON_DISK_SUPPORT && AFU_CAPSULE_ON_DISK_SUPPORT
//------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------

//------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------


/**
    Stalls execution for a passed in number of microseconds

        
    @param CONST EFI_PEI_SERVICES **PeiServices 
    @param UINT32 Microseconds- the number of microseconds to stall execution

         
    @retval VOID

**/
//VOID LemDelay(CONST EFI_PEI_SERVICES **PeiServices, UINT32 Microseconds)
//{
//    EFI_PEI_STALL_PPI *Stall;
//    EFI_STATUS Status = (*PeiServices)->LocatePpi(PeiServices,&gEfiPeiStallPpiGuid,0,NULL,(VOID**)&Stall);
    
//    if (EFI_ERROR(Status)) return;
    
//    Stall->Stall(PeiServices, Stall, Microseconds);
//}


/**
    Procedure:   PeiGetFFSDataAddress
    Description: Get PEI FFS Data
        
    @param[in]EFI_PEI_SERVICES     **PeiServices,
    @param[in]EFI_GUID             Guid,
    @param[in][out] UINTN          *DateAddress

    @retval EFI_STATUS

**/
EFI_STATUS
PeiGetFFSDataAddress (
    IN EFI_PEI_SERVICES     **PeiServices,
    IN EFI_GUID             Guid,
    IN OUT UINTN            *DateAddress
)
{
    EFI_STATUS                    Status = EFI_SUCCESS;
    EFI_FIRMWARE_VOLUME_HEADER    *pFV;
    UINTN                         FvNum=0;
    EFI_FFS_FILE_HEADER           *ppFile=NULL;
    
    while ( TRUE ) {
        Status = (*PeiServices)->FfsFindNextVolume( PeiServices, FvNum, &pFV );
        if ( EFI_ERROR( Status ) ) {
            return Status;
        }
        
        ppFile = NULL;

        while ( TRUE ) {
            Status = (*PeiServices)->FfsFindNextFile( PeiServices,
                                               EFI_FV_FILETYPE_RAW,
                                               pFV,
                                               &ppFile );
            
            if ( Status == EFI_NOT_FOUND ) {
                break;
            }
            
            if (!guidcmp( &ppFile->Name, &Guid )) {
                *DateAddress = (UINTN)((UINT8 *) ppFile + sizeof (EFI_FFS_FILE_HEADER));
                return EFI_SUCCESS;
            }
        }
        FvNum++;
    }
    
    return EFI_NOT_FOUND;
}


/**
    Procedure:   AmiCapsuleUpdateOnEsp
    Description: 
    
    @param[in]EFI_PEI_SERVICES     **PeiServices,

    @retval BOOLEAN

**/
BOOLEAN
AmiCapsuleUpdateOnEsp(
  IN EFI_PEI_SERVICES     **PeiServices
)
{
    EFI_STATUS                          Status = EFI_SUCCESS;
    EFI_PEI_READ_ONLY_VARIABLE2_PPI     *ReadOnlyVar2 = NULL;
    static  EFI_GUID                    EfiPeiReadOnlyVariable2PpiGuid = EFI_PEI_READ_ONLY_VARIABLE2_PPI_GUID;
    UINTN                               VarSize = 0;
    UINT8                               AfuCapsuleUpdateOnDisk = 0;
    EFI_GUID                            AfuCapsuleUpdateOnDiskGuid = AFU_CAPSULE_UPDATE_ON_DISK_GUID;
    
    
    if(PeiServices == NULL || *PeiServices == NULL) return FALSE;
    
    Status = (*PeiServices)->LocatePpi(
            PeiServices,
            &EfiPeiReadOnlyVariable2PpiGuid,
            0,
            NULL,
            &ReadOnlyVar2
           );
    if(EFI_ERROR(Status)) return FALSE;
    
    VarSize = sizeof(UINT8);
    Status = ReadOnlyVar2->GetVariable(ReadOnlyVar2,L"AmiCapsuleUpdateOnEsp",
              &AfuCapsuleUpdateOnDiskGuid,
              NULL,
              &VarSize,
              &AfuCapsuleUpdateOnDisk
             );
    if(EFI_ERROR(Status)) return FALSE;
    if(!AfuCapsuleUpdateOnDisk) return FALSE;
    
    return TRUE;
}

/**
    Procedure:   IsAmiCapsuleOnDiskUpdate
    Description: 

    @param IN EFI_PEI_SERVICES **PeiServices
                        
    @retval BOOLEAN
            
**/
BOOLEAN
IsAmiCapsuleOnDiskUpdate(
  IN EFI_PEI_SERVICES **PeiServices
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    EFI_HOB_GUID_TYPE               *AfuCapsuleOnDiskHob = NULL;
    EFI_GUID                        gCapsuleOnDiskUpdateImageCapsuleGuid = CAPSULE_ON_DISK_UPDATE_IMAGE_CAPSULE_GUID;
    VOID                            *FirstHob = NULL;
    EFI_HOB_UEFI_CAPSULE            *EfiHobUefiCapsule = NULL;
    EFI_CAPSULE_HEADER              *EfiCapsuleHeader = NULL;
    
    
    if(PeiServices == NULL || *PeiServices == NULL) return FALSE;
    
    (*PeiServices)->GetHobList(PeiServices, &FirstHob);
    if(FirstHob){
        EfiHobUefiCapsule = (EFI_HOB_UEFI_CAPSULE *)FirstHob;
        while (!EFI_ERROR(Status = FindNextHobByType(EFI_HOB_TYPE_UEFI_CAPSULE, &EfiHobUefiCapsule))) {
            EfiCapsuleHeader = (EFI_CAPSULE_HEADER *)(VOID *)(UINTN)EfiHobUefiCapsule->BaseAddress;
            if (!MemCmp(&EfiCapsuleHeader->CapsuleGuid, &gCapsuleOnDiskUpdateImageCapsuleGuid, sizeof(EFI_GUID))){
                LEM_DEBUG (( DEBUG_INFO, "[Afu Capsule on disk] Is Ami Capsule On Disk Update \n"));
                return TRUE;
            }
        }
    }
    
    return FALSE;
}
//#endif    //#if defined AFU_CAPSULE_ON_DISK_SUPPORT && AFU_CAPSULE_ON_DISK_SUPPORT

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
