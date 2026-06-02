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
#include <Protocol\PciIo.h>
#include <Protocol\NvmExpressPassthru.h>
#include <Protocol\AmiBdsAllDriversConnected.h>
#include <GenericVar.h>
#include <Protocol\LEMSataPortOverrideProtocol.h>
#include <Protocol\LEMDiskRelatedProtocol.h>
#include <Protocol\VmdDeviceInfoProtocol.h>


//----------------------------------------------------------------------
// External Function/Variable Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Internal Function Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Global Variable Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Function Definitions
//----------------------------------------------------------------------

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
    ThirdPartyNvme
    
    @param EFI_EVENT        Event
    @param VOID             *Context
    
    @retval
    
**/
VOID
ThirdPartyNvme(
    IN EFI_EVENT        Event,
    IN VOID             *Context
)
{
    EFI_STATUS                          Status = EFI_SUCCESS;
    LEM_SATA_PORT_OVERRIDE2_PROTOCOL    *LemSataPortOverride2Protocol = NULL;
    UINT8                               MaxPcieSlotNum = 0, MaxPcieNvmeNum = 0, i = 0, j = 0, k = 0;
    IDENTIFY_CONTROLLER_DATA            *IdentifyData = NULL;
    LDR_PCIE_SLOT_NVME                  *LdrPcieSlotNvme = NULL;
    LSPO_PCIE_SLOT_NVME                 *PcieNvme = NULL;
    VROC_DEVICE_INFO_PROTOCOL           *VrocDeviceInfoProtocol = NULL;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LDR] ThirdPartyNvme entry \n"));
    
    Status = pBS->LocateProtocol(&gEfiLEMSataPortOverride2ProtocolGuid, NULL, &LemSataPortOverride2Protocol);
    if(EFI_ERROR(Status)) return;
    
    Status = LemSataPortOverride2Protocol->ReadMaxPcieSlotPrintedNum(LemSataPortOverride2Protocol, &MaxPcieSlotNum);
    LEM_DEBUG (( DEBUG_INFO, "  ReadMaxPcieSlotPrintedNum %r,MaxPcieSlotNum %x \n",Status,MaxPcieSlotNum));
    if(EFI_ERROR(Status)) return;
    
    for(i = 0;i <= MaxPcieSlotNum;i++){
        Status = LemSataPortOverride2Protocol->ReadMaxPcieNvmeNum(LemSataPortOverride2Protocol, i, &MaxPcieNvmeNum);
        LEM_DEBUG (( DEBUG_INFO, "  ReadMaxPcieNvmeNum %x %r,MaxPcieNvmeNum %x \n",i,Status,MaxPcieNvmeNum));
        if(MaxPcieNvmeNum != 0){
            for(j = 0;j < MaxPcieNvmeNum;j++){
                Status = LemSataPortOverride2Protocol->ReadPcieNvme(LemSataPortOverride2Protocol, i, j, &PcieNvme);
                LEM_DEBUG (( DEBUG_INFO, "  ReadPcieNvme %r \n",Status));
                if(!EFI_ERROR(Status)){
                    if(PcieNvme->LdrPcieSlotNvme == NULL){
                        LEM_DEBUG (( DEBUG_INFO, "  PcieNvme->LdrPcieSlotNvme NULL \n"));
                        Status = pBS->AllocatePool(EfiBootServicesData, sizeof(LDR_PCIE_SLOT_NVME), &LdrPcieSlotNvme);
                        if(!EFI_ERROR(Status)){
                            pBS->SetMem (LdrPcieSlotNvme, sizeof(LDR_PCIE_SLOT_NVME), 0);
                            PcieNvme->LdrPcieSlotNvme = (void *)LdrPcieSlotNvme;
                            
                            Status = pBS->AllocatePool(EfiBootServicesData, sizeof(IDENTIFY_CONTROLLER_DATA), &IdentifyData);
                            if(!EFI_ERROR(Status)){
                                pBS->SetMem(IdentifyData, sizeof(IDENTIFY_CONTROLLER_DATA), 0);
                                
                                if(PcieNvme->LspoVmdNvme){  //it is VMD
                                    LEM_DEBUG (( DEBUG_INFO, "  VMD \n"));
                                    if(PcieNvme->LspoVmdNvme->VrocDeviceInfoProtocol){
                                        
                                        VrocDeviceInfoProtocol = PcieNvme->LspoVmdNvme->VrocDeviceInfoProtocol;
                                        for(k = 0; k < 40; k++){
                                            IdentifyData->ModelNumber[k] = (UINT8)((VrocDeviceInfoProtocol->ModelNumber)[k]);
                                        }
                                        
                                        LdrPcieSlotNvme->IdentifyData = IdentifyData;
                                    }
                                }
                                else if(PcieNvme->EfiNvmExpressPassThruProtocol){
                                    Status = NvmePassThruIdentifyCommand(PcieNvme->EfiNvmExpressPassThruProtocol, PcieNvme->NamespaceId, IdentifyData);
                                    LEM_DEBUG (( DEBUG_VERBOSE, "  NvmePassThruIdentifyCommand %r, PassThru %x NamespaceId %x \n ",Status, (UINTN)PcieNvme->EfiNvmExpressPassThruProtocol, PcieNvme->NamespaceId));
                                    if(!EFI_ERROR(Status)){
                                        LEM_DEBUG (( DEBUG_VERBOSE, "  update ThirdPartyNvme IdentifyData \n"));
                                        LdrPcieSlotNvme->IdentifyData = IdentifyData;
                                    }
                                }else{
                                    //others
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LDR] ThirdPartyNvme exit \n"));
    return;
}

/**
    ThirdPartyNvmeEntryPoint
    
    @param EFI_HANDLE       ImageHandle
    @param EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
ThirdPartyNvmeEntryPoint(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS      Status = EFI_SUCCESS;
    EFI_EVENT       gEvent = NULL;
    VOID            *gRegistration;
    
    
    InitAmiLib(ImageHandle,SystemTable);
    
    Status = RegisterProtocolCallback(
            &gAmiBdsAllDriversConnectedProtocolGuid,
            ThirdPartyNvme,
            NULL,
            &gEvent,
            &gRegistration
         );
    
    return Status;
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
