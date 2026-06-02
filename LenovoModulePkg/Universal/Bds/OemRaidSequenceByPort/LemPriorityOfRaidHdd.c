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

//*************************************************************************
// $Header:LenovoPkg\Universal\OemExBootOrder\LemPriorityOfRaidHdd.c  2015/07/17 15:42:37 IvanHu$
//
// $Revision:1 $
//
// $Date: 2015/07/17 15:42:37 $
//*************************************************************************
// Revision History
// ----------------
//
// 1. 2015/07/17 15:42:37 IvanHu
//   Initial Version.
//
//*************************************************************************
//<AMI_FHDR_START>
//
// Name:  LemPriorityOfRaidHdd.c
//
// Description:	 Creat Variable about RAID HDD boot sequence for OEMBootOrder.c 
//             
//
//<AMI_FHDR_END>
//*************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "Token.h"
#include <BootOptions.h>
#include "OemRaidDiskInfo.h"
#include "LemPriorityOfRaidHdd.h"
#include "Protocol\LEMSataPortOverrideProtocol.h"

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern VOID SortList(DLIST *List, COMPARE_FUNCTION Compare) ;
extern INT32 ComparePriorityThenBootOptionNumber(DLINK *Link1, DLINK *Link2) ;
extern EFI_HANDLE GetPhysicalBlockIoHandle(EFI_HANDLE BlockIoHandle) ;

EFI_DEVICE_PATH_PROTOCOL* _DiscoverPartition(EFI_DEVICE_PATH_PROTOCOL *DevicePath);

EFI_GUID gRaidDiskInfoProtocolGuid = OEM_RAID_DISK_INFO_DRIVER_GUID ;
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
LEM_RAID_CONFIG_TAB  gRaidConfigTabVar; //default 0xFF

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
VOID
UpdateRaidConfig(
    UINT16  PortNum,
    UINT16  BootOption,
    UINT16  BBSNumber,
    UINT32  ControllerDIDVID,
    BOOLEAN IsLegacy
);

/**
    Check if CSM ON/OFF

    @param 
    
    @retval BOOLEAN
    
**/
BOOLEAN
IsLegacyMode()
{
#if defined CSM_SUPPORT && CSM_SUPPORT == 1
    EFI_GUID        gEfiSetupGuid = SETUP_GUID;
    UINTN           VariableSize = sizeof(SETUP_DATA);
    SETUP_DATA      SetupData;
    EFI_STATUS      Status = EFI_SUCCESS;

    Status = pRS->GetVariable(
        L"Setup",
        &gEfiSetupGuid,
        NULL,
        &VariableSize,
        &SetupData
    );
    if(!EFI_ERROR(Status)){
        if (SetupData.CsmSupport== 1)  return TRUE ;
    }
#endif
	return FALSE;
}

/**
    Check HBA Port match SATA_DISK_INFO PortNumber

    @param EFI_HANDLE Handle,
    @param UINT8 Port,
    @param UINT32 * DidVid ,
    @param UINT16  BootOption,
    @param UINT16  BBSNumber
    
    @retval BOOLEAN
    
**/
BOOLEAN 
CheckPortMatchByRaidDiskInfo( EFI_HANDLE Handle, UINT32 * DidVid ,UINT16  BootOption, UINT16  BBSNumber)
{
    EFI_STATUS          Status;    
    UINT16              j;
    OEM_RAID_DISK_INFO  *RaidDisk = NULL;
    
    Status = pBS->HandleProtocol(Handle, &gRaidDiskInfoProtocolGuid, &RaidDisk) ;
    if (EFI_ERROR(Status)) return FALSE ;
    
    for (j = 0 ; j < RaidDisk->HandleCount ; j++)
    {
        EFI_DISK_INFO_PROTOCOL *DiskInfo = NULL;
        
        LEM_DEBUG (( DEBUG_VERBOSE,"  DiskInfoHandle[%x] = %x \n",j,RaidDisk->Handle_DidVid[j].DiskInfoHandle));
        
        Status = pBS->HandleProtocol(RaidDisk->Handle_DidVid[j].DiskInfoHandle,
                                     &gEfiDiskInfoProtocolGuid, 
                                     &DiskInfo);
        if (EFI_ERROR(Status)) continue ;
        
        if (((SATA_DISK_INFO *)DiskInfo)->SataDevInterface->PortNumber == 0xFF) continue;
        
            LEM_DEBUG (( DEBUG_VERBOSE,"  RaidDisk->DIDVID[%x] = %lx \n",j,RaidDisk->Handle_DidVid[j].DIDVID));
        *DidVid = RaidDisk->Handle_DidVid[j].DIDVID;
		
        UpdateRaidConfig(((SATA_DISK_INFO *)DiskInfo)->SataDevInterface->PortNumber, BootOption, BBSNumber, *DidVid, IsLegacyMode());
    }
    
    return TRUE;
}

