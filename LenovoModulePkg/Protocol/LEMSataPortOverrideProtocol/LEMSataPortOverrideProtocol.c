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
#include <GenericVar.h>
#include <Pci.h>
#include <Protocol/PciIo.h>
#include <Protocol/PciRootBridgeIo.h>
#include <protocol/BlockIo.h>
#include <Protocol/AmiBdsAllDriversConnected.h>
#include <Protocol/LEMDiskRelatedProtocol.h>
#include <Protocol/DiskInfo.h>
#include <CollectBootInfo.h>
#include <Protocol/VariableWrite.h>
#include "LEMSataPortOverride.h"


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
static LEM_SATA_PORT_MAPPING_STRUCTURE SataPortMappingBuffer[32] = {0xff};

#define FOR_EACH_LIST_ELEMENT(FirstLinkPtr,LinkPtr,ElementPtr,ELEMENT_TYPE)\
    for(  LinkPtr=(FirstLinkPtr)\
        ;    LinkPtr!=NULL\
          && (ElementPtr=OUTTER(LinkPtr,Link,ELEMENT_TYPE),LinkPtr=LinkPtr->pNext,TRUE)\
        ;\
    )

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
LEM_SATA_PORT_MAPPING_STRUCTURE *gSataPortMapping = NULL;
LEM_PCIE_SLOT_PRINTED_TABLE *gBoardPcieSlotPrintedTable = NULL;
extern STRING_REF  gPcieSlotDefaultStrName[];
UINT8 gSataPortMappingTotalNum = 0;
PORT_PRESENT_VAR PortPresent;
PCIE_PORT_PRESENT_VAR PciePortPresent;

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    Read Sata Contoller DIDVID
    
    @param LEM_SATA_MODE Mode
    @param UINT8 PrintedPortNum
    @param UINT16 *VID
    @param UINT16 *DID
    
    @retval EFI_STATUS
    
**/
EFI_STATUS 
ReadSataContollerDIDVID(
    IN LEM_SATA_MODE Mode,
    IN UINT8 PrintedPortNum,
    IN OUT UINT16 *VID,
    IN OUT UINT16 *DID
)
{
    EFI_STATUS Status = EFI_SUCCESS;
    
    
    if(gSataPortMapping == NULL) return EFI_NOT_READY;
    
    if(Mode == LEM_SATA_MODE_AHCI) {
        *VID = gSataPortMapping[PrintedPortNum].AHCIControllerVID;
        *DID = gSataPortMapping[PrintedPortNum].AHCIControllerDID;
    }else if(Mode == LEM_SATA_MODE_IDE ){
        *VID = gSataPortMapping[PrintedPortNum].IDEControllerVID;
        *DID = gSataPortMapping[PrintedPortNum].IDEControllerDID;
    }else if(Mode == LEM_SATA_MODE_RAID) {
        *VID = gSataPortMapping[PrintedPortNum].RAIDControllerVID;
        *DID = gSataPortMapping[PrintedPortNum].RAIDControllerDID;
    }
    
    return Status;
}

/**
    Read Sata Port Num By Index
    
    @param LEM_SATA_MODE Mode
    @param UINT8 Index
    @param UINT8 *PrintedPortNum
    @param UINT8 *ActualPortNum
    
    @retval EFI_STATUS
    
**/
EFI_STATUS 
ReadSataPortNumByIndex(
    IN LEM_SATA_MODE  Mode,
    IN UINT8 Index,
    OUT UINT8 *PrintedPortNum,
    OUT UINT8 *ActualPortNum
)
{
    EFI_STATUS Status = EFI_SUCCESS;
    
    
    if(gSataPortMapping == NULL) return EFI_NOT_READY;
    
    *PrintedPortNum = gSataPortMapping[Index].PrintedPortNum;
    
    if(Mode == LEM_SATA_MODE_IDE) {
        *ActualPortNum = gSataPortMapping[Index].IDEActualPortNum;
    }
    
    if((Mode == LEM_SATA_MODE_AHCI) || (Mode == LEM_SATA_MODE_RAID))
        *ActualPortNum = gSataPortMapping[Index].AHCIActualPortNum;
    
    return  Status;
}

/**
    Read Max Sata Port Num
    
    @param UINT8 *MaxPortNum
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
ReadMaxSataPortNum(
    OUT UINT8 *MaxPortNum
)
{
    EFI_STATUS Status = EFI_SUCCESS;
    UINTN i = 0;
    
    
    if(gSataPortMapping == NULL) return EFI_NOT_READY;
    
    *MaxPortNum = 0;
    for(i = 0; gSataPortMapping[i].PrintedPortNum !=0xff; i++) {
        if(*MaxPortNum <= gSataPortMapping[i].PrintedPortNum) {
            *MaxPortNum = gSataPortMapping[i].PrintedPortNum;
        }
    }
    
    *MaxPortNum = *MaxPortNum + 1;
    
    return Status;
}

/**
    Read Actual Port Num
    
    @param LEM_SATA_MODE Mode
    @param UINT8 PrintedPortNum
    @param UINT8 *ActualPortNum
    
    @retval EFI_STATUS
    
**/
EFI_STATUS 
ReadActualPortNum(
    IN LEM_SATA_MODE Mode,
    IN UINT8 PrintedPortNum,
    OUT UINT8 *ActualPortNum
)
{
    EFI_STATUS Status = EFI_SUCCESS;
    
    
    if(gSataPortMapping == NULL) return EFI_NOT_READY;
    
    if((Mode == LEM_SATA_MODE_AHCI) || (Mode == LEM_SATA_MODE_RAID)) {
        *ActualPortNum = gSataPortMapping[PrintedPortNum].AHCIActualPortNum;
    }else if(Mode == LEM_SATA_MODE_IDE) {
        *ActualPortNum = gSataPortMapping[PrintedPortNum].IDEActualPortNum;
    }
    
    return Status;
}

/**
    Read Printed Port Num
    
    @param LEM_SATA_MODE Mode
    @param UINT32 DIDVID
    @param UINT8 ActualPortNum
    @param UINT8 *PrintedPortNum
    
    @retval EFI_STATUS
    
**/
EFI_STATUS 
ReadPrintedPortNum(
    IN LEM_SATA_MODE Mode, 
    IN UINT32 DIDVID,
    IN UINT8 ActualPortNum,
    OUT UINT8 *PrintedPortNum
)
{
    EFI_STATUS Status = EFI_SUCCESS;
    UINT8 Index = 0;
    
    
    if(gSataPortMapping == NULL) return EFI_NOT_READY;
    
    if(Mode == LEM_SATA_MODE_RAID) {
        for(Index = 0; Index <= gSataPortMappingTotalNum; Index++) {
            if(gSataPortMapping[Index].RAIDControllerDID ==  ((UINT16)(DIDVID>>16)) && gSataPortMapping[Index].RAIDControllerVID == (UINT16)DIDVID \
                    && gSataPortMapping[Index].AHCIActualPortNum == ActualPortNum ) break;
        }
    }
    
    if(Mode == LEM_SATA_MODE_AHCI) {
        for(Index = 0; Index <= gSataPortMappingTotalNum; Index++) {
            if(gSataPortMapping[Index].AHCIControllerDID ==  ((UINT16)(DIDVID>>16)) && gSataPortMapping[Index].AHCIControllerVID == (UINT16)DIDVID \
                    && gSataPortMapping[Index].AHCIActualPortNum == ActualPortNum ) break;
        }
    }
    
    if( Mode == LEM_SATA_MODE_IDE) {
        for(Index = 0; Index <= gSataPortMappingTotalNum; Index++) {
            if(gSataPortMapping[Index].IDEControllerDID ==  ((UINT16)(DIDVID>>16)) && gSataPortMapping[Index].IDEControllerVID == (UINT16)DIDVID \
                    && gSataPortMapping[Index].IDEActualPortNum == ActualPortNum ) break;
        }
    }
    
    if(Index > gSataPortMappingTotalNum) return EFI_NOT_FOUND;
    
    *PrintedPortNum = gSataPortMapping[Index].PrintedPortNum;
    
    return Status;
}

/**
    Read Sata Port Nums
    
    @param UINT8 *Ports
    
    @retval EFI_STATUS
    
**/
EFI_STATUS 
ReadSataPortNums(
    OUT UINT8 *Ports
)
{
    EFI_STATUS Status = EFI_SUCCESS;
    UINT8 i = 0;
    
    
    if(gSataPortMapping == NULL) return EFI_NOT_READY;
    
    for(; gSataPortMapping[i].PrintedPortNum != 0xff; i++) {
    }
    
    *Ports = i;
    
    return Status;
}

/**
    Update Sata Port Present Var CallBack
    
    @param EFI_EVENT Event
    @param VOID *Context
    
    @retval EFI_STATUS
    
**/
VOID
UpdateSataPortPresentVarCallBack(
    IN EFI_EVENT Event,
    IN VOID *Context
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    
    
    if(Event) pBS->CloseEvent (Event);
    
    //record this value for setup use..
    Status = pRS->SetVariable( sPortPresentVarName,
                               &gLenovoGlobalVariableGuid,
                               EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                               sizeof(PORT_PRESENT_VAR),
                               &PortPresent
                               );
    
    return;
}

