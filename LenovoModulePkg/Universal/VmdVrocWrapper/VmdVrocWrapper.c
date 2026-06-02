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


//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Pci.h>
#include <Protocol\LEMDiskRelatedProtocol.h>
#include <Protocol\AmiNvmeController.h>
#include <Protocol\NvmExpressPassthru.h>
#include <Protocol\PciIo.h>
#include <GenericVar.h>
#include <Setup.h>
#include <Protocol\LEMSataPortOverrideProtocol.h>
#include <CollectBootInfo.h>
#include <Protocol\CollectBootInfoProtocol.h>
#include <Protocol\VmdDeviceInfoProtocol.h>


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
static COLLECT_BOOT_INFO_PROTOCOL           *sCollectBootInfoProtocol = NULL;
static LEM_SATA_PORT_OVERRIDE2_PROTOCOL     *sLEMSataPortOverride2Protocol = NULL;

EFI_STATUS
MapVrocDeviceToPcieSlot(
);
//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------


/**
    AddPcieNvmeBootInfo

    @param COLLECT_BOOT_INFO_PROTOCOL   *CollectBootInfoProtocol
    @param LSPO_PCIE_SLOT_NVME          *PcieSlotNvme
    @param VROC_DEVICE_INFO_PROTOCOL    *gVrocDeviceInfoProtocol
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
AddPcieNvmeBootInfo(
    IN COLLECT_BOOT_INFO_PROTOCOL   *CollectBootInfoProtocol,
    IN LSPO_PCIE_SLOT_NVME          *PcieSlotNvme,
    IN VROC_DEVICE_INFO_PROTOCOL    *gVrocDeviceInfoProtocol
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    LEM_BOOT_DEVICE_INFO_STRUCT     *TempNode = NULL;
    UINT8                           i = 0;
    
    
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(LEM_BOOT_DEVICE_INFO_STRUCT), &TempNode);
    if(!EFI_ERROR(Status)){
        
        pBS->SetMem(TempNode, sizeof(LEM_BOOT_DEVICE_INFO_STRUCT), 0);
        TempNode->PhysicalHandle = PcieSlotNvme->NvmePassthruHandle;
        TempNode->BbsIndex = 0xffff;
        TempNode->BootOptionNumber = 0xffff;
        TempNode->DeviceName = gVrocDeviceInfoProtocol->ModelNumber;
        
        Status = CollectBootInfoProtocol->AddBootInfo(PcieSlotNvme->LspoPcieSlot->Slot + LEM_PCIESlot0, PcieSlotNvme->PsdIndex, TempNode);
        LEM_DEBUG (( DEBUG_INFO, "[Lenovo VMD] AddPcieNvmeBootInfo AddBootInfo %r,PcieSlot %x PsdIndex %x \n",Status,PcieSlotNvme->LspoPcieSlot->Slot,PcieSlotNvme->PsdIndex));
        if(!EFI_ERROR(Status)){
            PcieSlotNvme->AddBootInfo = 1;
        }
    }
    
    return Status;
}

/**
    RecordVrocDevice

    @param EFI_HANDLE                   HandleBuffer
    @param VROC_DEVICE_INFO_PROTOCOL    *gVrocDeviceInfoProtocol
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
RecordVrocDevice(
    IN EFI_HANDLE                   HandleBuffer,
    IN VROC_DEVICE_INFO_PROTOCOL    *gVrocDeviceInfoProtocol
)
{
    EFI_STATUS                          Status = EFI_SUCCESS;
    LSPO_VMD_NVME                       *VmdNvme = NULL;
    EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL  *PassThru = NULL;
    LSPO_PCIE_SLOT_NVME                 *PcieSlotNvme = NULL;
    UINT32                              NamespaceId = 0xFFFFFFFF;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[Lenovo VMD] RecordVrocDevice \n"));
    Status = pBS->HandleProtocol(HandleBuffer, &gEfiNvmExpressPassThruProtocolGuid, &PassThru);
    if(EFI_ERROR(Status)) PassThru = NULL;
    
    Status = sLEMSataPortOverride2Protocol->AddVmdNvmeDevice(sLEMSataPortOverride2Protocol, HandleBuffer, NamespaceId, &VmdNvme);
    LEM_DEBUG (( DEBUG_INFO, "  AddVmdNvmeDevice %r \n",Status));
    if(!EFI_ERROR(Status)){
        VmdNvme->BusDevFun = (UINT32)((((UINT32)gVrocDeviceInfoProtocol->BusNumber)<<16) + (((UINT32)gVrocDeviceInfoProtocol->DeviceNumber)<<8) + ((UINT32)gVrocDeviceInfoProtocol->FunctionNumber));
        VmdNvme->EfiNvmExpressPassThruProtocol = (void *)PassThru;
        VmdNvme->RootPortNumber = gVrocDeviceInfoProtocol->RootPortNumber;
        VmdNvme->RootPortOffset = gVrocDeviceInfoProtocol->RootPortOffset;
        VmdNvme->VrocDeviceInfoProtocol = gVrocDeviceInfoProtocol;
        LEM_DEBUG (( DEBUG_INFO, "  RootPortNumber %x RootPortOffset %x \n",VmdNvme->RootPortNumber, VmdNvme->RootPortOffset ));
        
        Status = sLEMSataPortOverride2Protocol->MapVmdNvmeToPcie(sLEMSataPortOverride2Protocol, HandleBuffer, NamespaceId, &PcieSlotNvme);
        LEM_DEBUG (( DEBUG_INFO, "  MapVmdNvmeToPcie %r BusDevFun %x \n",Status, VmdNvme->BusDevFun));
        if(!EFI_ERROR(Status)){
            AddPcieNvmeBootInfo(sCollectBootInfoProtocol, PcieSlotNvme, gVrocDeviceInfoProtocol);
        }
    }
    
    return Status;
}

/**
    UpdateLEMBootInfoDlist

    @param EFI_EVENT        Event
    @param VOID             *Context
    
    @retval 
    
**/
VOID
UpdateLEMBootInfoDlist(
    IN EFI_EVENT        Event,
    IN VOID             *Context
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    EFI_GUID                        gEfiVrocDeviceInfoProtocolGuid = EFI_VROC_DEVICE_INFO_PROTOCOL_GUID;
    VROC_DEVICE_INFO_PROTOCOL       *gVrocDeviceInfoProtocol = NULL;
    EFI_HANDLE                      *pHandleBuf = NULL;
    UINTN                           nHandles = 0;
    UINTN                           i = 0;
    UINT8                           MaxPcieSlotNum = 0;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[Lenovo VMD] UpdateLEMBootInfoDlist entry \n")) ;
    
    Status = pBS->LocateHandleBuffer( ByProtocol,
                      &gEfiVrocDeviceInfoProtocolGuid,
                      NULL,
                      &nHandles,
                      &pHandleBuf);
    LEM_DEBUG (( DEBUG_VERBOSE, "  LocateHandleBuffer %r nHandles %x \n",Status,nHandles)) ;
    if(EFI_ERROR(Status)) return;
    
    if(sLEMSataPortOverride2Protocol == NULL){
        Status = pBS->LocateProtocol(&gEfiLEMSataPortOverride2ProtocolGuid, NULL, &sLEMSataPortOverride2Protocol);
        LEM_DEBUG (( DEBUG_VERBOSE, "  Locate gEfiLEMSataPortOverride2ProtocolGuid %r \n",Status)) ;
        if(EFI_ERROR(Status)) return;
    }
    
    if(sCollectBootInfoProtocol == NULL){
        Status = pBS->LocateProtocol(&gCollectBootInfoProtocolGuid, NULL, &sCollectBootInfoProtocol);
        LEM_DEBUG (( DEBUG_VERBOSE, "  Locate gCollectBootInfoProtocolGuid %r \n",Status)) ;
        if(EFI_ERROR(Status)) return;
    }
    
    Status = sLEMSataPortOverride2Protocol->ReadMaxPcieSlotPrintedNum(sLEMSataPortOverride2Protocol, &MaxPcieSlotNum);
    LEM_DEBUG (( DEBUG_VERBOSE, "  ReadMaxPcieSlotPrintedNum %r \n",Status)) ;
    if(EFI_ERROR(Status)) return;
    
    for (i = 0; i < nHandles; i++){
        Status = pBS->HandleProtocol(
                          pHandleBuf[i],
                          &gEfiVrocDeviceInfoProtocolGuid,
                          (void**)&gVrocDeviceInfoProtocol);
        if(EFI_ERROR(Status)) continue;
        
        RecordVrocDevice(pHandleBuf[i], gVrocDeviceInfoProtocol);
    }
    
    pBS->FreePool(pHandleBuf);
    
    return;
}

/**
    VmdVrocWrapperEntryPoint

    @param EFI_HANDLE       ImageHandle
    @param EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
VmdVrocWrapperEntryPoint(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    EFI_GUID                        gEfiVrocDeviceInfoProtocolGuid = EFI_VROC_DEVICE_INFO_PROTOCOL_GUID;
    EFI_EVENT                       NotifyEvent = NULL;
    VOID                            *NotifyRegistration =  NULL;
    
    
    InitAmiLib(ImageHandle,SystemTable);
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[Lenovo VMD] VmdVrocWrapperEntryPoint \n")) ;
    
    MapVrocDeviceToPcieSlot();
    
    Status = pBS->CreateEvent( EFI_EVENT_NOTIFY_SIGNAL,
                      TPL_CALLBACK,
                      UpdateLEMBootInfoDlist,
                      &NotifyRegistration,
                      &NotifyEvent);
    if(EFI_ERROR(Status)) return Status;
    
    Status = pBS->RegisterProtocolNotify( &gEfiVrocDeviceInfoProtocolGuid,
                      NotifyEvent,
                      &NotifyRegistration);
    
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