/**
    Update L"RaidConfigTab" Variable

    @param UINT16   PortNum,
    @param UINT16  BootOption,
    @param UINT16  BBSNumber,
    @param UINT32  ControllerDIDVID,
    @param BOOLEAN IsLegacy
    
    @retval VOID
    
**/
VOID
UpdateRaidConfig(
	UINT16 	PortNum,
	UINT16  BootOption, //unique
	UINT16  BBSNumber,
	UINT32  ControllerDIDVID,
	BOOLEAN IsLegacy
)
{
	EFI_STATUS  Status ;
	UINT8  	    i;
    EFI_GUID     gEfiLEMSataPortOverrideProtocolGuid = EFI_LEM_SATAPORT_OVERRIDE_PROTOCOL_GUID;
    LEM_SATA_PORT_OVERRIDE_PROTOCOL *LemHddPortOverrideProtocol = NULL;
    UINT8  PrintPort;
    
    if (LemHddPortOverrideProtocol == NULL){
    	Status = pBS->LocateProtocol(&gEfiLEMSataPortOverrideProtocolGuid,NULL, &LemHddPortOverrideProtocol);
    	if(EFI_ERROR(Status)) return;
    }
    LEM_DEBUG (( DEBUG_VERBOSE,"[Lenovo Boot Sequence] ReadPrintedPortNum111 = %r  DIDVID111=%lx\n",Status,ControllerDIDVID)) ;
    LEM_DEBUG (( DEBUG_VERBOSE,"  ControllerDIDVID %X  \n",(UINT16)(ControllerDIDVID>>16))) ;
    LemHddPortOverrideProtocol->ReadPrintedPortNum(LEM_SATA_MODE_RAID,ControllerDIDVID,(UINT8)PortNum,&PrintPort);
    LEM_DEBUG (( DEBUG_VERBOSE,"  ReadPrintedPortNum =%r  DIDVID=%lx\n",Status,ControllerDIDVID)) ;
    LEM_DEBUG (( DEBUG_VERBOSE,"  UpdateRaidConfig PortNum=%x; PrintPort=%x \n",PortNum,PrintPort )) ;
    LEM_DEBUG (( DEBUG_VERBOSE,"  UpdateRaidConfig %X %X \n",PortNum,PrintPort )) ;
    if(IsLegacy){
		for(i=0;i<MAX_SATAPORT_NUMBER;i++)
		{
			if(
			   ( gRaidConfigTabVar.Port[i].PrintedPort == 0xffff ||
			     ( gRaidConfigTabVar.Port[i].PrintedPort == PrintPort && gRaidConfigTabVar.Port[i].BootOptionNumber == BootOption )
			   )
			   /*&& BBSNumber != 0xffff */
			  ){
				gRaidConfigTabVar.Port[i].PrintedPort = PrintPort;
				gRaidConfigTabVar.Port[i].BBSIndex = BBSNumber;
				gRaidConfigTabVar.Port[i].BootOptionNumber = BootOption;
				break;
			}
		}
	}
	else{
		for(i=0;i<MAX_SATAPORT_NUMBER;i++){
			if(
			   ( gRaidConfigTabVar.Port[i].PrintedPort == 0xffff ||
			     ( gRaidConfigTabVar.Port[i].PrintedPort == PrintPort && gRaidConfigTabVar.Port[i].BootOptionNumber == BootOption ) ) &&
			   BBSNumber == 0xffff 
			  ){
				gRaidConfigTabVar.Port[i].PrintedPort = PrintPort;
				gRaidConfigTabVar.Port[i].BootOptionNumber = BBSNumber;
				gRaidConfigTabVar.Port[i].BootOptionNumber = BootOption;
				break;
			}
		}
	}
}