/**
    Update Pcie Port Present Var CallBack
    
    @param EFI_EVENT Event
    @param VOID *Context
    
    @retval EFI_STATUS
    
**/
VOID
UpdatePciePortPresentVarCallBack(
    IN EFI_EVENT Event,
    IN VOID *Context
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    
    
    if(Event) pBS->CloseEvent (Event);
    
     Status = pRS->SetVariable(sPciePortPresentVarName,
             &gLenovoGlobalVariableGuid,
             EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
             sizeof(PCIE_PORT_PRESENT_VAR),
             &PciePortPresent);
    
    return;
}

/**
    Initialize Pci Slot Mapping
    
    @param EFI_EVENT Event
    @param VOID *Context
    
    @retval EFI_STATUS
    
**/
VOID 
InitializePciSlotMapping(
    IN EFI_EVENT Event,
    IN VOID *Context
)
{
    EFI_STATUS Status = EFI_SUCCESS;
    UINTN HandleCount = 0;
    EFI_HANDLE *PciIoHandle = NULL;
    EFI_PCI_IO_PROTOCOL *PciIo = NULL ; 
    UINTN x = 0;
    LEM_PCIE_SLOT_PRINTED_TABLE Buffer[30] = {0xff};
    UINT8 Index = 0;
    
    
    Status = pBS->LocateHandleBuffer(ByProtocol, 
                                     &gEfiPciIoProtocolGuid,
                                     NULL, 
                                     &HandleCount, 
                                     &PciIoHandle);
    for(x = 0 ; x < HandleCount ; x++) {
        
        UINTN Seg = 0xff, Bus = 0xff, Dev = 0xff, Fun = 0xff;
        UINT8 ConfigSpace[256] = {0xff};
        
        Status = pBS->HandleProtocol(PciIoHandle[x], &gEfiPciIoProtocolGuid, &PciIo);
        if(EFI_ERROR(Status)) continue ;
        
        Status = PciIo->GetLocation(PciIo, &Seg, &Bus, &Dev, &Fun);
        if(EFI_ERROR(Status)) continue ;
        Status = PciIo->Pci.Read(PciIo, EfiPciIoWidthUint8, 0, sizeof(ConfigSpace), ConfigSpace);
        if(EFI_ERROR(Status)) continue ;
        
        if(Bus == 0 && ConfigSpace[PCI_BCC] == 0x06 && ConfigSpace[PCI_SCC] == 0x04) {
            Buffer[Index].Slot = Index;
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
            Buffer[Index].BusDevFun = (UINT32)( (Bus << 16) + (Dev << 8) + Fun );  //Bus << 16 | Dev << 8 | Fun
#endif
            Buffer[Index].DID = (UINT16)(ConfigSpace[PCI_DID+1] << 8) | ConfigSpace[PCI_DID];
            Buffer[Index].VID = (UINT16)(ConfigSpace[PCI_VID+1] << 8) | ConfigSpace[PCI_VID];
            Buffer[Index].StrName = 0xffff;
            Index++;
        }
    }
    
    if(Index > 0) {
        pBS->AllocatePool(EfiBootServicesData, sizeof(LEM_PCIE_SLOT_PRINTED_TABLE) * (Index + 1), &gBoardPcieSlotPrintedTable);
        pBS->SetMem(gBoardPcieSlotPrintedTable, sizeof(LEM_PCIE_SLOT_PRINTED_TABLE) * (Index + 1), 0xff);
        pBS->CopyMem(gBoardPcieSlotPrintedTable, Buffer, sizeof(LEM_PCIE_SLOT_PRINTED_TABLE) * Index);
    }
    
    for(x = 0 ; ; x++) {
        if(gBoardPcieSlotPrintedTable[x].Slot == 0xff) break;
//        AddLEMPcieSlotTitleDlink(&gBoardPcieSlotPrintedTable[x]);
    }
    
    MemSet(&PciePortPresent, sizeof(PCIE_PORT_PRESENT_VAR), 0x00);
    /*
    for(x = 0; x < Index; x++) {
        PciePortPresent.Present[x] = 1; 
    }
    
    PciePortPresent.AutoDetect = TRUE;
    Status = pRS->SetVariable(sPciePortPresentVarName, \
                              &gLenovoGlobalVariableGuid, \
                              EFI_VARIABLE_BOOTSERVICE_ACCESS, \
                              sizeof(PCIE_PORT_PRESENT_VAR) ,\
                              &PciePortPresent);
    */
    return;
}

/**
    Initialize Sata Port Mapping
    
    @param EFI_EVENT Event
    @param VOID *Context
    
    @retval EFI_STATUS
    
**/
VOID 
InitializeSataPortMapping(
    IN EFI_EVENT Event,
    IN VOID *Context
)
{
    EFI_STATUS Status = EFI_SUCCESS;
    UINTN HandleCount = 0;
    EFI_HANDLE *PciIoHandle = NULL;
    EFI_PCI_IO_PROTOCOL *PciIo = NULL ; 
    UINTN x, y;
    UINT8 Index = 0;
    UINT8 NumOfController = 0;
    
    
    pBS->SetMem(SataPortMappingBuffer, sizeof(SataPortMappingBuffer), 0xff);
    Status = pBS->LocateHandleBuffer(ByProtocol, 
                                     &gEfiPciIoProtocolGuid,
                                     NULL, 
                                     &HandleCount, 
                                     &PciIoHandle);
    for(x = 0 ; x < HandleCount ; x++) {
        
        UINTN Seg = 0xff, Bus = 0xff, Dev = 0xff, Fun = 0xff;
        UINT8 ConfigSpace[256] = {0xff};
        
        Status = pBS->HandleProtocol(PciIoHandle[x], &gEfiPciIoProtocolGuid, &PciIo);
        if(EFI_ERROR(Status)) continue ;
        
        Status = PciIo->GetLocation(PciIo, &Seg, &Bus, &Dev, &Fun);
        if(EFI_ERROR(Status)) continue ;
        Status = PciIo->Pci.Read(PciIo, EfiPciIoWidthUint8, 0, sizeof(ConfigSpace), ConfigSpace);
        if(EFI_ERROR(Status)) continue ;
        
        //if is intel
        if(Bus == 0 && ConfigSpace[PCI_BCC] == 0x01 && \
            (ConfigSpace[PCI_SCC] == SCC_IDE_CONTROLLER || ConfigSpace[PCI_SCC] == SCC_AHCI_CONTROLLER || ConfigSpace[PCI_SCC] == SCC_RAID_CONTROLLER)) {
            
            NumOfController++;
            
            for(y = 0; y < MAX_THEORETICAL_NUMBER ; y++, Index++) {
                
                SataPortMappingBuffer[Index].AHCIActualPortNum = Index;
                SataPortMappingBuffer[Index].IDEActualPortNum = Index;
                SataPortMappingBuffer[Index].PrintedPortNum = Index;
                
                if(ConfigSpace[PCI_SCC] == SCC_IDE_CONTROLLER) {
                    SataPortMappingBuffer[Index].IDEControllerVID = (UINT16)(ConfigSpace[PCI_VID+1] << 8) | ConfigSpace[PCI_VID];
                    SataPortMappingBuffer[Index].IDEControllerDID = (UINT16)(ConfigSpace[PCI_DID+1] << 8) | ConfigSpace[PCI_DID];
                }
                if(ConfigSpace[PCI_SCC] == SCC_AHCI_CONTROLLER) {
                    SataPortMappingBuffer[Index].AHCIControllerVID = (UINT16)(ConfigSpace[PCI_VID+1] << 8) | ConfigSpace[PCI_VID];
                    SataPortMappingBuffer[Index].AHCIControllerDID = (UINT16)(ConfigSpace[PCI_DID+1] << 8) | ConfigSpace[PCI_DID];
                }
                if(ConfigSpace[PCI_SCC] == SCC_RAID_CONTROLLER) {
                    SataPortMappingBuffer[Index].RAIDControllerVID = (UINT16)(ConfigSpace[PCI_VID+1] << 8) | ConfigSpace[PCI_VID];
                    SataPortMappingBuffer[Index].RAIDControllerDID = (UINT16)(ConfigSpace[PCI_DID+1] << 8) | ConfigSpace[PCI_DID];
                }
            }
        }
    }
    
    gSataPortMapping = (LEM_SATA_PORT_MAPPING_STRUCTURE *)SataPortMappingBuffer;
    //if(NumOfController > 0) {
    //    pBS->AllocatePool(EfiBootServicesData, sizeof(LEM_SATA_PORT_MAPPING_STRUCTURE) * (MAX_THEORETICAL_NUMBER * NumOfController + 1), &gSataPortMapping);
    //    pBS->SetMem(gSataPortMapping, sizeof(LEM_SATA_PORT_MAPPING_STRUCTURE) * (MAX_THEORETICAL_NUMBER * NumOfController + 1), 0xff);
    //    pBS->CopyMem(gSataPortMapping, Buffer, sizeof(LEM_SATA_PORT_MAPPING_STRUCTURE) * (MAX_THEORETICAL_NUMBER * NumOfController));
    //}
    
    return;
}

