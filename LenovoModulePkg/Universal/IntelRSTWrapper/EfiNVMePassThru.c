//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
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

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Protocol/LegacyBiosExt.h>
#include <GenericVar.h>
#include <Setup.h>
#include <Protocol/NvmExpressPassthru.h>
#include <Protocol/AmiNvmeController.h>
#include <Protocol/LEMSataPortOverrideProtocol.h>
#include "IntelRSTWrapper.h"


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern DLIST *RstBootDeviceList;
extern LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *sLEMSataPortOverride2Protocol;
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    NvmePassThruIdentifyCommand
        Send the Identify Command for the given ATA Pass Protocol and outputs the Identify Data

    @param EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL *PassThru
    @param UINT32                      NamespaceId
    @param IDENTIFY_CONTROLLER_DATA   *IdentifyData
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
NvmePassThruIdentifyCommand(
  IN EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL *PassThru,
  IN UINT32                      NamespaceId,
  IN OUT IDENTIFY_CONTROLLER_DATA   *IdentifyData
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_NVM_EXPRESS_PASS_THRU_COMMAND_PACKET CommandPacket;
    EFI_NVM_EXPRESS_COMMAND Command;
    EFI_NVM_EXPRESS_COMPLETION  Completion;
    
    
    MemSet(&CommandPacket, sizeof(CommandPacket), 0);
    MemSet(&Command, sizeof(Command), 0);
    MemSet(&Completion, sizeof(Completion), 0);
    Command.Cdw0.Opcode = 6; // NVME_ADMIN_IDENTIFY_CMD
    
    CommandPacket.NvmeCmd = &Command;
    CommandPacket.NvmeCompletion = &Completion;
    CommandPacket.TransferBuffer = IdentifyData;
    CommandPacket.TransferLength = sizeof (IDENTIFY_CONTROLLER_DATA);
    CommandPacket.CommandTimeout = 10000000; // 1 second
    CommandPacket.QueueType = NVME_ADMIN_QUEUE;
    Command.Cdw10 = 1; // Set bit 0 (Cns bit) to 1 to identify a controller
    Command.Flags = CDW10_VALID;
    
    Status = PassThru->PassThru (PassThru, NamespaceId, &CommandPacket, NULL);
    
    return Status;
}

/**
    IsIntelOptaneDevice

    @param 
    
    @retval BOOLEAN
    
**/
BOOLEAN
IsIntelOptaneDevice(
)
{
    return FALSE;
}

