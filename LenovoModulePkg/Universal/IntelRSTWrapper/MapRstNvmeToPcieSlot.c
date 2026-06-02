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
#include <Library/LEMBSPLib.h>
#include <CollectBootInfo.h>
#include <Protocol/LEMSataPortOverrideProtocol.h>
#include "IntelRSTWrapper.h"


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
static LEM_RST_NVME_MAP_TO_PCIE_SLOT_TABLE  *sBoardRstNvmeMapToPcieSlotTable = NULL;

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
LEM_RST_NVME_MAP_TO_PCIE_SLOT_TABLE*
GetRstNvmeMapToPcieSlotTable();

/**
    AddRstNvmeDevice

    @param LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This
    @param EFI_HANDLE  NvmePassthruHandle
    @param UINT32  NamespaceId
    @param LSPO_RST_NVME **pRstNvme
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
AddRstNvmeDevice(
    IN  LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This,
    IN  EFI_HANDLE  NvmePassthruHandle,
    IN  UINT32  NamespaceId,
    IN OUT LSPO_RST_NVME **pRstNvme
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    DLINK                   *Dlink;
    LSPO_IAD_HEADER         *LspoIadHeader = NULL;
    LSPO_PCIE_SLOT          *LEMPcieSlot = NULL;
    LSPO_RST_NVME           *RstNvme = NULL;
    LSPO_RST_NVME           *NewRstNvme = NULL;
    BOOLEAN                 NvmeDeviceAlreadyInDlink = FALSE;
    
    
    if(This->BdsAllDriversConnected) return EFI_ABORTED;
    
    FOR_EACH_LIST_ELEMENT(This->LspoList.pHead, Dlink, LspoIadHeader, LSPO_IAD_HEADER)
    {
        if(LspoIadHeader->LiadType == LEM_RstNvme){
            
            RstNvme = (LSPO_RST_NVME *)LspoIadHeader;
            if((RstNvme->NvmePassthruHandle == NvmePassthruHandle) && (RstNvme->NamespaceId == NamespaceId)){
                
                NvmeDeviceAlreadyInDlink = TRUE;
                break;
            }
        }
    }
    if(NvmeDeviceAlreadyInDlink) return EFI_ALREADY_STARTED;
    
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(LSPO_RST_NVME), &NewRstNvme);
    if(!EFI_ERROR(Status)){
        
        pBS->SetMem(NewRstNvme, sizeof(LSPO_RST_NVME), 0);
        
        NewRstNvme->LiadType = LEM_RstNvme;
        NewRstNvme->NvmePassthruHandle = NvmePassthruHandle;
        NewRstNvme->NamespaceId = NamespaceId;
        
        LEM_DEBUG (( DEBUG_VERBOSE, "[IRST][LSPO] DListAdd LspoList \n"));
        DListAdd(&(This->LspoList), &(NewRstNvme->Link));
        
        *pRstNvme = NewRstNvme;
    }
    
    return Status;
}

/**
    MapRstNvmeToPcie

    @param LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This
    @param EFI_HANDLE  NvmePassthruHandle
    @param UINT32  NamespaceId
    @param LSPO_PCIE_SLOT_NVME  **pPcieSlotNvme
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
MapRstNvmeToPcie(
    IN  LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This,
    IN  EFI_HANDLE  NvmePassthruHandle,
    IN  UINT32  NamespaceId,
    IN OUT LSPO_PCIE_SLOT_NVME  **pPcieSlotNvme
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    DLINK                   *Dlink;
    BOOLEAN                 MatchedPcieSlot = FALSE, MatchedRstNvmeToPcieSlot = FALSE;
    LSPO_IAD_HEADER         *LspoIadHeader = NULL;
    LSPO_PCIE_SLOT          *LEMPcieSlot = NULL;
    LSPO_PCIE_SLOT_NVME     *PcieSlotNvme = NULL;
    LSPO_PCIE_SLOT_NVME     *NewPcieSlotNvme = NULL;
    BOOLEAN                 NvmeDeviceAlreadyInDlink = FALSE;
    LSPO_RST_NVME           *RstNvme = NULL;
    UINT8                   i = 0, PsnIndex = 0;    //init
    BOOLEAN                 TheFirstNvmeDev = TRUE;
    UINT8                   Slot = 0;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[IRST][LSPO] MapRstNvmeToPcie entry \n"));
    Status = This->ReadRstNvmeDeviceByHandle(This, NvmePassthruHandle, NamespaceId, &RstNvme);
    if(EFI_ERROR(Status)) return Status;
    
    for(i = 0;;i++){
        
        //invalid
        if((sBoardRstNvmeMapToPcieSlotTable[i].RAIDControllerVID == 0xFFFF) &&
           (sBoardRstNvmeMapToPcieSlotTable[i].RAIDControllerDID == 0xFFFF)
           ) break;
        
        if((sBoardRstNvmeMapToPcieSlotTable[i].RAIDControllerVID == RstNvme->RAIDControllerVID) &&
           (sBoardRstNvmeMapToPcieSlotTable[i].RAIDControllerDID == RstNvme->RAIDControllerDID) &&
           (sBoardRstNvmeMapToPcieSlotTable[i].NamespaceId == RstNvme->NamespaceId)
           ){
            MatchedRstNvmeToPcieSlot = TRUE;
            
            break;
        }
    }
    if(MatchedRstNvmeToPcieSlot == FALSE) return EFI_NOT_FOUND;
    RstNvme->HBAPortNumber = sBoardRstNvmeMapToPcieSlotTable[i].HBAPortNumber;
    
    //not porting
    Status = This->ReadPcieSlotNumByVidDid(This, 
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
            sBoardRstNvmeMapToPcieSlotTable[i].PCIeSlotBusDevFun,
#endif
            sBoardRstNvmeMapToPcieSlotTable[i].PCIeSlotVID, sBoardRstNvmeMapToPcieSlotTable[i].PCIeSlotDID, &Slot);
    LEM_DEBUG (( DEBUG_INFO, "[IRST][LSPO] ReadPcieSlotNumByVidDid %r \n",Status));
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
    
    if(TheFirstNvmeDev)
        PsnIndex = 0;
    else
        PsnIndex += 1;
    
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(LSPO_PCIE_SLOT_NVME), &NewPcieSlotNvme);
    if(!EFI_ERROR(Status)){
        
        pBS->SetMem(NewPcieSlotNvme, sizeof(LSPO_PCIE_SLOT_NVME), 0);
        NewPcieSlotNvme->LiadType = LEM_PcieNvme;
        NewPcieSlotNvme->PsnIndex = PsnIndex; //start from 0
        NewPcieSlotNvme->NvmeIndex = PsnIndex; //start from 0
        NewPcieSlotNvme->StrName = LEMPcieSlot->StrName;
        NewPcieSlotNvme->EfiNvmExpressPassThruProtocol = RstNvme->EfiNvmExpressPassThruProtocol;
        NewPcieSlotNvme->NvmePassthruHandle = NvmePassthruHandle;
        NewPcieSlotNvme->NamespaceId = NamespaceId;
        NewPcieSlotNvme->BusDevFun = RstNvme->BusDevFun;
        NewPcieSlotNvme->LspoPcieSlot = LEMPcieSlot;
        
        NewPcieSlotNvme->LspoRstNvme = RstNvme;
        LEM_DEBUG (( DEBUG_VERBOSE, "[IRST][LSPO] MapRstNvmeToPcie DListAdd DeviceList \n"));
        DListAdd(&(LEMPcieSlot->DeviceList), &(NewPcieSlotNvme->Link));
        
        RstNvme->PcieSlotNvme = NewPcieSlotNvme;
        
        *pPcieSlotNvme = NewPcieSlotNvme;
    }
    
    return Status;
}

/**
    ReadRstNvmeDeviceByHandle

    @param LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This
    @param EFI_HANDLE  NvmePassthruHandle
    @param UINT32  NamespaceId
    @param LSPO_RST_NVME **RstNvme
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
ReadRstNvmeDeviceByHandle(
    IN  LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This,
    IN  EFI_HANDLE  NvmePassthruHandle,
    IN  UINT32  NamespaceId,
    IN OUT LSPO_RST_NVME **RstNvme
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    DLINK                   *PcieDlink;
    LSPO_IAD_HEADER         *LspoIadHeader = NULL;
    LSPO_RST_NVME           *mRstNvme = NULL;
    
    
    FOR_EACH_LIST_ELEMENT(This->LspoList.pHead, PcieDlink, LspoIadHeader, LSPO_IAD_HEADER)
    {
        if(LspoIadHeader->LiadType == LEM_RstNvme){
            
            mRstNvme = (LSPO_RST_NVME *)LspoIadHeader;
            if((mRstNvme->NvmePassthruHandle == NvmePassthruHandle) && (mRstNvme->NamespaceId == NamespaceId)){
                
                *RstNvme = mRstNvme;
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
    
    sBoardRstNvmeMapToPcieSlotTable = GetRstNvmeMapToPcieSlotTable();
    
    Status = pBS->LocateProtocol(&gEfiLEMSataPortOverride2ProtocolGuid, NULL, (VOID **)&mLEMSataPortOverride2Protocol);
    if(EFI_ERROR(Status)) return;
    
    mLEMSataPortOverride2Protocol->AddRstNvmeDevice                 = AddRstNvmeDevice;
    mLEMSataPortOverride2Protocol->ReadRstNvmeDeviceByHandle        = ReadRstNvmeDeviceByHandle;
    mLEMSataPortOverride2Protocol->MapRstNvmeToPcie                 = MapRstNvmeToPcie;
    
    return;
}

/**
    MapRstNvmeToPcieSlot

    @param 
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
MapRstNvmeToPcieSlot(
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
