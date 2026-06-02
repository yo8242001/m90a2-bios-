//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmtLockKBD.c
    AMT Lock KeyBoard Functions.

**/
#include <Token.h>
#include <Protocol/ConsoleControl.h>
#include <Protocol/DevicePath.h>
#include <Protocol/SimpleTextIn.h>
#include <Protocol/SimpleTextInEx.h>
#include <Protocol/AsfProtocol.h>  
#include <Library/MemoryAllocationLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/DebugLib.h>
#if (defined(LEGACYSREDIR_SUPPORT) && (LEGACYSREDIR_SUPPORT != 0))
#include <Protocol/AmiLegacySredir.h>
#include <Protocol/LegacyRegion2.h>
#else // (defined(LEGACYSREDIR_SUPPORT) && (LEGACYSREDIR_SUPPORT != 0))
#if (defined(CSM_SUPPORT) && (CSM_SUPPORT != 0))
#include "CSM/Csm.h"
#endif // (defined(CSM_SUPPORT) && (CSM_SUPPORT != 0))
#endif // (defined(LEGACYSREDIR_SUPPORT) && (LEGACYSREDIR_SUPPORT != 0))
//============================================================================
// Local defines for transaction types
//============================================================================
#define EFI_SIGNATURE_16(A,B)        ((A) | ((B)<<8))
#define EFI_SIGNATURE_32(A,B,C,D)    (EFI_SIGNATURE_16((A),(B)) | (EFI_SIGNATURE_16((C),(D)) << 16))
#define AMT_INT9_SIGNATURE           EFI_SIGNATURE_32 ('$', 'L', 'K', 'b')
#define SREDIR_FLAG_SIGNATURE        EFI_SIGNATURE_32 ('$', 'S', 'r', 'F')
#define END_DEVICE_PATH                END_DEVICE_PATH_TYPE
#define NODE_LENGTH(pPath) ((pPath)->Length[0]+((pPath)->Length[1]<<8))
#define NEXT_NODE(pPath) ((EFI_DEVICE_PATH_PROTOCOL*)((UINT8*)(pPath)+NODE_LENGTH(pPath)))
#define isEndNode(pDp) ((pDp)->Type==END_DEVICE_PATH)

#if (defined(CSM_SUPPORT) && (CSM_SUPPORT != 0))
/**
    Routine to find the Signature in Legacy Region

    @param StartAddress 
    @param Size 
    @param Signature 

    @retval UINT32

**/
UINT32
GetLegacyDriverSignaturePtr (
    IN UINT32               StartAddress,
    IN UINT32               Size,
    IN UINT32               Signature
)
{
    UINT8           *StartAddr = (UINT8 *)(UINTN)StartAddress;

    for ( ;(UINTN)StartAddr < (UINTN)(StartAddress + Size); StartAddr++ )
        if ( *(UINT32 *)StartAddr == Signature ) return ((UINT32)(UINTN)(UINT8 *)StartAddr);
    return FALSE;
}

