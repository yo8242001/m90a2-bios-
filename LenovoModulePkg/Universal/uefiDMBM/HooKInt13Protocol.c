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
// $Header:\LenovoPkg\Universal\uefiDMBM\HooKInt13Protocol.c  2012/12/4 11:00:11 lucifer $
//
// $Revision: 1 $
//
// $Date:2012/12/4 11:00:17  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\uefiDMBM\HooKInt13Protocol.c $
//
// 1. 2012/12/4 11:00:11 lucifer $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: HooKInt13Protocol.c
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
#include <Protocol\LegacyBios.h>
#include <Protocol\LegacyBiosExt.h>
#include <Protocol/LoadedImage.h>
#include <Library\LEMBSPLib.h>
#include <Guid/EventLegacyBios.h>
#include <GenericVar.h>
#include "UefiDMBM.H"
#include "HooKInt13Protocol.h"
#include "Library\OEMEMLib.h"


//----------------------------------------------------------------------
// External Function/Variable Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Internal Function Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Global Variable Declaration
//----------------------------------------------------------------------
//EFI_HANDLE       ThisImageHandle = NULL;
UEFI_DMBM_HOOK_INT13_PROTOCOL    UefiDMBMHookInt13Protocol;

//----------------------------------------------------------------------
// Function Definitions
//----------------------------------------------------------------------

/**
    Procedure:  LocateAndLoadRawData
    Description:  This routine will filter F2 when critical error shown
        
    @param[in]  EFI_GUID *FfsGuid,- Pointer to GUID of the FFS file to read
    @param[in]  VOID     *Address,- Address of the buffer to read data into
    @param[in]  UINTN    *Size - Size of the buffer
    
    @retval  EFI_STATUS    - Successful
             EFI_NOT_FOUND - Couldn't find the binaries
    
**/
EFI_STATUS ReadGuidSection(
    IN EFI_GUID *FfsGuid,
    IN VOID     *Address,
    IN UINTN    *Size )
{
    EFI_STATUS                   Status;
    EFI_HANDLE                   *HandleBuffer = NULL;
    UINTN                        NumberOfHandles;
    UINTN                        Index;
    UINT32                       Authentication;
    EFI_FIRMWARE_VOLUME2_PROTOCOL *FwVolumeProtocol = NULL;

    // Locate the Firmware volume protocol
    Status = pBS->LocateHandleBuffer(
        ByProtocol,
        &gEfiFirmwareVolume2ProtocolGuid, 
        NULL,
        &NumberOfHandles,
        &HandleBuffer
    );
    if (EFI_ERROR(Status))  return Status;
    
    // Find and read raw data
    for (Index = 0; Index < NumberOfHandles; Index++) {
        Status = pBS->HandleProtocol(
            HandleBuffer[Index],
            &gEfiFirmwareVolume2ProtocolGuid,
            &FwVolumeProtocol
        );
        if (EFI_ERROR(Status)) continue;
        
        Status = FwVolumeProtocol->ReadSection(
            FwVolumeProtocol,
            FfsGuid,
            EFI_SECTION_ALL,
            0x0,
            Address,
            Size,
            &Authentication
        );
        if (Status == EFI_SUCCESS) break;
    }
    
    pBS->FreePool(HandleBuffer);
    return Status;
}
 
