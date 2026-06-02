//*****************************************************************************
//*****************************************************************************
//**                                                                         **
//**  (C)Copyright 1985-2019, American Megatrends Software(KunShan) Co.,Ltd  **
//**                                                                         **
//**                           All Rights Reserved.                          **
//**                                                                         **
//**  Room 2101, Building 1, No. 198, Changjiang Middle Road, Kunshan City,  **
//**                          Jiangsu, China 215301                          **
//**                                                                         **
//**                         Phone (86)-512-57360204                         **
//**                                                                         **
//*****************************************************************************

/** @file
  Only produce the protocol in this file.

  Produce the ESRE for EC to the system and produce AmiReflashProtocol to the
  Reflash driver.

  ESRT - EFI SYSTEM RESOURCE TABLE
  ESRE - EFI SYSTEM RESOURCE ENTRY

  @par Specification Reference:
  [Unified Extensible Firmware Interface Specification, Version 2.7, Section 23.3, EFI System Resource Table](http://www.uefi.org/sites/default/files/resources/UEFI_Spec_2_7.pdf)
**/

#include <Guid/FmpCapsule.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/HobLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/DebugLib.h>
#include <Library/LnvCapsuleUpdateLib.h>
#include <Protocol/EsrtManagement.h>
#include <Protocol/AmiReflashProtocol.h>
#include <Capsule.h>
#include <Token.h>
#include <DevInfo.h>
#include <DevFlash.h>
#include <DevFmpCapAuth.h>
#include <DevFmpPlatInfo.h>
#include <DevLaunchFmp.h>
#include <DevMapTypeId.h>

/**
  Fill the Efi System Resource Entry for the device.

  @param[in] DevEsre the ESRE pointer waiting for inserting to the ESRT.
  @param[in] DevTypeGuid Pointer to the location in which the device GUID is
                placed.
**/
VOID
FillDevEsre (
    IN  EFI_SYSTEM_RESOURCE_ENTRY   *DevEsre ,
    IN  EFI_GUID                    *DevTypeGuid
)
{
    CopyGuid ( &DevEsre->FwClass , DevTypeGuid ) ;
    DevEsre->FwType                      = ESRT_FW_TYPE_DEVICEFIRMWARE ;
    DevEsre->FwVersion                   = GetCurrDevVer (DevTypeGuid) ;
    DevEsre->LowestSupportedFwVersion    = // use the EC_ROLLBACK_SUPPORT to control the rollback capability.
                                        #if DEV_ROLLBACK_SUPPORT
                                          0 ;
                                        #else
                                          GetCurrDevVer (DevTypeGuid) ;		//EIP596389 [Lenovo][USI][M90a-2] EC ESRT Table Update *
                                        #endif
    DevEsre->CapsuleFlags                = 0 ; // Porting it case by case, is used to indicate the capsule behavior.
    DevEsre->LastAttemptVersion          = GetCurrDevVer (DevTypeGuid) ;
    DevEsre->LastAttemptStatus           = LAST_ATTEMPT_STATUS_SUCCESS ;
	
	
    CopyGuid ( DevTypeGuid, &DevEsre->FwClass ) ;	//EIP515954 - Upgrade TPM WFU Patch ( fix 1.System hang; 2.Devices after TPM will disappear )
}