/**
    Read Pcie Slot Dlink By Slot
    
    @param LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This
    @param UINT8  Slot
    @param LSPO_PCIE_SLOT   **LEMPcieSlot
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
ReadPcieSlotDlinkBySlot(
    IN  LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This,
    IN  UINT8  Slot,
    IN OUT  LSPO_PCIE_SLOT   **LEMPcieSlot
)
{
    EFI_STATUS          Status = EFI_SUCCESS;
    DLINK               *Dlink;
    LSPO_IAD_HEADER     *LspoIadHeader = NULL;
    LSPO_PCIE_SLOT      *mLEMPcieSlot = NULL;
    
    
    FOR_EACH_LIST_ELEMENT(This->LspoList.pHead, Dlink, LspoIadHeader, LSPO_IAD_HEADER)
    {
        if(LspoIadHeader->LiadType == LEM_PCIESlot)
        {
            mLEMPcieSlot = (LSPO_PCIE_SLOT *)LspoIadHeader;
            
            if(mLEMPcieSlot->Slot == Slot)
            {
                *LEMPcieSlot = mLEMPcieSlot;
                return EFI_SUCCESS;
            }
        }
    }
    
    return EFI_NOT_FOUND;
}

/**
    Read Pcie Slot Pci Info
    
    @param LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This
    @param UINT8  Slot
    @param DLIST   **PcieSlotPciInfoList
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
ReadPcieSlotPciInfo(
   IN  LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This,
   IN   UINT8  Slot,
   IN OUT  DLIST   **PcieSlotPciInfoList
)
{
    EFI_STATUS          Status = EFI_SUCCESS;
    LSPO_PCIE_SLOT      *LEMPcieSlot = NULL;
    
    
    Status = ReadPcieSlotDlinkBySlot(This, Slot, &LEMPcieSlot);
    if(!EFI_ERROR(Status))
    {
        *PcieSlotPciInfoList = &(LEMPcieSlot->PcieSlotPciInfoList);
    }
    
    return Status;
}

/**
    Read Pcie Slot StringRef
    
    @param LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This
    @param UINT8  Slot
    @param STRING_REF   *StringRef
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
ReadPcieSlotStringRef(
    IN  LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This,
    IN   UINT8  Slot,
    IN OUT  STRING_REF   *StringRef
)
{
    EFI_STATUS          Status = EFI_SUCCESS;
    LSPO_PCIE_SLOT      *LEMPcieSlot = NULL;
    
    
    Status = ReadPcieSlotDlinkBySlot(This, Slot, &LEMPcieSlot);
    if(!EFI_ERROR(Status))
    {
        *StringRef = LEMPcieSlot->StrName;
    }
    
    return Status;
}

/**
    Read Pcie Slot Printed Buffer
    
    @param LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This
    @param UINT8 **PcieSlotBuff
    @param UINT8 *PcieSlotSize
    
    @retval EFI_STATUS
    
**/
EFI_STATUS 
ReadPcieSlotPrintedBuffer(
    IN  LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This,
    IN OUT UINT8 **PcieSlotBuff,
    IN OUT UINT8 *PcieSlotSize
)
{
    EFI_STATUS          Status = EFI_SUCCESS;
    DLINK               *Dlink;
    LSPO_IAD_HEADER     *LspoIadHeader = NULL;
    LSPO_PCIE_SLOT      *PcieSlot = NULL;
    UINT8               MaxPcieSlotNum = 0;
    UINT8               *sPcieSlotBuff = NULL;
    UINT8               i = 0;
    
    
    //count PcieSlotSize
    *PcieSlotSize = 0;  //init
    FOR_EACH_LIST_ELEMENT(This->LspoList.pHead, Dlink, LspoIadHeader, LSPO_IAD_HEADER)
    {
        if(LspoIadHeader->LiadType == LEM_PCIESlot)
        {
            *PcieSlotSize = *PcieSlotSize + 1;
        }
    }
    if(*PcieSlotSize == 0) return EFI_NOT_FOUND;
    
    Status = pBS->AllocatePool(EfiBootServicesData, *PcieSlotSize, &sPcieSlotBuff);
    if(EFI_ERROR(Status)) return Status;
    pBS->SetMem (sPcieSlotBuff, *PcieSlotSize, 0);  //init mem
    
    //fill PcieSlotBuff
    FOR_EACH_LIST_ELEMENT(This->LspoList.pHead, Dlink, LspoIadHeader, LSPO_IAD_HEADER)
    {
        if(LspoIadHeader->LiadType == LEM_PCIESlot)
        {
            PcieSlot = (LSPO_PCIE_SLOT *)LspoIadHeader;
            sPcieSlotBuff[i++] = PcieSlot->Slot;
        }
    }
    
    *PcieSlotBuff = sPcieSlotBuff;
    
    return Status;
}

