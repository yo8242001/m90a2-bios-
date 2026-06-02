//#***********************************************************************
//#*                                                                     *
//#*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//#*                                                                     *
//#*      All rights reserved. Subject to AMI licensing agreement.       *
//#*                                                                     *
//#***********************************************************************

/** @file BiosGuardNvs.c
    BiosGuardNvs for Tool Interface

**/
#include <Token.h>
#include <AmiDxeLib.h>
#include <Protocol/AcpiTable.h>
#include <AcpiRes.h>
#include <BiosGuardNvs.h>
#include <Uefi/UefiBaseType.h>
#include <IndustryStandard/AcpiAml.h>
#include <Library/DebugLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <AmiBiosGuard.h>
#include <Library/AmiBiosGuardMiscLib.h>
#include <Protocol/VariableLock.h>

//----------------------------------------------------------------------------
// Variable and External Declaration(s)
//----------------------------------------------------------------------------
AMI_BIOS_GUARD_NVS_AREA_PROTOCOL  mAmiBiosGuardNvsAreaProtocol;
EFI_HANDLE                        mImageHandle;
VOID                            *gBiosGuardVariableToLockReg = NULL;
EDKII_VARIABLE_LOCK_PROTOCOL    *gVariableLockProtocol = NULL;


VOID
PlatformBiosGuardNvsUpdate (
    AMI_BIOS_GUARD_NVS_AREA  *AmiBiosGuardNvsArea
);


/**
    This function will lock this BiosGuard Variable.

    @param Event Event of callback
    @param Context Context of callback.

    @retval VOID
**/
VOID
EFIAPI
BiosGuardVariableToLock(
    IN EFI_EVENT        Event,
    IN VOID             *Context
)
{
    EFI_GUID            BiosGuardRecoveryAddressGuid = BIOS_GUARD_RECOVERY_ADDRESS_GUID;
    EFI_STATUS          Status;

    //
    // Kill the Event
    //
    if(Event != NULL)
        gBS->CloseEvent(Event);

    if(gVariableLockProtocol == NULL)
        Status = gBS->LocateProtocol (
                          &gEdkiiVariableLockProtocolGuid,
                          NULL,
                          (VOID **) &gVariableLockProtocol
                          );

    if (gVariableLockProtocol != NULL) {
        Status = gVariableLockProtocol->RequestToLock (
                                            gVariableLockProtocol,
                                            L"BiosGuardRecoveryAddressVariable",
                                            &BiosGuardRecoveryAddressGuid
                                            );
        DEBUG((DEBUG_INFO, "BiosGuard: BiosGuardRecoveryAddressVariable Variable to Lock. Status = %r.\n", Status));
        ASSERT_EFI_ERROR (Status);
    }
}

