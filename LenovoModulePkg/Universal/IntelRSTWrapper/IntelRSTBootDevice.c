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
#include <Protocol/LegacyBiosExt.h>
#include <GenericVar.h>
#include <Setup.h>
#include <Protocol/NvmExpressPassthru.h>
#include <Protocol/AmiNvmeController.h>
#include <Protocol/PciIo.h>
#include <Pci.h>
#include <CollectBootInfo.h>
#include "IntelRSTWrapper.h"


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern DLIST *RstBootDeviceList;
extern LEM_RST_NVME_MAP_TO_PCIE_SLOT_TABLE     *gBoardRstNvmeMapToPcieSlotTable;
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
    NewBootOptionFilterDlink

    @param 
    
    @retval LEM_BOOT_OPTION_IRST_DLINK *
    
**/
LEM_BOOT_OPTION_IRST_DLINK *
NewBootOptionFilterDlink()
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    LEM_BOOT_OPTION_IRST_DLINK      *LEMBootOptionIrstDlink = NULL;
    
    
    Status = pBS->AllocatePool(EfiBootServicesCode, sizeof(LEM_BOOT_OPTION_IRST_DLINK), &LEMBootOptionIrstDlink);
    if(EFI_ERROR(Status)) return NULL;
    if(LEMBootOptionIrstDlink == NULL) return NULL;
    
    pBS->SetMem(LEMBootOptionIrstDlink, sizeof(LEM_BOOT_OPTION_IRST_DLINK), 0);
    
    LEMBootOptionIrstDlink->HBAPortNumber = (UINT16)-1;
    LEMBootOptionIrstDlink->BootOptionNumber = (UINT16)-1;
    LEMBootOptionIrstDlink->Type = LEM_Unknown;
    LEMBootOptionIrstDlink->Index = (UINT16)-1;
    LEMBootOptionIrstDlink->DidVid = (UINT32)-1;
//    LEMBootOptionIrstDlink->ActualPortNum = (UINT8)-1;
    
    return LEMBootOptionIrstDlink;
}

/**
    GetControllerDidVid

    @param EFI_HANDLE ControllerHandle
    @param UINT32 *DidVid
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
GetControllerDidVid(
    IN EFI_HANDLE ControllerHandle,
    IN OUT UINT32 *DidVid
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    EFI_PCI_IO_PROTOCOL             *PciIo = NULL;
    
    
    Status = pBS->HandleProtocol(ControllerHandle, &gEfiPciIoProtocolGuid, &PciIo);
    if(EFI_ERROR(Status)) return Status;
    
    Status = PciIo->Pci.Read(PciIo,
                                 EfiPciIoWidthUint32,
                                 PCI_VID,
                                 1,
                                 DidVid);
    
    return Status;
}

/**
    RaidMode

    @param EFI_HANDLE ControllerHandle
    
    @retval BOOLEAN
    
**/
BOOLEAN
RaidMode(
    IN EFI_HANDLE ControllerHandle
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    EFI_PCI_IO_PROTOCOL             *PciIo = NULL;
    UINT8                           SubClassCode = 0xff;
    
    
    Status = pBS->HandleProtocol(ControllerHandle, &gEfiPciIoProtocolGuid, &PciIo);
    if(EFI_ERROR(Status)) return FALSE;
    
    Status = PciIo->Pci.Read(PciIo,
            EfiPciIoWidthUint8,
            PCI_SCC,
            1,
            &SubClassCode);
    if(!EFI_ERROR(Status)){
        if(SubClassCode == PCI_CL_MASS_STOR_SCL_RAID) return TRUE;
    }
    
    return FALSE;
}

/**
    DeviceHandleAlreadyInDList

    @param EFI_HANDLE ControllerHandle
    @param UINT32 DidVid
    @param LEM_BOOT_OPTION_ATTRIBUTE *Attribute
    
    @retval BOOLEAN
    
**/
BOOLEAN
DeviceHandleAlreadyInDList(
    IN EFI_HANDLE ControllerHandle,
    IN UINT32 DidVid,
    IN LEM_BOOT_OPTION_ATTRIBUTE *Attribute
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    DLINK                           *Dlink;
    LEM_BOOT_OPTION_IRST_DLINK      *LEMBootOptionIrstDlink;
    
    
    for(Dlink = RstBootDeviceList->pHead; Dlink != NULL; Dlink = Dlink->pNext)
    {
        LEMBootOptionIrstDlink = OUTTER(Dlink, Link, LEM_BOOT_OPTION_IRST_DLINK);
        
        if(LEMBootOptionIrstDlink->ControllerHandle != ControllerHandle) continue;
        if(LEMBootOptionIrstDlink->DidVid != DidVid) continue;
        
        if((LEMBootOptionIrstDlink->Attribute.LEM_AHCI && Attribute->LEM_AHCI) ||
                (LEMBootOptionIrstDlink->Attribute.LEM_NVME && Attribute->LEM_NVME))
            return TRUE;
    }
    
    return FALSE;
}