/**
    Read Max Pcie Slot Printed Num
    
    @param LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This
    @param UINT8 *MaxPcieSlotNum
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
ReadMaxPcieSlotPrintedNum(
    IN  LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This,
    OUT UINT8 *MaxPcieSlotNum
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    BOOLEAN                 Present = FALSE;
    DLINK                   *Dlink;
    LSPO_IAD_HEADER         *LspoIadHeader = NULL;
    LSPO_PCIE_SLOT          *LEMPcieSlot = NULL;
    
    
    *MaxPcieSlotNum = 0;    //init
    FOR_EACH_LIST_ELEMENT(This->LspoList.pHead, Dlink, LspoIadHeader, LSPO_IAD_HEADER)
    {
        if(LspoIadHeader->LiadType == LEM_PCIESlot)
        {
            LEMPcieSlot = (LSPO_PCIE_SLOT *)LspoIadHeader;
            
            Present = TRUE;
            if(*MaxPcieSlotNum <= LEMPcieSlot->Slot)
            {
                *MaxPcieSlotNum = LEMPcieSlot->Slot;
            }
        }
    }
    if(Present == FALSE) return EFI_NOT_FOUND;
    
    return EFI_SUCCESS;
}

/**
    Read Pcie Slot Num By Device Bus
    
    @param LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This
    @param UINT8  Bus
    @param UINT8  *Slot
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
ReadPcieSlotNumByDeviceBus(
    IN  LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This,
    IN   UINT8  Bus,
    IN OUT   UINT8  *Slot
){
    EFI_STATUS          Status = EFI_SUCCESS;
    DLINK               *Dlink;
    LSPO_IAD_HEADER     *LspoIadHeader = NULL;
    LSPO_PCIE_SLOT      *LEMPcieSlot = NULL;
    DLINK               *PcieSlotPciInfoDlink;
    LSPO_PCIE_SLOT_PCI_INFO   *PcieSlotPciInfo = NULL;
    
    
    if(Bus == 0 || Bus == 0xFF) return EFI_INVALID_PARAMETER;
    
    FOR_EACH_LIST_ELEMENT(This->LspoList.pHead, Dlink, LspoIadHeader, LSPO_IAD_HEADER)
    {
        if(LspoIadHeader->LiadType == LEM_PCIESlot)
        {
            LEMPcieSlot = (LSPO_PCIE_SLOT *)LspoIadHeader;
            FOR_EACH_LIST_ELEMENT(LEMPcieSlot->PcieSlotPciInfoList.pHead, PcieSlotPciInfoDlink, PcieSlotPciInfo, LSPO_PCIE_SLOT_PCI_INFO)
            {
                if((Bus >= PcieSlotPciInfo->SecondaryBus) && (Bus <= PcieSlotPciInfo->SubordinateBus))
                {
                    *Slot = LEMPcieSlot->Slot;
                    return EFI_SUCCESS;
                }
            }
        }
    }
    
    return EFI_NOT_FOUND;
}

/**
    Read Pcie Slot Num By VidDid
    
    @param LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This
    @param UINT16  VID
    @param UINT16  DID
    @param UINT8  *Slot
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
ReadPcieSlotNumByVidDid(
    IN  LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This,
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
    IN   UINT32  BusDevFun,      //Bus << 16 | Dev << 8 | Fun
#endif
    IN   UINT16  VID,
    IN   UINT16  DID,
    IN OUT   UINT8  *Slot
){
    EFI_STATUS          Status = EFI_SUCCESS;
    DLINK               *Dlink;
    LSPO_IAD_HEADER     *LspoIadHeader = NULL;
    LSPO_PCIE_SLOT      *LEMPcieSlot = NULL;
    DLINK               *PcieSlotPciInfoDlink;
    LSPO_PCIE_SLOT_PCI_INFO   *PcieSlotPciInfo = NULL;
    
    
    FOR_EACH_LIST_ELEMENT(This->LspoList.pHead, Dlink, LspoIadHeader, LSPO_IAD_HEADER)
    {
        if(LspoIadHeader->LiadType == LEM_PCIESlot)
        {
            LEMPcieSlot = (LSPO_PCIE_SLOT *)LspoIadHeader;
            
            FOR_EACH_LIST_ELEMENT(LEMPcieSlot->PcieSlotPciInfoList.pHead, PcieSlotPciInfoDlink, PcieSlotPciInfo, LSPO_PCIE_SLOT_PCI_INFO)
            {
                if(
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
                        (PcieSlotPciInfo->BusDevFun == BusDevFun) &&
#endif
                        (PcieSlotPciInfo->VID == VID) && (PcieSlotPciInfo->DID == DID))
                {
                    *Slot = LEMPcieSlot->Slot;
                    return EFI_SUCCESS;
                }
            }
        }
    }
    
    return EFI_NOT_FOUND;
}

/**
    Read Max Pcie Nvme Num
    
    @param LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This
    @param UINT8  Slot
    @param UINT8 *MaxPcieNvmeNum
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
ReadMaxPcieNvmeNum(
    IN  LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This,
    IN  UINT8  Slot,
    IN OUT UINT8 *MaxPcieNvmeNum
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    DLINK                   *Dlink;
    LSPO_IAD_HEADER         *LspoIadHeader = NULL;
    LSPO_PCIE_SLOT          *LEMPcieSlot = NULL;
    BOOLEAN                 PcieSlotFound = FALSE;
    LSPO_PCIE_SLOT_NVME     *PcieSlotNvme = NULL;
    BOOLEAN                 Present = FALSE;
    
    
    *MaxPcieNvmeNum = 0;	//init
    FOR_EACH_LIST_ELEMENT(This->LspoList.pHead, Dlink, LspoIadHeader, LSPO_IAD_HEADER)
    {
        if(LspoIadHeader->LiadType == LEM_PCIESlot)
        {
            LEMPcieSlot = (LSPO_PCIE_SLOT *)LspoIadHeader;
            
            if(Slot == LEMPcieSlot->Slot)
            {
                PcieSlotFound = TRUE;
                break;
            }
        }
    }
    if(!PcieSlotFound) return EFI_NOT_FOUND;
    
    FOR_EACH_LIST_ELEMENT(LEMPcieSlot->DeviceList.pHead, Dlink, LspoIadHeader, LSPO_IAD_HEADER)
    {
        if(LspoIadHeader->LiadType == LEM_PcieNvme)
        {
            Present = TRUE;
            PcieSlotNvme = (LSPO_PCIE_SLOT_NVME *)LspoIadHeader;
            *MaxPcieNvmeNum = (PcieSlotNvme->PsnIndex >= *MaxPcieNvmeNum) ? PcieSlotNvme->PsnIndex : *MaxPcieNvmeNum;
        }
    }
    if(Present == FALSE) return EFI_NOT_FOUND;
    
    //PsnIndex start from 0
    *MaxPcieNvmeNum = *MaxPcieNvmeNum + 1;
    
    return EFI_SUCCESS;
}

/**
    Read Max Pcie Device Num
    
    @param LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This
    @param UINT8  Slot
    @param UINT8 *MaxPcieDeviceNum
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
ReadMaxPcieDeviceNum(
    IN  LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This,
    IN  UINT8  Slot,
    IN OUT UINT8 *MaxPcieDeviceNum
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    DLINK                   *Dlink;
    LSPO_IAD_HEADER         *LspoIadHeader = NULL;
    LSPO_PCIE_DEVICE_HEADER *PcieDevHeader = NULL;
    LSPO_PCIE_SLOT          *LEMPcieSlot = NULL;
    BOOLEAN                 PcieSlotFound = FALSE;
    LSPO_PCIE_SLOT_NVME     *PcieSlotNvme = NULL;
    BOOLEAN                 Present = FALSE;
    
    
    *MaxPcieDeviceNum = 0;    //init
    FOR_EACH_LIST_ELEMENT(This->LspoList.pHead, Dlink, LspoIadHeader, LSPO_IAD_HEADER)
    {
        if(LspoIadHeader->LiadType == LEM_PCIESlot)
        {
            LEMPcieSlot = (LSPO_PCIE_SLOT *)LspoIadHeader;
            
            if(Slot == LEMPcieSlot->Slot)
            {
                PcieSlotFound = TRUE;
                break;
            }
        }
    }
    if(!PcieSlotFound) return EFI_NOT_FOUND;
    
    FOR_EACH_LIST_ELEMENT(LEMPcieSlot->DeviceList.pHead, Dlink, PcieDevHeader, LSPO_PCIE_DEVICE_HEADER)
    {
        Present = TRUE;
        *MaxPcieDeviceNum = (PcieDevHeader->PsdIndex >= *MaxPcieDeviceNum) ? PcieDevHeader->PsdIndex : *MaxPcieDeviceNum;
    }
    if(Present == FALSE) return EFI_NOT_FOUND;  //if not device present, MaxPcieSlotDevicesNum = 0
    
    //PsnIndex start from 0
    *MaxPcieDeviceNum = *MaxPcieDeviceNum + 1;
    
    return EFI_SUCCESS;
}

/**
    Read Pcie Nvme
    
    @param LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This
    @param UINT8  Slot
    @param UINT8  PsnIndex
    @param LSPO_PCIE_SLOT_NVME **PcieNvme
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
ReadPcieNvme(
    IN  LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This,
    IN  UINT8  Slot,
    IN  UINT8  PsnIndex,
    IN OUT LSPO_PCIE_SLOT_NVME **PcieNvme
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    DLINK                   *Dlink;
    LSPO_IAD_HEADER         *LspoIadHeader = NULL;
    LSPO_PCIE_SLOT          *LEMPcieSlot = NULL;
    BOOLEAN                 Present = FALSE;
    LSPO_PCIE_SLOT_NVME     *mPcieSlotNvme = NULL;
    
    
    FOR_EACH_LIST_ELEMENT(This->LspoList.pHead, Dlink, LspoIadHeader, LSPO_IAD_HEADER)
    {
        if(LspoIadHeader->LiadType == LEM_PCIESlot)
        {
            LEMPcieSlot = (LSPO_PCIE_SLOT *)LspoIadHeader;
            
            if(Slot == LEMPcieSlot->Slot)
            {
                Present = TRUE;
                break;
            }
        }
    }
    if(!Present) return EFI_NOT_FOUND;
    
    FOR_EACH_LIST_ELEMENT(LEMPcieSlot->DeviceList.pHead, Dlink, LspoIadHeader, LSPO_IAD_HEADER)
    {
        if(LspoIadHeader->LiadType == LEM_PcieNvme)
        {
            mPcieSlotNvme = (LSPO_PCIE_SLOT_NVME *)LspoIadHeader;
            if(PsnIndex == mPcieSlotNvme->PsnIndex)
            {
                *PcieNvme = mPcieSlotNvme;
                return EFI_SUCCESS;
            }
        }
    }
    
    return EFI_NOT_FOUND;
}

/**
    Read Pcie Device
    
    @param LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This
    @param UINT8  Slot
    @param UINT8  PsdIndex
    @param void **PcieDevice
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
ReadPcieDevice(
    IN  LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This,
    IN  UINT8  Slot,
    IN  UINT8  PsdIndex,
    IN OUT void **PcieDevice
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    DLINK                   *Dlink;
    LSPO_IAD_HEADER         *LspoIadHeader = NULL;
    LSPO_PCIE_SLOT          *LEMPcieSlot = NULL;
    LSPO_PCIE_DEVICE_HEADER *PcieDeviceHeader = NULL;
    BOOLEAN                 Present = FALSE;
    
    
    FOR_EACH_LIST_ELEMENT(This->LspoList.pHead, Dlink, LspoIadHeader, LSPO_IAD_HEADER)
    {
        if(LspoIadHeader->LiadType == LEM_PCIESlot)
        {
            LEMPcieSlot = (LSPO_PCIE_SLOT *)LspoIadHeader;
            
            if(Slot == LEMPcieSlot->Slot)
            {
                Present = TRUE;
                break;
            }
        }
    }
    if(!Present) return EFI_NOT_FOUND;
    
    FOR_EACH_LIST_ELEMENT(LEMPcieSlot->DeviceList.pHead, Dlink, PcieDeviceHeader, LSPO_PCIE_DEVICE_HEADER)
    {
        if(PcieDeviceHeader->PsdIndex == PsdIndex)
        {
            *PcieDevice = PcieDeviceHeader;
            return EFI_SUCCESS;
        }
    }
    
    return EFI_NOT_FOUND;
}

/**
    Read Pcie Nvme StringRef
    
    @param LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This
    @param UINT8  Slot
    @param UINT8  PsnIndex
    @param STRING_REF   *StringRef
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
ReadPcieNvmeStringRef(
    IN  LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This,
    IN  UINT8  Slot,
    IN  UINT8  PsnIndex,
    IN OUT  STRING_REF   *StringRef
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    LSPO_PCIE_SLOT_NVME     *mPcieSlotNvme = NULL;
    
    
    Status = ReadPcieNvme(This, Slot, PsnIndex, &mPcieSlotNvme);
    if(!EFI_ERROR(Status))
    {
        *StringRef = mPcieSlotNvme->StrName;
    }
    
    return Status;
}

/**
    Read Max Nvme Num
    
    @param LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This
    @param UINT8  *MaxNvmeNum
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
ReadMaxNvmeNum(
    IN  LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This,
    IN OUT  UINT8  *MaxNvmeNum
)
{
    EFI_STATUS          Status = EFI_SUCCESS;
    UINT8               MaxPcieSlotNum = 0;
    UINT8               MaxPcieNvmeNum = 0;
    UINT8               i = 0;
    BOOLEAN             Present = FALSE;
    
    
    *MaxNvmeNum = 0;
    
    Status = This->ReadMaxPcieSlotPrintedNum(This, &MaxPcieSlotNum);
    if(!EFI_ERROR(Status))
    {
        for(i = 0; i <= MaxPcieSlotNum; i++)
        {
            Status = ReadMaxPcieNvmeNum(This, i, &MaxPcieNvmeNum);
            if(MaxPcieNvmeNum != 0)
            {
                Present = TRUE;
                *MaxNvmeNum += MaxPcieNvmeNum;
            }
        }
    }
    if(Present == FALSE) return EFI_NOT_FOUND;
    
    return EFI_SUCCESS;
}

/**
    Read Nvme
    
    @param LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This
    @param UINT8  NvmeIndex
    @param LSPO_PCIE_SLOT_NVME **PcieNvme
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
ReadNvme(
    IN  LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This,
    IN  UINT8  NvmeIndex,
    IN OUT LSPO_PCIE_SLOT_NVME **PcieNvme
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    DLINK                   *PcieDlink, *NvmeDlink;
    LSPO_IAD_HEADER         *LspoIadHeader = NULL;
    LSPO_PCIE_SLOT          *LEMPcieSlot = NULL;
    LSPO_PCIE_SLOT_NVME     *mPcieSlotNvme = NULL;
    
    
    if(This->BdsAllDriversConnected == FALSE) return EFI_NOT_READY;
    
    FOR_EACH_LIST_ELEMENT(This->LspoList.pHead, PcieDlink, LspoIadHeader, LSPO_IAD_HEADER)
    {
        if(LspoIadHeader->LiadType == LEM_PCIESlot)
        {
            LEMPcieSlot = (LSPO_PCIE_SLOT *)LspoIadHeader;
            FOR_EACH_LIST_ELEMENT(LEMPcieSlot->DeviceList.pHead, NvmeDlink, LspoIadHeader, LSPO_IAD_HEADER)
            {
                if(LspoIadHeader->LiadType == LEM_PcieNvme)
                {
                    mPcieSlotNvme = (LSPO_PCIE_SLOT_NVME *)LspoIadHeader;
                    if(mPcieSlotNvme->NvmeIndex == NvmeIndex)
                    {
                        *PcieNvme = mPcieSlotNvme;
                        return EFI_SUCCESS;
                    }
                }
            }
        }
    }
    
    return EFI_NOT_FOUND;
}

/**
    Add Pcie Nvme Device
    
    @param LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This
    @param UINT8  Bus
    @param EFI_HANDLE  NvmePassthruHandle
    @param UINT32  NamespaceId
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
AddPcieNvmeDevice(
    IN  LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This,
    IN  UINT8  Bus,
    IN  EFI_HANDLE  NvmePassthruHandle,
    IN  UINT32  NamespaceId,
    IN  OUT LSPO_PCIE_SLOT_NVME **pPcieSlotNvme
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    DLINK                   *Dlink;
    BOOLEAN                 MatchedPcieSlot = FALSE;
    LSPO_IAD_HEADER         *LspoIadHeader = NULL;
    LSPO_PCIE_SLOT          *LEMPcieSlot = NULL;
    LSPO_PCIE_SLOT_NVME     *PcieSlotNvme = NULL;
    LSPO_PCIE_SLOT_NVME     *NewPcieSlotNvme = NULL;
    DLINK                   *PcieSlotPciInfoDlink;
    LSPO_PCIE_SLOT_PCI_INFO   *PcieSlotPciInfo = NULL;
    BOOLEAN                 NvmeDeviceAlreadyInDlink = FALSE;
    UINT8                   PsnIndex = 0;    //init
    UINT8                   PsdIndex = 0;    //init
    BOOLEAN                 TheFirstNvmeDev = TRUE;
    
    
    if(This->BdsAllDriversConnected == TRUE) return EFI_ABORTED;
    if(Bus == 0 || Bus == 0xFF) return EFI_INVALID_PARAMETER;
    
    FOR_EACH_LIST_ELEMENT(This->LspoList.pHead, Dlink, LspoIadHeader, LSPO_IAD_HEADER)
    {
        if(LspoIadHeader->LiadType == LEM_PCIESlot)
        {
            LEMPcieSlot = (LSPO_PCIE_SLOT *)LspoIadHeader;
            FOR_EACH_LIST_ELEMENT(LEMPcieSlot->PcieSlotPciInfoList.pHead, PcieSlotPciInfoDlink, PcieSlotPciInfo, LSPO_PCIE_SLOT_PCI_INFO)
            {
                if((Bus >= PcieSlotPciInfo->SecondaryBus) && (Bus <= PcieSlotPciInfo->SubordinateBus))
                {
                    MatchedPcieSlot = TRUE;
                    break;
                }
            }
            
            if(MatchedPcieSlot) break;
        }
    }
    if(MatchedPcieSlot == FALSE) return EFI_NOT_FOUND;
    
    FOR_EACH_LIST_ELEMENT(LEMPcieSlot->DeviceList.pHead, Dlink, LspoIadHeader, LSPO_IAD_HEADER)
    {
        if(LspoIadHeader->LiadType == LEM_PcieNvme)
        {
            PcieSlotNvme = (LSPO_PCIE_SLOT_NVME *)LspoIadHeader;
            if((PcieSlotNvme->NvmePassthruHandle == NvmePassthruHandle) && (PcieSlotNvme->NamespaceId == NamespaceId))
            {
                NvmeDeviceAlreadyInDlink = TRUE;
                break;
            }
            
            PsnIndex = (PcieSlotNvme->PsnIndex >= PsnIndex) ? PcieSlotNvme->PsnIndex : PsnIndex; //current maximum index value
            TheFirstNvmeDev = FALSE;
        }
    }
    if(NvmeDeviceAlreadyInDlink) return EFI_ALREADY_STARTED;
    
    if(TheFirstNvmeDev)
        PsnIndex = 0;
    else
        PsnIndex += 1;
    
    ReadMaxPcieDeviceNum(This, LEMPcieSlot->Slot, &PsdIndex);
    
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(LSPO_PCIE_SLOT_NVME), &NewPcieSlotNvme);
    if(!EFI_ERROR(Status))
    {
        pBS->SetMem(NewPcieSlotNvme, sizeof(LSPO_PCIE_SLOT_NVME), 0);
        NewPcieSlotNvme->LiadType = LEM_PcieNvme;
        NewPcieSlotNvme->PsnIndex = PsnIndex; //start from 0
        NewPcieSlotNvme->PsdIndex = PsdIndex; //start from 0
        NewPcieSlotNvme->NvmeIndex = PsnIndex; //start from 0
        NewPcieSlotNvme->StrName = LEMPcieSlot->StrName;
        NewPcieSlotNvme->NvmePassthruHandle = NvmePassthruHandle;
        NewPcieSlotNvme->NamespaceId = NamespaceId;
        NewPcieSlotNvme->LspoPcieSlot = LEMPcieSlot;
        
        LEM_DEBUG (( DEBUG_VERBOSE, "[LSPO] DListAdd DeviceList \n"));
        DListAdd(&(LEMPcieSlot->DeviceList), &(NewPcieSlotNvme->Link));
        
        *pPcieSlotNvme = NewPcieSlotNvme;
    }
    
    return Status;
}

/**
    Add Rst Nvme Device
    
    @param LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This
    @param EFI_HANDLE  NvmePassthruHandle
    @param UINT32  NamespaceId
    @param LSPO_RST_NVME **RstNvme
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
AddRstNvmeDevice(
    IN  LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This,
    IN  EFI_HANDLE  NvmePassthruHandle,
    IN  UINT32  NamespaceId,
    IN OUT LSPO_RST_NVME **RstNvme
)
{
    return EFI_NOT_READY;
}

/**
    Map Rst Nvme To Pcie
    
    @param LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This
    @param EFI_HANDLE  NvmePassthruHandle
    @param UINT32  NamespaceId
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
MapRstNvmeToPcie(
    IN  LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This,
    IN  EFI_HANDLE  NvmePassthruHandle,
    IN  UINT32  NamespaceId,
    IN OUT LSPO_PCIE_SLOT_NVME  **PcieSlotNvme
)
{
    return EFI_NOT_READY;
}

/**
    Read Rst Nvme Device By Handle
    
    @param LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This
    @param EFI_HANDLE  NvmePassthruHandle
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
    return EFI_NOT_READY;
}

/**
    Add Vmd Nvme Device
    
    @param LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This
    @param EFI_HANDLE  NvmePassthruHandle
    @param UINT32  NamespaceId
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
AddVmdNvmeDevice(
    IN  LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This,
    IN  EFI_HANDLE  NvmePassthruHandle,
    IN  UINT32  NamespaceId,
    IN OUT LSPO_VMD_NVME  **VmdNvme
)
{
    return EFI_NOT_READY;
}

/**
    Read Vmd Nvme Device By Handle
    
    @param LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This
    @param EFI_HANDLE  NvmePassthruHandle
    @param UINT32  NamespaceId
    @param LSPO_VMD_NVME **VmdNvme
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
ReadVmdNvmeDeviceByHandle(
    IN  LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This,
    IN  EFI_HANDLE  NvmePassthruHandle,
    IN  UINT32  NamespaceId,
    IN OUT LSPO_VMD_NVME **VmdNvme
)
{
    return EFI_NOT_READY;
}

/**
    Map Vmd Nvme To Pcie
    
    @param LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This
    @param EFI_HANDLE  NvmePassthruHandle
    @param UINT32  NamespaceId
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
MapVmdNvmeToPcie(
    IN  LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This,
    IN  EFI_HANDLE  NvmePassthruHandle,
    IN  UINT32  NamespaceId,
    IN OUT LSPO_PCIE_SLOT_NVME  **PcieSlotNvme
)
{
    return EFI_NOT_READY;
}

/**
    Read Pcie Nvme Device By Handle
    
    @param LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This
    @param EFI_HANDLE  NvmePassthruHandle
    @param UINT32  NamespaceId
    @param LSPO_PCIE_SLOT_NVME **PcieSlotNvme
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
ReadPcieNvmeDeviceByHandle(
    IN  LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This,
    IN  EFI_HANDLE  NvmePassthruHandle,
    IN  UINT32  NamespaceId,
    IN OUT LSPO_PCIE_SLOT_NVME **PcieSlotNvme
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    DLINK                   *PcieDlink, *NvmeDlink;
    LSPO_IAD_HEADER         *LspoIadHeader = NULL;
    LSPO_PCIE_SLOT          *LEMPcieSlot = NULL;
    LSPO_PCIE_SLOT_NVME     *mPcieSlotNvme = NULL;
    
    
    FOR_EACH_LIST_ELEMENT(This->LspoList.pHead, PcieDlink, LspoIadHeader, LSPO_IAD_HEADER)
    {
        if(LspoIadHeader->LiadType == LEM_PCIESlot)
        {
            LEMPcieSlot = (LSPO_PCIE_SLOT *)LspoIadHeader;
            FOR_EACH_LIST_ELEMENT(LEMPcieSlot->DeviceList.pHead, NvmeDlink, LspoIadHeader, LSPO_IAD_HEADER)
            {
                if(LspoIadHeader->LiadType == LEM_PcieNvme)
                {
                    mPcieSlotNvme = (LSPO_PCIE_SLOT_NVME *)LspoIadHeader;
                    if((mPcieSlotNvme->NvmePassthruHandle == NvmePassthruHandle) && (mPcieSlotNvme->NamespaceId == NamespaceId))
                    {
                        *PcieSlotNvme = mPcieSlotNvme;
                        return EFI_SUCCESS;
                    }
                }
            }
        }
    }
    
    return EFI_NOT_FOUND;
}

/**
    Read Pcie Nvme Device By Passthru
    
    @param LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This
    @param void  *Passthru
    @param UINT32  NamespaceId
    @param LSPO_PCIE_SLOT_NVME **PcieSlotNvme
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
ReadPcieNvmeDeviceByPassthru(
    IN  LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This,
    IN  void  *Passthru,
    IN  UINT32  NamespaceId,
    IN OUT LSPO_PCIE_SLOT_NVME **PcieSlotNvme
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    DLINK                   *PcieDlink, *NvmeDlink;
    LSPO_IAD_HEADER         *LspoIadHeader = NULL;
    LSPO_PCIE_SLOT          *LEMPcieSlot = NULL;
    LSPO_PCIE_SLOT_NVME     *mPcieSlotNvme = NULL;
    
    
    FOR_EACH_LIST_ELEMENT(This->LspoList.pHead, PcieDlink, LspoIadHeader, LSPO_IAD_HEADER)
    {
        if(LspoIadHeader->LiadType == LEM_PCIESlot)
        {
            LEMPcieSlot = (LSPO_PCIE_SLOT *)LspoIadHeader;
            FOR_EACH_LIST_ELEMENT(LEMPcieSlot->DeviceList.pHead, NvmeDlink, LspoIadHeader, LSPO_IAD_HEADER)
            {
                if(LspoIadHeader->LiadType == LEM_PcieNvme)
                {
                    mPcieSlotNvme = (LSPO_PCIE_SLOT_NVME *)LspoIadHeader;
                    if((mPcieSlotNvme->EfiNvmExpressPassThruProtocol == Passthru) && (mPcieSlotNvme->NamespaceId == NamespaceId))
                    {
                        *PcieSlotNvme = mPcieSlotNvme;
                        return EFI_SUCCESS;
                    }
                }
            }
        }
    }
    
    return EFI_NOT_FOUND;
}

/**
    Read Pcie Nvme Index By Handle
    
    @param LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This
    @param EFI_HANDLE  NvmePassthruHandle
    @param UINT32  NamespaceId
    @param UINT8  *Slot
    @param UINT8  *PsnIndex
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
ReadPcieNvmeIndexByHandle(
    IN  LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This,
    IN  EFI_HANDLE  NvmePassthruHandle,
    IN  UINT32  NamespaceId,
    IN OUT  UINT8  *Slot,
    IN OUT  UINT8  *PsnIndex
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    DLINK                   *PcieDlink, *NvmeDlink;
    LSPO_IAD_HEADER         *LspoIadHeader = NULL;
    LSPO_PCIE_SLOT          *LEMPcieSlot = NULL;
    LSPO_PCIE_SLOT_NVME     *mPcieSlotNvme = NULL;
    
    
    FOR_EACH_LIST_ELEMENT(This->LspoList.pHead, PcieDlink, LspoIadHeader, LSPO_IAD_HEADER)
    {
        if(LspoIadHeader->LiadType == LEM_PCIESlot)
        {
            LEMPcieSlot = (LSPO_PCIE_SLOT *)LspoIadHeader;
            FOR_EACH_LIST_ELEMENT(LEMPcieSlot->DeviceList.pHead, NvmeDlink, LspoIadHeader, LSPO_IAD_HEADER)
            {
                if(LspoIadHeader->LiadType == LEM_PcieNvme)
                {
                    mPcieSlotNvme = (LSPO_PCIE_SLOT_NVME *)LspoIadHeader;
                    if((mPcieSlotNvme->NvmePassthruHandle == NvmePassthruHandle) && (mPcieSlotNvme->NamespaceId == NamespaceId))
                    {
                        *Slot = mPcieSlotNvme->LspoPcieSlot->Slot;
                        *PsnIndex = mPcieSlotNvme->PsnIndex;
                        return EFI_SUCCESS;
                    }
                }
            }
        }
    }
    
    return EFI_NOT_FOUND;
}

/**
    Read Pcie Nvme NamespaceIds ByHandle
    
    @param LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This
    @param EFI_HANDLE  NvmePassthruHandle
    @param UINT8  *NvmeNum
    @param UINT32  **NamespaceIds
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
ReadPcieNvmeNamespaceIdsByHandle(
    IN  LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This,
    IN  EFI_HANDLE  NvmePassthruHandle,
    IN OUT UINT8  *NvmeNum,
    IN OUT UINT32  **NamespaceIds
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    DLINK                   *PcieDlink, *NvmeDlink;
    LSPO_IAD_HEADER         *LspoIadHeader = NULL;
    LSPO_PCIE_SLOT          *LEMPcieSlot = NULL;
    LSPO_PCIE_SLOT_NVME     *mPcieSlotNvme = NULL;
    UINT8                   Index = 0;
    BOOLEAN                 Present = FALSE;
    
    
    *NvmeNum = 0;
    //count NvmeNum
    FOR_EACH_LIST_ELEMENT(This->LspoList.pHead, PcieDlink, LspoIadHeader, LSPO_IAD_HEADER)
    {
        if(LspoIadHeader->LiadType == LEM_PCIESlot)
        {
            LEMPcieSlot = (LSPO_PCIE_SLOT *)LspoIadHeader;
            FOR_EACH_LIST_ELEMENT(LEMPcieSlot->DeviceList.pHead, NvmeDlink, LspoIadHeader, LSPO_IAD_HEADER)
            {
                if(LspoIadHeader->LiadType == LEM_PcieNvme)
                {
                    mPcieSlotNvme = (LSPO_PCIE_SLOT_NVME *)LspoIadHeader;
                    if(mPcieSlotNvme->NvmePassthruHandle == NvmePassthruHandle)
                    {
                        Present = TRUE;
                        *NvmeNum = *NvmeNum + 1;
                    }
                }
            }
        }
    }
    if(Present == FALSE) return EFI_NOT_FOUND;
    
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(UINT32) * (*NvmeNum), NamespaceIds);
    if(EFI_ERROR(Status)) return Status;
    
    //fill NamespaceIds buffer
    FOR_EACH_LIST_ELEMENT(This->LspoList.pHead, PcieDlink, LspoIadHeader, LSPO_IAD_HEADER)
    {
        if(LspoIadHeader->LiadType == LEM_PCIESlot)
        {
            LEMPcieSlot = (LSPO_PCIE_SLOT *)LspoIadHeader;
            FOR_EACH_LIST_ELEMENT(LEMPcieSlot->DeviceList.pHead, NvmeDlink, LspoIadHeader, LSPO_IAD_HEADER)
            {
                if(LspoIadHeader->LiadType == LEM_PcieNvme)
                {
                    mPcieSlotNvme = (LSPO_PCIE_SLOT_NVME *)LspoIadHeader;
                    if(mPcieSlotNvme->NvmePassthruHandle == NvmePassthruHandle)
                    {
                        (*NamespaceIds)[Index++] = mPcieSlotNvme->NamespaceId;
                    }
                }
            }
        }
    }
    
    return EFI_SUCCESS;
}

/**
    Add LEMPcieSlotDlink
    
    @param LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This
    @param LEM_PCIE_SLOT_PRINTED_TABLE *PcieSlotPrintedTable
    
    @retval EFI_STATUS
    
**/
VOID
AddLEMPcieSlotDlink(
    IN  LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This,
    IN LEM_PCIE_SLOT_PRINTED_TABLE *PcieSlotPrintedTable
)
{
    EFI_STATUS          Status = EFI_SUCCESS;
    LSPO_PCIE_SLOT      *LEMPcieSlot = NULL;
    LSPO_PCIE_SLOT      *NewLEMPcieSlot = NULL;
    LSPO_PCIE_SLOT_PCI_INFO   *NewPcieSlotPciInfoLink;
    
    
    Status = ReadPcieSlotDlinkBySlot(This, PcieSlotPrintedTable->Slot, &LEMPcieSlot);
    if(!EFI_ERROR(Status))
    {
        Status = pBS->AllocatePool(EfiBootServicesData, sizeof(LSPO_PCIE_SLOT_PCI_INFO), &NewPcieSlotPciInfoLink);
        if(!EFI_ERROR(Status))
        {
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
            NewPcieSlotPciInfoLink->BusDevFun = PcieSlotPrintedTable->BusDevFun;
#endif
            NewPcieSlotPciInfoLink->VID = PcieSlotPrintedTable->VID;
            NewPcieSlotPciInfoLink->DID = PcieSlotPrintedTable->DID;
            NewPcieSlotPciInfoLink->SecondaryBus = 0xFF;   //set to invalid 0xFF as default
            NewPcieSlotPciInfoLink->SubordinateBus = 0xFF; //set to invalid 0xFF as default
            DListAdd(&(LEMPcieSlot->PcieSlotPciInfoList), &(NewPcieSlotPciInfoLink->Link));
        }
        
        LEM_DEBUG (( DEBUG_VERBOSE, "[LSPO] DListAdd PcieSlotPciInfoList \n"));
    }
    else if(Status == EFI_NOT_FOUND)
    {
        Status = pBS->AllocatePool(EfiBootServicesData, sizeof(LSPO_PCIE_SLOT), &NewLEMPcieSlot);
        if(!EFI_ERROR(Status))
        {
            pBS->SetMem(NewLEMPcieSlot, sizeof(LSPO_PCIE_SLOT), 0);
            
            NewLEMPcieSlot->LiadType = LEM_PCIESlot;
            NewLEMPcieSlot->Slot = PcieSlotPrintedTable->Slot;
            
            NewLEMPcieSlot->StrName = PcieSlotPrintedTable->StrName;
            //default value
            if(PcieSlotPrintedTable->StrName == 0xffff)
            {
                NewLEMPcieSlot->StrName = gPcieSlotDefaultStrName[NewLEMPcieSlot->Slot];
            }
            
            DListInit(&(NewLEMPcieSlot->PcieSlotPciInfoList));
            DListInit(&(NewLEMPcieSlot->DeviceList));
            
            Status = pBS->AllocatePool(EfiBootServicesData, sizeof(LSPO_PCIE_SLOT_PCI_INFO), &NewPcieSlotPciInfoLink);
            if(!EFI_ERROR(Status))
            {
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
                NewPcieSlotPciInfoLink->BusDevFun = PcieSlotPrintedTable->BusDevFun;
#endif
                NewPcieSlotPciInfoLink->VID = PcieSlotPrintedTable->VID;
                NewPcieSlotPciInfoLink->DID = PcieSlotPrintedTable->DID;
                NewPcieSlotPciInfoLink->SecondaryBus = 0xFF;   //set to invalid 0xFF as default
                NewPcieSlotPciInfoLink->SubordinateBus = 0xFF; //set to invalid 0xFF as default
                DListAdd(&(NewLEMPcieSlot->PcieSlotPciInfoList), &(NewPcieSlotPciInfoLink->Link));
            }
            
            DListAdd(&(This->LspoList), &(NewLEMPcieSlot->Link));
            LEM_DEBUG (( DEBUG_VERBOSE, "[LSPO] DListAdd LspoList \n"));
        }
    }
    
    return;
}

