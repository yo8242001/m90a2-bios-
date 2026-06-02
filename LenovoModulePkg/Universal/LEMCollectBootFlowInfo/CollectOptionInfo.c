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

/**
  Network: Network Boot Option (legacy/IPV4/HTTP4) in one device have the same BUS,DEV,FUN
  
**/

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <Token.h>
#include <Pci.h>
#include <AmiDxeLib.h>
#include <BootOptions.h>
#include <Library/DevicePathLib.h>
#include <CollectBootInfo.h>
#include <Protocol/CollectBootInfoProtocol.h>
#include <Protocol/LEMDiskRelatedProtocol.h>
#include <Protocol/blockio.h>
#include <Library/PciLib.h>
#include <LEMCommonDef.h>
#include <Protocol/LEMSataPortOverrideProtocol.h>
#if Win8UseDevice_SUPPORT
#include "LenovoModulePkg/Universal/Win8UseDevice/Win8UseDevice.h"
#endif
#include "LEMCollectBootFlowInfo.h"
#include <LEMCollectBootFlowInfoElink.h>


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern void RemoveUefiFromString(CHAR16 *String);
EFI_HANDLE GetPhysicalBlockIoHandle(EFI_HANDLE BlockIoHandle);
EFI_STATUS 
ClassifyByBootOptionDispatchProtocol(
    BOOT_OPTION *BootOption, LEM_BOOT_OPTION_ATTRIBUTE *Temp, UINT16 *Type, UINT16 *Index
);
VOID
GetVMDVolumeName(
    IN BOOT_OPTION *BootOption,
    IN OUT LEM_BOOT_DEVICE_INFO_STRUCT *TempNode
);

#pragma pack(push,1)

typedef struct _LEM_NETWORK_BOOT_OPTION{
    UINT32                      BusDevFun;  /*(UINT32)((Bus << 16) | (Dev << 8) | (Func))*/
    UINT16                      BootOptionNumber;
    UINT16                      Type;
    UINT16                      Index;
}LEM_NETWORK_BOOT_OPTION;

typedef struct _LEM_NETWORK_BOOT_OPTION_GROUP{
    UINT16                      TotalNum;
    LEM_NETWORK_BOOT_OPTION     NetworkBootOption[1];
}LEM_NETWORK_BOOT_OPTION_GROUP;

#pragma pack(pop)

LEM_NETWORK_BOOT_OPTION_GROUP    *NetworkBootOptionGroup = NULL;

extern COLLECT_BOOT_INFO_PROTOCOL       *gCollectBootInfoProtocol;
extern LEM_SATA_PORT_OVERRIDE_PROTOCOL  *LemHddPortOverrideProtocol;
extern LEM_SATA_PORT_OVERRIDE2_PROTOCOL *sLEMSataPortOverride2Protocol;
extern DLIST gLEMPcieSlotConfigList;
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

UINTN pSataPortPhysicalHandle[SETUP_MAX_HDD_NUMBER] = {0};

UINT8  OnBoardNetworkIndex = 0;
UINT8  OffBoardNetworkIndex = 0;
UINT8  UsbNetworkIndex = 0;
UINT8  UsbKeyIndex = 0;
UINT8  UsbFloppyIndex = 0;
UINT8  UsbHarddiskIndex = 0;
UINT8  UsbCdromIndex = 0;
UINT8  InterVolumeIndex = 0;
//UINT8  HaveFoundNumber = 0;

UINT8  OthersIndex = 0;
UINT8  VMDIndex = 0;

UINT16  PcieSlot0Index = 0;
UINT16  PcieSlot1Index = 0;
UINT16  PcieSlot2Index = 0;
UINT16  PcieSlot3Index = 0;
UINT16  PcieSlot4Index = 0;
UINT16  PcieSlot5Index = 0;
UINT16  PcieSlot6Index = 0;
UINT16  PcieSlot7Index = 0;
UINT16  PcieSlot8Index = 0;
UINT16  PcieSlot9Index = 0;
UINT16  PcieSlot10Index = 0;
UINT16  PcieSlot11Index = 0;
UINT16  PcieSlot12Index = 0;
UINT16  PcieSlot13Index = 0;
UINT16  PcieSlot14Index = 0;
UINT16  PcieSlot15Index = 0;

UINT16  PcieSlot16Index = 0;
UINT16  PcieSlot17Index = 0;
UINT16  PcieSlot18Index = 0;
UINT16  PcieSlot19Index = 0;
UINT16  PcieSlot20Index = 0;
UINT16  PcieSlot21Index = 0;
UINT16  PcieSlot22Index = 0;
UINT16  PcieSlot23Index = 0;
UINT16  PcieSlot24Index = 0;
UINT16  PcieSlot25Index = 0;
UINT16  PcieSlot26Index = 0;
UINT16  PcieSlot27Index = 0;
UINT16  PcieSlot28Index = 0;
UINT16  PcieSlot29Index = 0;
UINT16  PcieSlot30Index = 0;
UINT16  PcieSlot31Index = 0;

UINT32  TempLanPcieAddr =0;

UINT32 LEMOnBoardLanID[] =
{
    ON_BOARD_LAN_DIDVID_LIST
    0xffffffff
};
UINTN pLEMOnBoardLanCount = sizeof(LEMOnBoardLanID)/sizeof(UINT32);

UINT32 LEMOffBoardLanID[] =
{
    OFF_BOARD_LAN_DIDVID_LIST
    0xffffffff
};

UINT16 DevicePathNodeMaxNumber = 30;

#if defined LEM_VMDRaid_SUPPORT && LEM_VMDRaid_SUPPORT == 1
//EIP294416 ;support by Core team
EFI_STATUS
GetRaidHddInfo
(
    UINT16  BootOptionNumber,
    UINT8   *HddType
);
#endif
//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

VOID
LemDumpBootOptionList(
    DLIST *BootOptionList,
    CHAR8 *ListCaption
)
{
    DLINK *Link;
    BOOT_OPTION *Option;
    
    
    if (ListCaption!=NULL)
        LEM_DEBUG (( DEBUG_VERBOSE, "%a: \n\n",ListCaption));
    
    FOR_EACH_BOOT_OPTION(BootOptionList,Link,Option)
    {
        CHAR8 *Details1, *Details2, *Details3;
        
        
        if (Option->GroupHeader) Details1 = "(group header)";
        else if (!IsBootOptionWithDevice(Option)) Details1 = "(orphan)";
        else Details1 = "";
        
        if ((Option->Attributes & LOAD_OPTION_ACTIVE) != LOAD_OPTION_ACTIVE) Details2 = "(disabled)";
        else Details2 = "";
        
        if ((Option->Attributes & LOAD_OPTION_HIDDEN) == LOAD_OPTION_HIDDEN) Details3 = "(hidden)";
        else Details3 = "";
        
        LEM_DEBUG (( DEBUG_VERBOSE, "Attributes %08x, FilePathListLength %x, DeviceHandle %x \n",
                       Option->Attributes,Option->FilePathListLength,(UINTN)(Option->DeviceHandle)
                    ));
        
        LEM_DEBUG (( DEBUG_VERBOSE, "%04X(%08X/%08X).%S%a%a%a \n\n",
               Option->BootOptionNumber,Option->Priority,Option->Tag,Option->Description,
               Details1,Details2,Details3
            ));
    }
    
    return;
}
 
/**
    Procedure:   CollectInfoinitialize
    Description:  initialize
    
    @param  
    
    @retval  
**/
VOID
CollectInfoinitialize()
{
    EFI_STATUS                  Status;
    
    Status = gCollectBootInfoProtocol->GetMaxIndexNumByType(LEM_PCIESlot0, &PcieSlot0Index);
    Status = gCollectBootInfoProtocol->GetMaxIndexNumByType(LEM_PCIESlot1, &PcieSlot1Index);
    Status = gCollectBootInfoProtocol->GetMaxIndexNumByType(LEM_PCIESlot2, &PcieSlot2Index);
    Status = gCollectBootInfoProtocol->GetMaxIndexNumByType(LEM_PCIESlot3, &PcieSlot3Index);
    Status = gCollectBootInfoProtocol->GetMaxIndexNumByType(LEM_PCIESlot4, &PcieSlot4Index);
    Status = gCollectBootInfoProtocol->GetMaxIndexNumByType(LEM_PCIESlot5, &PcieSlot5Index);
    Status = gCollectBootInfoProtocol->GetMaxIndexNumByType(LEM_PCIESlot6, &PcieSlot6Index);
    Status = gCollectBootInfoProtocol->GetMaxIndexNumByType(LEM_PCIESlot7, &PcieSlot7Index);
    Status = gCollectBootInfoProtocol->GetMaxIndexNumByType(LEM_PCIESlot8, &PcieSlot8Index);
    Status = gCollectBootInfoProtocol->GetMaxIndexNumByType(LEM_PCIESlot9, &PcieSlot9Index);
    Status = gCollectBootInfoProtocol->GetMaxIndexNumByType(LEM_PCIESlot10, &PcieSlot10Index);
    Status = gCollectBootInfoProtocol->GetMaxIndexNumByType(LEM_PCIESlot11, &PcieSlot11Index);
    Status = gCollectBootInfoProtocol->GetMaxIndexNumByType(LEM_PCIESlot12, &PcieSlot12Index);
    Status = gCollectBootInfoProtocol->GetMaxIndexNumByType(LEM_PCIESlot13, &PcieSlot13Index);
    Status = gCollectBootInfoProtocol->GetMaxIndexNumByType(LEM_PCIESlot14, &PcieSlot14Index);
    Status = gCollectBootInfoProtocol->GetMaxIndexNumByType(LEM_PCIESlot15, &PcieSlot15Index);
    
    Status = gCollectBootInfoProtocol->GetMaxIndexNumByType(LEM_PCIESlot16, &PcieSlot16Index);
    Status = gCollectBootInfoProtocol->GetMaxIndexNumByType(LEM_PCIESlot17, &PcieSlot17Index);
    Status = gCollectBootInfoProtocol->GetMaxIndexNumByType(LEM_PCIESlot18, &PcieSlot18Index);
    Status = gCollectBootInfoProtocol->GetMaxIndexNumByType(LEM_PCIESlot19, &PcieSlot19Index);
    Status = gCollectBootInfoProtocol->GetMaxIndexNumByType(LEM_PCIESlot20, &PcieSlot20Index);
    Status = gCollectBootInfoProtocol->GetMaxIndexNumByType(LEM_PCIESlot21, &PcieSlot21Index);
    Status = gCollectBootInfoProtocol->GetMaxIndexNumByType(LEM_PCIESlot22, &PcieSlot22Index);
    Status = gCollectBootInfoProtocol->GetMaxIndexNumByType(LEM_PCIESlot23, &PcieSlot23Index);
    Status = gCollectBootInfoProtocol->GetMaxIndexNumByType(LEM_PCIESlot24, &PcieSlot24Index);
    Status = gCollectBootInfoProtocol->GetMaxIndexNumByType(LEM_PCIESlot25, &PcieSlot25Index);
    Status = gCollectBootInfoProtocol->GetMaxIndexNumByType(LEM_PCIESlot26, &PcieSlot26Index);
    Status = gCollectBootInfoProtocol->GetMaxIndexNumByType(LEM_PCIESlot27, &PcieSlot27Index);
    Status = gCollectBootInfoProtocol->GetMaxIndexNumByType(LEM_PCIESlot28, &PcieSlot28Index);
    Status = gCollectBootInfoProtocol->GetMaxIndexNumByType(LEM_PCIESlot29, &PcieSlot29Index);
    Status = gCollectBootInfoProtocol->GetMaxIndexNumByType(LEM_PCIESlot30, &PcieSlot30Index);
    Status = gCollectBootInfoProtocol->GetMaxIndexNumByType(LEM_PCIESlot31, &PcieSlot31Index);
    
    return;
}
 
/**
    Procedure:   PcieSlotNvmeBootInfoExist
    Description:  initialize
    
    @param [in]  EFI_HANDLE     BlockIoHandle,
    @param [out] UINT16        *Type,
    @param [out] UINT16        *PcieSlotIndex,
    @param [in] UINT32         Bus,
    @param [in] UINT32         Device,
    @param [in] UINT32         Function,
    
    @retval  
**/
BOOLEAN
PcieSlotNvmeBootInfoExist(
  IN EFI_HANDLE     BlockIoHandle,
  OUT UINT16        *Type,
  OUT UINT16        *PcieSlotIndex,
  IN UINT32         Bus,
  IN UINT32         Device,
  IN UINT32         Function
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINT16                      i = 0, j = 0, MaxPcieSlotIndex = 0;
    UINT16                      DeviceType;
    EFI_HANDLE                  NvmePassthruHandle = NULL;
    void                        *PcieDevice = NULL;
    LSPO_PCIE_SLOT_NVME         *PcieSlotNvme = NULL;
    LSPO_PCIE_DEVICE_HEADER     *PcieDeviceHeader = NULL;
    DLINK                       *Dlink;
    LEM_PCIE_SLOT_CONFIG        *pPcieSlotConfig;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LSPO] PcieSlotNvmeBootInfoExist entry \n"));
    //Get PhysicalHandle
    NvmePassthruHandle = GetNvmePassthruHandle(BlockIoHandle);
    if(NvmePassthruHandle == NULL) return FALSE;
    
    for(Dlink = gLEMPcieSlotConfigList.pHead; Dlink != NULL; Dlink = Dlink->pNext)
    {
        pPcieSlotConfig = OUTTER(Dlink, Link, LEM_PCIE_SLOT_CONFIG);
        
        if(pPcieSlotConfig->SlotNum == 0xff) continue;
        DeviceType = (UINT16)(pPcieSlotConfig->SlotNum) + LEM_PCIESlot0;
        
        Status = gCollectBootInfoProtocol->GetMaxIndexNumByType(DeviceType, &MaxPcieSlotIndex);
        LEM_DEBUG (( DEBUG_INFO, "  GetMaxIndexNumByType %r DeviceType %x, MaxPcieSlotIndex %x \n",Status,DeviceType,MaxPcieSlotIndex));
        if(EFI_ERROR(Status)) continue;
        
        for(j=0;j<MaxPcieSlotIndex;j++)
        {
            Status = sLEMSataPortOverride2Protocol->ReadPcieDevice(sLEMSataPortOverride2Protocol, pPcieSlotConfig->SlotNum, (UINT8)j, &PcieDevice);
            LEM_DEBUG (( DEBUG_INFO, "  ReadPcieDevice %r \n",Status));
            if(EFI_ERROR(Status)) continue;
            
            PcieDeviceHeader = (LSPO_PCIE_DEVICE_HEADER *)PcieDevice;
            //it is LEM_PcieNvme
            if(PcieDeviceHeader->LiadType != LEM_PcieNvme) continue;
            PcieSlotNvme = (LSPO_PCIE_SLOT_NVME *)PcieDevice;
            //COLLECT_BOOT_INFO_PROTOCOL.AddBootInfo called
            if(PcieSlotNvme->AddBootInfo == 0) continue;
            
            if((PcieSlotNvme->NvmePassthruHandle == NvmePassthruHandle) &&
               (PcieSlotNvme->BusDevFun == ((Bus << 16) | (Device << 8) | (Function)))
               ){
                *Type = DeviceType;
                *PcieSlotIndex = j;
                LEM_DEBUG (( DEBUG_INFO, "[LBO] match found DeviceType %x Index %x \n",DeviceType,j));
                
                return TRUE;
            }
        }
    }
    
    return FALSE;
}
 
