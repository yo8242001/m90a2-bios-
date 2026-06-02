//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

#include <AmiLib.h>
#include <Library/BaseLib.h>
#include <Library/DebugLib.h>
#include <Library/UefiDriverEntryPoint.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/MemoryAllocationLib.h>
#include <CrbSmbiosType9.h>
#include <Library/PciSegmentLib.h>
#include <Library/PchPcieRpLib.h>
#include <PlatformBoardId.h>
#include <Library/AmiBoardInfoLib.h>
#include <Library/PcdLib.h>
#include <Library/AmiChipsetIoLib.h>
#include <IndustryStandard/Pci.h>
#include <PchConfigHob.h>
#include <Library/HobLib.h>

#ifdef AMI_CRB_EC_SUPPORT_FLAG
SMBIOS_TYPE_9 SystemSlotsInfo_BoardIdRocketLakeS[] = {
    {{{9, 0x13, 0}, 1, SYS_SLOT_PCIE_3_X16,  DBW_16X, 3, 4, 0, 0x0C, 1, 0, 0x0, 0x08}, DBW_16X, 0, NULL, "J5B1", 0xFF},
    {{{9, 0x13, 0}, 1, SYS_SLOT_PCIE_3_X4,   DBW_4X,  3, 3, 1, 0x0C, 1, 0, 0x0,  0xD8}, DBW_4X,  0, NULL, "J7B1",  21},
    {{{9, 0x13, 0}, 1, SYS_SLOT_PCIE_3_X4,   DBW_4X,  3, 3, 2, 0x0C, 1, 0, 0x0,  0xE8}, DBW_4X,  0, NULL, "J8B1",  9},
    {0}
};
#endif

/**
  Function to update SMBIOS type 9 for system slot information

  @param None
  @return EFI_STATUS

**/
VOID
EFIAPI
UpdateSmbiosType9 (VOID)
{
    EFI_STATUS                          Status;
    EFI_SMBIOS_PROTOCOL                 *EfiSmbios;
    SMBIOS_TYPE_9                       *Type9;
    SMBIOS_TYPE_9                       *SlotEntries;
    UINTN                               DevNum;
    UINTN                               FuncNum;
    UINT64                              RpBase;
    UINT64                              EpBase;
    UINT8                               CapPtr;
    UINT32                              SlotCapabilities;
    UINT16                              VendorId;
    EFI_PEI_HOB_POINTERS                HobPtr;
    PCH_CONFIG_HOB                      *PchConfigHob;
    EFI_GUID                            PchConfigHobGuid = { 0x524ed3ca, 0xb250, 0x49f5, { 0x94, 0xd9, 0xa2, 0xba, 0xff, 0xc7, 0x0e, 0x14 }};
    UINTN                               SystemSlotsInfoSize;
    UINT8                               Index;
    UINTN                               PeerDevNum;
    UINTN                               PeerFuncNum;
    
    Status = gBS->LocateProtocol (&gEfiSmbiosProtocolGuid, NULL, (VOID **) &EfiSmbios);
    if (EFI_ERROR (Status))
    {
        DEBUG ((DEBUG_ERROR , "gBS->LocateProtocol(gEfiSmbiosProtocolGuid)... ERROR\n"));
        return;
    }

    HobPtr.Guid   = GetFirstGuidHob(&PchConfigHobGuid);
    ASSERT (HobPtr.Guid != NULL);
    PchConfigHob = (PCH_CONFIG_HOB *)GET_GUID_HOB_DATA(HobPtr.Guid);

    if (PcdGet64 (PcdSmbiosMainSlotEntry) == 0) return;

    SlotEntries = (SMBIOS_TYPE_9 *) (UINTN) PcdGet64 (PcdSmbiosMainSlotEntry);

    while(SlotEntries->SlotInfo.StructureType.Type == 0x9) {

        SystemSlotsInfoSize = sizeof(SMBIOS_SYSTEM_SLOTS_INFO) + 2 + SlotEntries->PeerCount * sizeof(PEER_DEVICE);

        Type9 = AllocateZeroPool (SystemSlotsInfoSize + AsciiStrLen(SlotEntries->sSlotDes) + 2);

        SystemSlotsInfoSize -= SlotEntries->PeerCount * sizeof(PEER_DEVICE);

        MemCpy(Type9, SlotEntries, SystemSlotsInfoSize);

        Type9->SlotInfo.StructureType.Handle = 0xFFFE;

        for (Index = 0; Index < SlotEntries->PeerCount; Index++) {
            if (SlotEntries->CrbPeerDevice[Index].RootPortIndex != 0xFF) {
                GetPchPcieRpDevFun (SlotEntries->CrbPeerDevice[Index].RootPortIndex, &PeerDevNum, &PeerFuncNum);
                SlotEntries->CrbPeerDevice[Index].PeerDevice.PeerDeviceFunctionNumber = (UINT8) (PeerDevNum << 3 | PeerFuncNum);
            }
            MemCpy(((UINT8*)Type9 + SystemSlotsInfoSize + Index * sizeof(PEER_DEVICE)), &(SlotEntries->CrbPeerDevice[Index].PeerDevice), sizeof(PEER_DEVICE));
        }

        SystemSlotsInfoSize += SlotEntries->PeerCount * sizeof(PEER_DEVICE);

        MemCpy(((UINT8*)Type9 + SystemSlotsInfoSize), SlotEntries->sSlotDes, AsciiStrLen(SlotEntries->sSlotDes));

        DevNum = SlotEntries->SlotInfo.DevFuncNumber >> 3;
        FuncNum = SlotEntries->SlotInfo.DevFuncNumber & 0x7;

        if (SlotEntries->RootPortIndex != 0xFF) {
            GetPchPcieRpDevFun (SlotEntries->RootPortIndex, &DevNum, &FuncNum);
            Type9->SlotInfo.DevFuncNumber = (UINT8) (DevNum << 3 | FuncNum);
            Type9->SlotInfo.SlotID = PchConfigHob->PcieRp.RootPort[SlotEntries->RootPortIndex].PcieRpCommonConfig.PhysicalSlotNumber;
        }

        RpBase = PCI_SEGMENT_LIB_ADDRESS (0, 0, DevNum, FuncNum, 0);
        VendorId = PciSegmentRead16(RpBase);
        if (VendorId != 0xFFFF) {

            if (VendorId == 0x8086) {
                // Port is used by Plug-in card or enabled for hot plug
                Type9->SlotInfo.CurrentUsage = SlotUsageInUse;
            } else {
                EpBase = PCI_SEGMENT_LIB_ADDRESS (0, PciSegmentRead8(RpBase + PCI_BRIDGE_SECONDARY_BUS_REGISTER_OFFSET), 0, 0, 0);
                if (PciSegmentRead16(EpBase) != 0xFFFF) {
                    // Device present
                    Type9->SlotInfo.CurrentUsage = SlotUsageInUse;
                } else {
                    CapPtr = FindCapPtr(PCIEX_BASE_ADDRESS + RpBase, EFI_PCI_CAPABILITY_ID_PCIEXP);
                    SlotCapabilities = PciSegmentRead32(RpBase + CapPtr + 0x14);
                    // Check Hot Plug Capable bit
                    if ((CapPtr != 0) && (SlotCapabilities & BIT6)) {
                        Type9->SlotInfo.CurrentUsage = SlotUsageInUse;
                    }
                }
            }
        }

        Type9->SlotInfo.StructureType.Length = (UINT8)SystemSlotsInfoSize;

        Status = EfiSmbios->Add(EfiSmbios, NULL, &Type9->SlotInfo.StructureType.Handle, (EFI_SMBIOS_TABLE_HEADER *) Type9);
        DEBUG ((DEBUG_INFO , "Add SMBIOS type 9, Status %r\n", Status));

        SlotEntries++;
    }

    return;
}