/**
    This function install AmiBiosGuardNvsAreaProtocol for BGT tool use.
    @retval VOID

    @retval VOID
**/
VOID
InstallBiosGuardNvs (
    VOID
)
{
    EFI_STATUS                        Status;
    UINTN                             Pages;
    EFI_PHYSICAL_ADDRESS              Address;
    EFI_ACPI_DESCRIPTION_HEADER       *DsdtTable;
    EFI_PHYSICAL_ADDRESS              DsdtAddr;
    UINT32                            Length;
    UINT8                             *ptr;
    AMI_BIOS_GUARD_RECOVERY           *ApRecoveryAddress;
    ASL_OBJ_INFO                      ObjInfo;
    UINT32                            BiosGuardRecoveryAddress;    
    UINTN                             BiosGuardRecoveryAddressVarSize = sizeof(UINT32);
    EFI_GUID                          BiosGuardRecoveryAddressGuid = BIOS_GUARD_RECOVERY_ADDRESS_GUID;
    EFI_GUID                          AmiBiosGuardNvsAreaProtocolGuid = AMI_BIOS_GUARD_NVS_AREA_PROTOCOL_GUID;
    EFI_EVENT                         Event;

    Pages = EFI_SIZE_TO_PAGES (sizeof (AMI_BIOS_GUARD_NVS_AREA_PROTOCOL));

    Address = 0xffffffff; // allocate address below 4G.

    Status  = gBS->AllocatePages (
                  AllocateMaxAddress,
                  EfiACPIMemoryNVS,
                  Pages,
                  &Address
              );
    ASSERT_EFI_ERROR (Status);
    if (EFI_ERROR(Status)) return;

    mAmiBiosGuardNvsAreaProtocol.Area = (AMI_BIOS_GUARD_NVS_AREA *)(UINTN) Address;

    gBS->SetMem (mAmiBiosGuardNvsAreaProtocol.Area, sizeof (AMI_BIOS_GUARD_NVS_AREA), 0);

    //
    // mAmiBiosGuardNvsAreaProtocol.Area has the address of BGNV in ACPI NVS area
    // update this as BGNV opRegion field of BGNV area in DSDT.
    //
    Status = LibGetDsdt(&DsdtAddr, EFI_ACPI_TABLE_VERSION_ALL);
    if (EFI_ERROR(Status)) {
        DEBUG((DEBUG_ERROR, "Fail to Get DSDT - returned %r\n", Status));
        ASSERT_EFI_ERROR(Status);
        return;
    }
    DsdtTable = (EFI_ACPI_DESCRIPTION_HEADER *)(UINTN)DsdtAddr;

    if (DsdtTable) {
        Length = DsdtTable->Length - sizeof(EFI_ACPI_DESCRIPTION_HEADER);
        ptr = (UINT8*)((UINTN)DsdtTable + sizeof(EFI_ACPI_DESCRIPTION_HEADER));
        Status = GetAslObj(ptr, Length, (UINT8*)"ABNV", otOpReg, &ObjInfo);
        ASSERT_EFI_ERROR (Status);

        ptr = (UINT8*)ObjInfo.DataStart;
        *(UINT32*)(ptr + 2) = (UINT32)(UINTN)mAmiBiosGuardNvsAreaProtocol.Area;
        *(UINT16*)(ptr + 2 + 5) = sizeof (AMI_BIOS_GUARD_NVS_AREA);
        DEBUG((DEBUG_INFO, "ACPI Bios Guard NVS Ptr=0x%X, Length=0x%X\n", (UINT32)(UINTN) mAmiBiosGuardNvsAreaProtocol.Area, sizeof (AMI_BIOS_GUARD_NVS_AREA)));
    }

    Status = gBS->AllocatePool (EfiACPIMemoryNVS, sizeof (AMI_BIOS_GUARD_RECOVERY), (VOID **)&ApRecoveryAddress);
    ASSERT_EFI_ERROR (Status);
    if (EFI_ERROR(Status)) return;

    ApRecoveryAddress->Signature = SIGNATURE_64('_', 'A', 'M', 'I', 'B', 'S', 'G', 'D');
    ApRecoveryAddress->Version = 0;
    ApRecoveryAddress->ReoveryMode = 0;
    ApRecoveryAddress->ReoveryAddress = 0;

    // AmiBiosGuardNvsAreaProtocol.Area->AmiBiosGuardMemAddress = mCpuNvsAreaProtocol->Area->BiosGuardMemAddress;
    // AmiBiosGuardNvsAreaProtocol.Area->AmiBiosGuardMemSize = mCpuNvsAreaProtocol->Area->BiosGuardMemSize;
    // AmiBiosGuardNvsAreaProtocol.Area->AmiBiosGuardIoTrapAddress = mCpuNvsAreaProtocol->Area->BiosGuardIoTrapAddress;
    // AmiBiosGuardNvsAreaProtocol.Area->AmiBiosGuardIoTrapLength = mCpuNvsAreaProtocol->Area->BiosGuardIoTrapLength;
    mAmiBiosGuardNvsAreaProtocol.Area->AmiBiosGuardRecoveryAddress = (UINT32)(UINTN)ApRecoveryAddress;
    mAmiBiosGuardNvsAreaProtocol.Area->AmiBiosGuardRecoverySize = sizeof(AMI_BIOS_GUARD_NVS_AREA);
    PlatformBiosGuardNvsUpdate(mAmiBiosGuardNvsAreaProtocol.Area);
	
    // if (SetupData.BiosGuardToolsInterface == 0) { // Flash wear out protection is enable
    //     mAmiBiosGuardNvsAreaProtocol.Area->AmiBiosGuardFlashWearOutProtection = 1;
    // }
    mAmiBiosGuardNvsAreaProtocol.Area->AmiBiosGuardBgtSupportVersion = BIOS_GUARD_BGT_VERSION;    

    DEBUG((DEBUG_INFO, "[BiosGuardNvs.c] mAmiBiosGuardNvsAreaProtocol.Area->AmiBiosGuardMemAddress = %X\n", mAmiBiosGuardNvsAreaProtocol.Area->AmiBiosGuardMemAddress));
    DEBUG((DEBUG_INFO, "[BiosGuardNvs.c] mAmiBiosGuardNvsAreaProtocol.Area->AmiBiosGuardMemSize = %X\n", mAmiBiosGuardNvsAreaProtocol.Area->AmiBiosGuardMemSize));
    DEBUG((DEBUG_INFO, "[BiosGuardNvs.c] mAmiBiosGuardNvsAreaProtocol.Area->AmiBiosGuardIoTrapAddress = %X\n", mAmiBiosGuardNvsAreaProtocol.Area->AmiBiosGuardIoTrapAddress));
    DEBUG((DEBUG_INFO, "[BiosGuardNvs.c] mAmiBiosGuardNvsAreaProtocol.Area->AmiBiosGuardIoTrapLength = %X\n", mAmiBiosGuardNvsAreaProtocol.Area->AmiBiosGuardIoTrapLength));
    DEBUG((DEBUG_INFO, "[BiosGuardNvs.c] mAmiBiosGuardNvsAreaProtocol.Area->AmiBiosGuardRecoveryAddress = %X\n", mAmiBiosGuardNvsAreaProtocol.Area->AmiBiosGuardRecoveryAddress));
    DEBUG((DEBUG_INFO, "[BiosGuardNvs.c] mAmiBiosGuardNvsAreaProtocol.Area->AmiBiosGuardRecoverySize = %X\n", mAmiBiosGuardNvsAreaProtocol.Area->AmiBiosGuardRecoverySize));    
    DEBUG((DEBUG_INFO, "[BiosGuardNvs.c] mAmiBiosGuardNvsAreaProtocol.Area->AmiBiosGuardFlashWearOutProtection = %X\n", mAmiBiosGuardNvsAreaProtocol.Area->AmiBiosGuardFlashWearOutProtection));    
    DEBUG((DEBUG_INFO, "[BiosGuardNvs.c] mAmiBiosGuardNvsAreaProtocol.Area->AmiBiosGuardBgtSupportVersion = %X\n", mAmiBiosGuardNvsAreaProtocol.Area->AmiBiosGuardBgtSupportVersion));    

    Status = gBS->InstallMultipleProtocolInterfaces (
                 &mImageHandle,
                 &AmiBiosGuardNvsAreaProtocolGuid,
                 &mAmiBiosGuardNvsAreaProtocol,
                 NULL);

    BiosGuardRecoveryAddress = mAmiBiosGuardNvsAreaProtocol.Area->AmiBiosGuardRecoveryAddress;
    Status = gRT->SetVariable(L"BiosGuardRecoveryAddressVariable",
                              &BiosGuardRecoveryAddressGuid,
                              (EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS),
                              BiosGuardRecoveryAddressVarSize,
                              &BiosGuardRecoveryAddress);
    ASSERT_EFI_ERROR(Status);

    //
    // BiosGuard Variable to locks.
    //
    Status = gBS->LocateProtocol (
                      &gEdkiiVariableLockProtocolGuid,
                      NULL,
                      (VOID **) &gVariableLockProtocol
                      );
    if (!EFI_ERROR (Status)) {
        BiosGuardVariableToLock(NULL, NULL);
    } else {
        // Status = RegisterProtocolCallback(
        //              &gEdkiiVariableLockProtocolGuid,
        //              BiosGuardVariableToLock,
        //              NULL,
        //              &Event,
        //              &gBiosGuardVariableToLockReg
        //              );
        Status = gBS->CreateEvent (
                        EVT_NOTIFY_SIGNAL,
                        TPL_CALLBACK,
                        BiosGuardVariableToLock,
                        NULL,
                        &Event
                        );

        Status = gBS->RegisterProtocolNotify (
                        &gEdkiiVariableLockProtocolGuid,
                        Event,
                        &gBiosGuardVariableToLockReg
                        );

    }


    return;
}