/**
    Procedure:   _DiscoverPartition2
    Description: function to launch the boot operation
    
    @param  EFI_DEVICE_PATH_PROTOCOL *DevicePath
    
    @retval  device path
**/
EFI_DEVICE_PATH_PROTOCOL* _DiscoverPartition2(EFI_DEVICE_PATH_PROTOCOL *DevicePath)
{
    EFI_STATUS	Status;
    EFI_HANDLE	*Handle;
    UINTN		Count, i;

    EFI_DEVICE_PATH_PROTOCOL *FullDevicePath=NULL;
    HARDDRIVE_DEVICE_PATH* BootParitionDevicePath  = (HARDDRIVE_DEVICE_PATH*)DevicePath;

    //get list of available Block I/O devices
    Status = pBS->LocateHandleBuffer(ByProtocol,&gEfiBlockIoProtocolGuid,NULL,&Count,&Handle);
    if (EFI_ERROR(Status)) return NULL;

    for( i=0; i<Count; i++ )
    {
        EFI_BLOCK_IO_PROTOCOL		*BlockIo;
        EFI_DEVICE_PATH_PROTOCOL	*PartitionDevicePath, *TmpDevicePath;
        HARDDRIVE_DEVICE_PATH*		PartitionNode;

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
    Procedure:   CollectSataPhysicalHandle
    Description:  
    
    @param  
    
    @retval  
**/
EFI_STATUS 
CollectSataPhysicalHandle()
{
	EFI_STATUS                  Status;	
	UINT8                       i;
	EFI_HANDLE                  Handle;   
	LEM_DISK_RELATED_PROTOCOL   *pLemDiskRelatedPortocol = NULL;
	
    Status = pBS->LocateProtocol(&gEfiLEMDiskRelatedProtocolGuid,NULL, &pLemDiskRelatedPortocol);
    if(EFI_ERROR(Status))  return Status; 
        
    for(i=0;i<SETUP_MAX_HDD_NUMBER;i++)
    {
    	Status = pLemDiskRelatedPortocol->GetSataDevHandleByPort(i, &Handle); 
    	if(EFI_ERROR(Status))
    		pSataPortPhysicalHandle[i] = (UINTN)(-1);
    	else	
    		pSataPortPhysicalHandle[i] = (UINTN)Handle;    
    }
    return Status;
}

/**
    Procedure:   CollectPcieSlotRootPort
    Description:  
    
    @param  
    
    @retval  
**/
EFI_STATUS 
CollectPcieSlotRootPort()
{
	EFI_STATUS                  Status = EFI_SUCCESS;
	UINT8                       i = 0;
    UINT8                       *PcieSlotBuff = NULL;
    UINT8                       PcieSlotSize = 0;
    DLIST                       *PcieSlotPciInfoList = NULL;
    DLINK                       *PcieSlotPciInfoDlink;
    LSPO_PCIE_SLOT_PCI_INFO     *PcieSlotPciInfo = NULL;
    LEM_PCIE_SLOT_CONFIG        *pPcieSlotConfig;
    
    
    Status = sLEMSataPortOverride2Protocol->ReadPcieSlotPrintedBuffer(sLEMSataPortOverride2Protocol, &PcieSlotBuff, &PcieSlotSize);
    if(EFI_ERROR(Status)) return Status;
    
    for(i=0; i < PcieSlotSize; i++){
        Status = sLEMSataPortOverride2Protocol->ReadPcieSlotPciInfo(sLEMSataPortOverride2Protocol, PcieSlotBuff[i], &PcieSlotPciInfoList);
        if(EFI_ERROR(Status)) continue;
        
        for(PcieSlotPciInfoDlink = PcieSlotPciInfoList->pHead; PcieSlotPciInfoDlink != NULL; PcieSlotPciInfoDlink = PcieSlotPciInfoDlink->pNext){
            
            PcieSlotPciInfo = OUTTER(PcieSlotPciInfoDlink, Link, LSPO_PCIE_SLOT_PCI_INFO);
            
            Status = pBS->AllocatePool(EfiBootServicesData, sizeof(LEM_PCIE_SLOT_CONFIG), &pPcieSlotConfig);
            if(!EFI_ERROR(Status)){
                pPcieSlotConfig->SlotNum = PcieSlotBuff[i];
                pPcieSlotConfig->SecondaryBus = PcieSlotPciInfo->SecondaryBus;
                pPcieSlotConfig->SubordinateBus = PcieSlotPciInfo->SubordinateBus;
                
                DListAdd(&gLEMPcieSlotConfigList, &(pPcieSlotConfig->Link));
                
                LEM_DEBUG (( DEBUG_VERBOSE, "[LSPO] fill pPcieSlotConfig \n"));
            }
        }
    }
    
    return Status;
}
 
/**
    Procedure:   IfNeedSkipThisBootOption
    Description:  Check if have been add to list
    
    @param  UINT16 BootOptionNumber 
    
    @retval  BOOLEAN
                 TRUE: skip
                 FALSE: not skip, default
**/
BOOLEAN 
IfNeedSkipThisBootOption(UINT16 BootOptionNumber)
{
    EFI_STATUS                      Status;
    LEM_BOOT_DEVICE_INFO_STRUCT     *pNode = NULL;
    
    Status = gCollectBootInfoProtocol->GetBootInfoByBootOption(BootOptionNumber, &pNode);
    if(EFI_ERROR(Status))
    {
        LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] IfNeedSkipThisBootOption BootOptionNumber = %x, FLASE \n",BootOptionNumber));
        return FALSE;
    }
    else
    {
        LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] IfNeedSkipThisBootOption BootOptionNumber = %x, TRUE \n",BootOptionNumber));
        return TRUE;
    }
}
 
/**
    Procedure:   QueryNetworkPciAddress
    Description:  
    
    @param  UINT16 BootOptionNumber 
    
    @retval  
**/
UINT32
QueryNetworkPciAddress(
  UINT16 BootOptionNumber
)
{
    UINT16 i = 0;
    UINT32 Def = 0xffffffff;
    
    
    if(NetworkBootOptionGroup == NULL) {
        return FALSE;
    }else {
        for(i = 0; i < NetworkBootOptionGroup->TotalNum; i++) {
            
            if(BootOptionNumber == NetworkBootOptionGroup->NetworkBootOption[i].BootOptionNumber) {
                return NetworkBootOptionGroup->NetworkBootOption[i].BusDevFun;
            }
        }
    }
    
    return Def;
}
 
/**
    Procedure:   QueryNetworkBootOptionNumber
    Description:  
    
    @param      UINTN Bus,
    @param      UINTN Dev,
    @param      UINTN Func,
    @param      UINT16 *BootOptionNumber,
    @param      UINT16 *Type,
    @param      UINT16 *Index
    
    @retval  
**/
BOOLEAN
QueryNetworkBootOptionNumber(
  UINTN Bus,
  UINTN Dev,
  UINTN Func,
  UINT16 *BootOptionNumber,
  UINT16 *Type,
  UINT16 *Index
)
{
    UINT16                      i = 0;
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] QueryNetworkBootOptionNumber; Bus = %x; Dev = %x; Func = %x; \n",Bus,Dev,Func));
    
    if(NetworkBootOptionGroup == NULL){
        return FALSE;
    }
    else
    {
        for(i = 0;i < NetworkBootOptionGroup->TotalNum;i++)
        {
            if((UINT32)((Bus << 16) | (Dev << 8) | (Func)) == NetworkBootOptionGroup->NetworkBootOption[i].BusDevFun)
            {
                *BootOptionNumber = NetworkBootOptionGroup->NetworkBootOption[i].BootOptionNumber;
                *Type = NetworkBootOptionGroup->NetworkBootOption[i].Type;
                *Index = NetworkBootOptionGroup->NetworkBootOption[i].Index;
                
                return TRUE;
            }
        }
    }
    
    return FALSE;
}
 
/**
    Procedure:   RecordNetworkBootOption
    Description:  
    
    @param      UINTN Bus,
    @param      UINTN Dev,
    @param      UINTN Func,
    @param      UINT16 *BootOptionNumber,
    @param      UINT16 *Type,
    @param      UINT16 *Index
    
    @retval  
**/
void
RecordNetworkBootOption(
  UINTN Bus,
  UINTN Dev,
  UINTN Func,
  UINT16 BootOptionNumber,
  UINT16 Type,
  UINT16 Index
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINTN                       Size = 0;
    UINT16                      QueryBootOptionNumber = 0,QueryType = 0,QueryIndex = 0;
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] RecordNetworkBootOption; Bus = %x; Dev = %x; Func = %x; \n",Bus,Dev,Func));
    
    if(NetworkBootOptionGroup == NULL){
        Size = sizeof(LEM_NETWORK_BOOT_OPTION_GROUP);
        Status = pBS->AllocatePool(EfiBootServicesData, Size, &NetworkBootOptionGroup);
        pBS->SetMem(NetworkBootOptionGroup, Size, 0);
    }
    else
    {
        LEM_NETWORK_BOOT_OPTION_GROUP    *TempNetworkBootOptionGroup = NULL;
        
        Size = sizeof(LEM_NETWORK_BOOT_OPTION_GROUP) + sizeof(LEM_NETWORK_BOOT_OPTION) * NetworkBootOptionGroup->TotalNum;
        Status = pBS->AllocatePool(EfiBootServicesData, Size, &TempNetworkBootOptionGroup);
        pBS->SetMem(TempNetworkBootOptionGroup, Size, 0);
        pBS->CopyMem(TempNetworkBootOptionGroup, NetworkBootOptionGroup, Size - sizeof(LEM_NETWORK_BOOT_OPTION));
        
        pBS->FreePool(NetworkBootOptionGroup);
        NetworkBootOptionGroup = TempNetworkBootOptionGroup;
    }
    
    if(QueryNetworkBootOptionNumber(Bus, Dev, Func, &QueryBootOptionNumber, &QueryType, &QueryIndex))
        return;
    
    LEM_DEBUG (( DEBUG_VERBOSE, "  RecordNetworkBootOption ;ADD! \n"));
    NetworkBootOptionGroup->NetworkBootOption[NetworkBootOptionGroup->TotalNum].BusDevFun = (UINT32)((Bus << 16) | (Dev << 8) | (Func));
    NetworkBootOptionGroup->NetworkBootOption[NetworkBootOptionGroup->TotalNum].BootOptionNumber = BootOptionNumber;
    NetworkBootOptionGroup->NetworkBootOption[NetworkBootOptionGroup->TotalNum].Type = Type;
    NetworkBootOptionGroup->NetworkBootOption[NetworkBootOptionGroup->TotalNum].Index = Index;
    NetworkBootOptionGroup->TotalNum ++;
    
    return;
}

/**
    In OffBoardLanDidVidList

    @param IN UINT32   DidVid
    
    @retval BOOLEAN
    
**/
BOOLEAN
InOffBoardLanDidVidList(
    IN UINT32   DidVid
)
{
    UINT8       i = 0;
    
    for( i=0; ; i++ )
    {
        if(LEMOffBoardLanID[i] == 0xffffffff)  break;
        if(LEMOffBoardLanID[i] == DidVid)
        {
            LEM_DEBUG (( DEBUG_VERBOSE, "  DidVid %04x In OffBoardLanDidVidList \n",DidVid));
            return TRUE;
        }
    }
    
    return FALSE;   //return FALSE as default
}

/**
    Procedure:   AddWin8UseDeviceBootOption
    Description:  Add Win8UseDevice BootOption
    
    @param  BOOT_OPTION *BootOption
    
    @retval  
**/
EFI_STATUS 
AddWin8UseDeviceBootOption(BOOT_OPTION *BootOption)
{
    EFI_STATUS                      Status = EFI_NOT_FOUND;
    LEM_BOOT_DEVICE_INFO_STRUCT     *pElement = NULL;
    UINT16                          Win8UseDeviceIndex = 0;
    
#if Win8UseDevice_SUPPORT
    if(MemCmp(BootOption->Description, CD_DVD_STRING, ((Wcslen(CD_DVD_STRING) + 1) * sizeof(CHAR16)))
    && MemCmp(BootOption->Description, GENERIC_USB_STRING, ((Wcslen(GENERIC_USB_STRING) + 1) * sizeof(CHAR16))))
        return EFI_NOT_FOUND;
    
    if(IfNeedSkipThisBootOption(BootOption->BootOptionNumber))
        return EFI_SUCCESS;
    
    Status = gCollectBootInfoProtocol->GetMaxIndexNumByType(LEM_Win8UseDevice, &Win8UseDeviceIndex);
    
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(LEM_BOOT_DEVICE_INFO_STRUCT), &pElement);
    pBS->SetMem(pElement, sizeof(LEM_BOOT_DEVICE_INFO_STRUCT), 0);
    pElement->BootOptionNumber = BootOption->BootOptionNumber;
    
    Status = gCollectBootInfoProtocol->AddBootInfo(LEM_Win8UseDevice, Win8UseDeviceIndex, pElement);
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] AddWin8UseDeviceBootOption LEM_Win8UseDevice =%S;%x \n",BootOption->Description,Win8UseDeviceIndex));
#endif
    
    return Status;
}
 
/**
    Procedure:   IsBootOptionHidden
    Description: Only judge the 'Active' state , show the Boot option if 
                 it is enable . 
                 Hide the option if there is only hidden state.
    
    @param  BOOT_OPTION *BootOption
    
    @retval  TRUE  : Hide
             FALSE : Not hide
**/
BOOLEAN 
IsBootOptionHidden(BOOT_OPTION *BootOption)
{
    /*if(BootOption->Attributes & LOAD_OPTION_HIDDEN) return TRUE;
    else return FALSE;*/
    if(BootOption->Attributes & LOAD_OPTION_ACTIVE) 
        return FALSE;
    if(BootOption->Attributes & LOAD_OPTION_HIDDEN) 
        return TRUE;
    
    return FALSE;
}

