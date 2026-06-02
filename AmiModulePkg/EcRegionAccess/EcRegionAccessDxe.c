#include "EcRegionAccessDxeInc.h"

BOOLEAN
IsUpdateBootFlow(
    IN  VOID
)
{
    EFI_BOOT_MODE   BootMode;

    BootMode = GetBootModeHob();
    if( BootMode == BOOT_ON_FLASH_UPDATE )
        return TRUE;

    return FALSE;
}

BOOLEAN
FmpCapsuleAvailable(
    IN  VOID
)
{
    EFI_HOB_UEFI_CAPSULE    *CapsuleHob;

    for( CapsuleHob = GetFirstHob( EFI_HOB_TYPE_UEFI_CAPSULE );
         CapsuleHob != NULL;
         CapsuleHob = GetNextHob( EFI_HOB_TYPE_UEFI_CAPSULE, GET_NEXT_HOB(CapsuleHob) ) )
    {
        EFI_CAPSULE_HEADER  *Capsule;

        Capsule = (EFI_CAPSULE_HEADER*)(UINTN)CapsuleHob->BaseAddress;
        DebugPrint((UINTN)-1, "[Kuan] Capsule->CapsuleGuid = %g, gEfiFmpCapsuleGuid = %g\n", Capsule->CapsuleGuid, gEfiFmpCapsuleGuid);                        
        if( CompareGuid( &Capsule->CapsuleGuid, &gEfiFmpCapsuleGuid ) == TRUE )
            return TRUE;
    }

    return FALSE;
}

VOID
InstallEcRegionAccessProtocol(
    IN  VOID
)
{
    VOID        *Buffer;
    EFI_GUID    EcRegionAccessProtocolGuid = EC_REGION_ACCESS_PROTOCOL_GUID;
    EFI_HANDLE  Handle;
    EFI_STATUS  Status;

    Buffer = PrepareEcRegionAccess();
    if( Buffer == NULL )
        return;

    Handle = NULL;
    Status = gBS->InstallProtocolInterface(
                    &Handle,
                    &EcRegionAccessProtocolGuid,
                    EFI_NATIVE_INTERFACE,
                    Buffer );
    if( EFI_ERROR(Status) )
        DEBUG((DEBUG_ERROR, "EcRegionAccessProtocol install fail\n"));

    return;
}

EFI_STATUS
EFIAPI
EcRegionAccessDxeEntry(
    IN  EFI_HANDLE          ImageHandle,
    IN  EFI_SYSTEM_TABLE    *SystemTable
)
{
    //if( (IsUpdateBootFlow() == TRUE) || (FmpCapsuleAvailable() == TRUE) )
        InstallEcRegionAccessProtocol();

    return EFI_SUCCESS;
}