/**
    FilterEfiNVMePassThruProtocol

    @param EFI_HANDLE BlockIoHandle
    
    @retval 
    
**/
VOID
FilterEfiNVMePassThruProtocol(
    IN EFI_HANDLE BlockIoHandle
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    EFI_HANDLE                      ControllerHandle = NULL;
    IDENTIFY_CONTROLLER_DATA        *IdentifyData;
    EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL  *PassThru = NULL;
    CHAR16                          *NameString = NULL;
    UINT8                           i = 0;
    EFI_DEVICE_PATH_PROTOCOL        *TmpDevicePath, *BlockIoDp, *PassThruDp;
    UINT32                          NamespaceId = 0xFFFFFFFF;
    SATA_DEVICE_PATH                *SataDevicePath = NULL;
    LEM_BOOT_OPTION_IRST_DLINK      *LEMBootOptionIrstDlink = NULL;
    UINT16                          HBAPortNumber = 0xFFFF;
    UINT32                          DidVid = 0;
    LEM_BOOT_OPTION_ATTRIBUTE       Attribute = {0};
    LSPO_PCIE_SLOT_NVME             *PcieSlotNvme = NULL;
    BOOLEAN                         IsRaidMode = FALSE;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[IRST] FilterEfiNVMePassThruProtocol \n "));
    
    Status = pBS->HandleProtocol(BlockIoHandle, &gEfiDevicePathProtocolGuid, &BlockIoDp);
    if(EFI_ERROR(Status)) return;
    
    PassThruDp = BlockIoDp;
    while(TRUE){
        Status = pBS->LocateDevicePath(&gEfiNvmExpressPassThruProtocolGuid, &PassThruDp, &ControllerHandle);
        if(!EFI_ERROR(Status)) break;
        
        TmpDevicePath = PassThruDp;
        PassThruDp = DPCut(TmpDevicePath);
        if (PassThruDp == NULL){
            ControllerHandle = NULL;
            break;
        }
    }
    if(ControllerHandle == NULL) return;
    
    Status = pBS->HandleProtocol(ControllerHandle, &gEfiNvmExpressPassThruProtocolGuid, (VOID**)&PassThru);
    if(EFI_ERROR(Status)) return;
    
    IsRaidMode = RaidMode(ControllerHandle);
    GetControllerDidVid(ControllerHandle, &DidVid);
    if(IsRaidMode){
        LEM_DEBUG (( DEBUG_INFO, "[IRST][LNOP] RAIDControllerVID = %x, RAIDControllerDID = %x \n",
                (UINT16)DidVid,(UINT16)(DidVid>>16)));
    }
    
    pBS->SetMem(&Attribute, sizeof(LEM_BOOT_OPTION_ATTRIBUTE), 0);
    Attribute.LEM_NVME = 1;
//    if(DeviceHandleAlreadyInDList(ControllerHandle, DidVid, &Attribute)) return;
    
    NamespaceId = 0xFFFFFFFF;
    while(TRUE){
        Status = PassThru->GetNextNamespace (PassThru, &NamespaceId);
        if(Status == EFI_NOT_FOUND) break;
        
        Status = pBS->AllocatePool(EfiBootServicesData, sizeof(IDENTIFY_CONTROLLER_DATA), &IdentifyData);
        if(EFI_ERROR(Status)) break;
        pBS->SetMem(IdentifyData, sizeof(IDENTIFY_CONTROLLER_DATA), 0);
        
        Status = NvmePassThruIdentifyCommand(PassThru, NamespaceId, IdentifyData);
        LEM_DEBUG (( DEBUG_VERBOSE, "  NvmePassThruIdentifyCommand %r, PassThru %x NamespaceId %x \n ",Status, (UINTN)PassThru, NamespaceId));
        if(EFI_ERROR(Status)) continue;
//        LEM_DEBUG (( DEBUG_INFO, "[IRST] VID %x, SSVID %x, ControllerID %x \n ",IdentifyData->VID,IdentifyData->SSVID,IdentifyData->ControllerID));
        
        if(IsIntelOptaneDevice())
        {
            LEM_DEBUG (( DEBUG_VERBOSE, "  Is Intel Optane Device \n "));
        }
        
        Status = pBS->AllocatePool(EfiBootServicesData, 0x80, &NameString);
        if(EFI_ERROR(Status)) break;
        pBS->SetMem(NameString, 0x80, 0);
        
        for(i = 0; i < 40; i++){
            NameString[i] = (CHAR16)(IdentifyData->ModelNumber)[i];
        }
        
        LEMBootOptionIrstDlink = NewBootOptionFilterDlink();
        if(LEMBootOptionIrstDlink == NULL) continue;
        
        LEMBootOptionIrstDlink->DidVid = DidVid;
        LEMBootOptionIrstDlink->ControllerHandle = ControllerHandle;
        
        LEMBootOptionIrstDlink->HBAPortNumber = GetHBAPortNumberByNamespaceId(NamespaceId, DidVid);
        LEM_DEBUG (( DEBUG_INFO, "[IRST] HBAPortNumber = %x \n ",LEMBootOptionIrstDlink->HBAPortNumber));
        
        LEMBootOptionIrstDlink->ModelNumber = NameString;
        LEMBootOptionIrstDlink->IdentifyData = IdentifyData;
        LEMBootOptionIrstDlink->Attribute.LEM_NVME = 1;
        LEMBootOptionIrstDlink->Attribute.LEM_RAID = 1;
        LEMBootOptionIrstDlink->Attribute.LEM_OPTANE = 1;
        LEMBootOptionIrstDlink->Type = LEM_Unknown;
        
        Status = sLEMSataPortOverride2Protocol->ReadPcieNvmeDeviceByHandle(sLEMSataPortOverride2Protocol, ControllerHandle, NamespaceId, &PcieSlotNvme);
        LEM_DEBUG (( DEBUG_INFO, "[IRST] LEMSataPortOverride2 ReadPcieNvmeDeviceByHandle = %r \n ",Status));
        if(!EFI_ERROR(Status)){
            
            LEMBootOptionIrstDlink->Type = PcieSlotNvme->LspoPcieSlot->Slot + LEM_PCIESlot0;
            LEMBootOptionIrstDlink->Index = PcieSlotNvme->PsdIndex;
            LEM_DEBUG (( DEBUG_INFO, "[IRST] Type = %x,Index = %x \n",LEMBootOptionIrstDlink->Type,LEMBootOptionIrstDlink->Index));
        }
        
        if(IsRaidMode && (!DeviceHandleAlreadyInDList(ControllerHandle, DidVid, &Attribute)))
            DListAdd(RstBootDeviceList, &LEMBootOptionIrstDlink->Link);
        LEM_DEBUG (( DEBUG_INFO, "[IRST][LNOP] NamespaceId = %x, ModelNumber = %S \n ", (UINT64)NamespaceId, NameString));
    }
    
    return;
}

//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                    (C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                            All Rights Reserved                           **
//**                                                                          **
//**        No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                         Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