/**
    Procedure:   AddLegacyBootOption
    Description: Save legacy and related UEFI boot option to list
    
    @param  UINT16 DeviceType  
    @param  UINT16 SubType
    @param  BOOT_OPTION *BootOption
    
    @retval  
**/
EFI_STATUS
AddLegacyBootOption(UINT16 DeviceType,UINT16 Index,BOOT_OPTION *BootOption,LEM_BOOT_OPTION_ATTRIBUTE *Attribute)
{
	EFI_STATUS			            Status = EFI_SUCCESS;	
	EFI_HANDLE                      PhysicalHandle;
	UINT16                          *SaveOption = NULL;
	DLINK                           *Link = NULL;
	BOOT_OPTION                     *Option = NULL;
	LEM_BOOT_DEVICE_INFO_STRUCT     *TempNode = NULL,*pHeader = NULL,*pElement = NULL;	
	BOOLEAN                         TempNodeExist = TRUE;
	
	LEM_DEBUG (( DEBUG_VERBOSE,"[LEM] AddLegacyBootOption \n"));
    //Create New One
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(LEM_BOOT_DEVICE_INFO_STRUCT), &pElement);
    pBS->SetMem(pElement, sizeof(LEM_BOOT_DEVICE_INFO_STRUCT), 0);
    pElement->DriverName = NULL;
    pElement->Next = NULL;
    
    Status = gCollectBootInfoProtocol->GetBootInfoByType(DeviceType,Index,&TempNode);
    if(EFI_ERROR(Status))
    {
        TempNodeExist = FALSE;
        TempNode = pElement;
    }
    
    //1.Add uefi boot option
    // !! Uefi boot option bbsindex default = 0xffff
    if(!TempNode->DriverName){
        if(Attribute->LEM_RAID){
            Status = pBS->AllocatePool(EfiBootServicesData, 100, &TempNode->DriverName);
            pBS->SetMem(TempNode->DriverName,100,0);
            pBS->CopyMem(TempNode->DriverName,BootOption->Description,(Wcslen(BootOption->Description)+1)*sizeof(CHAR16));
        }
    }
    
    if(TempNodeExist){
        while(TempNode->Next != NULL){
            TempNode = TempNode->Next;
        }
        if(TempNode->BootOptionNumber != 0xffff){
            TempNode->Next = pElement;
            TempNode = TempNode->Next;
        }
    }
    
    TempNode->BbsIndex = BootOption->BbsIndex;
    TempNode->BootOptionNumber = BootOption->BootOptionNumber;
    LEM_DEBUG (( DEBUG_VERBOSE,"  BootOptionNumber = %x; DeviceType = %x; Index = %x \n",BootOption->BootOptionNumber,DeviceType,Index));
    
    pBS->CopyMem(&TempNode->BootOptionAttribute,Attribute,sizeof(LEM_BOOT_OPTION_ATTRIBUTE));
    TempNode->PhysicalHandle = (EFI_HANDLE)BootOption->BbsEntry->IBV1;	   
    Status = pBS->AllocatePool(EfiBootServicesData, (Wcslen(BootOption->Description)+1)*sizeof(UINT16), &TempNode->Description);	   
    pBS->CopyMem(TempNode->Description,BootOption->Description,(Wcslen(BootOption->Description)+1)*sizeof(UINT16));  	
    LEM_DEBUG (( DEBUG_VERBOSE, "  (EFI_HANDLE)BootOption->BbsEntry->IBV1 %x \n",(EFI_HANDLE)BootOption->BbsEntry->IBV1));
    
    //Save this boot option to list for skip it 
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(UINT16), &SaveOption);
    pBS->SetMem(SaveOption,sizeof(UINT16),0);
    //if(BootOption->BootOptionNumber != 0)
    //{
    //*SaveOption = BootOption->BootOptionNumber;			    	
    //Status = gCollectBootInfoProtocol->AddBootInfo(LEM_HaveFound,HaveFoundNumber,SaveOption);
    //HaveFoundNumber++;
    //}
    
    pHeader = TempNode;
    
	//Try add other related uefi boot option to legacy node
	FOR_EACH_BOOT_OPTION(BootOptionList,Link,Option)
	{	
	    if(IsBootOptionHidden(Option)) continue;
    	if(IfNeedSkipThisBootOption(Option->BootOptionNumber)) 
    		continue;

		if(!IsLegacyBootOption(Option))
		{
			PhysicalHandle = GetPhysicalBlockIoHandle(Option->DeviceHandle);  
			LEM_DEBUG (( DEBUG_VERBOSE, "  PhysicalHandle %x \n",PhysicalHandle));	
			LEM_DEBUG (( DEBUG_VERBOSE, "  IBV1 %x, %a \n",BootOption->BbsEntry->IBV1,
			        (UINTN)((UINTN)BootOption->BbsEntry->DescStringSegment<<4) + BootOption->BbsEntry->DescStringOffset ));  
			
			//Attention: PhysicalHandle should not be zero, if it is zero need CRB team debug.
			if(PhysicalHandle == (EFI_HANDLE)BootOption->BbsEntry->IBV1 && (PhysicalHandle != 0) )
			{	
			    LEM_DEBUG (( DEBUG_VERBOSE, "  LEGACY RALTED UEFI %S %x \n",Option->Description,Option->BootOptionNumber));	
			    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(LEM_BOOT_DEVICE_INFO_STRUCT), &pElement);
				pBS->SetMem(pElement,sizeof(LEM_BOOT_DEVICE_INFO_STRUCT),0);
				pElement->Next = NULL;
				pElement->DriverName = NULL;
				pElement->BbsIndex = 0xffff;
				pElement->BootOptionNumber = Option->BootOptionNumber;
				LEM_DEBUG (( DEBUG_VERBOSE, "  BootOptionNumber = %x \n",Option->BootOptionNumber));
				LEM_DEBUG (( DEBUG_VERBOSE,"  Description = %S \n",Option->Description));
				
				pBS->CopyMem(&pElement->BootOptionAttribute,Attribute,sizeof(LEM_BOOT_OPTION_ATTRIBUTE));
				pElement->PhysicalHandle = Option->DeviceHandle;				
				Status = pBS->AllocatePool(EfiBootServicesData, (Wcslen(Option->Description)+1)*sizeof(UINT16), &pElement->Description);				   
				pBS->CopyMem(pElement->Description,Option->Description,(Wcslen(Option->Description)+1)*sizeof(UINT16)); 
				
				pHeader->Next=pElement;			
			    pHeader = pHeader->Next;
			    
			    //Save this boot option to list for skip it in uefi part
			    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(UINT16), &SaveOption);
			    pBS->SetMem(SaveOption,sizeof(UINT16),0);
			    //if(Option->BootOptionNumber != 0)
			    //{
			    //*SaveOption = Option->BootOptionNumber;			    	
			    //Status = gCollectBootInfoProtocol->AddBootInfo(LEM_HaveFound,HaveFoundNumber,SaveOption);
			    //HaveFoundNumber++;
			    //}
			}			
		}
	} 
	
	if(!TempNodeExist) Status = gCollectBootInfoProtocol->AddBootInfo(DeviceType,Index,TempNode); 
	return 	Status;
}
 
/**
    Procedure:   AddUefiBootOption
    Description: Save UEFI and related UEFI boot option to list
    
    @param  UINT16 DeviceType  
    @param  UINT16 SubType
    @param  BOOT_OPTION *BootOption
    
    @retval  
**/
EFI_STATUS
AddUefiBootOption(UINT16 DeviceType,UINT16 Index,BOOT_OPTION *BootOption,LEM_BOOT_OPTION_ATTRIBUTE *Attribute)
{
	EFI_STATUS			            Status;
	UINT16                          *SaveOption = NULL;
	CHAR16                          *ControllerStr = NULL;
	EFI_HANDLE                      CurrentHandle,PhysicalHandle;
	DLINK                           *Link = NULL;
	BOOT_OPTION                     *Option = NULL;
	LEM_BOOT_DEVICE_INFO_STRUCT     *TempNode = NULL,*pHeader = NULL,*pElement = NULL;
	BOOLEAN                         TempNodeExist = TRUE ,NameFound = FALSE;
	EFI_PCI_IO_PROTOCOL             *PciIo = NULL;
	EFI_DEVICE_PATH_PROTOCOL        *DevicePath=NULL;
	EFI_HANDLE                      DevHandle;
	UINTN                           Seg = 0xff,Bus = 0xff,Dev = 0xff,Func = 0xff;

	LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] AddUefiBootOption entry \n"));
	CurrentHandle = GetPhysicalBlockIoHandle(BootOption->DeviceHandle); 
    
	//Create New One
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(LEM_BOOT_DEVICE_INFO_STRUCT), &pElement);
    pBS->SetMem(pElement, sizeof(LEM_BOOT_DEVICE_INFO_STRUCT), 0);
    pElement->DriverName = NULL;
    pElement->Next = NULL;
    
	Status = gCollectBootInfoProtocol->GetBootInfoByType(DeviceType,Index,&TempNode);
	if(EFI_ERROR(Status))
	{
	    TempNodeExist = FALSE;
	    TempNode = pElement;
	}
	
	if(Attribute->LEM_VMD) GetVMDVolumeName(BootOption, TempNode);
	
	//1.Add uefi boot option
    // !! Uefi boot option bbsindex default = 0xffff
    if(Attribute->LEM_RAID){
        if(!TempNode->DriverName){
            Status = pBS->AllocatePool(EfiBootServicesData, 100, &TempNode->DriverName);
            pBS->SetMem(TempNode->DriverName,100,0);
        }
        NameFound = GetControllerName(CurrentHandle, &ControllerStr);
        if(NameFound){
            pBS->CopyMem(TempNode->DriverName,ControllerStr,(Wcslen(ControllerStr)+1)*sizeof(CHAR16));
        }
    }
    
    if(TempNodeExist){
        while(TempNode->Next != NULL){
            TempNode = TempNode->Next;
        }
        if(TempNode->BootOptionNumber != 0xffff){
            TempNode->Next = pElement;
            TempNode = TempNode->Next;
        }
    }
    
    TempNode->BbsIndex = 0xffff;
    TempNode->BootOptionNumber = BootOption->BootOptionNumber;
    LEM_DEBUG (( DEBUG_VERBOSE, "  BootOptionNumber =%x;DeviceType =%x;Index = %x\n",BootOption->BootOptionNumber,DeviceType,Index));
    
    pBS->CopyMem(&TempNode->BootOptionAttribute,Attribute,sizeof(LEM_BOOT_OPTION_ATTRIBUTE));
    TempNode->PhysicalHandle = BootOption->DeviceHandle;
    LEM_DEBUG (( DEBUG_VERBOSE, "  BootOption 1 %S Attribute %x \n",BootOption->Description,TempNode->BootOptionAttribute.LBootOptionAtt));	
    Status = pBS->AllocatePool(EfiBootServicesData, (Wcslen(BootOption->Description)+1)*sizeof(UINT16), &TempNode->Description);
    pBS->CopyMem(TempNode->Description,BootOption->Description,(Wcslen(BootOption->Description)+1)*sizeof(UINT16));
    
    //Save this boot option to list for skip it 
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(UINT16), &SaveOption);
    pBS->SetMem(SaveOption,sizeof(UINT16),0);
    //if(BootOption->BootOptionNumber != 0)
    //{
    //*SaveOption = BootOption->BootOptionNumber;			    	
    //Status = gCollectBootInfoProtocol->AddBootInfo(LEM_HaveFound,HaveFoundNumber,SaveOption);
    //HaveFoundNumber++;
    //}
	pHeader = TempNode;
	
	//2.add other realted boot option to before uefi's node
	FOR_EACH_BOOT_OPTION(BootOptionList,Link,Option)
	{
	    if(IsBootOptionHidden(Option)) continue;
    	if(IfNeedSkipThisBootOption(Option->BootOptionNumber)) 
    		continue;

		if(!IsLegacyBootOption(Option))
		{
			DevicePath = Option->FilePathList;
			PhysicalHandle = GetPhysicalBlockIoHandle(Option->DeviceHandle);
			if(PhysicalHandle == 0) continue;
			//Locate PciIo
			Seg = 0xff;
			Bus = 0xff;
			Dev = 0xff;
			Func = 0xff;
		    Status = pBS->LocateDevicePath (&gEfiPciIoProtocolGuid,&DevicePath,&DevHandle);	
		    if(!EFI_ERROR(Status))
		    	Status = pBS->HandleProtocol(DevHandle,&gEfiPciIoProtocolGuid,&PciIo);	
			if(!EFI_ERROR(Status))
				Status = PciIo->GetLocation(PciIo, &Seg, &Bus, &Dev, &Func);
			LEM_DEBUG (( DEBUG_VERBOSE, "  TempLanPcieAddr = %x \n",TempLanPcieAddr));
			LEM_DEBUG (( DEBUG_VERBOSE, "  ((Bus << 16) | (Dev << 8) | (Func)) = %x \n",((Bus << 16) | (Dev << 8) | (Func))));

			//PhysicalHandle = GetPhysicalBlockIoHandle(Option->DeviceHandle);
			LEM_DEBUG (( DEBUG_VERBOSE,"  PhysicalHandle %x \n",PhysicalHandle));	
			if(((PhysicalHandle == CurrentHandle) && (BootOption->BootOptionNumber != Option->BootOptionNumber)) || \
				(TempLanPcieAddr == ((Bus << 16) | (Dev << 8) | (Func)) && (BootOption->BootOptionNumber != Option->BootOptionNumber)))
			{	
			    LEM_DEBUG (( DEBUG_VERBOSE, "  Option->BootOptionNumber %x \n",Option->BootOptionNumber));	
			    LEM_DEBUG (( DEBUG_VERBOSE, "  BootOption 2 %S \n",BootOption->Description));
			    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(LEM_BOOT_DEVICE_INFO_STRUCT), &pElement);
				pBS->SetMem(pElement,sizeof(LEM_BOOT_DEVICE_INFO_STRUCT),0);
				pElement->Next = NULL;
				pElement->DriverName = NULL;
				pElement->BbsIndex = 0xffff;
				pElement->BootOptionNumber = Option->BootOptionNumber;
				LEM_DEBUG (( DEBUG_VERBOSE, "  BootOptionNumber = %x \n",Option->BootOptionNumber));
				LEM_DEBUG (( DEBUG_VERBOSE,"  Option = %S \n",BootOption->Description));
				
				pBS->CopyMem(&pElement->BootOptionAttribute,Attribute,sizeof(LEM_BOOT_OPTION_ATTRIBUTE));
				pElement->PhysicalHandle = Option->DeviceHandle;			
				Status = pBS->AllocatePool(EfiBootServicesData, (Wcslen(Option->Description)+1)*sizeof(UINT16), &pElement->Description);				   
				pBS->CopyMem(pElement->Description,Option->Description,(Wcslen(Option->Description)+1)*sizeof(UINT16));
				
				pHeader->Next=pElement;			
			    pHeader = pHeader->Next;
			    
			    //Save this boot option to list for skip it in uefi part
			    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(UINT16), &SaveOption);
			    pBS->SetMem(SaveOption,sizeof(UINT16),0);
			    //if(Option->BootOptionNumber != 0)
			    //{
			    //*SaveOption = Option->BootOptionNumber;			    	
			    //Status = gCollectBootInfoProtocol->AddBootInfo(LEM_HaveFound,HaveFoundNumber,SaveOption);
			    //HaveFoundNumber++;
			    //}
			}
		} 
	}
	
	if(!TempNodeExist) Status = gCollectBootInfoProtocol->AddBootInfo(DeviceType,Index,TempNode); 

	return 	Status;
}
 
