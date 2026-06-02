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
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\IntelRSTWrapper\BootOptionDispatch.c  $
//
// 1. 2017/07/24 11:11:11 $
//   Initial Version.
//      
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: BootOptionDispatch.c
//
// Description: 
//
//<AMI_FHDR_END>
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
#include <Setup.h>
#include <Protocol/PciIo.h>
#include <IndustryStandard/AmiAtaAtapi.h>
#include <Protocol/AtaPassThru.h>
#include <Protocol/AmiBdsAllDriversConnected.h>
#include <BootOptions.h>
#include <CollectBootInfo.h>
#include "IntelRSTWrapper.h"


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern DLIST *RstBootDeviceList;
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
    ValidBootOptionNumberField

    @param UINT16 BootOptionNumber
    
    @retval BOOLEAN
    
**/
BOOLEAN
ValidBootOptionNumberField(
    IN UINT16 BootOptionNumber
)
{
    if(BootOptionNumber == 0xFFFF) return FALSE;
    
    return TRUE;
}

/**
    ValidHBAPortNumberField

    @param UINT16 HBAPortNumber
    
    @retval BOOLEAN
    
**/
BOOLEAN
ValidHBAPortNumberField(
    IN UINT16 HBAPortNumber
)
{
    if(HBAPortNumber == 0xFFFF) return FALSE;
    
    return TRUE;
}

/**
    UpdateBootOptionAttr

    @param LEM_BOOT_OPTION_ATTRIBUTE *BootOptionAttr
    @param LEM_BOOT_OPTION_IRST_DLINK *BootOptionDlink
    
    @retval 
    
**/
void
UpdateBootOptionAttr(
    IN OUT LEM_BOOT_OPTION_ATTRIBUTE *BootOptionAttr,
    IN LEM_BOOT_OPTION_IRST_DLINK *BootOptionDlink
)
{
    if(BootOptionDlink->Attribute.LEM_HARDDISK) BootOptionAttr->LEM_HARDDISK = 1;
    if(BootOptionDlink->Attribute.LEM_SATA) BootOptionAttr->LEM_SATA = 1;
    if(BootOptionDlink->Attribute.LEM_RAID) BootOptionAttr->LEM_RAID = 1;
    if(BootOptionDlink->Attribute.LEM_AHCI) BootOptionAttr->LEM_AHCI = 1;
    if(BootOptionDlink->Attribute.LEM_NVME) BootOptionAttr->LEM_NVME = 1;
    if(BootOptionDlink->Attribute.LEM_OPTANE) BootOptionAttr->LEM_OPTANE = 1;
    
    return;
}

/**
    _DiscoverPartition

    @param EFI_DEVICE_PATH_PROTOCOL *DevicePath
    
    @retval EFI_DEVICE_PATH_PROTOCOL*
    
**/
EFI_DEVICE_PATH_PROTOCOL* _DiscoverPartition(EFI_DEVICE_PATH_PROTOCOL *DevicePath)
{
    EFI_STATUS  Status;
    EFI_HANDLE  *Handle;
    UINTN       Count, i;

    EFI_DEVICE_PATH_PROTOCOL *FullDevicePath=NULL;
    HARDDRIVE_DEVICE_PATH* BootParitionDevicePath  = (HARDDRIVE_DEVICE_PATH*)DevicePath;

    //get list of available Block I/O devices
    Status = pBS->LocateHandleBuffer(ByProtocol,&gEfiBlockIoProtocolGuid,NULL,&Count,&Handle);
    if (EFI_ERROR(Status)) return NULL;

    for( i=0; i<Count; i++ )
    {
        EFI_BLOCK_IO_PROTOCOL       *BlockIo;
        EFI_DEVICE_PATH_PROTOCOL    *PartitionDevicePath, *TmpDevicePath;
        HARDDRIVE_DEVICE_PATH*      PartitionNode;

        Status = pBS->HandleProtocol(Handle[i],&gEfiBlockIoProtocolGuid,&BlockIo);
        if (EFI_ERROR(Status))
            continue;

        // if this is not partition, continue
        if (!BlockIo->Media->LogicalPartition)
            continue;

        Status = pBS->HandleProtocol(Handle[i],&gEfiDevicePathProtocolGuid,&PartitionDevicePath);
        if (EFI_ERROR(Status))
            continue;

        // Get last node of the device path. It should be partition node
        PartitionNode = (HARDDRIVE_DEVICE_PATH*)PartitionDevicePath;

        for( TmpDevicePath = PartitionDevicePath;
             !IsDevicePathEndType(TmpDevicePath);
             TmpDevicePath=NextDevicePathNode(TmpDevicePath) )
        {
            PartitionNode = (HARDDRIVE_DEVICE_PATH*)TmpDevicePath;
        }

        //Check if our partition matches Boot partition
        if (PartitionNode->Header.Type!=MEDIA_DEVICE_PATH || PartitionNode->Header.SubType!=MEDIA_HARDDRIVE_DP)
            continue;

        if ( PartitionNode->PartitionNumber==BootParitionDevicePath->PartitionNumber &&
             PartitionNode->SignatureType==BootParitionDevicePath->SignatureType &&
             !MemCmp(PartitionNode->Signature,BootParitionDevicePath->Signature,16) )
        {
            //Match found
            FullDevicePath = DPAdd(PartitionDevicePath,NextDevicePathNode(DevicePath));
            break;
        }
    }

    pBS->FreePool(Handle);
    return FullDevicePath;
}