/**
  Update the Efi System Resource Entry for Embedded Controller to the
  Efi System Resource Table.
  You should only invoke this function when you indeed update the device
  ESRE.

  @param[in] DevEsre the ESRE pointer waiting for inserting to the ESRT.
**/
VOID
UpdateDevEsre (
    IN EFI_SYSTEM_RESOURCE_ENTRY   *DevEsre
)
{
    EFI_STATUS                  Status = EFI_SUCCESS ;
    ESRT_MANAGEMENT_PROTOCOL    *EsrtProtocol ;
    EFI_SYSTEM_RESOURCE_ENTRY   TmpEsrtTblEntry ;

    Status = gBS->LocateProtocol ( &gEsrtManagementProtocolGuid, NULL ,
                                    &EsrtProtocol ) ;
    if ( EFI_ERROR(Status) )
    {
        LEM_DEBUG (( DEBUG_ERROR ,
                    "[LDEVFWUPD] Error: %a locate EsrtManagementProtocol error with %r\n" ,
                    __FUNCTION__ , Status )) ;
        return ;
    }

    Status = EsrtProtocol->GetEsrtEntry ( &DevEsre->FwClass ,
                                        &TmpEsrtTblEntry ) ;
    if ( !EFI_ERROR(Status) )
    {
        Status = EsrtProtocol->UnRegisterEsrtEntry (
                                    &DevEsre->FwClass ) ;
        if ( EFI_ERROR(Status) )
        {
            LEM_DEBUG (( DEBUG_ERROR ,
                        "[LDEVFWUPD] Error: %a unregister the (%g) ESRE fail with %r\n" ,
                        __FUNCTION__ , &DevEsre->FwClass , Status )) ;
            return ;
        }
    }

    Status = EsrtProtocol->RegisterEsrtEntry ( DevEsre ) ;
    if ( EFI_ERROR(Status) )
    {
        LEM_DEBUG (( DEBUG_ERROR , "[LDEVFWUPD] Error: %a register the (%g) ESRE fail with %r" ,
                    __FUNCTION__ , &DevEsre->FwClass , Status )) ;
        return ;
    }

    LEM_DEBUG (( DEBUG_VERBOSE , "[LDEVFWUPD] %a Update the ESRE successfully\n" , __FUNCTION__ )) ;
}

/**
  Add all devices ESRE to the ESRT, the ESRT will be captured by the
  operating system.
**/
VOID
AddDevsEsre (
    VOID
)
{
    EFI_SYSTEM_RESOURCE_ENTRY   DevEsre ;
    EFI_GUID                    DevTypeGuid = {0} ;

    while ( (LnvNextDevInList(&DevTypeGuid) != EFI_OUT_OF_RESOURCES) )
    {
        FillDevEsre ( &DevEsre , &DevTypeGuid ) ;
        UpdateDevEsre ( &DevEsre ) ;
    }
}

/**
  The helper is used to update the Embedded Controller firmware.
  Reflash driver will invoke it to do the work.

  @retval EFI_ABORTED Abort the action, some critical error occurred.
  @retval EFI_SECURITY_VIOLATION Abort the action, can't make sure it is
            valid image.
**/
EFI_STATUS
DevCapUpdHelper (
    IN EFI_REFLASH_PROTOCOL *This
)
{
    EFI_GUID            DevTypeGuid = {0} ;
    UINT16              DrvsCount ;
    EFI_HANDLE          *DrvsHandle ;
    EFI_CAPSULE_HEADER  *DevFmpCapHdr ;
    UINT8               *CapsuleBuffer ;
    EFI_STATUS          Status ;

    if ( *(UINT32*)(This+1) != SIGNATURE_32('L', 'D', 'F', 'U') )
    {
        LEM_DEBUG (( DEBUG_WARN ,
                "[LDEVFWUPD] Warning: The Reflash is not installed by DevFwUpd component, skip\n" )) ;
        return EFI_ABORTED ;
    }

    DevFmpCapHdr = *(EFI_CAPSULE_HEADER**)((UINT32*)(This+1) + 1) ;

    CapsuleBuffer = (UINT8*)DevFmpCapHdr + DevFmpCapHdr->HeaderSize ;

    if ( !AuthFmpCap(DevFmpCapHdr) )
    {
        LEM_DEBUG (( DEBUG_WARN ,
                "[LDEVFWUPD] Warning: Authenticate the image unsuccessfully, it is invalid image\n" )) ;
        return EFI_SECURITY_VIOLATION ;
    }

    PrepareFmpPlatInfo ( MapTypeId(&DevFmpCapHdr->CapsuleGuid) ) ;
    DrvsCount = ((EFI_FIRMWARE_MANAGEMENT_CAPSULE_HEADER*)CapsuleBuffer)->EmbeddedDriverCount ;
    Status = gBS->AllocatePool (
                EfiBootServicesData ,
                sizeof(EFI_HANDLE) * DrvsCount ,
                (VOID**)&DrvsHandle ) ;
    if ( EFI_ERROR(Status) )
    {
        LEM_DEBUG (( DEBUG_WARN , "[LDEVFWUPD] Warning: Allocate pool for handle return %r\n" )) ;
        return Status ;
    }
    LaunchDevFmpDriver (
            (EFI_FIRMWARE_MANAGEMENT_CAPSULE_HEADER*)CapsuleBuffer ,
            DrvsHandle ) ;
    DevFlash ( DevFmpCapHdr ) ;
    UnloadCapFmpDriver ( DrvsHandle , DrvsCount ) ;
    gBS->FreePool ( DrvsHandle ) ;
    return EFI_SUCCESS ;
}