/**
    Procedure:   ClassifyBootOptionByBBS
    Description:  
    
    @param  LEM_BOOT_OPTION_ATTRIBUTE * Temp
    @param  BOOT_OPTION *BootOption
    
    @retval  
**/
EFI_STATUS
ClassifyBootOptionByBBS(BOOT_OPTION *BootOption, LEM_BOOT_OPTION_ATTRIBUTE * Temp)
{
	EFI_STATUS      Status = EFI_SUCCESS;
	BBS_TABLE       *BbsEntry = BootOption->BbsEntry;
	UINT16          DeviceType = 0xFFFF;
	UINT8           HddType = 0xff;
	
	
	LEM_DEBUG (( DEBUG_VERBOSE, "  Next device is %S \n",BootOption->Description));
	
    if(BbsEntry != NULL)
    {
        switch (BbsEntry->DeviceType)
        {
            case BBS_FLOPPY : Temp->LEM_FLOPPY = 1;
                 break;
            case BBS_HARDDISK : Temp->LEM_HARDDISK = 1;
                 break;
            case BBS_CDROM : Temp->LEM_CDROM = 1;
                 break;
            case BBS_USB : Temp->LEM_USB = 1;
                 break;
            case BBS_EMBED_NETWORK : Temp->LEM_NETWORK = 1;
                 break;
            default:
                 break;		
        }
        
        //RAID
        if ( BbsEntry->Class == PCI_CL_MASS_STOR && BbsEntry->SubClass == PCI_CL_MASS_STOR_SCL_RAID)    	
            Temp->LEM_RAID = 1;
    
        //IDE
        if ( BbsEntry->Class == PCI_CL_MASS_STOR && BbsEntry->SubClass == PCI_CL_MASS_STOR_SCL_IDE)       
            Temp->LEM_IDE = 1;
        
        //AHCI
        if ( BbsEntry->Class == PCI_CL_MASS_STOR && BbsEntry->SubClass == PCI_CL_MASS_STOR_SCL_AHCI)    	
            Temp->LEM_AHCI = 1;
    
        //NVME
        if ( BbsEntry->Class == PCI_CL_MASS_STOR && BbsEntry->SubClass == PCI_CL_MASS_STOR_NVME)    	
            Temp->LEM_NVME = 1;
       
        //NETWORK
        if ( BbsEntry->Class == PCI_CL_NETWORK )  	 
            Temp->LEM_NETWORK = 1;
        
        //USB
        if ( BbsEntry->Class == PCI_CL_SER_BUS && BbsEntry->SubClass == PCI_CL_SER_BUS_SCL_USB )    	
            Temp->LEM_USB = 1;
    }
    
#if defined LEM_VMDRaid_SUPPORT && LEM_VMDRaid_SUPPORT == 1
    //EIP294416 ;support by Core team
    Status = GetRaidHddInfo(BootOption->BootOptionNumber, &HddType);
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] GetRaidHddInfo :%r:%x ,HddType = %x  \n",Status,BootOption->BootOptionNumber,HddType));
    if(!EFI_ERROR(Status) && HddType == 2)
        Temp->LEM_VMD = 1;
#endif
    
	return Status;
}
 
/**
    Procedure:   ClassifyBootOptionByIBV
    Description:  
    
    @param  LEM_BOOT_OPTION_ATTRIBUTE * Temp
    @param  BOOT_OPTION *BootOption
    @param  UINT16 * Type
    @param  UINT16 * Index, 
    @param  UINT16 BootOptionNumber
    
    @retval  
**/
EFI_STATUS
ClassifyBootOptionByIBV(BOOT_OPTION *BootOption, LEM_BOOT_OPTION_ATTRIBUTE *Temp,UINT16 * Type ,UINT16 * Index, UINT16 BootOptionNumber)
{
	EFI_STATUS                      Status = EFI_SUCCESS;
	UINT8                           i = 0;
	UINT32                          PciAddr=0;
	UINT32                          DidVid=0;
	UINT64                          SizeInMb = 0;
	EFI_HANDLE                      Handle; 
	EFI_BLOCK_IO_PROTOCOL           *BlkIo = NULL;
	EFI_PCI_ROOT_BRIDGE_IO_PROTOCOL *pPciRootBridgeIo=NULL;
	BBS_TABLE                       *BbsEntry = BootOption->BbsEntry;
	EFI_PCI_IO_PROTOCOL             *PciIo = NULL;
	UINT8                           MaxPrintedPortNum = 0;
	UINT16                          VID = 0,DID = 0;
	DLINK                           *Dlink;
	LEM_PCIE_SLOT_CONFIG            *pPcieSlotConfig;
	
	
	LEM_DEBUG (( DEBUG_VERBOSE, "[LEM]  BbsEntry->Bus:%x  \n",BbsEntry->Bus));
	LEM_DEBUG (( DEBUG_VERBOSE, "\n\n"));
	LEM_DEBUG (( DEBUG_VERBOSE, "  ClassifyBootOptionByIBV; BootOptionNumber = %x;ATTRIBUTE = %x \n",BootOption->BootOptionNumber,*Temp));
	LEM_DEBUG (( DEBUG_VERBOSE, "  Description = %S \n",BootOption->Description));
	
	Handle = (EFI_HANDLE)BbsEntry->IBV1;
	LEM_DEBUG (( DEBUG_VERBOSE, "  ClassifyBootOptionByIBV;Handle = %x \n",(UINT32)Handle));
	
#if defined LEM_USB_ETHERNET_SHOW_ON_NETWORK && LEM_USB_ETHERNET_SHOW_ON_NETWORK
//	  if(Temp->LEM_NETWORK)	//debug
	if(Temp->LEM_USB && Temp->LEM_MACADDR)
	{
	    *Type = LEM_USBNetwork;
	    *Index = UsbNetworkIndex++;
	    
	    LEM_DEBUG (( DEBUG_VERBOSE, "  LEM_USBNetwork Index %x \n",*Index));
	    
	    return EFI_SUCCESS;
	}
#endif
	
	//1.HANDLE USB DEVICE 
	if(Temp->LEM_USB && (Temp->LEM_HARDDISK || Temp->LEM_CDROM || Temp->LEM_FLOPPY))
	{
#if defined LEM_USBKEY_USBFLOPPY_GROUP_SUPPORT && LEM_USBKEY_USBFLOPPY_GROUP_SUPPORT
		if(Temp->LEM_FLOPPY)
		{
			*Type = LEM_USBFloppy;		
			*Index = UsbFloppyIndex;	
			UsbFloppyIndex++;
			return EFI_SUCCESS;					
		}
#endif
		if(Temp->LEM_CDROM)
		{
			*Type = LEM_USBCdrom;
			*Index = UsbCdromIndex;	
			UsbCdromIndex++;
			return EFI_SUCCESS;					
		}

#if defined LEM_USBKEY_USBFLOPPY_GROUP_SUPPORT && LEM_USBKEY_USBFLOPPY_GROUP_SUPPORT
		if(Temp->LEM_HARDDISK)
		{
		    if(!EFI_ERROR( Status = pBS->HandleProtocol(Handle,&gEfiBlockIoProtocolGuid,&BlkIo)))
		    {
		    	
		        SizeInMb = MultU64x32(BlkIo->Media->LastBlock + 1, BlkIo->Media->BlockSize);
		        SizeInMb = DivU64x32(SizeInMb, 0x100000); //0x100000 = 1024*1024
		        LEM_DEBUG (( DEBUG_VERBOSE, "  Usb Device SizeInMb = %d \n",SizeInMb));
		        
		        if (SizeInMb <= USBFLOPPY_RANGE_SIZE)
		        {
					*Type = LEM_USBFloppy;
					*Index = UsbFloppyIndex;	
					UsbFloppyIndex++;
					return EFI_SUCCESS;					
		        }
		        else if (SizeInMb <= USBKEY_RANGE_SIZE )
		        {
					*Type = LEM_USBKey;
					*Index = UsbKeyIndex;	
					UsbKeyIndex++;
					return EFI_SUCCESS;					
		        }
		        else
		        {
					*Type = LEM_USBHarddisk;
					*Index = UsbHarddiskIndex;	
					UsbHarddiskIndex++;
					return EFI_SUCCESS;						
		        }
		    }			
		}
#endif

		*Type = LEM_USBHarddisk;
		*Index = UsbHarddiskIndex;	
		UsbHarddiskIndex++;
		return EFI_SUCCESS;						
	}	
	
	//2.HANDLE SATA DEVICE
	if(Temp->LEM_IDE || Temp->LEM_AHCI || Temp->LEM_CDROM/*|| Temp->LEM_RAID*/)
	{
	    for(i=0;i<SETUP_MAX_HDD_NUMBER;i++)
	    {
	        if((UINTN)Handle == pSataPortPhysicalHandle[i])
	        {
	            //if(Temp->LEM_RAID){
	            //    *Type = LEM_Intervolume;
	            //    *Index = InterVolumeIndex;
	            //    InterVolumeIndex++;
	            //    return EFI_SUCCESS;
	            //}else{
	                *Type = LEM_Sata;
	                *Index = i;
	                return EFI_SUCCESS;
	            //}
	        }
	    }
	}
	
	if(Temp->LEM_RAID)
	{
	    Status = pBS->LocateProtocol(&gEfiPciRootBridgeIoProtocolGuid,NULL,&pPciRootBridgeIo);
        if(!EFI_ERROR(Status)){
            PciAddr = EFI_PCI_CFG_ADDRESS(BbsEntry->Bus, BbsEntry->Device, BbsEntry->Function, PCI_VID);
            Status = pPciRootBridgeIo->Pci.Read(pPciRootBridgeIo,EfiPciIoWidthUint32,PciAddr,1,(VOID*)&DidVid);
            LEM_DEBUG (( DEBUG_VERBOSE, "  LEM_RAID DidVid = %x \n",DidVid));
            
            if(!EFI_ERROR(Status) && LemHddPortOverrideProtocol != NULL){
                Status = LemHddPortOverrideProtocol->ReadMaxSataPortNum(&MaxPrintedPortNum);
                if(MaxPrintedPortNum){
                    for(i=0;i<MaxPrintedPortNum;i++){
                        Status = LemHddPortOverrideProtocol->ReadSataContollerDIDVID(LEM_SATA_MODE_RAID, i, &VID, &DID);
                        if(!EFI_ERROR(Status)){
                            if((VID == (UINT16)DidVid) && (DID == (UINT16)(DidVid >>16))){
                                *Type = LEM_Intervolume;
                                *Index = InterVolumeIndex;
                                InterVolumeIndex++;
                                return EFI_SUCCESS;
                            }
                        }
                    }
                }
            }
        }
	}
    
	//3.HANDLE NETWORK DEVICE
	if(Temp->LEM_NETWORK)
	{
		Status = pBS->LocateProtocol(&gEfiPciRootBridgeIoProtocolGuid,NULL,&pPciRootBridgeIo);
		if(EFI_ERROR(Status))   return Status;
		if(pPciRootBridgeIo == NULL) return Status; 
		
		PciAddr = EFI_PCI_CFG_ADDRESS(BbsEntry->Bus, BbsEntry->Device, BbsEntry->Function, PCI_VID);
		
		Status = pPciRootBridgeIo->Pci.Read(pPciRootBridgeIo,EfiPciIoWidthUint32,PciAddr,1,(VOID*)&DidVid);
		if(EFI_ERROR(Status))  return Status;
   	
    	for(i=0;i<pLEMOnBoardLanCount;i++)
    	{
    		if(LEMOnBoardLanID[i] == 0xffffffff)  break;
    		if(LEMOnBoardLanID[i] == DidVid)
    		{ 
    			*Type = LEM_OnBoardNetwork;
    			*Index = OnBoardNetworkIndex;
    			RecordNetworkBootOption(BbsEntry->Bus, BbsEntry->Device, BbsEntry->Function, BootOptionNumber, *Type, *Index);
    			OnBoardNetworkIndex++;
    			return EFI_SUCCESS;
    		}
    	}
    	
		//If network on pcie solt,it should be off board network
		for(Dlink = gLEMPcieSlotConfigList.pHead; Dlink != NULL; Dlink = Dlink->pNext)
        {
		    pPcieSlotConfig = OUTTER(Dlink, Link, LEM_PCIE_SLOT_CONFIG);
		    
		    LEM_DEBUG (( DEBUG_VERBOSE, "  pPcieSlotConfig[i].SlotNum  %x   \n",pPcieSlotConfig[i].SlotNum));
		    LEM_DEBUG (( DEBUG_VERBOSE, "  pPcieSlotConfig[i].SecondaryBus  %x %x  \n",pPcieSlotConfig[i].SecondaryBus,BbsEntry->Bus));
		    if(pPcieSlotConfig->SlotNum == 0xff) break;
		    if((pPcieSlotConfig->SecondaryBus == 0xff) && (pPcieSlotConfig->SubordinateBus == 0xff)) continue;
            
	        if((BbsEntry->Bus >= pPcieSlotConfig->SecondaryBus) && (BbsEntry->Bus <= pPcieSlotConfig->SubordinateBus))
	        {
	            *Type = LEM_OffBoardNetwork;
	            *Index = OffBoardNetworkIndex;
	            RecordNetworkBootOption(BbsEntry->Bus, BbsEntry->Device, BbsEntry->Function, BootOptionNumber, *Type, *Index);
	            OffBoardNetworkIndex++;
	            return EFI_SUCCESS; 
	        }
		    
		}
		
    	//Avoid someone forget to porting on board network
    	if( (BbsEntry->Bus == 0) && !InOffBoardLanDidVidList(DidVid) )
    	{
    	    *Type = LEM_OnBoardNetwork;
            *Index = OnBoardNetworkIndex;
            RecordNetworkBootOption(BbsEntry->Bus, BbsEntry->Device, BbsEntry->Function, BootOptionNumber, *Type, *Index);
            OnBoardNetworkIndex++;
            return EFI_SUCCESS;
    	}
    	else
    	{
    	    *Type = LEM_OffBoardNetwork;
    	    *Index = OffBoardNetworkIndex;
    	    RecordNetworkBootOption(BbsEntry->Bus, BbsEntry->Device, BbsEntry->Function, BootOptionNumber, *Type, *Index);
    	    OffBoardNetworkIndex++;
    	    return EFI_SUCCESS;
    	}
    }
	
	//4.HANDLE PCIE SLOT
	if(Temp->LEM_NVME || (BbsEntry->Bus!=0 &&  BbsEntry->Bus != 0xff))
	{
	    if(PcieSlotNvmeBootInfoExist(Handle, Type, Index, BbsEntry->Bus, BbsEntry->Device, BbsEntry->Function))
	        return EFI_SUCCESS;
	    
		for(Dlink = gLEMPcieSlotConfigList.pHead; Dlink != NULL; Dlink = Dlink->pNext)
        {
            pPcieSlotConfig = OUTTER(Dlink, Link, LEM_PCIE_SLOT_CONFIG);
            
			if(pPcieSlotConfig->SlotNum == 0xff) break;
			if((pPcieSlotConfig->SecondaryBus == 0xff) && (pPcieSlotConfig->SubordinateBus == 0xff)) continue;
			
			if((BbsEntry->Bus >= pPcieSlotConfig->SecondaryBus) && (BbsEntry->Bus <= pPcieSlotConfig->SubordinateBus))
			{
				switch(pPcieSlotConfig->SlotNum)
				{
				case 0:
                    *Index = PcieSlot0Index++;
                    break;
				case 1:
					*Index = PcieSlot1Index++;
					break;
				case 2:
					*Index = PcieSlot2Index++;
					break;
				case 3:
					*Index = PcieSlot3Index++;
					break;
				case 4:
					*Index = PcieSlot4Index++;
					break;
				case 5:
					*Index = PcieSlot5Index++;
					break;
				case 6:
					*Index = PcieSlot6Index++;
					break;
				case 7:
					*Index = PcieSlot7Index++;
					break;
				case 8:
					*Index = PcieSlot8Index++;
					break;
				case 9:
                    *Index = PcieSlot9Index++;
                    break;
                case 10:
                    *Index = PcieSlot10Index++;
                    break;
                case 11:
                    *Index = PcieSlot11Index++;
                    break;
                case 12:
                    *Index = PcieSlot12Index++;
                    break;
                case 13:
                    *Index = PcieSlot13Index++;
                    break;
				case 14:
                    *Index = PcieSlot14Index++;
                    break;
                case 15:
                    *Index = PcieSlot15Index++;
                    break;
                case 16:
                    *Index = PcieSlot16Index++;
                    break;
                case 17:
                    *Index = PcieSlot17Index++;
                    break;
                case 18:
                    *Index = PcieSlot18Index++;
                    break;
                case 19:
                    *Index = PcieSlot19Index++;
                    break;
                case 20:
                    *Index = PcieSlot20Index++;
                    break;
                case 21:
                    *Index = PcieSlot21Index++;
                    break;
                case 22:
                    *Index = PcieSlot22Index++;
                    break;
                case 23:
                    *Index = PcieSlot23Index++;
                    break;
                case 24:
                    *Index = PcieSlot24Index++;
                    break;
                case 25:
                    *Index = PcieSlot25Index++;
                    break;
                case 26:
                    *Index = PcieSlot26Index++;
                    break;
                case 27:
                    *Index = PcieSlot27Index++;
                    break;
                case 28:
                    *Index = PcieSlot28Index++;
                    break;
                case 29:
                    *Index = PcieSlot29Index++;
                    break;
                case 30:
                    *Index = PcieSlot30Index++;
                    break;
                case 31:
                    *Index = PcieSlot31Index++;
                    break;
                    
				default:
					break;
				}
				*Type = pPcieSlotConfig->SlotNum;
				return EFI_SUCCESS;									
			}
		}	
	}
	
	//VMD
	if(Temp->LEM_VMD)
    {
	    *Type = LEM_VMD;
	    *Index = VMDIndex++;
	    
	    return EFI_SUCCESS;
	}
	
    //5.HANDLE Other Device
    *Type = LEM_Others;
    *Index = OthersIndex++;
    
    return EFI_SUCCESS;
}
 