/**
    ReOrder Nvme Index
    
    @param LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This
    
    @retval EFI_STATUS
    
**/
void
ReOrderNvmeIndex(
    IN  LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *This
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    UINT8                   *PcieSlotBuff = NULL;
    UINT8                   PcieSlotSize = 0;
    UINT8                   MaxPcieNvmeNum = 0;
    UINT8                   i = 0,j = 0;
    LSPO_PCIE_SLOT_NVME     *PcieNvme = NULL;
    UINT8                   NvmeIndex = 0;  //start from 0
    
    
    Status = ReadPcieSlotPrintedBuffer(This, &PcieSlotBuff, &PcieSlotSize);
    if(!EFI_ERROR(Status))
    {
        for(i=0; i<PcieSlotSize; i++)
        {
            Status = ReadMaxPcieNvmeNum(This, PcieSlotBuff[i], &MaxPcieNvmeNum);
            if(!EFI_ERROR(Status))
            {
                for(j=0; j<MaxPcieNvmeNum; j++)
                {
                    Status = ReadPcieNvme(This, PcieSlotBuff[i], j, &PcieNvme);
                    if(!EFI_ERROR(Status))
                    {
                        PcieNvme->NvmeIndex = NvmeIndex++;
                    }
                }
            }
        }
    }
    
    This->BdsAllDriversConnected = TRUE;
    
    return;
}

