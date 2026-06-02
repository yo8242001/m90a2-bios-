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
//******************************************************************************

//----------------------------------------------------------------------
// Include(s)
//----------------------------------------------------------------------
#include <token.h>
#include <EFI.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Dxe.h>
#include <Pci.h>
#include <Library/DevicePathLib.h>
#include <Protocol/DevicePath.h>
#include <Protocol/AmiNvmeController.h>
#include <Protocol/NvmExpressPassthru.h>
#include <Protocol/PciIo.h>
#include <GenericVar.h>
#include <Protocol/LEMSataPortOverrideProtocol.h>
#include <CollectBootInfo.h>
#include <Protocol/CollectBootInfoProtocol.h>


//----------------------------------------------------------------------
// External Function/Variable Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Internal Function Declaration
//----------------------------------------------------------------------
static LEM_SATA_PORT_OVERRIDE2_PROTOCOL     *sLEMSataPortOverride2Protocol = NULL;
static COLLECT_BOOT_INFO_PROTOCOL           *gCollectBootInfoProtocol = NULL;
//----------------------------------------------------------------------
// Global Variable Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Function Definitions
//----------------------------------------------------------------------

/**
    NvmePassThruIdentifyCommand
        Send the Identify Command for the given ATA Pass Protocol and outputs the Identify Data
    
    @param EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL *PassThru,
    @param UINT32                      NamespaceId,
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
    EFI_STATUS                                  Status = EFI_SUCCESS;
    EFI_NVM_EXPRESS_PASS_THRU_COMMAND_PACKET    CommandPacket;
    EFI_NVM_EXPRESS_COMMAND                     Command;
    EFI_NVM_EXPRESS_COMPLETION                  Completion;
    
    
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
    AddPcieNvmeBootInfo
    
    @param COLLECT_BOOT_INFO_PROTOCOL   *CollectBootInfoProtocol,
    @param LSPO_PCIE_SLOT_NVME          *PcieSlotNvme
    @param LEM_BOOT_OPTION_ATTRIBUTE    *BootOptionAtt
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
AddPcieNvmeBootInfo(
    IN COLLECT_BOOT_INFO_PROTOCOL   *CollectBootInfoProtocol,
    IN LSPO_PCIE_SLOT_NVME          *PcieSlotNvme,
    IN LEM_BOOT_OPTION_ATTRIBUTE    *BootOptionAtt
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    LEM_BOOT_DEVICE_INFO_STRUCT     *TempNode = NULL;
    IDENTIFY_CONTROLLER_DATA        *IdentifyData = NULL;
    UINT8                           i = 0;
    
    
    LEM_DEBUG (( DEBUG_INFO, "[LSPO] AddPcieNvmeBootInfo entry \n"));
    
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(LEM_BOOT_DEVICE_INFO_STRUCT), &TempNode);
    if(!EFI_ERROR(Status)){
        
        pBS->SetMem(TempNode, sizeof(LEM_BOOT_DEVICE_INFO_STRUCT), 0);
        
        if( BootOptionAtt != NULL )
            pBS->CopyMem(&TempNode->BootOptionAttribute, BootOptionAtt, sizeof(LEM_BOOT_OPTION_ATTRIBUTE));
        
        TempNode->PhysicalHandle = PcieSlotNvme->NvmePassthruHandle;
        TempNode->BbsIndex = 0xffff;
        TempNode->BootOptionNumber = 0xffff;
        TempNode->BootOptionAttribute.LEM_NVME = 1;
        
        LEM_DEBUG (( DEBUG_INFO, "  BootOptionAtt %x \n",TempNode->BootOptionAttribute.LBootOptionAtt));
        
        Status = pBS->AllocatePool(EfiBootServicesData, sizeof(IDENTIFY_CONTROLLER_DATA), &IdentifyData);
        if(!EFI_ERROR(Status)){
            pBS->SetMem(IdentifyData, sizeof(IDENTIFY_CONTROLLER_DATA), 0);
            
            if(PcieSlotNvme->EfiNvmExpressPassThruProtocol){
                Status = NvmePassThruIdentifyCommand(PcieSlotNvme->EfiNvmExpressPassThruProtocol, PcieSlotNvme->NamespaceId, IdentifyData);
                LEM_DEBUG (( DEBUG_VERBOSE, "  NvmePassThruIdentifyCommand %r, PassThru %x NamespaceId %x \n ",Status, (UINTN)PcieSlotNvme->EfiNvmExpressPassThruProtocol, PcieSlotNvme->NamespaceId));
                if(!EFI_ERROR(Status)){
                    Status = pBS->AllocatePool(EfiBootServicesData, 100, &TempNode->DriverName);
                    pBS->SetMem(TempNode->DriverName, 100, 0);
                    
                    for(i = 0; i < 40; i++){
                        TempNode->DriverName[i] = (CHAR16)((IdentifyData->ModelNumber)[i]);
                    }
                }
            }
        }
        
        if(IdentifyData) pBS->FreePool(IdentifyData);
        
        Status = CollectBootInfoProtocol->AddBootInfo(PcieSlotNvme->LspoPcieSlot->Slot + LEM_PCIESlot0, PcieSlotNvme->PsdIndex, TempNode);
        LEM_DEBUG (( DEBUG_INFO, "[LSPO] AddPcieNvmeBootInfo AddBootInfo %r,PcieSlot %x PsdIndex %x \n",Status,PcieSlotNvme->LspoPcieSlot->Slot,PcieSlotNvme->PsdIndex));
        if(!EFI_ERROR(Status)){
            PcieSlotNvme->AddBootInfo = 1;
        }
    }
    
    return Status;
}

/**
    RecordPcieNvme
    
    @param EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL  *PassThru,
    @param EFI_HANDLE HandleBuffer,
    @param UINT32 NamespaceId
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
RecordPcieNvme(
    IN EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL  *PassThru,
    IN EFI_HANDLE HandleBuffer,
    IN UINT32 NamespaceId
)
{
    EFI_STATUS                          Status = EFI_SUCCESS;
    LSPO_PCIE_SLOT_NVME                 *PcieSlotNvme = NULL;
    EFI_PCI_IO_PROTOCOL                 *PciIo = NULL;
    UINTN                               Seg = 0, Bus = 0, Dev = 0, Fun = 0;
    UINT8                               BaseClassCode = 0, SubClassCode = 0, InterfaceType = 0;
    
    
    Status = pBS->HandleProtocol(HandleBuffer,&gEfiPciIoProtocolGuid,(VOID **) &PciIo);
    LEM_DEBUG (( DEBUG_INFO, "[LSPO] RecordPcieNvme HandleProtocol PciIo %r \n",Status));
    if(EFI_ERROR(Status)) return Status;
    
    Status = PciIo->GetLocation(PciIo, &Seg, &Bus, &Dev, &Fun);
    if(EFI_ERROR(Status)) return Status;
    
    //ClassCode, SubClasscode, InterfaceType
    Status = PciIo->Pci.Read(PciIo,
                             EfiPciIoWidthUint8,
                             PCI_BCC,
                             1,
                             &BaseClassCode);
    if(EFI_ERROR (Status)) return Status;
    
    Status = PciIo->Pci.Read(PciIo,
                             EfiPciIoWidthUint8,
                             PCI_SCC,
                             1,
                             &SubClassCode);
    if(EFI_ERROR (Status)) return Status;
    
    Status = PciIo->Pci.Read(PciIo,
                             EfiPciIoWidthUint8,
                             PCI_IFT,
                             1,
                             &InterfaceType);
    if(EFI_ERROR (Status)) return Status;
    LEM_DEBUG (( DEBUG_INFO, "[LSPO] BaseClassCode = %x SubClassCode = %x InterfaceType = %x \n",BaseClassCode, SubClassCode, InterfaceType));
    
    //is Pcie Nvme Device
    if( !( (BaseClassCode == 0x01) && (SubClassCode == 0x08) ) ) return EFI_DEVICE_ERROR;
    
    Status = sLEMSataPortOverride2Protocol->AddPcieNvmeDevice(sLEMSataPortOverride2Protocol, (UINT8)Bus, HandleBuffer, NamespaceId, &PcieSlotNvme);
    LEM_DEBUG (( DEBUG_INFO, "[LSPO] AddPcieNvmeDevice %r, Bus = %x \n",Status,Bus));
    if(!EFI_ERROR(Status)){
        PcieSlotNvme->BusDevFun = (UINT32)((((UINT32)Bus)<<16) + (((UINT32)Dev)<<8) + ((UINT32)Fun));
        PcieSlotNvme->EfiNvmExpressPassThruProtocol = (void *)PassThru;
        
        LEM_DEBUG (( DEBUG_INFO, "[LSPO] BusDevFun %x \n",PcieSlotNvme->BusDevFun));
        AddPcieNvmeBootInfo(gCollectBootInfoProtocol, PcieSlotNvme, NULL);
    }
    
    //is PcieNvme
    return EFI_SUCCESS;
}

/**
    RecordRstNvme
    
    @param EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL  *PassThru,
    @param EFI_HANDLE HandleBuffer,
    @param UINT32 NamespaceId
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
RecordRstNvme(
    IN EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL  *PassThru,
    IN EFI_HANDLE HandleBuffer,
    IN UINT32 NamespaceId
)
{
    EFI_STATUS                          Status = EFI_SUCCESS;
    LSPO_RST_NVME                       *RstNvme = NULL;
    EFI_PCI_IO_PROTOCOL                 *PciIo = NULL;
    UINT16                              VID = 0, DID = 0;
    UINTN                               Seg = 0, Bus = 0, Dev = 0, Fun = 0;
    UINT8                               BaseClassCode = 0, SubClassCode = 0, InterfaceType = 0;
    EFI_DEVICE_PATH_PROTOCOL            *TmpDevicePath = NULL, *DevicePath = NULL;
    SATA_DEVICE_PATH                    *mSataDevicePath = NULL;
    UINT16                              HBAPortNumber = 0;
    LSPO_PCIE_SLOT_NVME                 *PcieSlotNvme = NULL;
    LEM_BOOT_OPTION_ATTRIBUTE           BootOptionAtt;
    
    
    Status = pBS->HandleProtocol(HandleBuffer,&gEfiPciIoProtocolGuid,(VOID **) &PciIo);
    LEM_DEBUG (( DEBUG_INFO, "[LSPO] RecordRstNvme HandleProtocol PciIo %r \n",Status));
    if(EFI_ERROR(Status)) return Status;
    
    Status = PciIo->GetLocation(PciIo, &Seg, &Bus, &Dev, &Fun);
    if(EFI_ERROR(Status)) return Status;
    
    Status = PciIo->Pci.Read(PciIo,
                             EfiPciIoWidthUint16,
                             PCI_VID,
                             1,
                             &VID);
    if(EFI_ERROR (Status)) return Status;
    
    Status = PciIo->Pci.Read(PciIo,
                             EfiPciIoWidthUint16,
                             PCI_DID,
                             1,
                             &DID);
    if(EFI_ERROR (Status)) return Status;
    
    //ClassCode, SubClasscode, InterfaceType
    Status = PciIo->Pci.Read(PciIo,
                             EfiPciIoWidthUint8,
                             PCI_BCC,
                             1,
                             &BaseClassCode);
    if(EFI_ERROR (Status)) return Status;
    
    Status = PciIo->Pci.Read(PciIo,
                             EfiPciIoWidthUint8,
                             PCI_SCC,
                             1,
                             &SubClassCode);
    if(EFI_ERROR (Status)) return Status;
    
    Status = PciIo->Pci.Read(PciIo,
                             EfiPciIoWidthUint8,
                             PCI_IFT,
                             1,
                             &InterfaceType);
    if(EFI_ERROR (Status)) return Status;
    LEM_DEBUG (( DEBUG_INFO, "[LSPO] VID = %x DID = %x BaseClassCode = %x SubClassCode = %x InterfaceType = %x \n",
            VID, DID, BaseClassCode, SubClassCode, InterfaceType));
    
    //is RAID controller
    if( !( (BaseClassCode == PCI_CL_MASS_STOR) && (SubClassCode == PCI_CL_MASS_STOR_SCL_RAID) ) ) return EFI_DEVICE_ERROR;
    
    BootOptionAtt.LBootOptionAtt = 0;   //init
    BootOptionAtt.LEM_RAID = 1;
    
    //Status = pBS->HandleProtocol(HandleBuffer, &gEfiDevicePathProtocolGuid, &DevicePath);
    //LEM_DEBUG (( DEBUG_INFO, "[LSPO] Handle DevicePathProtocol %r \n",Status));
    //if(!EFI_ERROR(Status)){
    //    for( TmpDevicePath = DevicePath;
    //            !IsDevicePathEnd(TmpDevicePath);
    //            TmpDevicePath=NextDevicePathNode(TmpDevicePath) ){
    //        if((TmpDevicePath->Type == MESSAGING_DEVICE_PATH) && (TmpDevicePath->SubType == MSG_SATA_DP)){
                
    //            mSataDevicePath = (SATA_DEVICE_PATH *)TmpDevicePath;
    //            HBAPortNumber = mSataDevicePath->HBAPortNumber;
    //            LEM_DEBUG (( DEBUG_VERBOSE, "[LSPO] HBAPortNumber %x \n",HBAPortNumber));
    //        }
    //    }
    //}
    
    Status = sLEMSataPortOverride2Protocol->AddRstNvmeDevice(sLEMSataPortOverride2Protocol, HandleBuffer, NamespaceId, &RstNvme);
    LEM_DEBUG (( DEBUG_INFO, "[LSPO] AddRstNvmeDevice %r,NamespaceId = %x \n",Status,NamespaceId));
    if(!EFI_ERROR(Status)){
        RstNvme->BusDevFun = (UINT32)((((UINT32)Bus)<<16) + (((UINT32)Dev)<<8) + ((UINT32)Fun));
        RstNvme->EfiNvmExpressPassThruProtocol = (void *)PassThru;
        RstNvme->RAIDControllerVID = VID;
        RstNvme->RAIDControllerDID = DID;
        
        Status = sLEMSataPortOverride2Protocol->MapRstNvmeToPcie(sLEMSataPortOverride2Protocol, HandleBuffer, NamespaceId, &PcieSlotNvme);
        LEM_DEBUG (( DEBUG_INFO, "[LSPO] MapRstNvmeToPcie %r BusDevFun %x \n",Status, RstNvme->BusDevFun));
        if(!EFI_ERROR(Status)){
            AddPcieNvmeBootInfo(gCollectBootInfoProtocol, PcieSlotNvme, &BootOptionAtt);
        }
    }
    
    //is Rst Nvme
    return EFI_SUCCESS;
}

/**
    NvmeFilter
    
    @param EFI_HANDLE *HandleBuffer,
    @param UINTN NumHandles
    
    @retval VOID
    
**/
VOID
EFIAPI
NvmeFilter(
    EFI_HANDLE *HandleBuffer,
    UINTN NumHandles
)
{
    EFI_STATUS                          Status = EFI_SUCCESS, Status2 = EFI_SUCCESS;
    UINTN                               Index = 0;
    EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL  *PassThru = NULL;
    UINT8                               MaxPcieSlotNum = 0;
    UINT32                              NamespaceId = 0xFFFFFFFF;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LSPO] NvmeFilter start \n"));
    
    if(sLEMSataPortOverride2Protocol == NULL){
        Status = pBS->LocateProtocol(&gEfiLEMSataPortOverride2ProtocolGuid, NULL, &sLEMSataPortOverride2Protocol);
        if(EFI_ERROR(Status)) return;
    }
    
    if(gCollectBootInfoProtocol == NULL){
        Status = pBS->LocateProtocol(&gCollectBootInfoProtocolGuid, NULL, &gCollectBootInfoProtocol);
        if(EFI_ERROR(Status)) return;
    }
    
    Status = sLEMSataPortOverride2Protocol->ReadMaxPcieSlotPrintedNum(sLEMSataPortOverride2Protocol, &MaxPcieSlotNum);
    if(EFI_ERROR(Status)) return;
    
    for(Index = 0; Index < NumHandles; Index++){
        Status = pBS->HandleProtocol(HandleBuffer[Index],
                          &gEfiNvmExpressPassThruProtocolGuid,
                          &PassThru);
        if(EFI_ERROR(Status)) continue;
        
        NamespaceId = 0xFFFFFFFF;
        while(TRUE){
            Status = PassThru->GetNextNamespace (PassThru, &NamespaceId);
            LEM_DEBUG (( DEBUG_INFO, "[LSPO] GetNextNamespace %r NamespaceId %x \n",Status, NamespaceId));
            
            //on AHCI mode, NVMe-s install gEfiNvmExpressPassThruProtocolGuid times
            //and each NVMe NamespaceId == 0xFFFFFFFF
            //and a status of EFI_NOT_FOUND is returned
            if(Status == EFI_INVALID_PARAMETER) break;
            if(Status == EFI_NOT_FOUND || Status == EFI_SUCCESS){
                Status2 = RecordPcieNvme(PassThru, HandleBuffer[Index], NamespaceId);
                if(EFI_ERROR(Status2)){
                    Status2 = RecordRstNvme(PassThru, HandleBuffer[Index], NamespaceId);
                    if(EFI_ERROR(Status2)){
                    }
                }
            }
            
            //the last namespace
            if(Status == EFI_NOT_FOUND) break;
            if(NamespaceId == 0xFFFFFFFF) break;
        }
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LSPO] NvmeFilter end \n"));
    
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