/**
    Procedure:   ClassifyBootOptionByDp
    Description:  
    
    @param  LEM_BOOT_OPTION_ATTRIBUTE * Temp
    @param  BOOT_OPTION *BootOption

    @retval  
**/
EFI_STATUS
ClassifyBootOptionByDp(BOOT_OPTION *BootOption,LEM_BOOT_OPTION_ATTRIBUTE * Temp)
{
    EFI_STATUS                Status = EFI_SUCCESS;
    EFI_DEVICE_PATH_PROTOCOL  *Dp=NULL;
    UINT8                     HddType = 0xff;
    UINT16                    DevicePathNodeNumber = 0;
    EFI_HANDLE                DevHandle;
    EFI_PCI_IO_PROTOCOL       *PciIo = NULL;
    UINTN                     Seg = 0xff,Bus = 0xff,Dev = 0xff,Func = 0xff;
    UINT8                     BaseClassCode = 0xff, SubClassCode = 0xff;
    
    
    Dp = BootOption->FilePathList;
    if(Dp != NULL)
    {
        if (Dp->Type==MEDIA_DEVICE_PATH && Dp->SubType==MEDIA_HARDDRIVE_DP)
            Dp = _DiscoverPartition2(Dp);
        
        LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] ClassifyBootOptionByDp START \n"));
        LEM_DEBUG (( DEBUG_VERBOSE, "  Next device is %S \n",BootOption->Description));
        
        //Locate PciIo
        Status = pBS->LocateDevicePath (&gEfiPciIoProtocolGuid, &Dp, &DevHandle); 
        if(!EFI_ERROR(Status))
        {
            Status = pBS->HandleProtocol(DevHandle,&gEfiPciIoProtocolGuid,&PciIo);  
            if(!EFI_ERROR(Status))
            {
                Status = PciIo->GetLocation(PciIo, &Seg, &Bus, &Dev, &Func);
                Status = PciIo->Pci.Read(PciIo,
                        EfiPciIoWidthUint8,
                        PCI_BCC,
                        1,
                        &BaseClassCode);
                if(!EFI_ERROR(Status)){
                    if(BaseClassCode == PCI_CL_MASS_STOR){
                        Status = PciIo->Pci.Read(PciIo,
                                EfiPciIoWidthUint8,
                                PCI_SCC,
                                1,
                                &SubClassCode);
                        if(!EFI_ERROR(Status)){
                            if(SubClassCode == PCI_CL_MASS_STOR_SCL_IDE) Temp->LEM_IDE = 1;
                            if(SubClassCode == PCI_CL_MASS_STOR_SCL_AHCI) Temp->LEM_AHCI = 1;
                            if(SubClassCode == PCI_CL_MASS_STOR_SCL_RAID) Temp->LEM_RAID = 1;
                            
                            LEM_DEBUG (( DEBUG_VERBOSE,"  SubClassCode = %x;LEM_BOOT_OPTION_ATTRIBUTE = %x \n",SubClassCode,*Temp));
                        }
                    }
                }
            }
        }
        
        while(!IsDevicePathEnd(Dp))
        {
            LEM_DEBUG (( DEBUG_VERBOSE, "  ByDp Dp->Type = %x Dp->SubType = %x \n",Dp->Type,Dp->SubType));
            
            DevicePathNodeNumber += 1;
            
            if( DevicePathNodeNumber > DevicePathNodeMaxNumber)
            {
                LEM_DEBUG (( DEBUG_VERBOSE, "  error ! DevicePathNodeNumber = %x, DevicePathNodeMaxNumber = %x \n",DevicePathNodeNumber, DevicePathNodeMaxNumber));
                break;
            }
            
            if ((Dp->Type == MESSAGING_DEVICE_PATH) && (Dp->SubType == MSG_USB_DP))
                Temp->LEM_USB = 1;
            
            if ((Dp->Type == MESSAGING_DEVICE_PATH) && (Dp->SubType == MSG_USB_CLASS_DP))
                Temp->LEM_USB = 1;
            
            if ((Dp->Type == MESSAGING_DEVICE_PATH) && (Dp->SubType == MSG_MAC_ADDR_DP))
            {
                Temp->LEM_NETWORK = 1;
                Temp->LEM_MACADDR = 1;
            }
            
            if ((Dp->Type == MESSAGING_DEVICE_PATH) && (Dp->SubType == MSG_IPv4_DP))
                Temp->LEM_IPV4 = 1;
            
            if ((Dp->Type == MESSAGING_DEVICE_PATH) && (Dp->SubType == MSG_IPv6_DP))
                Temp->LEM_IPV6 = 1;
            
            if ((Dp->Type == MESSAGING_DEVICE_PATH) && (Dp->SubType == MSG_URI_DP))
            {
                LEM_DEBUG (( DEBUG_VERBOSE, "  get MSG_URI_DP \n"));
                Temp->LEM_URI = 1;
            }
            
            if ((Dp->Type == MESSAGING_DEVICE_PATH) && (Dp->SubType == MSG_SATA_DP))
                Temp->LEM_SATA = 1;
            
            if ((Dp->Type == MESSAGING_DEVICE_PATH) && (Dp->SubType == MSG_NVME_DP))
            {
                LEM_DEBUG (( DEBUG_VERBOSE, "  get MSG_NVME_DP \n"));
                Temp->LEM_NVME = 1;
            }
            
            if ((Dp->Type == MEDIA_DEVICE_PATH) && (Dp->SubType == MEDIA_HARDDRIVE_DP))
                Temp->LEM_HARDDISK = 1;    
                
            if ((Dp->Type == MEDIA_DEVICE_PATH) && (Dp->SubType == MEDIA_CDROM_DP))
                Temp->LEM_CDROM = 1;
           
           if(DevicePathNodeLength(Dp) < sizeof(EFI_DEVICE_PATH_PROTOCOL)) break;
            Dp = NextDevicePathNode( Dp );
        }
    }
    
#if defined LEM_VMDRaid_SUPPORT && LEM_VMDRaid_SUPPORT == 1
	 //EIP294416 ;support by Core team
	 Status = GetRaidHddInfo(BootOption->BootOptionNumber, &HddType);
	 LEM_DEBUG (( DEBUG_VERBOSE,"[LEM] GetRaidHddInfo :%r:%x ,HddType = %x  \n",Status,BootOption->BootOptionNumber,HddType));
	 if(!EFI_ERROR(Status) && HddType == 2 && Temp->LEM_RAID)
	     Temp->LEM_VMD = 1;
#endif
	 
	 if(GetNvmePassthruHandle(BootOption->DeviceHandle) != NULL){
	     LEM_DEBUG (( DEBUG_VERBOSE, "  GetNvmePassthruHandle Success \n"));
	     Temp->LEM_NVME = 1;
	 }
	 
	 return Status;
}
 
/**
    Procedure:   ClassifyBootOptionByHandle
    Description:  
    
    @param  LEM_BOOT_OPTION_ATTRIBUTE * Temp
    @param  BOOT_OPTION *BootOption
    @param  UINT16 * Type
    @param  UINT16 * Index, 
    @param  UINT16 BootOptionNumber
    
    @retval  
**/
EFI_STATUS 
ClassifyBootOptionByHandle(
    BOOT_OPTION *BootOption,
    LEM_BOOT_OPTION_ATTRIBUTE *Temp,
    UINT16 *Type,
    UINT16 *Index
)
{
	EFI_STATUS  					Status = EFI_SUCCESS;
	UINT16      					i, TempBootOptionNumber = 0xffff;
	UINT32                          DidVid=0;
	UINT64                          SizeInMb = 0;
	UINTN                           Seg = 0xff,Bus = 0xff,Dev = 0xff,Func = 0xff;
	EFI_HANDLE  					PhysicalHandle,DevHandle;
	EFI_BLOCK_IO_PROTOCOL           *BlkIo = NULL;
	EFI_PCI_IO_PROTOCOL             *PciIo = NULL;
	EFI_DEVICE_PATH_PROTOCOL        *DevicePath=NULL;
	UINT8                           BaseClassCode = 0xff, SubClassCode = 0xff;
	UINT8                           MaxPrintedPortNum = 0,Temp8 = 0;
	UINT16                          VID = 0,DID = 0;
	DLINK                           *Dlink;
	LEM_PCIE_SLOT_CONFIG            *pPcieSlotConfig;
	
    
	LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] ClassifyBootOptionByHandle Entry \n"));
	LEM_DEBUG (( DEBUG_VERBOSE, " BootOptionNumber = %x;ATTRIBUTE = %x \n",BootOption->BootOptionNumber,*Temp));
	LEM_DEBUG (( DEBUG_VERBOSE, "  Description = %S \n",BootOption->Description));
	
	DevicePath = BootOption->FilePathList;
    if (DevicePath->Type==MEDIA_DEVICE_PATH && DevicePath->SubType==MEDIA_HARDDRIVE_DP)
    	DevicePath = _DiscoverPartition2(DevicePath);

	//Get PhysicalHandle
	PhysicalHandle = GetPhysicalBlockIoHandle(BootOption->DeviceHandle);

	//Locate PciIo
    Status = pBS->LocateDevicePath (&gEfiPciIoProtocolGuid,&DevicePath,&DevHandle);	
    if(!EFI_ERROR(Status))
    {
        Status = pBS->HandleProtocol(DevHandle,&gEfiPciIoProtocolGuid,&PciIo);  
        if(!EFI_ERROR(Status))
        {
            Status = PciIo->GetLocation(PciIo, &Seg, &Bus, &Dev, &Func);
            Status = PciIo->Pci.Read(PciIo,
                    EfiPciIoWidthUint8,
                    PCI_BCC,
                    1,
                    &BaseClassCode);
            if(!EFI_ERROR(Status)){
                if(BaseClassCode == PCI_CL_MASS_STOR){
                    Status = PciIo->Pci.Read(PciIo,
                            EfiPciIoWidthUint8,
                            PCI_SCC,
                            1,
                            &SubClassCode);
                    if(!EFI_ERROR(Status)){
                        if(SubClassCode == PCI_CL_MASS_STOR_SCL_IDE) Temp->LEM_IDE = 1;
                        if(SubClassCode == PCI_CL_MASS_STOR_SCL_AHCI) Temp->LEM_AHCI = 1;
                        if(SubClassCode == PCI_CL_MASS_STOR_SCL_RAID) Temp->LEM_RAID = 1;
                        
                        LEM_DEBUG (( DEBUG_VERBOSE,"  SubClassCode = %x;LEM_BOOT_OPTION_ATTRIBUTE = %x \n",SubClassCode,*Temp));
                    }
                }
            }
        }
    }
    
    LEM_DEBUG (( DEBUG_INFO, "[LSPO] ClassifyBootOptionByHandle LEM_BOOT_OPTION_ATTRIBUTE %x \n", *((UINT16 *)(Temp))));
    
#if defined LEM_USB_ETHERNET_SHOW_ON_NETWORK && LEM_USB_ETHERNET_SHOW_ON_NETWORK
//    if(Temp->LEM_NETWORK)   //debug
    if(Temp->LEM_USB && Temp->LEM_MACADDR)
    {
        *Type = LEM_USBNetwork;
        *Index = UsbNetworkIndex++;
        
        LEM_DEBUG (( DEBUG_INFO, "  LEM_USBNetwork Index %x \n", *Index));
        
        return EFI_SUCCESS;
    }
