//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

#include <Token.h>
#include <PiDxe.h>
#include <Library/IoLib.h>
#include <Library/UefiLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Protocol/SmmAccess2.h>
#include <Protocol/SmmControl2.h>


#define AMI_TSEG_INFO_GUID \
    {0x202f0384, 0xaa82, 0x4a04, 0xae, 0x64, 0x2c, 0x21, 0xf4, 0x61, 0xa5, 0xc}

#define AMI_CSP_GET_TSEG_TOOL_Version    2

EFI_STATUS
EFIAPI
AmiGetTsegEntryPoint(
    IN EFI_HANDLE                     ImageHandle,
    IN EFI_SYSTEM_TABLE               *SystemTable
)
{
    EFI_STATUS                  Status;
    EFI_SMM_ACCESS2_PROTOCOL    *SmmAccess;
    EFI_SMM_CONTROL2_PROTOCOL   *SmmCtl;
    UINTN                       MapSize;
    UINTN                       DataSize;
    UINTN                       UnusedTsegPageSize;
    EFI_SMRAM_DESCRIPTOR        *SmramRanges;
    UINTN                       Index;
    UINTN                       SmramRangeCount;
    UINTN                       TsegSize = 0;
    EFI_GUID                    AmiTsegInfoGuid = AMI_TSEG_INFO_GUID;
    UINT8                       SwSmiValue;

    Print(L"Get Tseg Info Utility V0.%d\n", AMI_CSP_GET_TSEG_TOOL_Version);
    Print(L"Copyright (c) 1985-2020, American Megatrends International LLC\n\n");

    //
    // Locate SMM Access2 Protocol
    //
    Status = gBS->LocateProtocol(
                 &gEfiSmmAccess2ProtocolGuid,
                 NULL,
                 (VOID **)&SmmAccess);
    
    if (EFI_ERROR(Status)) {
        Print(L"LocateProtocol gEfiSmmAccess2ProtocolGuid %r\n", Status);
        return Status;
    }
    
    Status = gBS->LocateProtocol(
                 &gEfiSmmControl2ProtocolGuid,
                 NULL,
                 (VOID **)&SmmCtl);
    
    if (EFI_ERROR(Status)) {
        Print(L"LocateProtocol gEfiSmmControl2ProtocolGuid %r\n", Status);
        return Status;
    }

    //
    // Get SMRAM range information
    //
    MapSize = 0;
    Status = SmmAccess->GetCapabilities(SmmAccess, &MapSize, NULL);
    if (Status != EFI_BUFFER_TOO_SMALL) {
        Print(L"Can't get Smm MapSize %r\n", Status);
        return Status;
    }

    SmramRanges = (EFI_SMRAM_DESCRIPTOR *)AllocatePool(MapSize);
    
    if (SmramRanges == NULL) {
        Print(L"AllocatePool SmramRanges %r\n", Status);
        return EFI_OUT_OF_RESOURCES;
    }

    Status = SmmAccess->GetCapabilities(SmmAccess, &MapSize, SmramRanges);
    
    if (EFI_ERROR(Status)) {
        Print(L"Can't get Smm Map %r\n", Status);
        return Status;
    }

    SmramRangeCount = MapSize / sizeof (EFI_SMRAM_DESCRIPTOR);

    Print(L"Total SmramRangeCount : %d\n",SmramRangeCount);

    for (Index = 0; Index < SmramRangeCount; Index++) {
        Print(L"Tseg SmramRanges[%d].CpuStart      : 0x%X\n", Index, SmramRanges[Index].CpuStart);
        Print(L"Tseg SmramRanges[%d].PhysicalSize  : 0x%X\n", Index, SmramRanges[Index].PhysicalSize);
        Print(L"Tseg SmramRanges[%d].PhysicalStart : 0x%X\n", Index, SmramRanges[Index].PhysicalStart);
        Print(L"Tseg SmramRanges[%d].RegionState   : 0x%X\n\n", Index, SmramRanges[Index].RegionState); 
        TsegSize += SmramRanges[Index].PhysicalSize;
    }
    
    SwSmiValue = CRB_SWSMI;
    
    Status = SmmCtl->Trigger(SmmCtl, &SwSmiValue, NULL, FALSE, 0);
    
    if (EFI_ERROR(Status)) {
        Print(L"SmmCtl->Trigger %r\n", Status);
        return Status;
    }

    DataSize = sizeof(UINT32);
    UnusedTsegPageSize = 0;
    
    Status = gRT->GetVariable(
                 L"GetTsegInfo",
                 &AmiTsegInfoGuid,
                 NULL,
                 &DataSize,
                 &UnusedTsegPageSize);
    
    if (EFI_ERROR(Status)) {
        Print(L"GetVariable GetTsegInfo %r\n", Status);
        return Status;
    }
    
    Print(L"Total Tseg Size : 0x%X (%d KB)\n", TsegSize, TsegSize / 1024);
    
    Print(L"Used Tseg Size  : 0x%X (%d KB)\n",
            TsegSize - EFI_PAGES_TO_SIZE(UnusedTsegPageSize),
            (TsegSize - EFI_PAGES_TO_SIZE(UnusedTsegPageSize)) / 1024);
    
    Print(L"Free Tseg Size  : 0x%X (%d KB)\n",
            EFI_PAGES_TO_SIZE(UnusedTsegPageSize),
            EFI_PAGES_TO_SIZE(UnusedTsegPageSize) / 1024);

    return EFI_SUCCESS;
}