/**
  Callback function executed when the EndOfDxe event group is signaled.

  @param[in] Event      Event whose notification function is being invoked.
  @param[in] Context    The pointer to the notification function's context, which
                        is implementation-dependent.
**/
VOID
EFIAPI
UpdateSmbiosOnEndOfDxe (
  IN EFI_EVENT  Event,
  IN VOID       *Context
  )
{
    EFI_STATUS          Status;

    UpdateSmbiosType9();

    Status = gBS->CloseEvent (Event);
    ASSERT_EFI_ERROR (Status);
}
/**
   The entry function of the CrbSmbios driver.

   This function updates SMBIOS for different board design.

   @param[in] ImageHandle  The firmware allocated handle for the EFI image.
   @param[in] SystemTable  A pointer to the EFI System Table.

   @retval EFI_SUCCESS     The entry point is executed successfully.
   @retval EFI_UNSUPPORTED Do not support ACPI S3.
   @retval other           Some error occurs when executing this entry point.

**/
EFI_STATUS
EFIAPI
CrbSmbiosType9Init (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  )
{
    EFI_STATUS    Status;
    EFI_EVENT     EndOfDxeEvent;
#ifdef AMI_CRB_EC_SUPPORT_FLAG
    UINT16        BoardId;

    DEBUG((DEBUG_INFO, "CrbSmbiosInit enter\n"));

    Status = AmiGetBoardInfo (&BoardId);

    if (BoardId == BoardIdRklSUdimm6Erb || BoardId == BoardIdRklSUdimm6Rvp || 
            BoardId == BoardIdRklSSodimmErb || BoardId == BoardIdRklSSodimmRvp ||
            BoardId == BoardIdRklSOcUdimmRvp){
        PcdSet64S (PcdSmbiosMainSlotEntry, (UINTN)&SystemSlotsInfo_BoardIdRocketLakeS);
    } else {
        DEBUG((DEBUG_ERROR, "BoardId not match any SystemSlotInfo table\n"));
        return EFI_SUCCESS;
    }
#endif

    Status = gBS->CreateEventEx (
                    EVT_NOTIFY_SIGNAL,
                    TPL_CALLBACK,
                    UpdateSmbiosOnEndOfDxe,
                    NULL,
                    &gEfiEndOfDxeEventGroupGuid,
                    &EndOfDxeEvent
                    );
    ASSERT_EFI_ERROR (Status);

    return Status;
}