#endif
    
	//1.HANDLE USB
	if(Temp->LEM_USB && (Temp->LEM_HARDDISK || Temp->LEM_CDROM ))
	{
		if(Temp->LEM_CDROM)
		{
			*Type = LEM_USBCdrom;
			*Index = UsbCdromIndex;	
			UsbCdromIndex++;
			return EFI_SUCCESS;					
		}

#if defined LEM_USBKEY_USBFLOPPY_GROUP_SUPPORT && LEM_USBKEY_USBFLOPPY_GROUP_SUPPORT
		if(Temp->LEM_HARDDISK)
		{
			Status = pBS->HandleProtocol(PhysicalHandle,&gEfiBlockIoProtocolGuid,&BlkIo);
		    if(EFI_ERROR(Status))//DEFAULT
		    {
				*Type = LEM_USBHarddisk;
				*Index = UsbHarddiskIndex;	
		    	UsbHarddiskIndex++;
				return EFI_SUCCESS;					
		    }
			
		    SizeInMb = MultU64x32(BlkIo->Media->LastBlock + 1, BlkIo->Media->BlockSize);
		    SizeInMb = DivU64x32(SizeInMb, 0x100000); //0x100000 = 1024*1024

	        if (SizeInMb <= USBFLOPPY_RANGE_SIZE)
	        {
				*Type = LEM_USBFloppy;
				*Index = UsbFloppyIndex;
				UsbFloppyIndex++;
				return EFI_SUCCESS;					
	        }
	        else if (SizeInMb <= USBKEY_RANGE_SIZE )
	        {
				*Type = LEM_USBKey;
				*Index = UsbKeyIndex;
				UsbKeyIndex++;
				return EFI_SUCCESS;					
	        }
	        else
	        {
	    		*Type = LEM_USBHarddisk;
	    		*Index = UsbHarddiskIndex;
	        	UsbHarddiskIndex++;
	    		return EFI_SUCCESS;					
	        }
		}
#endif
		
        *Type = LEM_USBHarddisk;
        *Index = UsbHarddiskIndex;
        UsbHarddiskIndex++;
        return EFI_SUCCESS; 
	}
	//USB FDD maybe have no HARDDISK DevicePath
	if(Temp->LEM_USB)
    {
#if defined LEM_USBKEY_USBFLOPPY_GROUP_SUPPORT && LEM_USBKEY_USBFLOPPY_GROUP_SUPPORT
        SizeInMb = 0;
        Status = pBS->HandleProtocol(PhysicalHandle, &gEfiBlockIoProtocolGuid, &BlkIo);
        LEM_DEBUG (( DEBUG_INFO, "  HandleProtocol %r \n", Status));
        if(EFI_ERROR(Status))//DEFAULT
        {
            *Type = LEM_USBHarddisk;
            *Index = UsbHarddiskIndex;
            UsbHarddiskIndex++;
            return EFI_SUCCESS; 
        }
        
        if(!EFI_ERROR(Status)){
            SizeInMb = MultU64x32(BlkIo->Media->LastBlock + 1, BlkIo->Media->BlockSize);
            SizeInMb = DivU64x32(SizeInMb, 0x100000); //0x100000 = 1024*1024
        }
        
        if (SizeInMb <= USBFLOPPY_RANGE_SIZE)
        {
            *Type = LEM_USBFloppy;
            *Index = UsbFloppyIndex;
            UsbFloppyIndex++;
            return EFI_SUCCESS;                 
        }
        else if (SizeInMb <= USBKEY_RANGE_SIZE )
        {
            *Type = LEM_USBKey;
            *Index = UsbKeyIndex;
            UsbKeyIndex++;
            return EFI_SUCCESS;                 
        }
        else
        {
            *Type = LEM_USBHarddisk;
            *Index = UsbHarddiskIndex;
            UsbHarddiskIndex++;
            return EFI_SUCCESS;                 
        }
#endif
        
        *Type = LEM_USBHarddisk;
        *Index = UsbHarddiskIndex;
        UsbHarddiskIndex++;
        return EFI_SUCCESS; 
    }
	
	//2.HANDLE SATA
    if((Temp->LEM_IDE || Temp->LEM_AHCI || Temp->LEM_CDROM/*|| Temp->LEM_RAID*/) && !Temp->LEM_NVME)
    {
        for(i=0;i<SETUP_MAX_HDD_NUMBER;i++)
        {
            if((UINTN)PhysicalHandle == pSataPortPhysicalHandle[i])
            {
                //if(Temp->LEM_RAID){
                //    *Type = LEM_Intervolume;
                //    *Index = InterVolumeIndex;
                //    InterVolumeIndex++;
                //    return EFI_SUCCESS;
                //}else{
                    *Type = LEM_Sata;
                    *Index = i;
                    return EFI_SUCCESS;
                //}
            }
        }
    }
    
    if(Temp->LEM_RAID && (PciIo != NULL) && (!Temp->LEM_NVME))
    {
        Status = PciIo->Pci.Read (PciIo,
                EfiPciIoWidthUint32,
                PCI_VID,
                1,
                &DidVid);
        if(!EFI_ERROR(Status) && LemHddPortOverrideProtocol != NULL){
            LEM_DEBUG (( DEBUG_VERBOSE, "  DidVid = %x \n",DidVid));
            Status = LemHddPortOverrideProtocol->ReadMaxSataPortNum(&MaxPrintedPortNum);
            LEM_DEBUG (( DEBUG_VERBOSE, "  ReadMaxSataPortNum %r MaxPrintedPortNum %x \n",Status, MaxPrintedPortNum));
            if(MaxPrintedPortNum){
                for(Temp8=0;Temp8<MaxPrintedPortNum;Temp8++){
                    Status = LemHddPortOverrideProtocol->ReadSataContollerDIDVID(LEM_SATA_MODE_RAID, Temp8, &VID, &DID);
                    LEM_DEBUG (( DEBUG_VERBOSE, "  ReadSataContollerDIDVID %r VID %x DID %x \n",Status, VID, DID));
                    if(!EFI_ERROR(Status)){
                        if((VID == (UINT16)DidVid) && (DID == (UINT16)(DidVid >>16))){
                            *Type = LEM_Intervolume;
                            *Index = InterVolumeIndex;
                            InterVolumeIndex++;
                            return EFI_SUCCESS;
                        }
                    }
                }
            }
        }
    }
    
	//3.HANDLE NETWORK
	if(Temp->LEM_NETWORK && Temp->LEM_IPV6) 
		return EFI_NOT_FOUND;
	if(Temp->LEM_NETWORK && Temp->LEM_IPV4)
	{
		Status = PciIo->Pci.Read (PciIo,
		                          EfiPciIoWidthUint32,
		                          PCI_VID,
		                          1,
		                          &DidVid);
		if(EFI_ERROR(Status))  return Status;
		
		if(QueryNetworkBootOptionNumber(Bus, Dev, Func, &TempBootOptionNumber, Type, Index))
		    return EFI_SUCCESS;
        
		TempLanPcieAddr = (UINT32)((Bus << 16) | (Dev << 8) | (Func));
		
    	for(i=0;i<pLEMOnBoardLanCount;i++)
    	{
    		if(LEMOnBoardLanID[i] == 0xffffffff)  break;
    		if(LEMOnBoardLanID[i] == DidVid)
    		{ 
    			*Type = LEM_OnBoardNetwork;
    			*Index = OnBoardNetworkIndex;
    			RecordNetworkBootOption(Bus, Dev, Func, BootOption->BootOptionNumber, *Type, *Index);
    			OnBoardNetworkIndex++;
    			return EFI_SUCCESS;					
    		}
    	}
		
		//If network on pcie solt,it should be off board network
		for(Dlink = gLEMPcieSlotConfigList.pHead; Dlink != NULL; Dlink = Dlink->pNext)
        {
            pPcieSlotConfig = OUTTER(Dlink, Link, LEM_PCIE_SLOT_CONFIG);
            
            if(pPcieSlotConfig->SlotNum == 0xff) break;
            if((pPcieSlotConfig->SecondaryBus == 0xff) && (pPcieSlotConfig->SubordinateBus == 0xff)) continue;
            
            if((Bus >= pPcieSlotConfig->SecondaryBus) && (Bus <= pPcieSlotConfig->SubordinateBus))
            {
                *Type = LEM_OffBoardNetwork;
                *Index = OffBoardNetworkIndex;
                RecordNetworkBootOption(Bus, Dev, Func, BootOption->BootOptionNumber, *Type, *Index);
                OffBoardNetworkIndex++;
                return EFI_SUCCESS; 
            }
            
        }
    	
    	//Avoid someone forget to porting on board network
    	if( (Bus == 0)  && !InOffBoardLanDidVidList(DidVid) )
    	{
            *Type = LEM_OnBoardNetwork;
            *Index = OnBoardNetworkIndex;
            RecordNetworkBootOption(Bus, Dev, Func, BootOption->BootOptionNumber, *Type, *Index);
            OnBoardNetworkIndex++;
            return EFI_SUCCESS;
    	}
    	else
    	{
    	   *Type = LEM_OffBoardNetwork;
           *Index = OffBoardNetworkIndex;
           RecordNetworkBootOption(Bus, Dev, Func, BootOption->BootOptionNumber, *Type, *Index);
           OffBoardNetworkIndex++;
           return EFI_SUCCESS;
    	}
	}
    
    //4.HANDLE PCIE SLOT
    if(Temp->LEM_NVME || ((Bus != 0) && (Bus != 0xff)))
    {
        if(PcieSlotNvmeBootInfoExist(PhysicalHandle, Type, Index, (UINT32)Bus, (UINT32)Dev, (UINT32)Func))
            return EFI_SUCCESS;
        
		for(Dlink = gLEMPcieSlotConfigList.pHead; Dlink != NULL; Dlink = Dlink->pNext)
        {
            pPcieSlotConfig = OUTTER(Dlink, Link, LEM_PCIE_SLOT_CONFIG);
            
			if(pPcieSlotConfig->SlotNum == 0xff) break;
			if((pPcieSlotConfig->SecondaryBus == 0xff) && (pPcieSlotConfig->SubordinateBus == 0xff)) continue;
            
			if((Bus >= pPcieSlotConfig->SecondaryBus) && (Bus <= pPcieSlotConfig->SubordinateBus))
			{
				switch(pPcieSlotConfig->SlotNum)
				{
				case 0:
                    *Index = PcieSlot0Index++;
                    break;
				case 1:
					*Index = PcieSlot1Index++;
					break;
				case 2:
					*Index = PcieSlot2Index++;
					break;
				case 3:
					*Index = PcieSlot3Index++;
					break;
				case 4:
					*Index = PcieSlot4Index++;
					break;
				case 5:
					*Index = PcieSlot5Index++;
					break;
				case 6:
					*Index = PcieSlot6Index++;
					break;
				case 7:
					*Index = PcieSlot7Index++;
					break;
				case 8:
					*Index = PcieSlot8Index++;
					break;
				case 9:
                    *Index = PcieSlot9Index++;
                    break;
                case 10:
                    *Index = PcieSlot10Index++;
                    break;
                case 11:
                    *Index = PcieSlot11Index++;
                    break;
                case 12:
                    *Index = PcieSlot12Index++;
                    break;
                case 13:
                    *Index = PcieSlot13Index++;
                    break;
                case 14:
                    *Index = PcieSlot14Index++;
                    break;
                case 15:
                    *Index = PcieSlot15Index++;
                    break;
                case 16:
                    *Index = PcieSlot16Index++;
                    break;
                case 17:
                    *Index = PcieSlot17Index++;
                    break;
                case 18:
                    *Index = PcieSlot18Index++;
                    break;
                case 19:
                    *Index = PcieSlot19Index++;
                    break;
                case 20:
                    *Index = PcieSlot20Index++;
                    break;
                case 21:
                    *Index = PcieSlot21Index++;
                    break;
                case 22:
                    *Index = PcieSlot22Index++;
                    break;
                case 23:
                    *Index = PcieSlot23Index++;
                    break;
                case 24:
                    *Index = PcieSlot24Index++;
                    break;
                case 25:
                    *Index = PcieSlot25Index++;
                    break;
                case 26:
                    *Index = PcieSlot26Index++;
                    break;
                case 27:
                    *Index = PcieSlot27Index++;
                    break;
                case 28:
                    *Index = PcieSlot28Index++;
                    break;
                case 29:
                    *Index = PcieSlot29Index++;
                    break;
                case 30:
                    *Index = PcieSlot30Index++;
                    break;
                case 31:
                    *Index = PcieSlot31Index++;
                    break;
                    
                default:
                    break;
				}
				*Type = pPcieSlotConfig->SlotNum;
				return EFI_SUCCESS;									
			}
		}	
	}
	
	//VMD
    if(Temp->LEM_VMD)
    {
        *Type = LEM_VMD;
        *Index = VMDIndex++;
        
        return EFI_SUCCESS;
    }
	
	//5.HANDLE Other Device
    *Type = LEM_Others;
    *Index = OthersIndex++;
    
    return EFI_SUCCESS;
}
 
/**
    Procedure:   ClassifyIpvByHandle
    Description:  
    
    @param  LEM_BOOT_OPTION_ATTRIBUTE * Temp
    @param  BOOT_OPTION *BootOption
    @param  UINT16 * Type
    @param  UINT16 * Index, 
    @param  UINT16 BootOptionNumber
    
    @retval  
**/
EFI_STATUS 
ClassifyIpvByHandle(BOOT_OPTION *BootOption,LEM_BOOT_OPTION_ATTRIBUTE * Temp,UINT16 * Type ,UINT16 * Index)
{
	EFI_STATUS  					Status = EFI_SUCCESS;
	UINT16      					i, TempBootOptionNumber = 0xffff;
	UINT32                          DidVid=0;
	UINTN                           Seg = 0xff,Bus = 0xff,Dev = 0xff,Func = 0xff;
	EFI_HANDLE  					DevHandle;
	EFI_BLOCK_IO_PROTOCOL           *BlkIo = NULL;
	EFI_PCI_IO_PROTOCOL             *PciIo = NULL;
	EFI_DEVICE_PATH_PROTOCOL        *DevicePath=NULL;

	DevicePath = BootOption->FilePathList;

	//Locate PciIo
    Status = pBS->LocateDevicePath (&gEfiPciIoProtocolGuid,&DevicePath,&DevHandle);	
	Status = pBS->HandleProtocol(DevHandle,&gEfiPciIoProtocolGuid,&PciIo);	
	if(!EFI_ERROR(Status))
		Status = PciIo->GetLocation(PciIo, &Seg, &Bus, &Dev, &Func);
			
	//3.HANDLE NETWORK
	if(Temp->LEM_NETWORK && Temp->LEM_IPV4) 
		return EFI_NOT_FOUND;
	if(Temp->LEM_NETWORK && Temp->LEM_IPV6)
	{
		Status = PciIo->Pci.Read (PciIo,
		                          EfiPciIoWidthUint32,
		                          PCI_VID,
		                          1,
		                          &DidVid);
		if(EFI_ERROR(Status))  return Status;
		
		if(QueryNetworkBootOptionNumber(Bus, Dev, Func, &TempBootOptionNumber, Type, Index))
		    return EFI_SUCCESS;
		
		TempLanPcieAddr = (UINT32)((Bus << 16) | (Dev << 8) | (Func));
		
    	for(i=0;i<pLEMOnBoardLanCount;i++){
    		if(LEMOnBoardLanID[i] == 0xffffffff)  break;
    		if(LEMOnBoardLanID[i] == DidVid)
    		{ 
    			*Type = LEM_OnBoardNetwork;
    			*Index = OnBoardNetworkIndex;
    			RecordNetworkBootOption(Bus, Dev, Func, BootOption->BootOptionNumber, *Type, *Index);
    			OnBoardNetworkIndex++;
    			return EFI_SUCCESS;
    		}
    	}
    	
    	//Avoid someone forget to porting on board network
        if( (Bus == 0)  && !InOffBoardLanDidVidList(DidVid) )
        {
            *Type = LEM_OnBoardNetwork;
            *Index = OnBoardNetworkIndex;
            RecordNetworkBootOption(Bus, Dev, Func, BootOption->BootOptionNumber, *Type, *Index);
            OnBoardNetworkIndex++;
            return EFI_SUCCESS;
        }
        else
        {
            *Type = LEM_OffBoardNetwork;
            *Index = OffBoardNetworkIndex;
            RecordNetworkBootOption(Bus, Dev, Func, BootOption->BootOptionNumber, *Type, *Index);
            OffBoardNetworkIndex++;
            return EFI_SUCCESS;
        }
	}
	
	return EFI_NOT_FOUND;
}
 