/**
    Lspo AllDriversConnected CallBack
    
    @param EFI_EVENT Event
    @param VOID *Context
    
    @retval EFI_STATUS
    
**/
VOID LspoAllDriversConnectedCallBack(
    IN EFI_EVENT Event,
    IN VOID *Context
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINT8                       MaxPcieSlotNum = 0;
    UINT8                       MaxPcieNvmeNum = 0;
    UINT8                       i = 0;
    UINT8                       PcieDeviceNum = 0;
    PCIE_DEVICE_TOTAL_NUM_VAR   PcieDeviceTotalNum;
    LSPO_PCIE_SLOT              *LEMPcieSlot = NULL;
    LEM_SATA_PORT_OVERRIDE2_PROTOCOL    *mLEMSataPortOverride2Protocol = NULL;
    
    
    if(Event) pBS->CloseEvent (Event);
    
    Status = pBS->LocateProtocol(&gEfiLEMSataPortOverride2ProtocolGuid, NULL, &mLEMSataPortOverride2Protocol);
    if(EFI_ERROR(Status)) return;
    
    ReOrderNvmeIndex(mLEMSataPortOverride2Protocol);
    
    Status = mLEMSataPortOverride2Protocol->ReadMaxPcieSlotPrintedNum(mLEMSataPortOverride2Protocol, &MaxPcieSlotNum);
    if(!EFI_ERROR(Status))
    {
        for(i = 0; i <= MaxPcieSlotNum; i++)
        {
            Status = ReadPcieSlotDlinkBySlot(mLEMSataPortOverride2Protocol, i, &LEMPcieSlot);
            if(Status == EFI_NOT_FOUND)  continue;
            
            Status = mLEMSataPortOverride2Protocol->ReadMaxPcieNvmeNum(mLEMSataPortOverride2Protocol, i, &MaxPcieNvmeNum);
            if(MaxPcieNvmeNum != 0)
            {
                PcieDeviceNum += MaxPcieNvmeNum;
            }
            else
            {
                PcieDeviceNum += 1;   //+ 1 Pcie slot
            }
        }
    }
    
    PcieDeviceTotalNum.Num = PcieDeviceNum;
    Status = pRS->SetVariable(sPcieDeviceTotalNumVarName,
            &gLenovoGlobalVariableGuid,
            EFI_VARIABLE_BOOTSERVICE_ACCESS,
            sizeof(PCIE_DEVICE_TOTAL_NUM_VAR),
            &PcieDeviceTotalNum
            );
    
    return;
}