/**
    This function can initialize AMI BiosGuard tool interface

    @param Event   - Event of callback
    @param Context - Context of callback.

    @retval VOID
**/

VOID 
EFIAPI
InitBiosGuardNvsEvent (
    IN EFI_EVENT        Event,
    IN VOID             *Context )
{ 
	InstallBiosGuardNvs();
}


/**
    This function Create the event call back when EndOfDxe.

    @param ImageHandle
    @param SystemTable

    @retval EFI_STATUS
**/
EFI_STATUS
EFIAPI
InstallBiosGuardNvsEntry (
    IN EFI_HANDLE         ImageHandle,
    IN EFI_SYSTEM_TABLE   *SystemTable
)
{
	EFI_STATUS		Status;
	EFI_EVENT       EndOfDxeEvent;
	
    InitAmiLib(ImageHandle,SystemTable); // Need provide qBS for LibGetDSDT

    mImageHandle = ImageHandle;

    DEBUG((DEBUG_INFO, "[BiosGuardNvs.c] InstallBiosGuardNvs Entry\n"));
    
    if (!AmiGetBiosGuard()){
        DEBUG ((DEBUG_INFO, "BIOS Guard is disabled or not supported \n"));
        return EFI_SUCCESS;
    }

    Status = gBS->CreateEventEx (
                    EVT_NOTIFY_SIGNAL,
                    TPL_CALLBACK,
                    InitBiosGuardNvsEvent,
                    NULL,
                    &gEfiEndOfDxeEventGroupGuid,
                    &EndOfDxeEvent
                    );
    ASSERT_EFI_ERROR(Status);    

    DEBUG((DEBUG_INFO, "[BiosGuardNvs.c] InstallBiosGuardNvs End\n"));
    return Status;
}