/**
    Procedure:   HandleCdromInRstMode
    Description:  ollect All Info About boot option
    
    @param  EFI_HANDLE       ImageHandle,
    @param  EFI_SYSTEM_TABLE *SystemTable
    
    @retval  
**/
EFI_STATUS
HandleCdromInRstMode()
{
    EFI_STATUS                      Status;
    DLINK                           *Link =NULL;
    BOOT_OPTION                     *Option =NULL;  
    LEM_BOOT_DEVICE_INFO_STRUCT     *TempNode = NULL,*pHeader = NULL,*pElement = NULL;  
    EFI_GUID                        gEfiLEMSataPortOverrideProtocolGuid = EFI_LEM_SATAPORT_OVERRIDE_PROTOCOL_GUID;
    LEM_SATA_PORT_OVERRIDE_PROTOCOL *LemHddPortOverrideProtocol = NULL;
    UINT16                          *SaveOption = NULL;
    CHAR16                          *String = NULL;
    UINT8                           i = 0;
    EFI_PCI_IO_PROTOCOL             *PciIo = NULL;
    EFI_HANDLE                      DevHandle;
    UINT32                          DidVid = 0xffffffff; 
    
    Status = pBS->LocateProtocol(&gEfiLEMSataPortOverrideProtocolGuid,NULL, &LemHddPortOverrideProtocol);
    if(EFI_ERROR(Status))   return Status;
    
	Status = pBS->AllocatePool(EfiBootServicesData, 100*sizeof(UINT16), &String);
	if(EFI_ERROR(Status))   return Status;

	LEM_DEBUG (( DEBUG_VERBOSE, "******HandleCdromInRstMode start ****** \n"));
	
    FOR_EACH_BOOT_OPTION(BootOptionList,Link,Option)
    {
        if(IfNeedSkipThisBootOption(Option->BootOptionNumber)) 
            continue;
        if(IsBootOptionHidden(Option)) continue;
        if(!IsLegacyBootOption(Option))
        {   
            EFI_STATUS                Status = EFI_SUCCESS;
            EFI_DEVICE_PATH_PROTOCOL  *Dp = NULL;
            UINT8                     HbaPortNumber = 0xff;
            UINT8                     PrintPort = 0xff;
            UINT8                     x = 0;
            BOOLEAN                   IsCD = FALSE;
			
            Dp = Option->FilePathList;
            
            LEM_DEBUG (( DEBUG_VERBOSE, "  this device is %S \n",Option->Description));
            //Defense 
            i = 0;
            while(!IsDevicePathEnd(Dp))
            {
                //Defense
                i++;
                if(i > 10)  break;
                
                 if(Dp->Type == 0x04 && Dp->SubType == 0x2)
                 {
                     IsCD = TRUE;
                     break;
                 }                

                 Dp = NextDevicePathNode( Dp );
            }
            if(!IsCD) continue;
            
            Dp = Option->FilePathList;
            
            Status = pBS->LocateDevicePath (&gEfiPciIoProtocolGuid,&Dp,&DevHandle);
            if(!EFI_ERROR(Status)){
                Status = pBS->HandleProtocol(DevHandle,&gEfiPciIoProtocolGuid,&PciIo);
                if(!EFI_ERROR(Status)){
                    Status = PciIo->Pci.Read(PciIo,
                            EfiPciIoWidthUint32,
                            PCI_VID,
                            1,
                            &DidVid);
                }
            }
            //Defense 
            i = 0;
            while(!IsDevicePathEnd(Dp))
            {
                LEM_DEBUG (( DEBUG_VERBOSE, "  002 ByDp Dp->Type = %x Dp->SubType = %x \n",Dp->Type,Dp->SubType));
                
                i++;
                if(i > 10)  break;
                 if(Dp->Type == 0x03 && Dp->SubType == 0x12)
                 {
                     LEM_DEBUG (( DEBUG_VERBOSE, "  HBAPortNumber = %x PortMultiplierPortNumber = %x \n",((SATA_DEVICE_PATH *)Dp)->HBAPortNumber,((SATA_DEVICE_PATH *)Dp)->PortMultiplierPortNumber));
                     if(((SATA_DEVICE_PATH *)Dp)->PortMultiplierPortNumber == 0x8000)
                     {
                         HbaPortNumber = (UINT8)((SATA_DEVICE_PATH *)Dp)->HBAPortNumber;
                         break;
                     }
                 }                

                 Dp = NextDevicePathNode( Dp );
            }
            
            if(HbaPortNumber != 0xff)
            {
                for(x = 0; x < 0x1f ; x++,HbaPortNumber >>= 0x1)
                    if(HbaPortNumber & 0x1) break;
                LEM_DEBUG (( DEBUG_VERBOSE, "  %x --> %x \n",x,PrintPort));
                Status = LemHddPortOverrideProtocol->ReadPrintedPortNum(LEM_SATA_MODE_RAID,DidVid,x,&PrintPort);
                LEM_DEBUG (( DEBUG_VERBOSE, "  %x --> %x \n",x,PrintPort));
                if(EFI_ERROR(Status)) continue;
                
                Status = gCollectBootInfoProtocol->GetBootInfoByType(LEM_Sata, PrintPort, &TempNode);
                if(!EFI_ERROR(Status))
                {
                    pHeader = TempNode;
                    
                    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(LEM_BOOT_DEVICE_INFO_STRUCT), &pElement);
                    pBS->SetMem(pElement,sizeof(LEM_BOOT_DEVICE_INFO_STRUCT),0);
                    pElement->Next = NULL;
                    pElement->DriverName = NULL;
                    pElement->BbsIndex = 0xffff;
                    pElement->BootOptionNumber = Option->BootOptionNumber;
                    
                    Status = pBS->AllocatePool(EfiBootServicesData, (Wcslen(Option->Description)+1)*sizeof(UINT16), &pElement->Description);                   
                    pBS->CopyMem(pElement->Description,Option->Description,(Wcslen(Option->Description)+1)*sizeof(UINT16)); 
                    
                    pHeader->Next = pElement;         
                    pHeader = pHeader->Next;
                    
                    //Save this boot option to list for skip it in uefi part
                    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(UINT16), &SaveOption);
                    pBS->SetMem(SaveOption,sizeof(UINT16),0);
                }  
                else
                {
                    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(LEM_BOOT_DEVICE_INFO_STRUCT), &pElement);
                    pBS->SetMem(pElement,sizeof(LEM_BOOT_DEVICE_INFO_STRUCT),0);
                    
                    pElement->Next = NULL;
                    pElement->BbsIndex = 0xffff;
                    pElement->BootOptionNumber = Option->BootOptionNumber;
                    
                    Status = pBS->AllocatePool(EfiBootServicesData, (Wcslen(Option->Description)+1)*sizeof(UINT16), &pElement->Description);                   
                    pBS->CopyMem(pElement->Description, Option->Description, (Wcslen(Option->Description)+1)*sizeof(UINT16)); 
                    
                    LEM_DEBUG (( DEBUG_VERBOSE, "  Description : %S \n",pElement->Description));
                    
                    pBS->SetMem(String, 100, 0);
                    for(i = 0; i < Wcslen(pElement->Description); i++)
                        String[i]=pElement->Description[i];
                    String[i] = (CHAR16)'\0';
                    RemoveUefiFromString(String);
                    Status = pBS->AllocatePool(EfiBootServicesData, (Wcslen(String)+1)*sizeof(UINT16), &pElement->DriverName);
                    pBS->CopyMem(pElement->DriverName, String, (Wcslen(String)+1)*sizeof(CHAR16));
                    
                    LEM_DEBUG (( DEBUG_VERBOSE, "  DriverName : %S \n",pElement->DriverName));
                    
                    Status = gCollectBootInfoProtocol->AddBootInfo(LEM_Sata, PrintPort, pElement); 
                }
            }
        }
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE, "******HandleCdromInRstMode end ****** \n"));
    
    if(String) {
        pBS->FreePool(String);
        String = NULL;
    }
    return Status;
}
 
/**
    Procedure:   RemovePxInDescription
    Description: Remove L"P0: ", L"P1: ", L"P2: " ... in BootOption->Description
    
    @param BOOT_OPTION *BootOption
    
    @retval  
**/
void 
RemovePxInDescription(BOOT_OPTION *BootOption)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    CHAR16                          *PxDesc = L"P0: ";
    CHAR16                          *Str0 = L"0";
    CHAR16                          *PxDescMem = NULL;
    CHAR16                          *Description = NULL;
    UINTN                           PxDescLength = 0;
    UINTN                           OptionDescLength = 0;
    
    
    PxDescLength = Wcslen(PxDesc);
    OptionDescLength = Wcslen(BootOption->Description);
    
    if(OptionDescLength > PxDescLength){
        
        if(L'P' != BootOption->Description[0]) //L'P'
            return;
        
        Status = pBS->AllocatePool(EfiBootServicesData, (PxDescLength + 1) * sizeof(CHAR16), &PxDescMem);
        pBS->SetMem(PxDescMem, (PxDescLength + 1) * sizeof(CHAR16), 0);
        
        pBS->CopyMem(PxDescMem, PxDesc, (PxDescLength * sizeof(CHAR16)));
        //override L"0" L"1" L"2" ...
        pBS->CopyMem(&PxDescMem[1], &BootOption->Description[1], Wcslen(Str0));
        
        if(!MemCmp(BootOption->Description, PxDescMem, (PxDescLength * sizeof(CHAR16)))){  //the same
            
            Status = pBS->AllocatePool(EfiBootServicesData, (OptionDescLength + 1) * sizeof(CHAR16), &Description);
            pBS->SetMem(Description, (OptionDescLength + 1) * sizeof(CHAR16), 0);
            
            pBS->CopyMem(Description, &BootOption->Description[PxDescLength], (OptionDescLength - PxDescLength) * sizeof(CHAR16));
            pBS->CopyMem(BootOption->Description, Description, (Wcslen(Description)+1)*sizeof(CHAR16));
            
            if(Description) pBS->FreePool(Description);
        }
        
        if(PxDescMem) pBS->FreePool(PxDescMem);
    }
    
    return;
}
 
/**
    Procedure:   AdjustIPxDescription
    Description:  
    
    @param BOOT_OPTION *BootOption
    
    @retval  
**/
void 
AdjustIPxDescription(BOOT_OPTION *BootOption)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    
    CHAR16*                         OrgIPxDesc[] = {
                                        L"UEFI: PXE IP4",
                                        L"UEFI: PXE IP6",
                                        
                                        L"UEFI: HTTP IP4",
                                        L"UEFI: HTTP IP6",
                                        
                                        NULL
                                    };
    UINTN                           OrgIPxDescLength = 0;
    
    CHAR16*                         ModIPxDesc[] = {
                                        L"UEFI: PXE IPV4",
                                        L"UEFI: PXE IPV6",
                                        
                                        L"UEFI: HTTP IPV4",
                                        L"UEFI: HTTP IPV6",
                                        
                                        NULL
                                    };
    UINTN                           ModIPxDescLength = 0;
    
    CHAR16                          *IPxDescMem = NULL;
    UINTN                           OptionDescLength = 0;
    UINT8                           i = 0;
    
    
    for(i=0;;i++){
        if(OrgIPxDesc[i] == NULL) break;
        
        OrgIPxDescLength = Wcslen(OrgIPxDesc[i]);
        ModIPxDescLength = Wcslen(ModIPxDesc[i]);
        OptionDescLength = Wcslen(BootOption->Description);
        
        if(OptionDescLength > OrgIPxDescLength){
            if(!MemCmp(BootOption->Description, OrgIPxDesc[i], (OrgIPxDescLength * sizeof(CHAR16)))){  //the same
                // + L"V" + null terminal
                Status = pBS->AllocatePool(EfiBootServicesData, (OptionDescLength + 2) * sizeof(CHAR16), &IPxDescMem);
                pBS->SetMem(IPxDescMem, (OptionDescLength + 2) * sizeof(CHAR16), 0);
                
                pBS->CopyMem(IPxDescMem, ModIPxDesc[i], (ModIPxDescLength * sizeof(CHAR16)));
                pBS->CopyMem(&IPxDescMem[ModIPxDescLength], &BootOption->Description[OrgIPxDescLength], (OptionDescLength - OrgIPxDescLength) * sizeof(CHAR16));
                
                if(BootOption->Description) pBS->FreePool(BootOption->Description);
                
                BootOption->Description = IPxDescMem;
            }
        }
    }
    
    return;
}