/**
    LEMSataPortOverrideProtocol Entry
    
    @param EFI_HANDLE       ImageHandle
    @param EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
LEMSataPortOverrideProtocolEntry(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS                          Status = EFI_SUCCESS;
    UINT8                               i = 0;
    EFI_HANDLE                          Handle = NULL;
    LEM_SATA_PORT_OVERRIDE_PROTOCOL     *LemSataPortOverrideProtocol = NULL;
    LEM_SATA_PORT_OVERRIDE2_PROTOCOL    *LemSataPortOverride2Protocol = NULL;
    UINT8                               PrintedPortNum = 0, ActualPortNum = 0;
    EFI_EVENT                           Event;
    VOID                                *Registration;
    VOID                                *gEfiVariableWriteProtocol;
    EFI_HII_HANDLE                      HiiHandle;
    UINT8                               MaxPcieSlotNum = 0;
    
    
    InitAmiLib(ImageHandle,SystemTable);
    
    Status = LoadStrings(ImageHandle, &HiiHandle);
    MemSet(&PciePortPresent, sizeof(PCIE_PORT_PRESENT_VAR), 0x00);
    
    gSataPortMapping = GetSataPortOverrideTable();
    ReadSataPortNums(&gSataPortMappingTotalNum);
    
    if(gSataPortMappingTotalNum == 0)
    {
        RegisterProtocolCallback(&gEfiSataPortOverrideDummyProtocolGuid, InitializeSataPortMapping, NULL, &Event, &Registration);
        MemSet(&PortPresent, sizeof(PORT_PRESENT_VAR), 0x0);
        for(PrintedPortNum = 0; PrintedPortNum < MAX_THEORETICAL_NUMBER; PrintedPortNum++) {
            PortPresent.Present[PrintedPortNum] = 1; //Identify This Port is present.
        }
        
        gSataPortMappingTotalNum = MAX_THEORETICAL_NUMBER;
    }
    else
    {
        
        MemSet(&PortPresent, sizeof(PORT_PRESENT_VAR), 0x0);
        for(i = 0; i < gSataPortMappingTotalNum; i++)
        {
            Status = ReadSataPortNumByIndex(0 , i, &PrintedPortNum, &ActualPortNum);
            if(!EFI_ERROR(Status)) PortPresent.Present[PrintedPortNum] = 1; //Identify This Port is present.
        }
    }
    
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(LEM_SATA_PORT_OVERRIDE_PROTOCOL), &LemSataPortOverrideProtocol);
    if(!EFI_ERROR(Status))
    {
        pBS->SetMem(LemSataPortOverrideProtocol, sizeof(LEM_SATA_PORT_OVERRIDE_PROTOCOL), 0);
        
        LemSataPortOverrideProtocol->ReadSataPortNums           = ReadSataPortNums;
        LemSataPortOverrideProtocol->ReadPrintedPortNum         = ReadPrintedPortNum;
        LemSataPortOverrideProtocol->ReadActualPortNum          = ReadActualPortNum;
        LemSataPortOverrideProtocol->ReadMaxSataPortNum         = ReadMaxSataPortNum;
        LemSataPortOverrideProtocol->ReadSataPortNumByIndex     = ReadSataPortNumByIndex;
        LemSataPortOverrideProtocol->ReadSataContollerDIDVID    = ReadSataContollerDIDVID;
        
        Handle = NULL;
        //Install sata port override protocol
        Status = pBS->InstallProtocolInterface(&Handle,
                                               &gEfiLEMSataPortOverrideProtocolGuid, 
                                               EFI_NATIVE_INTERFACE,
                                               LemSataPortOverrideProtocol);
        LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] Install gEfiLEMSataPortOverrideProtocolGuid %r \n",Status));
    }
    
    Status = pBS->LocateProtocol(&gEfiVariableWriteArchProtocolGuid, NULL, (VOID **)&gEfiVariableWriteProtocol);
    if(!EFI_ERROR(Status))
    {
        UpdateSataPortPresentVarCallBack(NULL, NULL);
    }
    else
    {
        RegisterProtocolCallback(&gEfiVariableWriteArchProtocolGuid, UpdateSataPortPresentVarCallBack, NULL, &Event, &Registration);
    }
    
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(LEM_SATA_PORT_OVERRIDE2_PROTOCOL), &LemSataPortOverride2Protocol);
    if(!EFI_ERROR(Status))
    {
        pBS->SetMem(LemSataPortOverride2Protocol, sizeof(LEM_SATA_PORT_OVERRIDE2_PROTOCOL), 0);
        
        LemSataPortOverride2Protocol->ReadPcieSlotPrintedBuffer         = ReadPcieSlotPrintedBuffer;
        LemSataPortOverride2Protocol->ReadMaxPcieSlotPrintedNum         = ReadMaxPcieSlotPrintedNum;
        LemSataPortOverride2Protocol->ReadPcieSlotPciInfo               = ReadPcieSlotPciInfo;
        LemSataPortOverride2Protocol->ReadPcieSlotStringRef             = ReadPcieSlotStringRef;
        LemSataPortOverride2Protocol->ReadPcieSlotNumByDeviceBus        = ReadPcieSlotNumByDeviceBus;
        LemSataPortOverride2Protocol->ReadPcieSlotNumByVidDid           = ReadPcieSlotNumByVidDid;
        LemSataPortOverride2Protocol->AddPcieNvmeDevice                 = AddPcieNvmeDevice;
        
        LemSataPortOverride2Protocol->AddRstNvmeDevice                  = AddRstNvmeDevice;
        LemSataPortOverride2Protocol->ReadRstNvmeDeviceByHandle         = ReadRstNvmeDeviceByHandle;
        LemSataPortOverride2Protocol->MapRstNvmeToPcie                  = MapRstNvmeToPcie;
        
        LemSataPortOverride2Protocol->AddVmdNvmeDevice                  = AddVmdNvmeDevice;
        LemSataPortOverride2Protocol->ReadVmdNvmeDeviceByHandle         = ReadVmdNvmeDeviceByHandle;
        LemSataPortOverride2Protocol->MapVmdNvmeToPcie                  = MapVmdNvmeToPcie;
        
        LemSataPortOverride2Protocol->ReadPcieNvmeDeviceByHandle        = ReadPcieNvmeDeviceByHandle;
        LemSataPortOverride2Protocol->ReadPcieNvmeDeviceByPassthru      = ReadPcieNvmeDeviceByPassthru;
        LemSataPortOverride2Protocol->ReadPcieNvmeIndexByHandle         = ReadPcieNvmeIndexByHandle;
        LemSataPortOverride2Protocol->ReadPcieNvmeNamespaceIdsByHandle  = ReadPcieNvmeNamespaceIdsByHandle;
        LemSataPortOverride2Protocol->ReadMaxPcieNvmeNum                = ReadMaxPcieNvmeNum;
        LemSataPortOverride2Protocol->ReadMaxPcieDeviceNum              = ReadMaxPcieDeviceNum;
        LemSataPortOverride2Protocol->ReadPcieNvme                      = ReadPcieNvme;
        LemSataPortOverride2Protocol->ReadPcieDevice                    = ReadPcieDevice;
        LemSataPortOverride2Protocol->ReadPcieNvmeStringRef             = ReadPcieNvmeStringRef;
        LemSataPortOverride2Protocol->ReadMaxNvmeNum                    = ReadMaxNvmeNum;
        LemSataPortOverride2Protocol->ReadNvme                          = ReadNvme;
        LemSataPortOverride2Protocol->HiiHandle                         = HiiHandle;
        LemSataPortOverride2Protocol->BdsAllDriversConnected            = FALSE;
        
        DListInit(&(LemSataPortOverride2Protocol->LspoList));
        
        Handle = NULL;
        Status = pBS->InstallProtocolInterface(&Handle,
                                               &gEfiLEMSataPortOverride2ProtocolGuid,
                                               EFI_NATIVE_INTERFACE,
                                               LemSataPortOverride2Protocol);
        LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] Install gEfiLEMSataPortOverride2ProtocolGuid %r \n",Status));
        
        //Pcie protocol install
        gBoardPcieSlotPrintedTable = GetPcieSlotPrintedTable();
        
        if(gBoardPcieSlotPrintedTable != NULL)
        {
            PciePortPresent.AutoDetect = FALSE;
            for(i = 0; ; i++)
            {
                if(gBoardPcieSlotPrintedTable[i].Slot == 0xff) break;
                
                PciePortPresent.Port[gBoardPcieSlotPrintedTable[i].Slot].Present = 1;
                PciePortPresent.Port[gBoardPcieSlotPrintedTable[i].Slot].M2Slot = gBoardPcieSlotPrintedTable[i].M2Slot;
                AddLEMPcieSlotDlink(LemSataPortOverride2Protocol, &gBoardPcieSlotPrintedTable[i]);
            }
        }
        
        Status = LemSataPortOverride2Protocol->ReadMaxPcieSlotPrintedNum(LemSataPortOverride2Protocol, &MaxPcieSlotNum);
        if(EFI_ERROR(Status))
        {
            RegisterProtocolCallback(&gEfiSataPortOverrideDummyProtocolGuid, InitializePciSlotMapping, NULL, &Event, &Registration);
        }
        
        Status = pBS->LocateProtocol(&gEfiVariableWriteArchProtocolGuid, NULL, (VOID **)&gEfiVariableWriteProtocol);
        if(!EFI_ERROR(Status))
        {
            UpdatePciePortPresentVarCallBack(NULL, NULL);
        }
        else
        {
            RegisterProtocolCallback(&gEfiVariableWriteArchProtocolGuid, UpdatePciePortPresentVarCallBack, NULL, &Event, &Registration);
        }
        
        RegisterProtocolCallback(&gAmiBdsAllDriversConnectedProtocolGuid, LspoAllDriversConnectedCallBack, NULL, &Event, &Registration);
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