/**
    GetSataDevicePath

    @param EFI_HANDLE Handle
    @param SATA_DEVICE_PATH **SataDevicePath
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
GetSataDevicePath(
    IN EFI_HANDLE Handle,
    IN OUT SATA_DEVICE_PATH **SataDevicePath
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    EFI_DEVICE_PATH_PROTOCOL        *TmpDevicePath = NULL, *DevicePath = NULL;
    SATA_DEVICE_PATH                *mSataDevicePath = NULL;
    
    
    if(!EFI_ERROR(pBS->HandleProtocol(Handle, &gEfiDevicePathProtocolGuid, &DevicePath))){
        for( TmpDevicePath = DevicePath;
                !IsDevicePathEnd(TmpDevicePath);
                TmpDevicePath=NextDevicePathNode(TmpDevicePath) ){
            if((TmpDevicePath->Type == MESSAGING_DEVICE_PATH) && (TmpDevicePath->SubType == MSG_SATA_DP)){
                mSataDevicePath = (SATA_DEVICE_PATH *)TmpDevicePath;
                
                *SataDevicePath = (SATA_DEVICE_PATH *)TmpDevicePath;
                return EFI_SUCCESS;
            }
        }
    }
    
    return EFI_NOT_FOUND;
}

/**
    GetHBAPortNumberByNamespaceId

    @param UINT32 NamespaceId
    @param UINT32 DidVid
    
    @retval UINT16
    
**/
UINT16
GetHBAPortNumberByNamespaceId(
    IN UINT32 NamespaceId,
    IN UINT32 DidVid
)
{
    UINTN           i = 0;
    
    
    for(i=0;;i++){
        if(gBoardRstNvmeMapToPcieSlotTable[i].RAIDControllerVID == 0xFFFF) break;
        LEM_DEBUG (( DEBUG_INFO, "[IRST] NamespaceId = %x,RAIDControllerVID = %x,RAIDControllerDID = %x,HBAPortNumber = %x \n ",
                gBoardRstNvmeMapToPcieSlotTable[i].NamespaceId,
                gBoardRstNvmeMapToPcieSlotTable[i].RAIDControllerVID,
                gBoardRstNvmeMapToPcieSlotTable[i].RAIDControllerDID,
                gBoardRstNvmeMapToPcieSlotTable[i].HBAPortNumber));
        
        if((gBoardRstNvmeMapToPcieSlotTable[i].NamespaceId == NamespaceId) &&
           (gBoardRstNvmeMapToPcieSlotTable[i].RAIDControllerVID == (UINT16)DidVid) &&
           (gBoardRstNvmeMapToPcieSlotTable[i].RAIDControllerDID == (UINT16)(DidVid >> 16))
           )
            return gBoardRstNvmeMapToPcieSlotTable[i].HBAPortNumber;
    }
    
    return 0xFFFF;
}

/**
    AddIntelRstBootDevice

    @param 
    
    @retval 
    
**/
VOID
AddIntelRstBootDevice()
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_BLOCK_IO_PROTOCOL       *BlockIoProtocol = NULL;
    UINTN                       Count = 0, m = 0;
    EFI_HANDLE                  *Handle;
    
    
    Status = pBS->LocateHandleBuffer(ByProtocol, &gEfiBlockIoProtocolGuid, NULL, &Count, &Handle);
    if(EFI_ERROR(Status)) return;
    
    for(m=0; m < Count; m++){
        Status = pBS->HandleProtocol(Handle[m], &gEfiBlockIoProtocolGuid, &BlockIoProtocol);
        if(EFI_ERROR(Status)) continue;
        
        if(BlockIoProtocol->Media->LogicalPartition) continue;
        
        FilterEfiNVMePassThruProtocol(Handle[m]);
        FilterEfiAtaPassThruProtocol(Handle[m]);
    }
    
    Status = pBS->FreePool(Handle);
    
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