/**
    UpdateUsbEthernetBootOption
    
    @param UINT8  ActionType,
        0 - Append
        1 - Add
        2 - Undefine
    @param UINT16 DeviceType,
    @param UINT16 Index,
    @param BOOT_OPTION *BootOption,
    @param LEM_BOOT_OPTION_ATTRIBUTE *Attribute
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
UpdateUsbEthernetBootOption(
    UINT8  ActionType,
    UINT16 DeviceType,
    UINT16 Index,
    BOOT_OPTION *BootOption,
    LEM_BOOT_OPTION_ATTRIBUTE *Attribute
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    UINT16                          i = 0;
    LEM_BOOT_DEVICE_INFO_STRUCT     *TempNode = NULL, *pElement = NULL;
    BOOLEAN                         TempNodeExist = TRUE;
    EFI_DEVICE_PATH_PROTOCOL        *Dp = NULL;
    UINT16                          DevicePathNodeNumber = 0;
    MAC_ADDR_DEVICE_PATH            *sMacAddDp = NULL;
    BOOLEAN                         FreepElement = TRUE;
    LEM_BOOT_INFO_STRUCT            *BootInfo = NULL;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] UpdateUsbEthernetBootOption entry \n"));
    
    //Create New One
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(LEM_BOOT_DEVICE_INFO_STRUCT), &pElement);
    pBS->SetMem(pElement, sizeof(LEM_BOOT_DEVICE_INFO_STRUCT), 0);
    
    pElement->DeviceName = NULL;
    pElement->DriverName = NULL;
    pElement->BbsIndex = 0xffff;    //init default
    pElement->BootOptionNumber = BootOption->BootOptionNumber;
    pBS->CopyMem(&pElement->BootOptionAttribute, Attribute, sizeof(LEM_BOOT_OPTION_ATTRIBUTE));
    pElement->PhysicalHandle = BootOption->DeviceHandle;
    
    Dp = BootOption->FilePathList;
    if(Dp != NULL)
    {
        while(!IsDevicePathEnd(Dp))
        {
            DevicePathNodeNumber += 1;
            LEM_DEBUG (( DEBUG_VERBOSE, "  ByDp Dp->Type %x Dp->SubType %x DevicePathNodeNumber %x \n",Dp->Type, Dp->SubType, DevicePathNodeNumber));
            
            if( DevicePathNodeNumber > DevicePathNodeMaxNumber)
            {
                LEM_DEBUG (( DEBUG_VERBOSE, "  error ! DevicePathNodeNumber %x, DevicePathNodeMaxNumber %x \n",DevicePathNodeNumber, DevicePathNodeMaxNumber));
                break;
            }
            
            if ((Dp->Type == MESSAGING_DEVICE_PATH) && (Dp->SubType == MSG_MAC_ADDR_DP))
            {
                sMacAddDp = (MAC_ADDR_DEVICE_PATH *)Dp;
                
                Status = pBS->AllocatePool(EfiBootServicesData, sizeof(EFI_MAC_ADDRESS), &pElement->MacAddress);
                LEM_DEBUG (( DEBUG_VERBOSE, "  AllocatePool %r \n",Status));
                if(EFI_ERROR(Status)) return Status;
                pBS->CopyMem(pElement->MacAddress, sMacAddDp->MacAddress.Addr, sizeof(EFI_MAC_ADDRESS));
                
#if defined(LEM_DEBUG_ENABLE) && LEM_DEBUG_ENABLE
                for(i = 0; i < sizeof(EFI_MAC_ADDRESS); i++)
                {
                    if(i && i%16 == 0) LEM_DEBUG (( DEBUG_VERBOSE, "\n"));
                    
                    LEM_DEBUG (( DEBUG_VERBOSE, "%02x ",pElement->MacAddress[i]));
                }
                
                LEM_DEBUG (( DEBUG_VERBOSE, "\n"));
#endif
            }
            
            Dp = NextDevicePathNode( Dp );
        }
    }
    
    if(!pElement->MacAddress) return EFI_ABORTED;
    
    Status = pBS->AllocatePool(EfiBootServicesData, (Wcslen(BootOption->Description) + 1) * sizeof(UINT16), &pElement->Description);
    pBS->CopyMem(pElement->Description, BootOption->Description, (Wcslen(BootOption->Description)+1)*sizeof(UINT16));
    pElement->Next = NULL;
    
    LEM_DEBUG (( DEBUG_VERBOSE, "  Option = %S \n",pElement->Description));
    
    /**
    0 - Append
    1 - Add
    2 - Undefine
    **/
    switch(ActionType)
    {
        case 0:
        for(i=0;;i++)
        {
            BootInfo = NULL;
            Status = gCollectBootInfoProtocol->GetBootInfo(LEM_USBNetwork, i, &BootInfo);
            LEM_DEBUG (( DEBUG_VERBOSE, "  GetBootInfo LEM_USBNetwork %x = %r \n", i, Status));
            if(EFI_ERROR(Status) || (BootInfo == NULL)) break;
            
            TempNode = (LEM_BOOT_DEVICE_INFO_STRUCT *)BootInfo->Data;
            
            if(!MemCmp( TempNode->MacAddress, pElement->MacAddress, sizeof(EFI_MAC_ADDRESS)))  //the same
            {
                while(TempNode->Next != NULL)
                {
                    TempNode = TempNode->Next;
                }
                
                TempNode->Next = pElement;
                FreepElement = FALSE;
                LEM_DEBUG (( DEBUG_VERBOSE, "  Append done \n"));
                
                break;
            }
        }
        break;
        
        case 1:
        Status = gCollectBootInfoProtocol->AddBootInfo(DeviceType, Index, pElement);
        LEM_DEBUG (( DEBUG_VERBOSE, "  AddBootInfo = %r \n",Status));
        if(!EFI_ERROR(Status)) FreepElement = FALSE;
        break;
        
        default:
        break;
    }
    
    if(FreepElement)
    {
        LEM_DEBUG (( DEBUG_VERBOSE, "  FreepElement \n"));
        
        if(pElement->MacAddress) pBS->FreePool(pElement->MacAddress);
        if(pElement->Description) pBS->FreePool(pElement->Description);
        if(pElement) pBS->FreePool(pElement);
    }
    
    return Status;
}
 
/**
    Procedure:   CollectOptionInfo
    Description:  Collect All Info About boot option
    
    @param  
    
    @retval  
**/
EFI_STATUS
CollectOptionInfo()
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    UINT16                          Type = 0xffff,Index = 0xffff;
    LEM_BOOT_OPTION_ATTRIBUTE       *TempAttribute;
    DLINK                           *Link =NULL;
    BOOT_OPTION                     *Option =NULL;
    LEM_DISK_RELATED_PROTOCOL       *pLemDiskRelatedPortocol = NULL;
    LEM_BOOT_DEVICE_INFO_STRUCT     *Temp = NULL;
    
    LEM_DEBUG (( DEBUG_VERBOSE, " *******CollectOptionInfo entry******** \n"));
    if(gCollectBootInfoProtocol == NULL) return EFI_UNSUPPORTED;
    
    //1. Collect Sata Physical Handle
    Status = CollectSataPhysicalHandle();
    
    //2. Collect PCIE Slot Root Port
    Status = CollectPcieSlotRootPort();
    
    //3. Init Attribute 
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(LEM_BOOT_OPTION_ATTRIBUTE), &TempAttribute);
    
    LemDumpBootOptionList(BootOptionList,"LEM CollectOptionInfo Start");
    
#if defined LEM_USB_ETHERNET_SHOW_ON_NETWORK && LEM_USB_ETHERNET_SHOW_ON_NETWORK
    FOR_EACH_BOOT_OPTION(BootOptionList, Link, Option)
    {
        if(IsBootOptionHidden(Option)) continue;
        if(IfNeedSkipThisBootOption(Option->BootOptionNumber)) continue;
        
        //dependency : USB Ethernet have no legacy boot option
        if(IsLegacyBootOption(Option)) continue;
        
        //init
        pBS->SetMem(TempAttribute,sizeof(LEM_BOOT_OPTION_ATTRIBUTE), 0);
        Type = 0xffff;
        Index = 0xffff;
        TempLanPcieAddr = 0;
        
        Status = ClassifyBootOptionByDp(Option, TempAttribute);
        LEM_DEBUG (( DEBUG_VERBOSE, "  ClassifyBootOptionByDp TempAttribute %x \n",*TempAttribute));
        
        //if not Usb Ethernet
//        if(!TempAttribute->LEM_MACADDR)   //debug
        if(!(TempAttribute->LEM_USB && TempAttribute->LEM_MACADDR))
        {
            LEM_DEBUG (( DEBUG_VERBOSE, "  not Usb Ethernet \n"));
            continue;
        }
        
        //Append
        Status = UpdateUsbEthernetBootOption(0, Type, Index, Option, TempAttribute);
        LEM_DEBUG (( DEBUG_VERBOSE, "  AppendUsbEthernetBootOption %r \n",Status));
        if(!EFI_ERROR(Status)) continue;
        
        Status = ClassifyBootOptionByHandle(Option, TempAttribute, &Type, &Index); 
        LEM_DEBUG (( DEBUG_VERBOSE, "  ClassifyBootOptionByHandle Type %x Index %x \n",Type, Index));
        
        //Add
        Status = UpdateUsbEthernetBootOption(1, Type, Index, Option, TempAttribute);
    }
#endif
    
    //4. Handle Legacy Boot Option
    FOR_EACH_BOOT_OPTION(BootOptionList,Link,Option)
    {
        LEM_DEBUG (( DEBUG_VERBOSE, " ******Handle Legacy Boot Option entry******\n"));
        RemovePxInDescription(Option);
        AdjustIPxDescription(Option);
        
        if(!EFI_ERROR(AddWin8UseDeviceBootOption(Option))) continue;
        if(IsBootOptionHidden(Option)) continue;
        
        if(IsLegacyBootOption(Option))
        {
            //Initialize firstly
            pBS->SetMem(TempAttribute, sizeof(LEM_BOOT_OPTION_ATTRIBUTE), 0);
            Type = 0xffff;
            Index = 0xffff;
            
            if(IfNeedSkipThisBootOption(Option->BootOptionNumber)) 
                continue;
            
            LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] Option Description %S \n",Option->Description));
            Status = ClassifyBootOptionByBBS(Option,TempAttribute);
            LEM_DEBUG (( DEBUG_VERBOSE, "  ClassifyBootOptionByBBS TempAttribute %x \n",*TempAttribute));
            Status = ClassifyBootOptionByIBV(Option,TempAttribute,&Type,&Index,Option->BootOptionNumber);
            LEM_DEBUG (( DEBUG_VERBOSE, "  ClassifyBootOptionByIBV TempAttribute %x Type %x Index %x \n",*TempAttribute,Type,Index));
            if(Type < LEM_Unknown)
                Status = AddLegacyBootOption(Type,Index,Option,TempAttribute);
        }
        LEM_DEBUG (( DEBUG_VERBOSE, "******Handle Legacy Boot Option end******\n"));
    }
    
    //Handle CD-ROM Special
    HandleCdromInRstMode();
    
    //5. Handle Pure UEFI Boot Option
    FOR_EACH_BOOT_OPTION(BootOptionList,Link,Option)
    {
        LEM_DEBUG (( DEBUG_VERBOSE, "\n******Handle Pure UEFI Boot Option entry******\n"));
        if(IsBootOptionHidden(Option)) continue;
        if(IsLegacyBootOption(Option)) continue;
        
        //Initialize firstly
        pBS->SetMem(TempAttribute,sizeof(LEM_BOOT_OPTION_ATTRIBUTE),0);
        Type = 0xffff;
        Index = 0xffff;
        TempLanPcieAddr = 0;
        
        if(IfNeedSkipThisBootOption(Option->BootOptionNumber)) 
            continue;
        
        Status = ClassifyBootOptionByDp(Option,TempAttribute);
        LEM_DEBUG (( DEBUG_VERBOSE, "  ClassifyBootOptionByDp Option %x TempAttribute %x \n",*Option,*TempAttribute));
        Status = ClassifyByBootOptionDispatchProtocol(Option,TempAttribute,&Type,&Index);
        if(EFI_ERROR(Status))
            Status = ClassifyBootOptionByHandle(Option,TempAttribute,&Type,&Index); 
        LEM_DEBUG (( DEBUG_VERBOSE, "  ClassifyBootOptionByDp Type %x Index %x \n",Type,Index));
        
        if(Type < LEM_Unknown)
            Status = AddUefiBootOption(Type,Index,Option,TempAttribute);
        LEM_DEBUG (( DEBUG_VERBOSE, "******Handle Pure UEFI Boot Option end******\n"));
    }
    
    FOR_EACH_BOOT_OPTION(BootOptionList,Link,Option)
    {
        if(IsBootOptionHidden(Option)) continue;
        if(IsLegacyBootOption(Option)) 
            continue;
        if(IfNeedSkipThisBootOption(Option->BootOptionNumber)) 
            continue;
        pBS->SetMem(TempAttribute,sizeof(LEM_BOOT_OPTION_ATTRIBUTE),0);
        Type = 0xffff;
        Index = 0xffff;
        TempLanPcieAddr = 0;
        
        Status = ClassifyBootOptionByDp(Option,TempAttribute);
        
        Status = ClassifyIpvByHandle(Option,TempAttribute,&Type,&Index);
        
        if(Type == LEM_OnBoardNetwork || Type == LEM_OffBoardNetwork)
            Status = AddUefiBootOption(Type,Index,Option,TempAttribute);
    }
    
    
    //TODO 
    //UefiPxeIpv6 is add to Network list and share the first Note legacypxe/UefiPxeIp4 attribute
    //thus not able to identify UefiPxeIpv6, UefiPxeIpv4
    //need find a way to get the correct attribute for each boot option
    
    //update Attribute
    LEM_DEBUG (( DEBUG_VERBOSE, "  Update LBootOption Attribute Start \n"));
    FOR_EACH_BOOT_OPTION(BootOptionList,Link,Option)
    {
        if(IsBootOptionHidden(Option)) continue;
        
        Status = gCollectBootInfoProtocol->GetBootInfoByBootOption(Option->BootOptionNumber, &Temp);
        LEM_DEBUG (( DEBUG_VERBOSE, "  GetBootInfoByBootOption Boot%04x %r \n",Option->BootOptionNumber, Status));
        if(!EFI_ERROR(Status))
        {
            LEM_DEBUG (( DEBUG_VERBOSE, "  Org Attr 01 %x \n",Temp->BootOptionAttribute.LBootOptionAtt));
            
            if(IsLegacyBootOption(Option))
            {
                Status = ClassifyBootOptionByBBS(Option, &Temp->BootOptionAttribute);
            }
            else
            {
                //reset attribute LEM_IPV4, LEM_IPV6, LEM_URI
                if(Temp->BootOptionAttribute.LEM_IPV4 ||
                        Temp->BootOptionAttribute.LEM_IPV6 ||
                        Temp->BootOptionAttribute.LEM_URI)
                {
                    Temp->BootOptionAttribute.LEM_IPV4 = 0;
                    Temp->BootOptionAttribute.LEM_IPV6 = 0;
                    Temp->BootOptionAttribute.LEM_URI = 0;
                    
                    LEM_DEBUG (( DEBUG_VERBOSE, "  Org Attr 02 %x \n",Temp->BootOptionAttribute.LBootOptionAtt));
                }
                
                Status = ClassifyBootOptionByDp(Option, &Temp->BootOptionAttribute);
            }
            
            LEM_DEBUG (( DEBUG_VERBOSE, "  mod Attr %x \n",Temp->BootOptionAttribute.LBootOptionAtt));
        }
    }
    LEM_DEBUG (( DEBUG_VERBOSE, "  Update LBootOption Attribute End \n"));
    LEM_DEBUG (( DEBUG_VERBOSE, " *******CollectOptionInfo entry******* \n"));
    return EFI_SUCCESS;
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
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