/**
    Sub-Routine to lock keyboard.

    @param VOID

    @retval VOID

**/
VOID
LegacyBiosLockLocalKeyboard (VOID)
{
    EFI_STATUS                    Status;
    UINT32                        AmtInt9Ptr = 0;
    UINT32                        SredirFlagPtr = 0;
    EFI_LEGACY_REGION2_PROTOCOL   *Region;
    UINT32					      Granularity;

    // Get AMT Int 9h signature pointer.
    AmtInt9Ptr = GetLegacyDriverSignaturePtr ( \
                                    0xe0000, 0x20000, AMT_INT9_SIGNATURE );
    // Get Legacy Serial Redirection Flag signature pointer.
    SredirFlagPtr = GetLegacyDriverSignaturePtr ( \
                                    0x90000, 0x10000, SREDIR_FLAG_SIGNATURE );
    if ( !AmtInt9Ptr ) return ;
    // Locate Legacy Bios Protocol for lock/unlock shadow ram.
    Status = gBS->LocateProtocol(&gEfiLegacyRegion2ProtocolGuid, NULL, (VOID**)&Region);
    if (EFI_ERROR(Status)) return;

    // Unlock Shadow ram.
    Status = Region->UnLock( Region, 0xE0000, 0x20000,  &Granularity);
    if (EFI_ERROR(Status)) return;
    // Update Legacy Serial Redirection Flag pointer to AMT Int 9h.
    if(!SredirFlagPtr) 
        SredirFlagPtr = (AmtInt9Ptr + 4);
    *(UINT32*)(UINTN)(AmtInt9Ptr + 4) = (UINT32)(((UINTN)SredirFlagPtr & 0xFFFF) + \
                                        (((UINTN)SredirFlagPtr & 0xF0000) << 12) + \
                                        sizeof ( SREDIR_FLAG_SIGNATURE ));
    // Lock Shadow ram.
    Region->Lock( Region, 0xE0000, 0x20000, &Granularity );
}
#endif
/**
    Sub-Routine to check if need to disable keyboard or not

    @param Event 
    @param Context 

    @retval VOID

**/
VOID
EFIAPI
EventAllConsoleDevicesStarted
(
    IN EFI_EVENT Event,
    IN VOID *Context
)
{
    EFI_STATUS                          Status;
    EFI_HANDLE                          *SimpleTextInHandle;
    UINTN                               HandleNum, Index;
    EFI_DEVICE_PATH_PROTOCOL            *DevicePathNode;
    EFI_DEVICE_PATH_PROTOCOL            *DevicePath;
    EFI_SIMPLE_TEXT_INPUT_PROTOCOL      *SimpleTextIn;
    EFI_SIMPLE_TEXT_INPUT_EX_PROTOCOL   *SimpleTextInEx;
    PCI_DEVICE_PATH                     *PciDevicePath;
    ALERT_STANDARD_FORMAT_PROTOCOL      *AsfProtocol;
    ASF_BOOT_OPTIONS                    *AsfBootOptions;

    Status = gBS->LocateProtocol (
                  &gAlertStandardFormatProtocolGuid,
                  NULL,
                  (VOID**)&AsfProtocol
                  );

    if (EFI_ERROR (Status)) {
        return;
    }

    AsfBootOptions = AllocateZeroPool (sizeof (ASF_BOOT_OPTIONS));
    if (AsfBootOptions != NULL) {
        ///
        /// Get ASF Boot Options
        ///
        CopyMem (AsfBootOptions, &AsfProtocol->AsfBootOptions, sizeof (ASF_BOOT_OPTIONS));
    }

    // If not Lock keyboard, return !!
    if(!((AsfBootOptions->BootOptionsMaskByte1) & LOCK_KEYBOARD))
        return;

    // 2. Uninstall all the console splitter drivers except SOL.
    // Locate Simple Text Input Protocol Handle Buffer.
    Status = gBS->LocateHandleBuffer (  ByProtocol, \
                                        &gEfiSimpleTextInProtocolGuid, \
                                        NULL, \
                                        &HandleNum, \
                                        &SimpleTextInHandle  );
    if ( EFI_ERROR ( Status ) ) return ;

    // Search USB keyboard and Generic PS2 Keyboard Device Path.
    for ( Index = 0; Index < HandleNum; Index++ )
    {
        // Locate Simple Text Input Protocol.
        Status = gBS->HandleProtocol (  SimpleTextInHandle[Index], \
                                        &gEfiDevicePathProtocolGuid, \
                                        (VOID**)&DevicePath );
        if ( EFI_ERROR ( Status ) ) continue;

        DevicePathNode = DevicePath;
        while ( !isEndNode ( DevicePathNode ) ) 
        {
            PciDevicePath = (PCI_DEVICE_PATH *) DevicePathNode;
            if ((( DevicePathNode->Type == MESSAGING_DEVICE_PATH ) && \
                ( DevicePathNode->SubType == MSG_USB_DP )) || \
                (( DevicePathNode->Type == HARDWARE_DEVICE_PATH ) && \
                ( DevicePathNode->SubType == HW_PCI_DP ) && \
                ( PciDevicePath->Device == 0x1f ) && \
                ( PciDevicePath->Function == 0 ))) 
            {

                //  Locate Simple Text Input Protocol.
                Status = gBS->HandleProtocol (  SimpleTextInHandle[Index], \
                                                &gEfiSimpleTextInProtocolGuid, \
                                                (VOID **)&SimpleTextIn  );
                if ( EFI_ERROR ( Status ) ) break;

                // Uninstall Simple Text Input Protocol for stopping keyboard.
                Status = gBS->UninstallProtocolInterface ( \
                                            SimpleTextInHandle[Index], \
                                            &gEfiSimpleTextInProtocolGuid, \
                                            SimpleTextIn    );
                if ( EFI_ERROR ( Status ) ) break;

                // Locate Simple Text Input EX Protocol.
                Status = gBS->HandleProtocol ( \
                                        SimpleTextInHandle[Index], \
                                        &gEfiSimpleTextInputExProtocolGuid, \
                                        (VOID **)&SimpleTextInEx  );
                if ( EFI_ERROR ( Status ) ) break;

                // Uninstall Simple Text Input EX Protocol for stopping
                // SIO keyboard.
                Status = gBS->UninstallProtocolInterface ( \
                                        SimpleTextInHandle[Index], \
                                        &gEfiSimpleTextInputExProtocolGuid, \
                                        SimpleTextInEx  );
                break;
            }
            DevicePathNode = NEXT_NODE ( DevicePathNode );
        }
    }
}
/**
    Sub-Routine to check if need to disable legacy keyboard or not

    @param Event 
    @param Context 

    @retval VOID

**/
VOID
EFIAPI
LockLegacyKbd
(
    IN EFI_EVENT Event,
    IN VOID *Context
)
{
#if (defined(LEGACYSREDIR_SUPPORT) && (LEGACYSREDIR_SUPPORT != 0))
    EFI_STATUS                            Status;
    EFI_LEGACY_SREDIR_PROTOCOL            *LegacySredir;

    Status = gBS->LocateProtocol(&gEfiLegacySredirProtocolGuid, NULL, (VOID**)&LegacySredir);
    if(EFI_ERROR(Status)) return;
    Status = LegacySredir->EnableLegacySredir(LegacySredir);
    if(EFI_ERROR(Status)) return;
    // 1. Hook Int 9h for locking local keyboard but keep the Legacy SOL
    // working in CSM and Legacy OS.
#if (defined(CSM_SUPPORT) && (CSM_SUPPORT != 0))
    LegacyBiosLockLocalKeyboard ();
#endif
#endif
}
/**
    This function is the entry point for this DXE driver. It implements
    AMT lock keyboard function

    @param[in] ImageHandle       Image handle of this driver.
    @param[in] SystemTable       Global system service table.

    @retval EFI_DEVICE_ERROR     Initialization fails
    @retval EFI_SUCCESS          Initialization completes successfully.

**/
EFI_STATUS EFIAPI AmtLockKbdEntryPoint(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS                          Status;
    EFI_EVENT                           ConInConnectEvt;
    VOID                                *ConInNotifyReg;
    EFI_EVENT                           ConInExConnectEvt;
    VOID                                *ConInExNotifyReg;
    EFI_EVENT                           AllDriverConnectEvt;
    VOID                                *AllDriverExNotifyReg;
    ALERT_STANDARD_FORMAT_PROTOCOL      *AsfProtocol;
    ASF_BOOT_OPTIONS                    *AsfBootOptions;

    Status = gBS->LocateProtocol (
                  &gAlertStandardFormatProtocolGuid,
                  NULL,
                  (VOID**)&AsfProtocol
                  );

    if (EFI_ERROR (Status)) {
        return Status;
    }

    AsfBootOptions = AllocateZeroPool (sizeof (ASF_BOOT_OPTIONS));
    if (AsfBootOptions != NULL) {
        ///
        /// Get ASF Boot Options
        ///
        CopyMem (AsfBootOptions, &AsfProtocol->AsfBootOptions, sizeof (ASF_BOOT_OPTIONS));
    }

    // If not Lock keyboard, return !!
    if (AsfBootOptions->BootOptionsMaskByte1 & LOCK_KEYBOARD)
    {
        Status = gBS->CreateEvent (
                      EVT_NOTIFY_SIGNAL,
                      TPL_CALLBACK,
                      EventAllConsoleDevicesStarted,
                      NULL,
                      &ConInExConnectEvt
                      );
        ASSERT_EFI_ERROR (Status);

        gBS->RegisterProtocolNotify (
            &gEfiSimpleTextInputExProtocolGuid,
            ConInExConnectEvt,
            &ConInExNotifyReg
            );

        Status = gBS->CreateEvent (
                      EVT_NOTIFY_SIGNAL,
                      TPL_CALLBACK,
                      EventAllConsoleDevicesStarted,
                      NULL,
                      &ConInConnectEvt
                      );
        ASSERT_EFI_ERROR (Status);

        gBS->RegisterProtocolNotify (
            &gEfiSimpleTextInProtocolGuid,
            ConInConnectEvt,
            &ConInNotifyReg
            );

        Status = gBS->CreateEvent (
                      EVT_NOTIFY_SIGNAL,
                      TPL_CALLBACK,
                      LockLegacyKbd,
                      NULL,
                      &AllDriverConnectEvt
                      );
        ASSERT_EFI_ERROR (Status);

        gBS->RegisterProtocolNotify (
            &gBdsAllDriversConnectedProtocolGuid,
            AllDriverConnectEvt,
            &AllDriverExNotifyReg
            );
    }
    if (AsfBootOptions->BootOptionsMaskByte1 & LOCK_POWER_BUTTON);
    return EFI_SUCCESS;
}