/**
    Adjust RAID HDD as LEM Priority

    @param 
    
    @retval VOID
    
**/
VOID 
AdjustLemRaidHddPriority()
{
    EFI_STATUS				            Status;
    UINT8 					            Port = 0;
    UINT16 					            PriIndex = 0, i = 0, j = 0;
    UINT32 					            BasePri = LOWEST_BOOT_OPTION_PRIORITY;
    UINT32                              DIDVID = 0;
    UINT64                              PciAddr = 0;
    BOOLEAN 				            OptionType = TRUE;
    DLINK 					            *Link;
    BOOT_OPTION 			            *Option;
    OEM_RAID_DISK_INFO 	                *Temp = NULL;
    EFI_PCI_IO_PROTOCOL                 *PciIo = NULL;
    EFI_PCI_ROOT_BRIDGE_IO_PROTOCOL     *gPciRootBridgeIo = NULL;
    
    //1.init gRaidConfigTabVar to 0xff 
    MemSet(&gRaidConfigTabVar, sizeof(LEM_RAID_CONFIG_TAB), 0xff);
    
    Status = pBS->LocateProtocol(&gRaidDiskInfoProtocolGuid, NULL, &Temp) ;
    if (EFI_ERROR(Status)) return ;
    
    DUMP_BOOT_OPTION_LIST(BootOptionList,"Before Lenovo Raid Policy");
    
    SortList(BootOptionList, ComparePriorityThenBootOptionNumber);
    
    //legacy Boot Option
    FOR_EACH_BOOT_OPTION(BootOptionList,Link,Option)
    {
        if (IsLegacyBootOption(Option))
        {
        	OEM_RAID_DISK_INFO *RaidDisk = NULL ;
            Status = pBS->HandleProtocol((EFI_HANDLE)Option->BbsEntry->IBV1,
                                         &gRaidDiskInfoProtocolGuid,
                                         &RaidDisk); 
            if (EFI_ERROR(Status)) continue ;
            
            CheckPortMatchByRaidDiskInfo((EFI_HANDLE)Option->BbsEntry->IBV1, &DIDVID, Option->BootOptionNumber, Option->BbsIndex);
        }
    }
    
    //Efi Boot Option
    FOR_EACH_BOOT_OPTION(BootOptionList,Link,Option)
    {
        
        if (!IsLegacyBootOption(Option))
        {
            OEM_RAID_DISK_INFO *RaidDisk = NULL ;
            EFI_HANDLE Handle = GetPhysicalBlockIoHandle(Option->DeviceHandle);
            
            Status = pBS->HandleProtocol(Handle,
                                         &gRaidDiskInfoProtocolGuid,
                                         &RaidDisk); 
            if (EFI_ERROR(Status)) continue ;
            
            CheckPortMatchByRaidDiskInfo(GetPhysicalBlockIoHandle(Option->DeviceHandle), &DIDVID, Option->BootOptionNumber, 0xffff);
        }
    }
    
    for(i=0;i<sizeof(LEM_RAID_CONFIG_TAB)/sizeof(LEM_RAID_CONFIG_STRUC);i++){
        if(gRaidConfigTabVar.Port[i].PrintedPort == 0xFFFF) continue;
        if(gRaidConfigTabVar.Port[i].BootOptionNumber == 0xFFFF) continue;
        
        for(j=i;j<sizeof(LEM_RAID_CONFIG_TAB)/sizeof(LEM_RAID_CONFIG_STRUC);j++){
            if(gRaidConfigTabVar.Port[j].PrintedPort == 0xFFFF) continue;
            if(gRaidConfigTabVar.Port[j].BootOptionNumber == 0xFFFF) continue;
            
            if(gRaidConfigTabVar.Port[i].BootOptionNumber == gRaidConfigTabVar.Port[j].BootOptionNumber){
                if(gRaidConfigTabVar.Port[i].PrintedPort < gRaidConfigTabVar.Port[j].PrintedPort){
                    gRaidConfigTabVar.Port[j].Visible = 0;
                    continue;
                }else if(gRaidConfigTabVar.Port[i].PrintedPort > gRaidConfigTabVar.Port[j].PrintedPort){
                    gRaidConfigTabVar.Port[i].Visible = 0;
                    break;
                }else{
                }
            }
        }
    }
    
    //set variable for oembootorder
    Status = pRS->SetVariable (
    		        RAID_CONFIG_TAB_VAR_NAME,
                    &gLenovoRaidCongigTableGuid,
                    EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                    sizeof (LEM_RAID_CONFIG_TAB),
                    &gRaidConfigTabVar
                    );
        
    DUMP_BOOT_OPTION_LIST(BootOptionList,"After Lenovo Raid Policy");
}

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
