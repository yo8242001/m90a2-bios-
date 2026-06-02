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
#include <Protocol/PciIo.h>
#include <GenericVar.h>
#include <Protocol/LEMSataPortOverrideProtocol.h>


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
    UpdateLEMPcieSlotPciInfo
    
    @param 
    
    @retval VOID
    
**/
VOID
UpdateLEMPcieSlotPciInfo()
{
    EFI_STATUS                          Status = EFI_SUCCESS;
    UINTN                               Seg = 0xff, Bus = 0xff, Dev = 0xff, Fun = 0xff;
    UINT8                               i=0, j=0, Secondary = 0, Subordinate = 0;
    UINTN                               HandleCount = 0, Index = 0;
    UINT32                              DidVid = 0;
    EFI_HANDLE                          *HandleBuffer;
    EFI_PCI_IO_PROTOCOL                 *PciIo = NULL;
    LEM_SATA_PORT_OVERRIDE2_PROTOCOL    *LemSataPortOverride2Protocol = NULL;
    DLIST                               *PcieSlotPciInfoList = NULL;
    DLINK                               *PcieSlotPciInfoDlink;
    LSPO_PCIE_SLOT_PCI_INFO             *PcieSlotPciInfo = NULL;
    UINT8                               *PcieSlotBuff = NULL;
    UINT8                               PcieSlotSize = 0;
    
    
    LEM_DEBUG(( DEBUG_INFO, "[LEM] UpdateLEMPcieSlotPciInfo start \n"));
    
    Status = pBS->LocateProtocol(&gEfiLEMSataPortOverride2ProtocolGuid, NULL, &LemSataPortOverride2Protocol);
    if(EFI_ERROR(Status)) return;
    
    Status = LemSataPortOverride2Protocol->ReadPcieSlotPrintedBuffer(LemSataPortOverride2Protocol, &PcieSlotBuff, &PcieSlotSize);
    if(EFI_ERROR(Status)) return;
    
    // Get all PCI IO protocols
    Status = pBS->LocateHandleBuffer(ByProtocol,
                                     &gEfiPciIoProtocolGuid,
                                     NULL,
                                     &HandleCount,
                                     &HandleBuffer);
    if(EFI_ERROR(Status)) return;
    
    for(i=0; i<PcieSlotSize; i++)
    {
        Status = LemSataPortOverride2Protocol->ReadPcieSlotPciInfo(LemSataPortOverride2Protocol, PcieSlotBuff[i], &PcieSlotPciInfoList);
        if(EFI_ERROR(Status)) continue;
        
        for(Index = 0; Index < HandleCount; Index++)
        {
            Status = pBS->HandleProtocol(HandleBuffer[Index],&gEfiPciIoProtocolGuid,(VOID **) &PciIo);
            if(EFI_ERROR (Status)) continue;
            
            Status = PciIo->GetLocation(PciIo, &Seg, &Bus, &Dev, &Fun);
            if(EFI_ERROR(Status)) continue;
            
            Status = PciIo->Pci.Read(PciIo,
                                     EfiPciIoWidthUint32,
                                     PCI_VID,
                                     1,
                                     &DidVid);
            if(EFI_ERROR(Status)) continue;
            
            Status = PciIo->Pci.Read(PciIo,
                                     EfiPciIoWidthUint8,
                                     PCI_SBUS,
                                     1,
                                     &Secondary);
            if(EFI_ERROR(Status)) continue;
            
            Status = PciIo->Pci.Read(PciIo,
                                     EfiPciIoWidthUint8,
                                     PCI_SUBUS,
                                     1,
                                     &Subordinate);
            if(EFI_ERROR(Status)) continue;
            
            for(PcieSlotPciInfoDlink = PcieSlotPciInfoList->pHead; PcieSlotPciInfoDlink != NULL; PcieSlotPciInfoDlink = PcieSlotPciInfoDlink->pNext)
            {
                PcieSlotPciInfo = OUTTER(PcieSlotPciInfoDlink, Link, LSPO_PCIE_SLOT_PCI_INFO);
                if(
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
                        ( PcieSlotPciInfo->BusDevFun == (UINT32)( (Bus << 16) + (Dev << 8) + Fun) ) &&//Bus << 16 | Dev << 8 | Fun) &&
#endif
                        (PcieSlotPciInfo->DID == (UINT16)(DidVid>>16)) && (PcieSlotPciInfo->VID == (UINT16)DidVid)){
                    
                    //no second bus
                    if((Secondary == 0) || (Secondary == 0xFF)) continue;
                    
                    //if default, init
                    if(PcieSlotPciInfo->SecondaryBus == 0xFF)
                    {
                        PcieSlotPciInfo->SecondaryBus = Secondary;
                    }
                    else
                    {
                        //update the smaller
                        if(Secondary < PcieSlotPciInfo->SecondaryBus) PcieSlotPciInfo->SecondaryBus = Secondary;
                    }
                    
                    //if default, init
                    if(PcieSlotPciInfo->SubordinateBus == 0xFF)
                    {
                        PcieSlotPciInfo->SubordinateBus = Subordinate;
                    }
                    else
                    {
                        //update the bigger
                        if(Subordinate > PcieSlotPciInfo->SubordinateBus) PcieSlotPciInfo->SubordinateBus = Subordinate;
                    }
                    
                    LEM_DEBUG(( DEBUG_INFO, "[LSPO] update PcieSlotPciInfoList SecondaryBus = %x,SubordinateBus = %x \n",Secondary,Subordinate));
                }
            }
            
        }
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