/**
    BootOptionDispatch

    @param LEM_BOOT_OPTION_DISPATCH_PROTOCOL *This
    @param VOID *BootOption
    @param UINT16 *Type
    @param UINT16 *Index
    @param LEM_BOOT_OPTION_ATTRIBUTE *BootOptionAttr
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
BootOptionDispatch(
  IN LEM_BOOT_OPTION_DISPATCH_PROTOCOL *This,
  IN VOID *BootOption,//BOOT_OPTION
  IN OUT UINT16 *Type,
  IN OUT UINT16 *Index,
  IN OUT LEM_BOOT_OPTION_ATTRIBUTE *BootOptionAttr
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    DLINK                           *Dlink = NULL;
    LEM_BOOT_OPTION_IRST_DLINK      *LEMBootOptionIrstDlink = NULL;
    LEM_BOOT_OPTION_IRST_DLINK      *SataBootOptionIrstDlink = NULL;
    LEM_BOOT_OPTION_IRST_DLINK      *NVMeBootOptionIrstDlink = NULL;
    BOOT_OPTION                     *Option = NULL;
    EFI_DEVICE_PATH_PROTOCOL        *TmpDevicePath = NULL, *DevicePath = NULL;
    SATA_DEVICE_PATH                *SataDp = NULL;
    EFI_HANDLE                      DevHandle = NULL;
    UINT32                          DidVid = 0xFFFFFFFF;
    UINT16                          HBAPortNumber = (UINT16)-1, DlinkHBAPortNumber = (UINT16)-1;
    UINT16                          BootOptionNumber = (UINT16)-1;
    UINT16                          SataIndex = (UINT16)-1;
    UINT16                          PCIeSlotNum = (UINT16)-1;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[IRST][LBO] BootOptionDispatch \n"));
    
    if(!RstBootDeviceList->pHead) return EFI_NOT_FOUND;
    
    Option = (BOOT_OPTION *)BootOption;
    if(IsLegacyBootOption(Option)) return EFI_NOT_FOUND;
    
    DevicePath = Option->FilePathList;
    if (DevicePath->Type == MEDIA_DEVICE_PATH && DevicePath->SubType == MEDIA_HARDDRIVE_DP)
        DevicePath = _DiscoverPartition(DevicePath);
    
    Status = pBS->LocateDevicePath (&gEfiPciIoProtocolGuid, &DevicePath, &DevHandle);
    if(EFI_ERROR(Status)) return EFI_NOT_FOUND;
    
    BootOptionNumber = Option->BootOptionNumber;
    
    LEM_DEBUG (( DEBUG_INFO, "[IRST][LBO] BootOptionNumber %x Description = %S \n",BootOptionNumber,Option->Description));
    if(!RaidMode(DevHandle)) return EFI_NOT_FOUND;
    GetControllerDidVid(DevHandle, &DidVid);
    
    for( TmpDevicePath = DevicePath;
            !IsDevicePathEnd(TmpDevicePath);
            TmpDevicePath=NextDevicePathNode(TmpDevicePath) ){
        if(DevicePathNodeLength(TmpDevicePath) < sizeof(EFI_DEVICE_PATH_PROTOCOL)) break;
        
        if(TmpDevicePath->Type == MESSAGING_DEVICE_PATH && TmpDevicePath->SubType == MSG_SATA_DP){
            SataDp = (SATA_DEVICE_PATH *)TmpDevicePath;
            
            LEM_DEBUG (( DEBUG_INFO, "[IRST][LNOP][LBO] HBAPortNumber = %x, PortMultiplierPortNumber = %x \n",SataDp->HBAPortNumber,SataDp->PortMultiplierPortNumber));
            if( (SataDp->PortMultiplierPortNumber == 0x8000) || BootOptionAttr->LEM_RAID )
                HBAPortNumber = SataDp->HBAPortNumber;
            
            break;
        }
    }
    if(HBAPortNumber == (UINT16)-1/*invalid*/) return EFI_NOT_FOUND;    //DEFAULT
