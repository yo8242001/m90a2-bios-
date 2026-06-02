//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file

PdrRecoveryPei main file

**/
#include "PdrRecoveryPei.h"
#include <token.h> 
#include <Library/IoLib.h> 

EFI_PEI_DEVICE_RECOVERY_MODULE_PPI  *gPdrRecoveryDevicePpi;

/**
    Function to check whether system in recovey mode.

    @param PeiServices Describes the list of possible PEI Services.

    @retval BOOLEAN Return TRUE if system is in recovery mode.

**/
BOOLEAN
IsRecoveryMode(
    IN  CONST EFI_PEI_SERVICES  **PeiServices
)
{
    EFI_STATUS      Status;
    EFI_BOOT_MODE   BootMode;
    VOID            *Ppi;

    Status = PeiServicesGetBootMode( &BootMode );
    if( !EFI_ERROR(Status) && (BootMode == BOOT_IN_RECOVERY_MODE) )
        return TRUE;

    Status = PeiServicesLocatePpi(
                &gEfiPeiBootInRecoveryModePpiGuid,
                0,
                NULL,
                &Ppi );
    if( !EFI_ERROR(Status) )
        return TRUE;

    return FALSE;
}
/**
    Implement of GetNumberRecoveryCapsules

    @param PeiServices Describes the list of possible PEI Services
    @param This
    @param NumberRecoveryCapsules

    @retval EFI_STATUS

**/
EFI_STATUS
EFIAPI
PdrGetNumber(
    IN  EFI_PEI_SERVICES                    **PeiServices,
    IN  EFI_PEI_DEVICE_RECOVERY_MODULE_PPI  *This,
    OUT UINTN                               *NumberRecoveryCapsules
)
{
    if( NumberRecoveryCapsules == NULL )
        return EFI_INVALID_PARAMETER;

    *NumberRecoveryCapsules = 0x01;

    return EFI_SUCCESS;
}
/**
    Implement of GetRecoveryCapsuleInfo

    @param PeiServices Describes the list of possible PEI Services
    @param This
    @param CapsuleInstance
    @param Size
    @param CapsuleType

    @retval EFI_STATUS

**/
EFI_STATUS
EFIAPI
PdrGetInfo(
    IN  EFI_PEI_SERVICES                    **PeiServices,
    IN  EFI_PEI_DEVICE_RECOVERY_MODULE_PPI  *This,
    IN  UINTN                               CapsuleInstance,
    OUT UINTN                               *Size,
    OUT EFI_GUID                            *CapsuleType
)
{
    EFI_STATUS  Status;
    UINTN       PdrBase;
    UINTN       PdrLimit;

    if( Size == NULL )
        return EFI_INVALID_PARAMETER;

    Status = GetFlashRegion( FlashRegionPlatformData, &PdrBase, &PdrLimit );
    if( !EFI_ERROR(Status) )
        *Size = PdrLimit - PdrBase + 0x01;
    else
        *Size = (UINTN)PcdGet32( PcdRecoveryImageSize );

    if( CapsuleType != NULL )
        CopyGuid( CapsuleType, &gBlockDeviceCapsuleGuid );

    return EFI_SUCCESS;
}
/**
    Report PdrRecovery loads image size to AMI recovery hob

    @param PdrImageSize

    @retval VOID

**/
VOID
ReportRecoverySize(
    IN  UINT32  PdrImageSize
)
{
    RECOVERY_IMAGE_HOB  *RecoveryHob;
    EFI_GUID            RecoveryHobGuid = AMI_RECOVERY_IMAGE_HOB_GUID;

    RecoveryHob = NULL;
    RecoveryHob = (RECOVERY_IMAGE_HOB*)GetFirstGuidHob( &RecoveryHobGuid );
    if( RecoveryHob != NULL )
        RecoveryHob->ImageSize = PdrImageSize;
}
/**
    Implement of LoadRecoveryCapsule

    @param PeiServices Describes the list of possible PEI Services
    @param This
    @param CapsuleInstance
    @param Buffer

    @retval EFI_STATUS

**/
EFI_STATUS
EFIAPI
PdrLoadCapsule(
    IN  EFI_PEI_SERVICES                    **PeiServices,
    IN  EFI_PEI_DEVICE_RECOVERY_MODULE_PPI  *This,
    IN  UINTN                               CapsuleInstance,
    OUT VOID                                *Buffer
)
{
    EFI_STATUS  Status;
    UINTN       PdrBase;
    UINTN       PdrLimit;
    UINT32      LoadSize;

    Status = GetFlashRegion( FlashRegionPlatformData, &PdrBase, &PdrLimit );
    if( !EFI_ERROR(Status) )
        LoadSize = (UINTN)(PdrLimit - PdrBase + 0x01);
    else
        LoadSize = PcdGet32( PcdRecoveryImageSize );

    Status = FlashRegionOperation(
                FlashRegionPlatformData,
                FlashRegionRead,
                0,
                LoadSize,
                Buffer );
    if( EFI_ERROR(Status) )
    {
        DEBUG((DEBUG_INFO,"PdrRecovery read PDR failed\n"));
    }

    ReportRecoverySize( LoadSize );

    return Status;
}
/**
    Install PdrRecovery module's EFI_PEI_DEVICE_RECOVERY_MODULE_PPI

    @param PeiServices

    @retval EFI_STATUS

**/
EFI_STATUS
InstallPdrRecoveryPpi(
    IN  CONST EFI_PEI_SERVICES  **PeiServices
)
{
    EFI_STATUS                          Status;
    EFI_PEI_DEVICE_RECOVERY_MODULE_PPI  *PdrRecoveryPpi;
    EFI_PEI_PPI_DESCRIPTOR              *PdrRecoveryDescriptor;

    Status = PeiServicesAllocatePool(
                sizeof(EFI_PEI_DEVICE_RECOVERY_MODULE_PPI),
                &PdrRecoveryPpi );
    if( EFI_ERROR(Status) )
        return Status;

    PdrRecoveryPpi->GetNumberRecoveryCapsules = PdrGetNumber;
    PdrRecoveryPpi->GetRecoveryCapsuleInfo = PdrGetInfo;
    PdrRecoveryPpi->LoadRecoveryCapsule = PdrLoadCapsule;

    gPdrRecoveryDevicePpi = PdrRecoveryPpi;

    Status = PeiServicesAllocatePool(
                sizeof(EFI_PEI_PPI_DESCRIPTOR),
                &PdrRecoveryDescriptor );
    if( EFI_ERROR(Status) )
        return Status;

    PdrRecoveryDescriptor->Flags = EFI_PEI_PPI_DESCRIPTOR_PPI | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST;
    PdrRecoveryDescriptor->Guid = &gEfiPeiDeviceRecoveryModulePpiGuid;
    PdrRecoveryDescriptor->Ppi = (VOID*)PdrRecoveryPpi;

    PeiServicesInstallPpi( PdrRecoveryDescriptor );

    return EFI_SUCCESS;
}
/**
    Function which will be triggered when EFI_PEI_DEVICE_RECOVERY_MODULE_PPI
    is installed. This is in order to make sure PdrRecovery module's ppi is installed
    after AMI Recovey module's ppi is installed.

    @param PeiServices Describes the list of possible PEI Services.
    @param NotifyDescriptor Address of the notification descriptor data structure.
    @param Ppi Address of the PPI that was installed.

    @retval EFI_STATUS Status of the notification.

**/
EFI_STATUS
EFIAPI
InstallPdrRecoveryPpiNotify(
    IN  EFI_PEI_SERVICES            **PeiServices,
    IN  EFI_PEI_NOTIFY_DESCRIPTOR   *NotifyDescriptor,
    IN  VOID                        *Ppi
)
{
    EFI_PEI_DEVICE_RECOVERY_MODULE_PPI  *RecoveryPpi;
    EFI_STATUS                          Status;
    UINTN                               Instance;

    RecoveryPpi = (EFI_PEI_DEVICE_RECOVERY_MODULE_PPI*)Ppi;

    //Make sure this notify is not triggered by installing PdrRecovey module's ppi.
    if( RecoveryPpi == gPdrRecoveryDevicePpi )
        return EFI_SUCCESS;

    //Make sure PdrRecovey module's ppi didn't be installed before.
    for( Instance = 0, Status = EFI_NOT_FOUND; !EFI_ERROR(Status); Instance++ )
    {
        Status = PeiServicesLocatePpi(
                    &gEfiPeiDeviceRecoveryModulePpiGuid,
                    Instance,
                    NULL,
                    (VOID**)&RecoveryPpi );
        if( !EFI_ERROR(Status) && (RecoveryPpi == gPdrRecoveryDevicePpi) )
            return EFI_SUCCESS;
    }

    Status = InstallPdrRecoveryPpi( PeiServices );
    if( EFI_ERROR(Status) )
    {
        DEBUG((DEBUG_INFO,"PdrRecovery install ppi failed\n"));
        return Status;
    }

    return EFI_SUCCESS;
}
/**
    Notify function which will be triggered when EFI_PEI_DEVICE_RECOVERY_MODULE_PPI
    is installed. This is in order to make sure PdrRecovery module's ppi is installed
    after AMI Recovey module's ppi is installed.

    @param PeiServices Describes the list of possible PEI Services.

    @retval EFI_STATUS Return EFI_SUCCESS if notify successfully.

**/
EFI_STATUS
NotifyPdrRecoveryPpi(
    IN  CONST EFI_PEI_SERVICES  **PeiServices
)
{
    EFI_STATUS                  Status;
    EFI_PEI_NOTIFY_DESCRIPTOR   *NotifyDescriptor;

    Status = PeiServicesAllocatePool(
                sizeof(EFI_PEI_NOTIFY_DESCRIPTOR),
                (VOID**)&NotifyDescriptor );
    if( EFI_ERROR(Status) )
        return Status;

    NotifyDescriptor->Flags = EFI_PEI_PPI_DESCRIPTOR_NOTIFY_CALLBACK | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST;
    NotifyDescriptor->Guid = &gEfiPeiDeviceRecoveryModulePpiGuid;
    NotifyDescriptor->Notify = InstallPdrRecoveryPpiNotify;

    Status = PeiServicesNotifyPpi( NotifyDescriptor );
    if( EFI_ERROR(Status) )
    {
        DEBUG((DEBUG_INFO,"PdrRecovery notify failed\n"));
        return Status;
    }

    return EFI_SUCCESS;
}
/**
    Trigger AMI recovery process

    @param PeiServices Describes the list of possible PEI Services

    @retval EFI_STATUS

**/
EFI_STATUS
TriggerRecoveryMode(
    IN  CONST EFI_PEI_SERVICES  **PeiServices
)
{
    EFI_STATUS              Status;
    EFI_PEI_PPI_DESCRIPTOR  *RecoveryModePpi;

    Status = PeiServicesAllocatePool(
                sizeof(EFI_PEI_PPI_DESCRIPTOR),
                (VOID**)&RecoveryModePpi );
    if( EFI_ERROR(Status) )
        return Status;

    RecoveryModePpi->Flags = EFI_PEI_PPI_DESCRIPTOR_PPI | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST;
    RecoveryModePpi->Guid = &gEfiPeiBootInRecoveryModePpiGuid;
    RecoveryModePpi->Ppi = NULL;

    PeiServicesSetBootMode( BOOT_IN_RECOVERY_MODE );
    PeiServicesInstallPpi( RecoveryModePpi );

    return EFI_SUCCESS;
}
/**
    Module entry point

    @param FileHandle   Handle of the file being invoked.
    @param PeiServices  Describes the list of possible PEI Services.

    @retval EFI_STATUS  based on result

**/
EFI_STATUS
EFIAPI
PdrRecoveryPeiEntry(
    IN  EFI_PEI_FILE_HANDLE     FileHandle,
    IN  CONST EFI_PEI_SERVICES  **PeiServices
)
{
    EFI_STATUS  Status;
    
//BIOS will do PDR recovery only if BBR Jumper is not presented
    UINT8 IfBBRJumper;
    
    IoWrite8(0x72, CMOS_LOAD_DEFAULT_FLAG);
    IfBBRJumper = IoRead8(0x73);
    if(IfBBRJumper == CMOS_LOAD_DEFAULT_FLAG){ //If BBR jumper is presented, do not perform PDR recovery
        return EFI_UNSUPPORTED; 
    }    
//BIOS will do PDR recovery only if BBR Jumper is not presented

    //If system is already in recovery mode
    if( IsRecoveryMode( PeiServices ) == TRUE )
    {
        //Just register notify to install device recovery module ppi
        NotifyPdrRecoveryPpi( PeiServices );

        return EFI_SUCCESS;
    }

    if( ForcePdrRecovery( PeiServices ) == FALSE )
        return EFI_UNSUPPORTED;

    Status = TriggerRecoveryMode( PeiServices );
    if( EFI_ERROR(Status) )
        return Status;

    Status = NotifyPdrRecoveryPpi( PeiServices );
    if( EFI_ERROR(Status) )
        return Status;

    return EFI_SUCCESS;
}