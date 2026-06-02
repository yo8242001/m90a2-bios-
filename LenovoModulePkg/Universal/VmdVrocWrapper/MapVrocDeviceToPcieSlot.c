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
#include <Library\LEMBSPLib.h>
#include <CollectBootInfo.h>
#include <Protocol\LEMSataPortOverrideProtocol.h>
#include <Protocol\VmdDeviceInfoProtocol.h>


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
#define FOR_EACH_LIST_ELEMENT(FirstLinkPtr,LinkPtr,ElementPtr,ELEMENT_TYPE)\
    for(  LinkPtr=(FirstLinkPtr)\
        ;    LinkPtr!=NULL\
          && (ElementPtr=OUTTER(LinkPtr,Link,ELEMENT_TYPE),LinkPtr=LinkPtr->pNext,TRUE)\
        ;\
    )
//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
static VROC_DEVICE_MAP_TO_PCIE_SLOT_TABLE  *sBoardVrocDeviceMapToPcieSlotTable = NULL;
//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
VROC_DEVICE_MAP_TO_PCIE_SLOT_TABLE*
GetVrocDeviceMapToPcieSlotTable();

/**
    AddVmdNvmeDevice

    @param LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This
    @param EFI_HANDLE  VrocDeviceInfoHandle
    @param UINT32  NamespaceId
    @param LSPO_VMD_NVME  **pVmdNvme
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
AddVmdNvmeDevice(
    IN  LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This,
    IN  EFI_HANDLE  VrocDeviceInfoHandle,
    IN  UINT32  NamespaceId,
    IN OUT LSPO_VMD_NVME  **pVmdNvme
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    DLINK                   *Dlink;
    BOOLEAN                 MatchedPcieSlot = FALSE;
    LSPO_IAD_HEADER         *LspoIadHeader = NULL;
    LSPO_PCIE_SLOT          *LEMPcieSlot = NULL;
    LSPO_VMD_NVME           *VmdNvme = NULL;
    LSPO_VMD_NVME           *NewVmdNvme = NULL;
    BOOLEAN                 NvmeDeviceAlreadyInDlink = FALSE;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[Lenovo VMD] AddVmdNvmeDevice entry \n"));
    
    if(This->BdsAllDriversConnected) return EFI_ABORTED;
    
    FOR_EACH_LIST_ELEMENT(This->LspoList.pHead, Dlink, LspoIadHeader, LSPO_IAD_HEADER)
    {
        if(LspoIadHeader->LiadType == LEM_VmdNvme){
            
            VmdNvme = (LSPO_VMD_NVME *)LspoIadHeader;
            if((VmdNvme->VrocDeviceInfoHandle == VrocDeviceInfoHandle) && (VmdNvme->NamespaceId == NamespaceId)){
                
                NvmeDeviceAlreadyInDlink = TRUE;
                break;
            }
        }
    }
    if(NvmeDeviceAlreadyInDlink) return EFI_ALREADY_STARTED;
    
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(LSPO_VMD_NVME), &NewVmdNvme);
    if(!EFI_ERROR(Status)){
        
        pBS->SetMem(NewVmdNvme, sizeof(LSPO_VMD_NVME), 0);
        
        NewVmdNvme->LiadType = LEM_VmdNvme;
        NewVmdNvme->VrocDeviceInfoHandle = VrocDeviceInfoHandle;
        NewVmdNvme->NamespaceId = NamespaceId;
        
        LEM_DEBUG (( DEBUG_VERBOSE, "  DListAdd LspoList VrocDeviceInfoHandle %x NamespaceId %x \n",(UINTN)VrocDeviceInfoHandle,NamespaceId));
        DListAdd(&(This->LspoList), &(NewVmdNvme->Link));
        
        *pVmdNvme = NewVmdNvme;
    }
    
    return Status;
}

/**
    MapVmdNvmeToPcie

    @param LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This
    @param EFI_HANDLE  VrocDeviceInfoHandle
    @param UINT32  NamespaceId
    @param LSPO_PCIE_SLOT_NVME  **pPcieSlotNvme
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
MapVmdNvmeToPcie(
    IN  LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This,
    IN  EFI_HANDLE  VrocDeviceInfoHandle,
    IN  UINT32  NamespaceId,
    IN OUT LSPO_PCIE_SLOT_NVME  **pPcieSlotNvme
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    DLINK                   *Dlink;
    BOOLEAN                 MatchedPcieSlot = FALSE, MatchedVrocDeviceToPcieSlot = FALSE;
    LSPO_IAD_HEADER         *LspoIadHeader = NULL;
    LSPO_PCIE_SLOT          *LEMPcieSlot = NULL;
    LSPO_PCIE_SLOT_NVME     *PcieSlotNvme = NULL;
    LSPO_PCIE_SLOT_NVME     *NewPcieSlotNvme = NULL;
    BOOLEAN                 NvmeDeviceAlreadyInDlink = FALSE;
    LSPO_VMD_NVME           *VmdNvme = NULL;
    UINT8                   i = 0, PsnIndex = 0;    //init
    UINT8                   PsdIndex = 0;    //init
    BOOLEAN                 TheFiVmdNvmeDev = TRUE;
    UINT8                   Slot = 0;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[Lenovo VMD] MapVmdNvmeToPcie entry \n"));
    Status = This->ReadVmdNvmeDeviceByHandle(This, VrocDeviceInfoHandle, NamespaceId, &VmdNvme);
    if(EFI_ERROR(Status)) return Status;
    
    for(i = 0;;i++){
        
        //invalid
        if((sBoardVrocDeviceMapToPcieSlotTable[i].PCIeSlotVID == 0xFFFF) && (sBoardVrocDeviceMapToPcieSlotTable[i].PCIeSlotDID == 0xFFFF)) break;
        
        if((sBoardVrocDeviceMapToPcieSlotTable[i].RootPortNumber == VmdNvme->RootPortNumber) &&
           (sBoardVrocDeviceMapToPcieSlotTable[i].RootPortOffset == VmdNvme->RootPortOffset)
           ){
            MatchedVrocDeviceToPcieSlot = TRUE;
            
            break;
        }
    }
    if(MatchedVrocDeviceToPcieSlot == FALSE) return EFI_NOT_FOUND;
    
    //not porting
    Status = This->ReadPcieSlotNumByVidDid(This, 
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
            sBoardVrocDeviceMapToPcieSlotTable[i].PCIeSlotBusDevFun,
#endif
            sBoardVrocDeviceMapToPcieSlotTable[i].PCIeSlotVID, sBoardVrocDeviceMapToPcieSlotTable[i].PCIeSlotDID, &Slot);
    LEM_DEBUG (( DEBUG_INFO, "  ReadPcieSlotNumByVidDid %r PCIeSlotVID %x PCIeSlotDID %x Slot %x \n",Status,
            sBoardVrocDeviceMapToPcieSlotTable[i].PCIeSlotVID, sBoardVrocDeviceMapToPcieSlotTable[i].PCIeSlotDID, Slot));
    if(EFI_ERROR(Status)) return Status;
    
    FOR_EACH_LIST_ELEMENT(This->LspoList.pHead, Dlink, LspoIadHeader, LSPO_IAD_HEADER)
    {
        if(LspoIadHeader->LiadType == LEM_PCIESlot){
            
            LEMPcieSlot = (LSPO_PCIE_SLOT *)LspoIadHeader;
            if(Slot == LEMPcieSlot->Slot){
                
                //get the correct pcie slot
                MatchedPcieSlot = TRUE;
                break;
            }
        }
    }
    if(MatchedPcieSlot == FALSE) return EFI_NOT_FOUND;
    
    FOR_EACH_LIST_ELEMENT(LEMPcieSlot->DeviceList.pHead, Dlink, LspoIadHeader, LSPO_IAD_HEADER)
    {
        if(LspoIadHeader->LiadType == LEM_PcieNvme)
        {
            PcieSlotNvme = (LSPO_PCIE_SLOT_NVME *)LspoIadHeader;
            if((PcieSlotNvme->NvmePassthruHandle == VrocDeviceInfoHandle) && (PcieSlotNvme->NamespaceId == NamespaceId))
            {
                NvmeDeviceAlreadyInDlink = TRUE;
                break;
            }
            
            PsnIndex = (PcieSlotNvme->PsnIndex >= PsnIndex) ? PcieSlotNvme->PsnIndex : PsnIndex; //current maximum index value
            TheFiVmdNvmeDev = FALSE;
        }
    }
    if(NvmeDeviceAlreadyInDlink) return EFI_ALREADY_STARTED;
    
    if(TheFiVmdNvmeDev)
        PsnIndex = 0;
    else
        PsnIndex += 1;
    
    This->ReadMaxPcieDeviceNum(This, LEMPcieSlot->Slot, &PsdIndex);
    
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(LSPO_PCIE_SLOT_NVME), &NewPcieSlotNvme);
    if(!EFI_ERROR(Status)){
        
        pBS->SetMem(NewPcieSlotNvme, sizeof(LSPO_PCIE_SLOT_NVME), 0);
        NewPcieSlotNvme->LiadType = LEM_PcieNvme;
        NewPcieSlotNvme->PsnIndex = PsnIndex; //start from 0
        NewPcieSlotNvme->PsdIndex = PsdIndex; //start from 0
        NewPcieSlotNvme->NvmeIndex = PsnIndex; //start from 0
        NewPcieSlotNvme->StrName = LEMPcieSlot->StrName;
        NewPcieSlotNvme->EfiNvmExpressPassThruProtocol = VmdNvme->EfiNvmExpressPassThruProtocol;
        NewPcieSlotNvme->NamespaceId = NamespaceId;
        NewPcieSlotNvme->BusDevFun = VmdNvme->BusDevFun;
        NewPcieSlotNvme->LspoPcieSlot = LEMPcieSlot;
        
        NewPcieSlotNvme->LspoVmdNvme = VmdNvme;
        LEM_DEBUG (( DEBUG_VERBOSE, "  MapVmdNvmeToPcie DListAdd DeviceList \n"));
        DListAdd(&(LEMPcieSlot->DeviceList), &(NewPcieSlotNvme->Link));
        
        VmdNvme->PcieSlotNvme = NewPcieSlotNvme;
        
        *pPcieSlotNvme = NewPcieSlotNvme;
    }
    
    return Status;
}

/**
    ReadVmdNvmeDeviceByHandle

    @param LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This
    @param EFI_HANDLE  VrocDeviceInfoHandle
    @param UINT32  NamespaceId
    @param LSPO_VMD_NVME **VmdNvme
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
ReadVmdNvmeDeviceByHandle(
    IN  LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This,
    IN  EFI_HANDLE  VrocDeviceInfoHandle,
    IN  UINT32  NamespaceId,
    IN OUT LSPO_VMD_NVME **VmdNvme
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    DLINK                   *PcieDlink;
    LSPO_IAD_HEADER         *LspoIadHeader = NULL;
    LSPO_VMD_NVME           *mVmdNvme = NULL;
    
    
    FOR_EACH_LIST_ELEMENT(This->LspoList.pHead, PcieDlink, LspoIadHeader, LSPO_IAD_HEADER)
    {
        if(LspoIadHeader->LiadType == LEM_VmdNvme){
            
            mVmdNvme = (LSPO_VMD_NVME *)LspoIadHeader;
            if((mVmdNvme->VrocDeviceInfoHandle == VrocDeviceInfoHandle) && (mVmdNvme->NamespaceId == NamespaceId)){
                
                *VmdNvme = mVmdNvme;
                return EFI_SUCCESS;
            }
        }
    }
    
    return EFI_NOT_FOUND;
}

/**
    SataPortOverride2ProtocolOverride

    @param EFI_EVENT Event
    @param VOID *Context
    
    @retval 
    
**/
VOID SataPortOverride2ProtocolOverride(
    IN EFI_EVENT Event,
    IN VOID *Context
)
{
    EFI_STATUS                          Status = EFI_SUCCESS;
    LEM_SATA_PORT_OVERRIDE2_PROTOCOL    *mLEMSataPortOverride2Protocol = NULL;
    
    
    if(Event) pBS->CloseEvent (Event);
    
    sBoardVrocDeviceMapToPcieSlotTable = GetVrocDeviceMapToPcieSlotTable();
    
    Status = pBS->LocateProtocol(&gEfiLEMSataPortOverride2ProtocolGuid, NULL, (VOID **)&mLEMSataPortOverride2Protocol);
    if(EFI_ERROR(Status)) return;
    
    mLEMSataPortOverride2Protocol->AddVmdNvmeDevice                 = AddVmdNvmeDevice;
    mLEMSataPortOverride2Protocol->ReadVmdNvmeDeviceByHandle        = ReadVmdNvmeDeviceByHandle;
    mLEMSataPortOverride2Protocol->MapVmdNvmeToPcie                 = MapVmdNvmeToPcie;
    
    return;
}

/**
    MapVrocDeviceToPcieSlot

    @param 
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
MapVrocDeviceToPcieSlot(
)
{
    EFI_STATUS                          Status = EFI_SUCCESS;
    LEM_SATA_PORT_OVERRIDE2_PROTOCOL    *mLEMSataPortOverride2Protocol = NULL;
    EFI_EVENT                           Event;
    VOID                                *Registration;
    
    
    Status = pBS->LocateProtocol(&gEfiLEMSataPortOverride2ProtocolGuid, NULL, (VOID **)&mLEMSataPortOverride2Protocol);
    if(!EFI_ERROR(Status)){
        SataPortOverride2ProtocolOverride(NULL, NULL);
    }else{
        RegisterProtocolCallback(&gEfiLEMSataPortOverride2ProtocolGuid, SataPortOverride2ProtocolOverride, NULL, &Event, &Registration);
    }
    
    return Status;
}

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