//    if(HBAPortNumber < 0x100) return EFI_NOT_FOUND; //NO REMAPPING
    
    LEM_DEBUG (( DEBUG_VERBOSE, "  BootOptionDispatch continue \n"));
    
    //fill BootOptionNumber
    for(Dlink = RstBootDeviceList->pHead; Dlink != NULL; Dlink = Dlink->pNext)
    {
        LEMBootOptionIrstDlink = OUTTER(Dlink, Link, LEM_BOOT_OPTION_IRST_DLINK);
        if(LEMBootOptionIrstDlink->DidVid != DidVid) continue;
        if(ValidBootOptionNumberField(LEMBootOptionIrstDlink->BootOptionNumber)) continue;
        
        if(HBAPortNumber & LEMBootOptionIrstDlink->HBAPortNumber)
            LEMBootOptionIrstDlink->BootOptionNumber = BootOptionNumber;
    }
    
    //SATA
    for(Dlink = RstBootDeviceList->pHead; Dlink != NULL; Dlink = Dlink->pNext)
    {
        LEMBootOptionIrstDlink = OUTTER(Dlink, Link, LEM_BOOT_OPTION_IRST_DLINK);
        if(LEMBootOptionIrstDlink->BootOptionNumber != BootOptionNumber) continue;
        if(!LEMBootOptionIrstDlink->Attribute.LEM_SATA) continue;
        
        DlinkHBAPortNumber = LEMBootOptionIrstDlink->HBAPortNumber;
        if(!ValidHBAPortNumberField(DlinkHBAPortNumber)) continue;
        
        if(SataIndex == (UINT16)-1) SataIndex = LEMBootOptionIrstDlink->Index;
        if(SataBootOptionIrstDlink == NULL) SataBootOptionIrstDlink = LEMBootOptionIrstDlink;
        
        if(LEMBootOptionIrstDlink->Index < SataIndex){
            SataIndex = LEMBootOptionIrstDlink->Index;
            SataBootOptionIrstDlink = LEMBootOptionIrstDlink;
        }
    }
    
    //NVMe
    for(Dlink = RstBootDeviceList->pHead; Dlink != NULL; Dlink = Dlink->pNext)
    {
        LEMBootOptionIrstDlink = OUTTER(Dlink, Link, LEM_BOOT_OPTION_IRST_DLINK);
        if(LEMBootOptionIrstDlink->BootOptionNumber != BootOptionNumber) continue;
        if(!LEMBootOptionIrstDlink->Attribute.LEM_NVME) continue;
        
        DlinkHBAPortNumber = LEMBootOptionIrstDlink->HBAPortNumber;
        if(!ValidHBAPortNumberField(DlinkHBAPortNumber)) continue;
        
        if(PCIeSlotNum == (UINT16)-1) PCIeSlotNum = LEMBootOptionIrstDlink->Index;
        if(NVMeBootOptionIrstDlink == NULL) NVMeBootOptionIrstDlink = LEMBootOptionIrstDlink;
        
        if(LEMBootOptionIrstDlink->Index < PCIeSlotNum){
            PCIeSlotNum = LEMBootOptionIrstDlink->Index;
            NVMeBootOptionIrstDlink = LEMBootOptionIrstDlink;
        }
    }
    
    if(SataBootOptionIrstDlink){
        *Type = SataBootOptionIrstDlink->Type;
        *Index = SataBootOptionIrstDlink->Index;
        
        UpdateBootOptionAttr(BootOptionAttr, SataBootOptionIrstDlink);
        LEM_DEBUG (( DEBUG_INFO, "[IRST][LBO] LEM_Sata,Index = %x \n",*Index));
        
        return EFI_SUCCESS;
    }
    
    if(NVMeBootOptionIrstDlink){
        *Type = NVMeBootOptionIrstDlink->Type;
        *Index = NVMeBootOptionIrstDlink->Index;
        
        UpdateBootOptionAttr(BootOptionAttr, NVMeBootOptionIrstDlink);
        LEM_DEBUG (( DEBUG_INFO, "[IRST][LBO] PCIeSlotNum, Type = %x,Index = %x \n",*Type,*Index));
        return EFI_SUCCESS;
    }
    
    return EFI_NOT_FOUND;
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