/**
  The helper is used to get the image which display when update the device.
  Reflash driver will invoke it to show the image to the user.
**/
EFI_STATUS
DevGetDisplayImageHelper (
    IN  EFI_REFLASH_PROTOCOL    *This ,
    OUT UINTN                   *CoordinateX ,
    OUT UINTN                   *CoordinateY ,
    OUT VOID                    **ImageAddress
)
{
    VOID    *HobList ;

    if( (CoordinateX == NULL) || (CoordinateY == NULL) ||
        (ImageAddress == NULL) )
    {
        LEM_DEBUG (( DEBUG_ERROR ,
                    "[LDEVFWUPD] Error: %a return %r\n" ,
                    __FUNCTION__ , EFI_INVALID_PARAMETER )) ;
        return EFI_INVALID_PARAMETER ;
    }

    for ( HobList = GetFirstHob(EFI_HOB_TYPE_UEFI_CAPSULE) ; HobList != NULL ;
            HobList = GetNextHob(EFI_HOB_TYPE_UEFI_CAPSULE, GET_NEXT_HOB(HobList)) )
    {
        EFI_CAPSULE_HEADER  *FwCapHdr ;
        EFI_GUID            WinsScreenImage = W8_SCREEN_IMAGE_CAPSULE_GUID ;

        FwCapHdr = (EFI_CAPSULE_HEADER*)((EFI_HOB_UEFI_CAPSULE*)HobList)->BaseAddress ;
        if ( CompareGuid ( &WinsScreenImage ,
                            &FwCapHdr->CapsuleGuid ) )
        {
            *CoordinateX    = ((W8_IMAGE_CAPSULE*)FwCapHdr)->ImageOffsetX ;
            *CoordinateY    = ((W8_IMAGE_CAPSULE*)FwCapHdr)->ImageOffsetY ;
            *ImageAddress   = ((W8_IMAGE_CAPSULE*)FwCapHdr)->Image ;
            LEM_DEBUG (( DEBUG_VERBOSE ,
                        "[LDEVFWUPD] Found the Windows Screen Image for EC Flash\n" )) ;
        }
    }

    return EFI_SUCCESS ;
}

/**
  Produce the AmiReflashProtocol to the Reflash driver which use update the
  device.
  Install the ReflashProtocol for device to the driver.

  @param[in] Handle the pointer to the device driver.
  @param[in] CapHdr the pointer to the buffer in which the capsule is placed.

  @return EFI_STATUS BootServices will return the status.
**/
EFI_STATUS
ProduceDevReflashProtocol (
    IN  EFI_HANDLE          *Handle ,
    IN  EFI_CAPSULE_HEADER  *CapHdr
)
{
    EFI_STATUS           Status ;
    EFI_REFLASH_PROTOCOL *ReflashProto ;

    Status = gBS->AllocatePool (
                EfiBootServicesData ,
                sizeof(EFI_REFLASH_PROTOCOL) +
                    sizeof(UINT32) + // Signature
                    sizeof(VOID*) , // Capsule Pointer
                &ReflashProto );
    if ( EFI_ERROR(Status) )
    {
        LEM_DEBUG (( DEBUG_ERROR , "[LDEVFWUPD] Error: Allocate pool %r\n" )) ;
        return Status ;
    }
    ReflashProto->CapUpdProgress = DevCapUpdHelper ;
    ReflashProto->GetDisplayImage = DevGetDisplayImageHelper ;
    *(UINT32*)(ReflashProto+1) = SIGNATURE_32('L', 'D', 'F', 'U') ;
    *(EFI_CAPSULE_HEADER**)((UINT32*)(ReflashProto+1) + 1) = CapHdr ;

    Status = gBS->InstallMultipleProtocolInterfaces (
                        Handle ,
                        &gAmiReflashProtocolGuid ,
                        ReflashProto , NULL ) ;
    LEM_DEBUG (( DEBUG_VERBOSE ,
                "[LDEVFWUPD] Install ReflashProtocol for device {%g}return %r\n" ,
                CapHdr->CapsuleGuid , Status )) ;
    return Status ;
}
