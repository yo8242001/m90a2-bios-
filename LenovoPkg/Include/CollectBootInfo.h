//*****************************************************************************
//*****************************************************************************
//**                                                                         **
//**  (C)Copyright 1985-2019, American Megatrends Software(KunShan) Co.,Ltd  **
//**                                                                         **
//**                           All Rights Reserved.                          **
//**                                                                         **
//**  Room 2101, Building 1, No. 198, Changjiang Middle Road, Kunshan City,  **
//**                          Jiangsu, China 215301                          **
//**                                                                         **
//**                         Phone (86)-512-57360204                         **
//**                                                                         **
//*****************************************************************************
//*****************************************************************************

/** @file
  Interfaces for collecting boot info.
**/

#ifndef __COLLECT_BOOT_INFO_H__
#define __COLLECT_BOOT_INFO_H__

#ifdef __cplusplus
extern "C" {
#endif
/****** DO NOT WRITE UPON THIS LINE *******/
//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------

#pragma pack(push,1)

//gLemBootInfoList lenovo info type defined 
typedef enum {
    LEM_PCIESlot0,
	LEM_PCIESlot1,
	LEM_PCIESlot2,
	LEM_PCIESlot3,
	LEM_PCIESlot4,
	LEM_PCIESlot5,
	LEM_PCIESlot6,
	LEM_PCIESlot7,
	LEM_PCIESlot8,
	LEM_PCIESlot9,
	LEM_PCIESlot10,
	LEM_PCIESlot11,
	LEM_PCIESlot12,
	LEM_PCIESlot13,
	LEM_PCIESlot14,
	LEM_PCIESlot15,
	
    LEM_PCIESlot16,
    LEM_PCIESlot17,
    LEM_PCIESlot18,
    LEM_PCIESlot19,
    LEM_PCIESlot20,
    LEM_PCIESlot21,
    LEM_PCIESlot22,
    LEM_PCIESlot23,
    LEM_PCIESlot24,
    LEM_PCIESlot25,
    LEM_PCIESlot26,
    LEM_PCIESlot27,
    LEM_PCIESlot28,
    LEM_PCIESlot29,
    LEM_PCIESlot30,
    LEM_PCIESlot31,
    
	LEM_USBKey,
	LEM_USBFloppy,
	LEM_USBHarddisk,
	LEM_USBCdrom,
	LEM_Sata,
	LEM_OnBoardNetwork, 
	LEM_OffBoardNetwork,
	LEM_USBNetwork,
	LEM_Network,
	LEM_Intervolume,
    LEM_Win8UseDevice,
    LEM_VMD,
    LEM_PCIESlot,
    LEM_NVME,
    LEM_PcieNvme,
    LEM_RstNvme,
    LEM_VmdNvme,
    LEM_OPAL,
	LEM_Others,
    LEM_Unknown,        //Valid Lenovo Device Type Must Above <LEM_Unknown> !!!
	LEM_HaveFound,
	LEM_SlotName,
    LEM_VMDNVMeName,
	LEM_MaxTypeNumber
};

typedef union{
    UINT32   LBootOptionAtt;
    struct {
        UINT32  LEM_HARDDISK: 1;
        UINT32  LEM_CDROM   : 1;
        UINT32  LEM_FLOPPY  : 1;
        UINT32  LEM_USB     : 1; //bit 4   
        UINT32  LEM_NETWORK : 1;
        UINT32  LEM_SATA    : 1; //legacy not set this bit
        UINT32  LEM_IPV4    : 1;
        UINT32  LEM_IPV6    : 1; //bit 8
        UINT32  LEM_RAID    : 1; 
        UINT32  LEM_AHCI    : 1;
        UINT32  LEM_NVME    : 1;
        UINT32  LEM_IDE     : 1; //bit 12
        UINT32  LEM_VMD     : 1;
        UINT32  LEM_OPTANE  : 1; //SATA Mode == OPTANE Mode
        UINT32  LEM_URI     : 1; //Uniform Resource Identifiers (URI), Refer to RFC 3986 for details on the URI contents.
        UINT32  LEM_MACADDR : 1; //bit 16
//-        UINT32  INTEL_OPTANE_DEVICE: 1;
    };
}LEM_BOOT_OPTION_ATTRIBUTE;

typedef struct _LEM_BOOT_DEVICE_INFO_STRUCT  LEM_BOOT_DEVICE_INFO_STRUCT;
typedef struct _LEM_BOOT_DEVICE_INFO_STRUCT{
	UINT16                           BbsIndex;          //must item, 0xffff as default
	UINT16                           BootOptionNumber;  //must item, 0xffff as default
	EFI_HANDLE                       PhysicalHandle;
	UINT8                            *MacAddress;       //(EFI_MAC_ADDRESS *) //LEM_MACADDR
	LEM_BOOT_OPTION_ATTRIBUTE        BootOptionAttribute;
	CHAR16                           *Description;      //Boot%04x Description
	CHAR16                           *DeviceName;       //Post Screen + Setup System Summary; Device Name
	CHAR16                           *DriverName;       //F12 + Setup boot sequence; Device Title
	VOID                             *ExtendInfo;
	LEM_BOOT_DEVICE_INFO_STRUCT      *Next;
}LEM_BOOT_DEVICE_INFO_STRUCT;

typedef struct _LEM_PCIE_NAME_STRUCT{
	UINT8                            Slot;
	CHAR16                           *Name;
}LEM_PCIE_NAME_STRUCT;

typedef struct _LEM_PCIE_SLOT_CONFIG{
    DLINK   Link;    //the first element
    UINT8   SlotNum;
//    UINT8   SelfDev;
    UINT8   SecondaryBus;
    UINT8   SubordinateBus;    
}LEM_PCIE_SLOT_CONFIG;

typedef struct _MERGE_NETWORK_INFO{
    UINT16 i;
    UINT32 PciAdderss;  
} MERGE_NETWORK_INFO;

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
#pragma pack(pop)

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif

#endif // __COLLECT_BOOT_INFO_H__

//*****************************************************************************
//*****************************************************************************
//**                                                                         **
//**  (C)Copyright 1985-2019, American Megatrends Software(KunShan) Co.,Ltd  **
//**                                                                         **
//**                           All Rights Reserved.                          **
//**                                                                         **
//**  Room 2101, Building 1, No. 198, Changjiang Middle Road, Kunshan City,  **
//**                          Jiangsu, China 215301                          **
//**                                                                         **
//**                         Phone (86)-512-57360204                         **
//**                                                                         **
//*****************************************************************************
//*****************************************************************************