/**
    Procedure:  UefiDMBMHookInt13
    Description:  This routine will filter F2 when critical error shown
        
    @param[in] EFI_EVENT    Event,
    @param[in] VOID         *Context
    
    @retval  VOID
    
**/
VOID UefiDMBMHookInt13 (
    IN EFI_EVENT    Event,
    IN VOID         *Context
)
{
    EFI_STATUS  Status;
    VOID        *UefiDMBMHookInt13Rom = NULL;
    UINTN       UefiDMBMHookInt13RomSize = 0;
    UINT16      RomImageSegment = 0, RomImageOffset = 0;
    VOID        *BackupLegacyRegionPtr = NULL;
    EFI_GUID    UefiDMBMHookInt13SectionGuid  = UEFI_DMBM_HOOKINT13_ROM_SECTION_GUID;
    EFI_LEGACY_BIOS_PROTOCOL    *LegacyBios = NULL;
    EFI_IA32_REGISTER_SET       RegSet;

    pBS->CloseEvent(Event);

    //if(!ThisImageHandle) return;

    Status = pBS->LocateProtocol (&gEfiLegacyBiosProtocolGuid,NULL, &LegacyBios);
    if(EFI_ERROR(Status)) return;

    //Locate a rom as a GUIDed section of the image
    Status = ReadGuidSection(&UefiDMBMHookInt13SectionGuid,&UefiDMBMHookInt13Rom, &UefiDMBMHookInt13RomSize );

    UefiDMBMHookInt13Rom = (VOID*)((EFI_GUID*)UefiDMBMHookInt13Rom+1);
    UefiDMBMHookInt13RomSize -= sizeof(EFI_GUID);

    //due to this oprom execute on real mode
    //backup legacy region 7000:0000~8000:ffff
    BackupLegacyRegionPtr = NULL;
    Status = pBS->AllocatePool(EfiBootServicesData, 0x20000, &BackupLegacyRegionPtr);
    if(EFI_ERROR(Status)) return;
    pBS->CopyMem(BackupLegacyRegionPtr, (UINT8*)(UINTN)0x70000, 0x20000);

    //force to copy optionrom to 7000:0 and then execute it
    RomImageSegment = (UINT16)((UINT32)0x70000>>4);
    RomImageOffset = 3;
    pBS->CopyMem( (UINT8*)0x70000, UefiDMBMHookInt13Rom, UefiDMBMHookInt13RomSize);

    // Run 16bit optionrom app
    pBS->SetMem(&RegSet, sizeof (EFI_IA32_REGISTER_SET), 0 );
    LEM_DEBUG (( DEBUG_VERBOSE , "[Uefi Dmbm] UefiDMBMHookInt13LegacyBootEvent Run ROM\n"));
    Status = LegacyBios->FarCall86 (LegacyBios, RomImageSegment, RomImageOffset, &RegSet, 0, 0);
    LEM_DEBUG (( DEBUG_VERBOSE , "  FarCall86 Status = %r \n",Status));

    //due to this oprom execute on real mode
    //restore legacy region 7000:0000~8000:ffff
    if(BackupLegacyRegionPtr) {
        pBS->CopyMem((UINT8*)(UINTN)0x70000, BackupLegacyRegionPtr, 0x20000);    
        pBS->FreePool (BackupLegacyRegionPtr);
    }

    return;    
}
 
/**
    Procedure:  ActiveInt13Hook
    Description:  This routine will filter F2 when critical error shown
        
    @param[in] 
    
    @retval  EFI_STATUS
    
**/
EFI_STATUS ActiveInt13Hook()
{
    EFI_STATUS  Status = EFI_SUCCESS;
    EFI_EVENT   AMILegacyBootEvent;
    VOID		*Registration;
    UINT8		DMBMRunFlag = 0x55; //disable legacy DMBM execution flag value

    LEM_DEBUG (( DEBUG_VERBOSE , "[Uefi Dmbm] UefiDMBM HooKInt13 Actived! \n"));

    // Create AMI legacy boot event to execute Uefi DMBM Hook INT13 component
    Status = RegisterProtocolCallback(
        &gEfiEventLegacyBootGuid,
        UefiDMBMHookInt13,
        NULL, &AMILegacyBootEvent, &Registration
    );

    // Set flag to disable legacy DMBM execution
    if(!EFI_ERROR(Status)){
	    Status = pRS->SetVariable(
                            L"DMBMRunFlag",
                            &gLenovoDmVariableGuid,
                            EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_BOOTSERVICE_ACCESS,
                            sizeof(UINT8),
                            &DMBMRunFlag
                            );
    }
    return Status;
}
 
/**
    Procedure:  UefiDMBMHooKInt13Entry
    Description:  
        
    @param[in] EFI_HANDLE       ImageHandle,
    @param[in] EFI_SYSTEM_TABLE *SystemTable
    
    @retval  EFI_STATUS
    
**/
EFI_STATUS InstallUefiDMBMHooKInt13Protocol(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
    )
{
    EFI_STATUS  Status = EFI_SUCCESS;
    EFI_GUID    UefiDMBMHookProtocolGuid  = UEFI_DMBM_HOOKINT13_PROTOCOL_GUID;
    EFI_HANDLE  Handle = NULL;
    
    
    InitAmiLib(ImageHandle,SystemTable);
    
    // with while CSM is enabled 
    if (LEMIsCsmOff()) return EFI_ABORTED;
    
    //ThisImageHandle = ImageHandle;
    
    UefiDMBMHookInt13Protocol.ActiveInt13Hook = ActiveInt13Hook;
    
    //install protocol
    Status = pBS->InstallProtocolInterface(
        &Handle,
        &UefiDMBMHookProtocolGuid,
        EFI_NATIVE_INTERFACE,
        &UefiDMBMHookInt13Protocol
    );
    
    return Status;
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
