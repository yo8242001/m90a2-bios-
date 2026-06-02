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
#include <LEMHddSecurity.h>
#include <Protocol\PciIo.h>
#include <Protocol\PciRootBridgeIo.h>
#include <protocol\BlockIo.h>
//#include <Protocol\PDiskInfo.h>
//#include <Protocol\PIDEController.h>
#include <Protocol\AmiHddSecurity.h>
#include <Protocol\LEMDiskRelatedProtocol.h>
#include <Protocol\DiskInfo.h>
#include <Protocol\LEMSataPortOverrideProtocol.h>
#include <Protocol\LEMDiskRelatedProtocol.h>
#include <Protocol\PciIo.h>

#if defined IdeBusSrc_SUPPORT && IdeBusSrc_SUPPORT
#include <Protocol\AmiIdeBus.h>
#endif

#include <Pci.h>

#include <CollectBootInfo.h>
#include <Protocol\CollectBootInfoProtocol.h>

#include <GenericVar.h> //LEM_SK_D20150414_ImproveForPurley

#include <LEMCommonDef.h>
//NVMe Password >>
#if LEMNvmeSecurity_SUPPORT
#include <AutoId.h>
#include <AmiDxeLib.h>
// Setup eModule Header
#include <Setup.h>
// For variable access
#include <Guid/GlobalVariable.h>
#include <Library/MemoryAllocationLib.h>
// For HII operations
#include <Library/HiiLib.h>
#include <Protocol/HiiString.h>
#include <Guid/MdeModuleHii.h>
#include <Library/AmiHiiUpdateLib.h>
// For HddSecurity data
#include <Protocol/PciIo.h>
#include <Protocol/BlockIo.h>
#include <HddSecurityCommon.h>
// For this Module

#include <AMIVfr.h>
#include <LEMHddSecurity.h>

#include <LenovoModulePkg/Universal/LEMNvmeSecurity/LEMNVMeDynamicSetup/LEMNVMeDynamicSetup.h>
#include <Protocol\CollectBootInfoProtocol.h>
#include <LenovoPkg\Include\Protocol\LEMSataPortOverrideProtocol.h>
#include <AmiTsePkg\Include\AMIVfr.h>
#include <AmiModulePkg\Include\Library\AmiHiiUpdateLib.h>
#include <LenovoPkg\Include\GenericVar.h>
#include <LenovoModulePkg\Universal\LEMNvmeSecurity\NVMePasswordCheck\NVMePasswordCheck.h>
#endif
//NVMe Password <<
#include <Nvme\NvmeBus.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

#if defined NVMe_SUPPORT && NVMe_SUPPORT
EFI_GUID gEfiNvmExpressPassThruProtocolGuid = EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL_GUID;
#endif

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
static  LEM_SECURITY_PROTOCOL   *gLemSecurityProtocol = NULL;
static  LEM_DISKINFO_PROTOCOL *gLemDiskInfoProtocol = NULL;
static  LEM_DISK_DEVICE_INTERFACE *gLemDiskDeviceInterface = NULL;
static  LEM_SATA_PORT_OVERRIDE_PROTOCOL *gLemHddPortOverrideProtocol = NULL;
static  LEM_SATA_PORT_OVERRIDE2_PROTOCOL *gLemSataPortOverride2Protocol = NULL;
static  LEM_HDD_SECURITY_CONFIG_ALL   *gLemHddSecurityConfig;

#if defined IdeBusSrc_SUPPORT && IdeBusSrc_SUPPORT
static  AMI_IDE_BUS_INIT_PROTOCOL *gIdeBusInitInterface = NULL;
#endif

static  AMI_AHCI_BUS_PROTOCOL *gAhciBusInterface = NULL;

static  LEM_DISK_RELATED_PROTOCOL *gLemDiskRelatedPortocol = NULL;
static  EFI_HANDLE  *gSataDevHandleBuffer = NULL;

static  LEM_SATA_MODE *gControllerMode = NULL;

//LEM_SATA_MODE   gSataMode = LEM_SATA_MODE_IDE;
//UINT8   MaxPortNum,PortNums, Flag=0;
//UINT8   gPortMap[50]={0};
static DISK_HANDLE  *gHandleBuffer = NULL;

static UINT8   gMaxPortNum = 0, gPortNums = 0, gSataController = 0;

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**@internal
    Routine to get the Active NameSpace

    @param NvmeController 
    @param NamespaceId 

    @retval Returns ACTIVE_NAMESPACE_DATA pointer for the NamespaceId
    @endinternal
**/

ACTIVE_NAMESPACE_DATA*
GetActiveNameSpace (
    AMI_NVME_CONTROLLER_PROTOCOL   *NvmeController,
    UINT32                         NamespaceId
)
{
    LIST_ENTRY            *LinkData;
    ACTIVE_NAMESPACE_DATA *ActiveNameSpace = NULL;
    
    if(!NvmeController) {
        return NULL;
    }

    for (LinkData = NvmeController->ActiveNameSpaceList.ForwardLink; 
            LinkData != &NvmeController->ActiveNameSpaceList; 
            LinkData = LinkData->ForwardLink) {

        ActiveNameSpace = BASE_CR(LinkData, ACTIVE_NAMESPACE_DATA, Link);
        
        // If NamespaceId is 0xFFFFFFFF, then return the first valid ActiveNameSpace
        if( NamespaceId == 0xFFFFFFFF ) {
            return ActiveNameSpace;
        }

        if(ActiveNameSpace->ActiveNameSpaceID == NamespaceId) {
            return ActiveNameSpace;
        }
    }
    return NULL;
}

/**
    GetSataDevHandleByPort
        This function will return the disk dev handle by printed port N.
    
    @param UINT8  PortNum
    @param EFI_HANDLE * Handle
    
    @retval EFI_STATUS
    
**/
EFI_STATUS  GetSataDevHandleByPort(
    IN  UINT8  PortNum,
    IN  OUT  EFI_HANDLE * Handle
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    
    if(PortNum > gMaxPortNum)    return EFI_NOT_FOUND;
    
    *Handle = gSataDevHandleBuffer[PortNum];
    
    if(*Handle == NULL)  Status = EFI_NOT_FOUND;
        
    return  Status;
}

/**
    GetDiskInfoByPortNumber
        This function will return the disk info protocol by printed port N.
    
    @param UINT8  PortNum
    @param EFI_DISK_INFO_PROTOCOL ** DiskInfo
    
    @retval EFI_STATUS
    
**/
EFI_STATUS  GetDiskInfoByPortNumber(
    IN  UINT8  PortNum,
    IN  OUT  EFI_DISK_INFO_PROTOCOL ** DiskInfo
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    
    if(PortNum >gMaxPortNum)  return EFI_NOT_FOUND;
        
    *DiskInfo = gLemDiskInfoProtocol[PortNum].DiskInfoProtocol;
    
    if(*DiskInfo == NULL)  Status = EFI_NOT_FOUND;
    
    return  Status;
}

/**
    InitializeLEMSataMode
        This function will initialize the sata mode AHCI/IDE.
    
    @param 
    
    @retval VOID
    
**/
VOID  InitializeLEMSataMode(
)
{
    /*
    DON'T USE THIS INTERFACE NOW...
    
    EFI_STATUS  Status;

    Status = pBS->LocateProtocol(&gAmiAhciBusProtocolGuid,NULL, &gAhciBusInterface);
    if(!EFI_ERROR(Status))   gSataMode = LEM_SATA_MODE_AHCI;
	
    Status = pBS->LocateProtocol(&gAmiIdeBusInitProtocolGuid,NULL, &gIdeBusInitInterface);
    if(!EFI_ERROR(Status))   gSataMode = LEM_SATA_MODE_IDE;
*/
	return;
}

/**
    GetLemSecurityProtocolInterface
        This function will return the security protocol interface by port n.
    
    @param UINT8  PrintedPortNum
    @param LEM_HDD_SECURITY_PROTOCOL  ** SecurityProtocol
    
    @retval EFI_STATUS
    
**/
EFI_STATUS  GetLemSecurityProtocolInterface(
    IN       UINT8  PrintedPortNum,
    IN  OUT  LEM_HDD_SECURITY_PROTOCOL  ** SecurityProtocol
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    
    if(PrintedPortNum>=gMaxPortNum)  return  EFI_NOT_FOUND;
    
   *SecurityProtocol = (LEM_HDD_SECURITY_PROTOCOL*)gLemSecurityProtocol[PrintedPortNum].SecurityProtocol;
   
   if(*SecurityProtocol == NULL)    Status = EFI_NOT_FOUND;
    
    return  Status;
}

/**
    GetLemHddSecurityConfig
        This function will return the hdd security config  by port n.
    
    @param UINT8  PrintedPortNum
    @param LEM_HDD_SECURITY_CONFIG  * SecurityConfig
    @param BOOLEAN  Refresh 
    
    @retval EFI_STATUS
    
**/
EFI_STATUS  GetLemHddSecurityConfig(
   IN       UINT8  PrintedPortNum,
   IN  OUT  LEM_HDD_SECURITY_CONFIG  * SecurityConfig,
   IN  BOOLEAN  Refresh 
)
{
    if(PrintedPortNum>=gMaxPortNum)  return EFI_NOT_FOUND;

    if(gLemHddSecurityConfig->Present[PrintedPortNum] == 0)  return EFI_NOT_FOUND; //cdrom..
    
    if(Refresh)  //Will load the latest security config.
        LEMUpdateHDDConfig( gLemSecurityProtocol[PrintedPortNum].SecurityProtocol ,gLemHddSecurityConfig,PrintedPortNum);
    
    SecurityConfig->Present = gLemHddSecurityConfig->Present[PrintedPortNum];
    SecurityConfig->Supported = gLemHddSecurityConfig->Supported[PrintedPortNum];
    SecurityConfig->Enabled = gLemHddSecurityConfig->Enabled[PrintedPortNum];
    SecurityConfig->Locked = gLemHddSecurityConfig->Locked[PrintedPortNum];
    SecurityConfig->Frozen = gLemHddSecurityConfig->Frozen[PrintedPortNum];
    SecurityConfig->UserPasswordStatus = gLemHddSecurityConfig->UserPasswordStatus[PrintedPortNum];
    SecurityConfig->MasterPasswordStatus = gLemHddSecurityConfig->MasterPasswordStatus[PrintedPortNum];

    return  EFI_SUCCESS;
}

/**
    CheckSecurityStatus
        This function will check the hdd security state.
    
    @param LEM_HDD_IDE_SECURITY_PROTOCOL  *LemIdeSecurityProtocol
    @param BOOLEAN               *ReqStatus
    @param UINT16                Mask 
    
    @retval BOOLEAN
    
**/
BOOLEAN CheckSecurityStatus(
    LEM_HDD_IDE_SECURITY_PROTOCOL  *LemIdeSecurityProtocol,
    BOOLEAN               *ReqStatus,
    UINT16                Mask 
    )
{
    UINT16                      SecurityStatus = 0;
    EFI_STATUS                  Status;
    
    
    //get the security status of the device
    //
    Status = LemIdeSecurityProtocol->ReturnSecurityStatus( LemIdeSecurityProtocol, &SecurityStatus );

    if ( EFI_ERROR( Status ))
        return FALSE;

    *ReqStatus = (BOOLEAN)((SecurityStatus & Mask) ? TRUE : FALSE );
    return TRUE;
}

/**
    LEMUpdateHDDConfig
        This function will GET the hdd security state.
    
    @param LEM_HDD_SECURITY_PROTOCOL * LemSecurityProtocol
    @param LEM_HDD_SECURITY_CONFIG_ALL *  LemHddSecurityConfig
    @param UINT8  PortIndex
    
    @retval VOID
    
**/
VOID LEMUpdateHDDConfig(
    IN       LEM_HDD_SECURITY_PROTOCOL * LemSecurityProtocol,
    IN  OUT  LEM_HDD_SECURITY_CONFIG_ALL *  LemHddSecurityConfig,
    IN       UINT8  PortIndex
)
{
    EFI_STATUS                  ReturnStatus = EFI_SUCCESS;
    BOOLEAN                     Status;
    UINT32                      IdePasswordFlags = 0;
    LEM_HDD_IDE_SECURITY_PROTOCOL *LemIdeSecurityProtocol =NULL;
    
    
    if(LemSecurityProtocol == NULL) return;
    
    LemIdeSecurityProtocol = (LEM_HDD_IDE_SECURITY_PROTOCOL*)LemSecurityProtocol;
    
    CheckSecurityStatus(
            LemIdeSecurityProtocol,
            &Status,
            SecuritySupportedMask );
    LemHddSecurityConfig->Supported[PortIndex] = Status ? 1 : 0;
    
    CheckSecurityStatus(
            LemIdeSecurityProtocol,
            &Status,
            SecurityEnabledMask );
    LemHddSecurityConfig->Enabled[PortIndex] = Status ? 1 : 0;
    
    CheckSecurityStatus(
            LemIdeSecurityProtocol,
            &Status,
            SecurityLockedMask );
    LemHddSecurityConfig->Locked[PortIndex] = Status ? 1 : 0;
    
    CheckSecurityStatus(
            LemIdeSecurityProtocol,
            &Status,
            SecurityFrozenMask );
    LemHddSecurityConfig->Frozen[PortIndex] = Status ? 1 : 0;
    
    ReturnStatus = LemIdeSecurityProtocol->ReturnIdePasswordFlags(
            LemIdeSecurityProtocol,
            &IdePasswordFlags );
    
    if(EFI_ERROR(ReturnStatus)) return;
    
    LemHddSecurityConfig->UserPasswordStatus[PortIndex]
            = (IdePasswordFlags & 0x00020000) ? 1 : 0;
    LemHddSecurityConfig->MasterPasswordStatus[PortIndex]
            = (IdePasswordFlags & 0x00010000) ? 1 : 0;

 //       ideSecConfig->ShowMaster = 0x0000;

 //       if ( ideSecConfig->Locked ){
 //           ideSecConfig->ShowMaster = 0x0001;
 //       }else if ((DataPtr->LoggedInAsMaster)){
 //           ideSecConfig->ShowMaster = 0x0001;
 //       }else if ( !(ideSecConfig->UserPasswordStatus)){
 //           ideSecConfig->ShowMaster = 0x0001;
      //  }
//    }// end if
    return;
}

/**
    GetLemDiskIdentifyData
        This function will return the identify data.
    
    @param UINT8  PrintedPortNum
    @param IDENTIFY_DATA  * IdentifyData
    
    @retval EFI_STATUS
    
**/
EFI_STATUS  GetLemDiskIdentifyData(
   IN       UINT8  PrintedPortNum,
   IN  OUT  IDENTIFY_DATA  * IdentifyData
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
/*	
    EFI_DISK_INFO_PROTOCOL * DiskInfoProtocol = NULL;
    UINT32  Size=sizeof(IDENTIFY_DATA);
*/
    SATA_DEVICE_INTERFACE * SataDevInterface;
#if defined IdeBusSrc_SUPPORT && IdeBusSrc_SUPPORT
    IDE_DEVICE_INTERFACE * IdeDevInterface;
#endif
/*    
    if(IdentifyData == NULL)    return  EFI_NOT_FOUND;
    
    if(Refresh){
        DiskInfoProtocol = gLemDiskInfoProtocol[PrintedPortNum].DiskInfoProtocol;
        if(DiskInfoProtocol == NULL)    return  EFI_NOT_FOUND;

        Status = DiskInfoProtocol->Identify(DiskInfoProtocol,IdentifyData,&Size);
        return  Status;
    }
*/  
    if(PrintedPortNum>=gMaxPortNum)  return  EFI_NOT_FOUND;
    
#if defined IdeBusSrc_SUPPORT && IdeBusSrc_SUPPORT
    if(gControllerMode[PrintedPortNum] == LEM_SATA_MODE_IDE){	    
        IdeDevInterface = (IDE_DEVICE_INTERFACE*)gLemDiskDeviceInterface[PrintedPortNum].DiskDeviceInterface;
        if(IdeDevInterface == NULL)     return  EFI_NOT_FOUND;
        MemCpy((void*)IdentifyData,(void*)&IdeDevInterface->IdentifyData,sizeof(IDENTIFY_DATA));
     }else
#endif
         if((gControllerMode[PrintedPortNum] == LEM_SATA_MODE_AHCI)||(gControllerMode[PrintedPortNum] == LEM_SATA_MODE_RAID)){ 
        SataDevInterface = (SATA_DEVICE_INTERFACE*)gLemDiskDeviceInterface[PrintedPortNum].DiskDeviceInterface;
        if(SataDevInterface == NULL)    return  EFI_NOT_FOUND;
        MemCpy((void*)IdentifyData,(void*)&SataDevInterface->IdentifyData,sizeof(IDENTIFY_DATA));
     }else
         Status = EFI_UNSUPPORTED;
     
    return Status;
}

/**
    GetSataDevInterface
        This function will return the sata device interface from bus protocol.
    
    @param AMI_AHCI_BUS_PROTOCOL                   *AhciBusInterface
    @param UINT8                               Port
    @param UINT8                               PMPort
    
    @retval SATA_DEVICE_INTERFACE *
    
**/
SATA_DEVICE_INTERFACE *
GetSataDevInterface(
    IN AMI_AHCI_BUS_PROTOCOL                   *AhciBusInterface, 
    IN UINT8                               Port,
    IN UINT8                               PMPort
)
{
    DLINK                   *dlink = AhciBusInterface->SataDeviceList.pHead; 
    SATA_DEVICE_INTERFACE   *SataDevInterface = NULL;

    if (!dlink) return NULL;
    do {
        SataDevInterface = OUTTER(dlink, SataDeviceLink, SATA_DEVICE_INTERFACE);
        if (SataDevInterface->PortNumber == Port && 
                SataDevInterface->PMPortNumber == PMPort ) break;
        dlink = dlink-> pNext;
        SataDevInterface = NULL;
    }while (dlink);    

    return SataDevInterface;
}

/**
    IsHandleProcessed
        This function will check if this handle has processed.
    
    @param EFI_HANDLE  Handle
    
    @retval BOOLEAN
    
**/
BOOLEAN
IsHandleProcessed(
    IN  EFI_HANDLE  Handle
){
    EFI_STATUS                  Status = EFI_SUCCESS;
    DISK_HANDLE                 *pHead = NULL,*pElement = NULL;

    pHead = gHandleBuffer;
    //IF null, then re-initialize the buffer
    if(gHandleBuffer == NULL){
        Status = pBS->AllocatePool (EfiBootServicesData, sizeof(DISK_HANDLE), (VOID **)&gHandleBuffer);
        if(EFI_ERROR(Status))   return  TRUE; //Don't handle
        gHandleBuffer->pHandle = Handle;
        gHandleBuffer->pNext = NULL;
        return  FALSE;
    }
    
    while(pHead->pNext!=NULL){
        if(pHead->pHandle==Handle)    return  TRUE;
        pHead = pHead->pNext;
    }
    
    if(pHead->pHandle == Handle) return  TRUE;
    
    Status = pBS->AllocatePool (EfiBootServicesData, sizeof(DISK_HANDLE), (VOID **)&pElement);
    pElement->pHandle = Handle;
    pElement->pNext = NULL;
    
    pHead->pNext=pElement;
    
    return  FALSE;
}

/**
    NotThisController
        This function will check if this port is attched the right contoller.
        IF did and vid is ffff, then we will use defautl rule.
    
    @param EFI_HANDLE  Handle
    @param UINT16      VID
    @param UINT16      DID
    @param UINT8       ActualPort
    
    @retval BOOLEAN
    
**/
BOOLEAN
NotThisController(
    IN  EFI_HANDLE  Handle,
    IN  UINT16      VID,
    IN  UINT16      DID,
    IN  UINT8       ActualPort
){
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_PCI_IO_PROTOCOL         *PciIo = NULL;
    UINT32                      VIDDID = 0;
    
    
    if((VID == 0xffff) || (DID == 0xffff)){
        //if is 0xffff, then it means we will use default setting...
        //If has mul same actual port, ..
 //       if(!Flag)
 //           if(gPortMap[ActualPort])    return  TRUE;

//        if(gPortMap[ActualPort]) {gPortMap[ActualPort]=0;  return  TRUE;}
        
        return FALSE;
    }
    
    //Check the DID VID
    Status = pBS->HandleProtocol(Handle, &gEfiPciIoProtocolGuid, &PciIo);
    if(EFI_ERROR(Status)) return TRUE; //Don't Handle
    
    Status = PciIo->Pci.Read ( PciIo, EfiPciIoWidthUint32, 0, /*sizeof(UINT32)*/1, &VIDDID);
    if(EFI_ERROR(Status)) return TRUE;
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] not this controller DIDVID is %x,%x,%x \n",VIDDID,VID,DID));
    
    if((VID == (UINT16)VIDDID) && (DID == (UINT16)(VIDDID >>16))) return FALSE;
    
    return TRUE;
}

/**
    InitialzieAHCIDiskRelatedProtocol
        This function will initialize the disk related protocol under AHCI.
    
    @param EFI_HANDLE  Controller
    @param LEM_SATA_MODE  Mode
    @param UINT8   MaxPortNum
    @param UINT8   PortNums
    
    @retval EFI_STATUS
    
**/
EFI_STATUS  InitialzieAHCIDiskRelatedProtocol(
  IN  EFI_HANDLE  Controller,
  IN  LEM_SATA_MODE Mode,
  IN  UINT8   MaxPortNum,
  IN  UINT8   PortNums
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINT8                       i=0,Index,PrintedPort,ActualPort;
    EFI_HANDLE                  *HandleBuffer=NULL;
    UINTN                       NumberOfHandles =0;
    SATA_DEVICE_INTERFACE       *SataDevInterface;
    AMI_AHCI_BUS_PROTOCOL       *AhciBusInterface = NULL;
    UINT16                      VID = 0xffff,DID = 0xffff;
    IDENTIFY_DATA               IdentifyData;
    
    
    if((Mode != LEM_SATA_MODE_AHCI) && (Mode != LEM_SATA_MODE_RAID)) return EFI_SUCCESS;;
    
    LEM_DEBUG (( DEBUG_VERBOSE, "  InitialzieAHCIDiskRelatedProtocol Start\n"));
    
    //2nd , process the current handle. 
    Status = pBS->HandleProtocol (Controller,&gAmiAhciBusProtocolGuid,&AhciBusInterface);
    if(EFI_ERROR(Status))   return	Status;
    
    for(Index = 0; Index<PortNums;Index++){
        Status= gLemHddPortOverrideProtocol->ReadSataPortNumByIndex(Mode,Index,&PrintedPort,&ActualPort);
        if(EFI_ERROR(Status)) continue;
        
        //GetThisPort DID VID
        Status= gLemHddPortOverrideProtocol->ReadSataContollerDIDVID(Mode,Index,&VID,&DID);
        
        //Check if this port is attached this controller ?
        if(NotThisController(Controller,VID,DID,ActualPort)) continue;
            
        //gPortMap[ActualPort] = 1; //record this port is handled.
        //Check port processed
        //if(IsPortProcessed()) continue;
        
        //patch for raid boot sequence, record the mode for all the port.
        if(Mode == LEM_SATA_MODE_RAID){
            gControllerMode[PrintedPort] = Mode;
        }
        
        //****Actual port number need confirm with multiple contoller***/
        SataDevInterface = GetSataDevInterface(AhciBusInterface,ActualPort,0xff);   //Dont Support PM port      
        //**********************************
        
        if(!SataDevInterface)   continue;

        //Initialzie the disk interface.
        gLemDiskDeviceInterface[PrintedPort].DiskDeviceInterface  = (void*)SataDevInterface;
        
        gLemDiskInfoProtocol[PrintedPort].DiskInfoProtocol = (EFI_DISK_INFO_PROTOCOL*)SataDevInterface->SataDiskInfo;
        
        Status = pBS->OpenProtocol ( SataDevInterface->IdeDeviceHandle, 
                                     &gAmiHddSecurityProtocolGuid, 
                                     NULL, 
                                     NULL, 
                                     NULL, 
                                     EFI_OPEN_PROTOCOL_TEST_PROTOCOL );
        LEM_DEBUG (( DEBUG_INFO, "  OpenProtocol gAmiHddSecurityProtocolGuid = %r \n",Status));
        if(!EFI_ERROR(Status)) gLemSecurityProtocol[PrintedPort].SecurityProtocol = SataDevInterface->IdeSecurityInterface;
        
        gSataDevHandleBuffer[PrintedPort] = SataDevInterface->IdeDeviceHandle;
        
        gControllerMode[PrintedPort] = Mode;
            //Initialize the hdd sec config
        gLemHddSecurityConfig->Present[PrintedPort] = 1;
        
        //Check if is ATAPI.
        MemCpy((void*)&IdentifyData,(void*)&SataDevInterface->IdentifyData,sizeof(IDENTIFY_DATA));
        
        if(IdentifyData.General_Config_0 & EFI_ATAPI_DEVICE_IDENTIFY_DATA)
        {
            gLemHddSecurityConfig->Present[PrintedPort] = 0;
            continue;
        }
        
        LEMUpdateHDDConfig( gLemSecurityProtocol[PrintedPort].SecurityProtocol, gLemHddSecurityConfig, PrintedPort);
        
        LEM_DEBUG (( DEBUG_VERBOSE, "  InitialzieAHCIDiskRelatedProtocol Index[%x]: PrintedPort=%x, ActualPort=%x\n", Index, PrintedPort,ActualPort));
        LEM_DEBUG (( DEBUG_VERBOSE, "  support is %x,Enable is %x\n", gLemHddSecurityConfig->Supported[PrintedPort],gLemHddSecurityConfig->Enabled[PrintedPort]));
        LEM_DEBUG (( DEBUG_VERBOSE, "  Locked is %x,Frozen is %x\n", gLemHddSecurityConfig->Locked[PrintedPort],gLemHddSecurityConfig->Frozen[PrintedPort]));
        LEM_DEBUG (( DEBUG_VERBOSE, "  UserPasswordStatus is %x,MasterPasswordStatus is %x\n", gLemHddSecurityConfig->UserPasswordStatus[PrintedPort],gLemHddSecurityConfig->MasterPasswordStatus[PrintedPort]));
        LEM_DEBUG (( DEBUG_VERBOSE, "  Mode is %x\n",Mode));
    }
    
    //record this variable for SD use...
    Status = pRS->SetVariable( LEMHddSecurityConfigVarName, \
                               &gLEMHddSecurityConfigVariableGuid, \
                               EFI_VARIABLE_BOOTSERVICE_ACCESS, \
                               sizeof(LEM_HDD_SECURITY_CONFIG_ALL) ,\
                               gLemHddSecurityConfig
                               );
    //Record the cycle flag
//    Flag ++;
    LEM_DEBUG (( DEBUG_VERBOSE, "  InitialzieAHCIDiskRelatedProtocol End \n"));
    
    return  Status;
}

#if defined IdeBusSrc_SUPPORT && IdeBusSrc_SUPPORT
/**
    InitialzieIDEDiskRelatedProtocol
        This function will initialize the disk related protocol under IDE.
    
    @param EFI_HANDLE  Controller
    @param LEM_SATA_MODE  Mode
    @param UINT8   MaxPortNum
    @param UINT8   PortNums
    
    @retval EFI_STATUS
    
**/
EFI_STATUS  InitialzieIDEDiskRelatedProtocol(
  IN  EFI_HANDLE  Controller,
  IN  LEM_SATA_MODE  Mode,
  IN  UINT8   MaxPortNum,
  IN  UINT8   PortNums
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    UINT8   i=0,Index=0,PrintedPort,ActualPort, ActualPort1, CurrentChannel, CurrentDrive;
    AMI_IDE_BUS_INIT_PROTOCOL * IdeBusInitProtocol = NULL;
    AMI_IDE_BUS_PROTOCOL * IdeBusProtocol = NULL;
    IDE_DEVICE_INTERFACE * IdeDeviceInterface = NULL;
    UINT16  VID =0xffff,DID=0xffff;
    IDENTIFY_DATA  IdentifyData;
    
    
    if(Mode != LEM_SATA_MODE_IDE)   return  EFI_SUCCESS;

    LEM_DEBUG (( DEBUG_VERBOSE, "  InitialzieIDEDiskRelatedProtocol start\n"));


    Status = pBS->HandleProtocol (Controller,&gAmiIdeBusInitProtocolGuid,&IdeBusInitProtocol);
    if(EFI_ERROR(Status))  return Status;
            
    for(CurrentChannel = PRIMARY_CHANNEL; CurrentChannel<=SECONDARY_CHANNEL;CurrentChannel++){
            
        for(CurrentDrive=MASTER_DRIVE; CurrentDrive<=SLAVE_DRIVE; CurrentDrive++){
        
            IdeBusProtocol = IdeBusInitProtocol->pIdeBusProtocol[CurrentChannel][CurrentDrive];      
            if(IdeBusProtocol==NULL)    continue;  //no device present
                
            ActualPort = CurrentChannel*2 + CurrentDrive;

            if((ActualPort==1) || (ActualPort==2))
            ActualPort ^= 3;                      // Port 0 = Primary Master
                                                  // Port 2 = Primary Slave
                                                  // Port 1 = Secondary Master
                                                  // Port 3 = Secondary Slave            
                //************************************************

            for(Index = 0; Index<PortNums;Index++){
                
                Status= gLemHddPortOverrideProtocol->ReadSataPortNumByIndex(Mode,Index,&PrintedPort,&ActualPort1);
                if(EFI_ERROR(Status))    continue;      
                
                Status= gLemHddPortOverrideProtocol->ReadSataContollerDIDVID(Mode,Index,&VID,&DID);

                if(NotThisController(Controller,VID,DID,ActualPort)) continue;
                 
                LEM_DEBUG (( DEBUG_VERBOSE, "  IDE initialize actual port is %x,%x\n",ActualPort, ActualPort1));       
                if(ActualPort != ActualPort1)   continue;
                 
                //if(Index > PortNums)    continue;
                
                //gPortMap[ActualPort] = 1; //record this port is handled.
                
                IdeDeviceInterface = &IdeBusProtocol->IdeDevice;
                //Initialzie the disk interface.
                gLemDiskDeviceInterface[PrintedPort].DiskDeviceInterface  = (void*)IdeDeviceInterface;
        
                gLemDiskInfoProtocol[PrintedPort].DiskInfoProtocol = (EFI_DISK_INFO_PROTOCOL*)IdeBusProtocol->IdeDiskInfo;
        
                gLemSecurityProtocol[PrintedPort].SecurityProtocol = IdeBusProtocol->IdeSecurityInterface;
                
                gSataDevHandleBuffer[PrintedPort] = IdeBusProtocol->IdeDeviceHandle;
                
                gControllerMode[PrintedPort] = Mode;
                
                //Check if is ATAPI.
                MemCpy((void*)&IdentifyData,(void*)&IdeDeviceInterface->IdentifyData,sizeof(IDENTIFY_DATA));
                
                if(IdentifyData.General_Config_0 & EFI_ATAPI_DEVICE_IDENTIFY_DATA)  {gLemHddSecurityConfig->Present[PrintedPort] =0; continue;}
                
                //Initialize the hdd sec config
                if(gLemSecurityProtocol[PrintedPort].SecurityProtocol == NULL) {gLemHddSecurityConfig->Present[PrintedPort] =0;}

		        LEMUpdateHDDConfig( gLemSecurityProtocol[PrintedPort].SecurityProtocol ,gLemHddSecurityConfig,PrintedPort);

		        LEM_DEBUG (( DEBUG_VERBOSE, "  InitialzieIDEDiskRelatedProtocol support is %x,Enable is %x\n", gLemHddSecurityConfig->Supported[PrintedPort],gLemHddSecurityConfig->Enabled[PrintedPort]));
		        LEM_DEBUG (( DEBUG_VERBOSE, "  InitialzieIDEDiskRelatedProtocol Locked is %x,Frozen is %x\n", gLemHddSecurityConfig->Locked[PrintedPort],gLemHddSecurityConfig->Frozen[PrintedPort]));
		        LEM_DEBUG (( DEBUG_VERBOSE, "  InitialzieIDEDiskRelatedProtocol UserPasswordStatus is %x,MasterPasswordStatus is %x\n", gLemHddSecurityConfig->UserPasswordStatus[PrintedPort],gLemHddSecurityConfig->MasterPasswordStatus[PrintedPort]));
		        LEM_DEBUG (( DEBUG_VERBOSE, "  Mode is %x\n",Mode));
            }
        }
    }
        //record this variable for SD use...
    Status = pRS->SetVariable( LEMHddSecurityConfigVarName, \
                               &gLEMHddSecurityConfigVariableGuid, \
                               EFI_VARIABLE_BOOTSERVICE_ACCESS, \
                               sizeof(LEM_HDD_SECURITY_CONFIG_ALL) ,\
                               gLemHddSecurityConfig
                               );
    
    //Record the cycle flag
//    Flag ++;
    
    LEM_DEBUG (( DEBUG_VERBOSE, "  InitialzieIDEDiskRelatedProtocol End\n"));

    return  Status;
}
#endif

/**
    LemGetControllerConfigurationMode
        This function will return the configuration mode related port.
    
    @param UINT8  PrintedPortNum
    @param LEM_SATA_MODE  * Mode
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
LemGetControllerConfigurationMode(
  IN       UINT8  PrintedPortNum,
  IN  OUT  LEM_SATA_MODE  * Mode
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    
    if(PrintedPortNum > gMaxPortNum)  return  EFI_NOT_FOUND;
        
    *Mode = gControllerMode[PrintedPortNum];
    
    return  Status;
}

/**
    LemCheckSataDevicePresent
        This function will return if have the phisical device present.
    
    @param UINT8  PrintedPortNum
    @param BOOLEAN *Present
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
LemCheckSataDevicePresent(
  IN  UINT8  PrintedPortNum,
  IN  OUT    BOOLEAN *Present
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    
    *Present = FALSE;
    if(PrintedPortNum > gMaxPortNum)    return EFI_NOT_FOUND;
    
    if(gSataDevHandleBuffer[PrintedPortNum] != NULL)  *Present = TRUE;

    return  Status;
}

/**
    LemGetSataControllerNumbers
        This function will return the numbers of Sata contoller.
    
    @param UINT8 * Numbers
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
LemGetSataControllerNumbers(
  IN  OUT    UINT8 * Numbers
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    
    *Numbers = gSataController;
    
    return  Status;
}

/**
    OverrideDiskRelatedProtocol
        This function will override LEM_DISK_RELATED_PROTOCOL.
    
    @param 
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
OverrideDiskRelatedProtocol(
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    
    
    if(gLemDiskRelatedPortocol != NULL) return EFI_SUCCESS;
    
    Status = pBS->LocateProtocol(&gEfiLEMDiskRelatedProtocolGuid, NULL, &gLemDiskRelatedPortocol);
    if(!EFI_ERROR(Status)){
        gLemDiskRelatedPortocol->GetLemDiskInfoByPortNumber = GetDiskInfoByPortNumber;
        gLemDiskRelatedPortocol->GetLemSecurityProtocolInterface = GetLemSecurityProtocolInterface;
        gLemDiskRelatedPortocol->GetLemHddSecurityConfig = GetLemHddSecurityConfig;
        gLemDiskRelatedPortocol->GetLemDiskIdentifyData = GetLemDiskIdentifyData;
        gLemDiskRelatedPortocol->GetSataDevHandleByPort = GetSataDevHandleByPort;
        gLemDiskRelatedPortocol->GetControllerConfigurationMode = LemGetControllerConfigurationMode;
        gLemDiskRelatedPortocol->LemCheckSataDevicePresent = LemCheckSataDevicePresent;
        gLemDiskRelatedPortocol->LemGetSataControllerNumbers = LemGetSataControllerNumbers;
        
        LEM_DEBUG (( DEBUG_VERBOSE, "[LDR] override LemDiskRelatedPortocol done \n"));
    }
    
    return  Status;
}

/**
    InitialzieNvmeRelatedProtocol
        This function Init Buffers .
    
    @param UINT8  MaxPortNum
    @param UINT8  PortNums
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
PreInitializeTheBuffer(
  IN  UINT8  MaxPortNum,
  IN  UINT8  PortNums
)
{
    EFI_STATUS  Status;
    UINT8   i;
 
//    if(gLemHddPortOverrideProtocol !=NULL ) return  EFI_SUCCESS;
    
    //Initialize the port map structure
//    MemSet(gPortMap, sizeof(gPortMap),0x00);
    

    Status = pBS->AllocatePool( EfiBootServicesData, sizeof(LEM_DISK_DEVICE_INTERFACE)*MaxPortNum, &gLemDiskDeviceInterface);
    if(EFI_ERROR(Status))   return  Status;
     
    for(i=0;i<MaxPortNum;i++)
        gLemDiskDeviceInterface[i].DiskDeviceInterface = NULL;

     
    Status = pBS->AllocatePool( EfiBootServicesData, sizeof(LEM_DISKINFO_PROTOCOL)*MaxPortNum, &gLemDiskInfoProtocol);
    if(EFI_ERROR(Status))   return  Status;  //freepool.

     //Initialize the lem disk info protocol to NULL;
    for(i=0;i<MaxPortNum;i++) {
        gLemDiskInfoProtocol[i].DiskInfoProtocol = NULL;
    }


    Status = pBS->AllocatePool( EfiBootServicesData, sizeof(LEM_SECURITY_PROTOCOL)*MaxPortNum, &gLemSecurityProtocol);
    if(EFI_ERROR(Status))   return  Status;  //freepool.

    for(i=0;i<MaxPortNum;i++) {
        gLemSecurityProtocol[i].SecurityProtocol = NULL;
    }

    Status = pBS->AllocatePool( EfiBootServicesData, sizeof(LEM_HDD_SECURITY_CONFIG_ALL), &gLemHddSecurityConfig);
    if(EFI_ERROR(Status))   return  Status;
         
    MemSet((VOID*)gLemHddSecurityConfig,sizeof(LEM_HDD_SECURITY_CONFIG_ALL),0x00);

    Status = pBS->AllocatePool( EfiBootServicesData, sizeof(EFI_HANDLE)*MaxPortNum, (void**)&gSataDevHandleBuffer);
    if(EFI_ERROR(Status))   return  Status;  //freepool.

     //Initialize the handle buffer to NULL;
    for(i=0;i<MaxPortNum;i++) {
        gSataDevHandleBuffer[i] = NULL;
    }

    Status = pBS->AllocatePool( EfiBootServicesData, sizeof(LEM_SATA_MODE)*MaxPortNum, (void**)&gControllerMode);
    if(EFI_ERROR(Status))   return  Status;  //freepool.

     //Initialize the handle buffer to NULL;
    for(i=0;i<MaxPortNum;i++) {
        gControllerMode[i] = LEM_SATA_MODE_INVALID;
    }


     //Initialize the sata mode
//    InitializeLEMSataMode();

     return Status;
}

/**
    InitialzieNvmeRelatedProtocol
        This function will initialize the disk related protocol under Nvme.
    
    @param EFI_HANDLE  Controller
    @param LEM_SATA_MODE *Mode
    
    @retval EFI_STATUS
    
**/
EFI_STATUS  InitialzieNvmeRelatedProtocol(
  IN  EFI_HANDLE  Controller,
  IN  OUT  LEM_SATA_MODE *Mode
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    AMI_NVME_CONTROLLER_PROTOCOL    *gAmiNvmeControllerProtocol = NULL;
    LEM_HDD_SECURITY_PROTOCOL       *HddSecurityProtocol = NULL;
    LDR_PCIE_SLOT_NVME              *LdrPcieSlotNvme = NULL;
    LSPO_PCIE_SLOT_NVME             *PcieSlotNvme = NULL;
    AMI_HDD_SECURITY_FLAGS          SecurityFlags;
    AMI_HDD_PASSWORD_FLAGS          IdePasswordFlags;
    UINT8                           NvmeNum = 0, i = 0;
    UINT32                          *NamespaceIdBuff = NULL;
    ACTIVE_NAMESPACE_DATA           *ActiveNameSpace = NULL;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LDR] InitialzieNvmeRelatedProtocol entry \n"));
    Status = pBS->HandleProtocol(Controller, &gAmiNvmeControllerProtocolGuid, &gAmiNvmeControllerProtocol);
    LEM_DEBUG (( DEBUG_INFO, "  Handle AmiNvmeController = %r \n",Status));
    if(EFI_ERROR(Status)) return EFI_SUCCESS;
    
    *Mode = LEM_SATA_MODE_NVME;
    
    //hdd security not supported
    if(gAmiNvmeControllerProtocol->SecurityInterface == NULL) return EFI_SUCCESS;
	
	ActiveNameSpace = GetActiveNameSpace( gAmiNvmeControllerProtocol, MAX_UINT32 );
    
    Status = pBS->OpenProtocol ( ActiveNameSpace->NvmeDeviceHandle, 
                                 &gAmiTcgStorageSecurityProtocolGuid, 
                                 NULL, 
                                 NULL, 
                                 NULL, 
                                 EFI_OPEN_PROTOCOL_TEST_PROTOCOL );
    LEM_DEBUG (( DEBUG_INFO, "  OpenProtocol gAmiTcgStorageSecurityProtocolGuid = %r \n",Status));
    if(EFI_ERROR(Status)) return EFI_SUCCESS;
    
    if(gLemSataPortOverride2Protocol == NULL) return EFI_NOT_READY;
    
    Status = gLemSataPortOverride2Protocol->ReadPcieNvmeNamespaceIdsByHandle(gLemSataPortOverride2Protocol, Controller, &NvmeNum, &NamespaceIdBuff);
    LEM_DEBUG (( DEBUG_INFO, "  ReadPcieNvmeNamespaceIdsByHandle = %r \n",Status));
    if(!EFI_ERROR(Status)){
        
        for(i=0; i<NvmeNum; i++){
            Status = gLemSataPortOverride2Protocol->ReadPcieNvmeDeviceByHandle(gLemSataPortOverride2Protocol, Controller, NamespaceIdBuff[i], &PcieSlotNvme);
            LEM_DEBUG (( DEBUG_INFO, "  ReadPcieNvmeDeviceByHandle = %r NamespaceId %x \n",Status,NamespaceIdBuff[i]));
            if(!EFI_ERROR(Status)){
                Status = pBS->AllocatePool(EfiBootServicesData, sizeof(LDR_PCIE_SLOT_NVME), &LdrPcieSlotNvme);
                if(EFI_ERROR(Status)) continue;
                
                pBS->SetMem (LdrPcieSlotNvme, sizeof(LDR_PCIE_SLOT_NVME), 0);
                PcieSlotNvme->LdrPcieSlotNvme = (void *)LdrPcieSlotNvme;
                
                HddSecurityProtocol = (LEM_HDD_SECURITY_PROTOCOL *)gAmiNvmeControllerProtocol->SecurityInterface;
                LdrPcieSlotNvme->SecurityProtocol = HddSecurityProtocol;
                
                LdrPcieSlotNvme->Signature = gAmiNvmeControllerProtocol->Signature;
                LEM_DEBUG (( DEBUG_INFO, "  Signature = %x \n",LdrPcieSlotNvme->Signature));
                
                LdrPcieSlotNvme->AmiHddSecurityEndHandle = Controller;
                LdrPcieSlotNvme->EfiNvmExpressPassThru = gAmiNvmeControllerProtocol->EfiNvmExpressPassThru;
                
                Status = HddSecurityProtocol->ReturnSecurityStatus(HddSecurityProtocol, &SecurityFlags);
                LEM_DEBUG (( DEBUG_INFO, "  ReturnSecurityStatus = %r SecurityFlags %x \n",Status,SecurityFlags));
                
                Status = HddSecurityProtocol->ReturnIdePasswordFlags(HddSecurityProtocol, &IdePasswordFlags );
                LEM_DEBUG (( DEBUG_INFO, "  ReturnIdePasswordFlags = %r IdePasswordFlags %x \n",Status,IdePasswordFlags));
                
                LdrPcieSlotNvme->IdentifyData = (IDENTIFY_CONTROLLER_DATA *)gAmiNvmeControllerProtocol->IdentifyControllerData;
                
                LdrPcieSlotNvme->SecReceiveBuffer = &(gAmiNvmeControllerProtocol->SecReceiveBuffer);
                LEM_DEBUG (( DEBUG_INFO, "  SecReceiveBuffer SecEraseTime %x, EnhancedSecEraseT %x, MasterPwdIdentifier %x \n",
                        ((NVME_SECURITY_RECEIVE_BUFFER *)LdrPcieSlotNvme->SecReceiveBuffer)->SecEraseTime,
                        ((NVME_SECURITY_RECEIVE_BUFFER *)LdrPcieSlotNvme->SecReceiveBuffer)->EnhancedSecEraseT,
                        ((NVME_SECURITY_RECEIVE_BUFFER *)LdrPcieSlotNvme->SecReceiveBuffer)->MasterPwdIdentifier));
                if((((NVME_SECURITY_RECEIVE_BUFFER *)LdrPcieSlotNvme->SecReceiveBuffer)->SecEraseTime == 0)
                        && (((NVME_SECURITY_RECEIVE_BUFFER *)LdrPcieSlotNvme->SecReceiveBuffer)->EnhancedSecEraseT == 0)){
                    LdrPcieSlotNvme->SecReceiveBuffer = NULL;
                    LEM_DEBUG (( DEBUG_WARN, "  SecReceiveBuffer not found \n"));
                }
            }
        }
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LDR] InitialzieNvmeRelatedProtocol exit \n"));
    return Status;
}

#if defined NvmeRstPassword_SUPPORT && NvmeRstPassword_SUPPORT
/**
    InitialzieNvmeRstRelatedProtocol
        This function will initialize the disk related protocol under Nvme Rst.
    
    @param EFI_HANDLE  Controller
    @param LEM_SATA_MODE *Mode
    
    @retval EFI_STATUS
    
**/
EFI_STATUS  InitialzieNvmeRstRelatedProtocol(
  IN  EFI_HANDLE  Controller,
  IN  OUT  LEM_SATA_MODE *Mode
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    NVME_RST_INTERFACE              *gNVMeRstInterface = NULL;
    EFI_GUID                        gRstPasswordDeviceProtocolGuid = NVME_RST_PASSWORD_PROTOCOL_GUID;
    LEM_HDD_SECURITY_PROTOCOL       *HddSecurityProtocol = NULL;
    LDR_PCIE_SLOT_NVME              *LdrPcieSlotNvme = NULL;
    LSPO_PCIE_SLOT_NVME             *PcieSlotNvme = NULL;
    AMI_HDD_SECURITY_FLAGS          SecurityFlags;
    AMI_HDD_PASSWORD_FLAGS          IdePasswordFlags;
    CHAR16                          *NameString = NULL;
    UINT8                           i = 0;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LDR] InitialzieNvmeRstRelatedProtocol entry \n"));
    Status = pBS->HandleProtocol(Controller, &gRstPasswordDeviceProtocolGuid, &gNVMeRstInterface);
    LEM_DEBUG (( DEBUG_INFO, "  Handle AmiNvmeController = %r \n",Status));
    if(EFI_ERROR(Status)) return EFI_SUCCESS;
    
    //#define RST_PWD_SIGNATURE  SIGNATURE_32 ('$','R','S','T')
    //'$' - 0x24 //'R' - 0x52 //'S' - 0x53 //'T' - 0x54
    LEM_DEBUG (( DEBUG_INFO, "  Signature = %x \n",gNVMeRstInterface->Signature));
    
    *Mode = LEM_SATA_MODE_NVME;
    
    //hdd security not supported
    if(gNVMeRstInterface->SecurityInterface == NULL) return EFI_SUCCESS;
    if(gLemSataPortOverride2Protocol == NULL) return EFI_NOT_READY;
    
    Status = gLemSataPortOverride2Protocol->ReadPcieNvmeDeviceByPassthru(gLemSataPortOverride2Protocol, gNVMeRstInterface->EfiNvmExpressPassThru, gNVMeRstInterface->RstNamespaceId, &PcieSlotNvme);
    LEM_DEBUG (( DEBUG_INFO, "  ReadPcieNvmeDeviceByPassthru = %r,NamespaceId = %x \n",Status, gNVMeRstInterface->RstNamespaceId));
    if(EFI_ERROR(Status))return Status;
    
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(LDR_PCIE_SLOT_NVME), &LdrPcieSlotNvme);
    if(EFI_ERROR(Status)) return Status;
    pBS->SetMem (LdrPcieSlotNvme, sizeof(LDR_PCIE_SLOT_NVME), 0);
    PcieSlotNvme->LdrPcieSlotNvme = (void *)LdrPcieSlotNvme;
    
    HddSecurityProtocol = (LEM_HDD_SECURITY_PROTOCOL *)gNVMeRstInterface->SecurityInterface;
    LdrPcieSlotNvme->SecurityProtocol = HddSecurityProtocol;
    
    LdrPcieSlotNvme->Signature = gNVMeRstInterface->Signature;
    LEM_DEBUG (( DEBUG_INFO, "  Signature = %x \n",LdrPcieSlotNvme->Signature));
    
    LdrPcieSlotNvme->AmiHddSecurityEndHandle = Controller;
    LdrPcieSlotNvme->EfiNvmExpressPassThru = gNVMeRstInterface->EfiNvmExpressPassThru;
    
    Status = HddSecurityProtocol->ReturnSecurityStatus(HddSecurityProtocol, &SecurityFlags);
    LEM_DEBUG (( DEBUG_INFO, "  ReturnSecurityStatus = %r SecurityFlags %x \n",Status,SecurityFlags));
    Status = HddSecurityProtocol->ReturnIdePasswordFlags(HddSecurityProtocol, &IdePasswordFlags );
    LEM_DEBUG (( DEBUG_INFO, "  ReturnIdePasswordFlags = %r IdePasswordFlags %x \n",Status,IdePasswordFlags));
    
    LdrPcieSlotNvme->IdentifyData = gNVMeRstInterface->IdentifyData;
    if(LdrPcieSlotNvme->IdentifyData != NULL)
    {
        Status = pBS->AllocatePool(EfiBootServicesData, 0x80, &NameString);
        if(!EFI_ERROR(Status))
        {
            pBS->SetMem(NameString, 0x80, 0);
            for(i = 0; i < 40; i++)
            {
                NameString[i] = (CHAR16)(LdrPcieSlotNvme->IdentifyData->ModelNumber)[i];
            }
            
            LEM_DEBUG (( DEBUG_INFO, "  ModelNumber = %S \n ", NameString));
        }
    }
    
    LdrPcieSlotNvme->SecReceiveBuffer = &(gNVMeRstInterface->SecReceiveBuffer);
    LEM_DEBUG (( DEBUG_INFO, "  SecReceiveBuffer SecEraseTime %x, EnhancedSecEraseT %x, MasterPwdIdentifier %x \n",
            ((NVME_RST_SECURITY_RECEIVE_BUFFER *)LdrPcieSlotNvme->SecReceiveBuffer)->SecEraseTime,
            ((NVME_RST_SECURITY_RECEIVE_BUFFER *)LdrPcieSlotNvme->SecReceiveBuffer)->EnhancedSecEraseT,
            ((NVME_RST_SECURITY_RECEIVE_BUFFER *)LdrPcieSlotNvme->SecReceiveBuffer)->MasterPwdIdentifier));
    if((((NVME_RST_SECURITY_RECEIVE_BUFFER *)LdrPcieSlotNvme->SecReceiveBuffer)->SecEraseTime == 0)
            && (((NVME_RST_SECURITY_RECEIVE_BUFFER *)LdrPcieSlotNvme->SecReceiveBuffer)->EnhancedSecEraseT == 0)){
        LdrPcieSlotNvme->SecReceiveBuffer = NULL;
        LEM_DEBUG (( DEBUG_WARN, "  SecReceiveBuffer not found \n"));
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LDR] InitialzieNvmeRstRelatedProtocol exit \n"));
    return Status;
}
#endif

/**
    GetControllerConfigurationMode
        This function will initialize the disk related protocol under AHCI.
    
    @param EFI_HANDLE *HandleBuffer
    @param UINTN NumHandles
    @param LEM_SATA_MODE *Mode
    @param EFI_HANDLE *Controller
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
GetControllerConfigurationMode(
  IN EFI_HANDLE *HandleBuffer,
  IN UINTN NumHandles,
  IN  OUT  LEM_SATA_MODE *Mode,
  IN  OUT  EFI_HANDLE *Controller
  )
{
    EFI_STATUS  Status = EFI_SUCCESS;
    UINT8       SCC;
    EFI_PCI_IO_PROTOCOL *PciIo = NULL;
    
    
    *Controller = HandleBuffer[0];
    
    Status = pBS->HandleProtocol(HandleBuffer[0], &gEfiPciIoProtocolGuid, &PciIo);
    if(EFI_ERROR(Status)) return Status;
    
    Status = PciIo->Pci.Read(PciIo,
                               EfiPciIoWidthUint8,
                               IDE_SUB_CLASS_CODE,
                               sizeof (UINT8),
                               &SCC
                               );
    if(EFI_ERROR(Status)) return Status;
    
    if(SCC == SCC_IDE_CONTROLLER) *Mode = LEM_SATA_MODE_IDE;
    else if(SCC == SCC_AHCI_CONTROLLER) *Mode = LEM_SATA_MODE_AHCI;
    else if(SCC == SCC_RAID_CONTROLLER) *Mode = LEM_SATA_MODE_RAID;
    
    return Status;
}

/**
    LEMDiskRelatedProtocolInitialize
        This function will instal disk related protocol by printed number.
    
    @param EFI_HANDLE *HandleBuffer
    @param UINTN NumHandles
    
    @retval 
    
**/
void LEMDiskRelatedProtocolInitialize(EFI_HANDLE *HandleBuffer, UINTN NumHandles)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    LEM_SATA_MODE               Mode = LEM_SATA_MODE_INVALID;
    EFI_HANDLE                  Controller = NULL;
    UINT8                       i = 0;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LDR] LEMDiskRelatedProtocolInitialize entry \n"));
    
    //prepare
    if(gLemSataPortOverride2Protocol == NULL){
        Status = pBS->LocateProtocol(&gEfiLEMSataPortOverride2ProtocolGuid, NULL, &gLemSataPortOverride2Protocol);
    }
    
    //1, check controller mode
    Status = GetControllerConfigurationMode(HandleBuffer, NumHandles, &Mode, &Controller);
//    if(EFI_ERROR(Status)) return;
    LEM_DEBUG (( DEBUG_VERBOSE, "  GetControllerConfigurationMode is %x \n", Mode));
    
    Status = InitialzieNvmeRelatedProtocol(Controller, &Mode);
    
#if defined NvmeRstPassword_SUPPORT && NvmeRstPassword_SUPPORT
    Status = InitialzieNvmeRstRelatedProtocol(Controller, &Mode);
#endif
    
    //Get the sata override protocol.
    if(gLemHddPortOverrideProtocol == NULL){
        Status = pBS->LocateProtocol(&gEfiLEMSataPortOverrideProtocolGuid,NULL, &gLemHddPortOverrideProtocol);
        if(EFI_ERROR(Status)) return;
        
        Status = gLemHddPortOverrideProtocol->ReadMaxSataPortNum(&gMaxPortNum);
        if(EFI_ERROR(Status)) return;
        
        Status = gLemHddPortOverrideProtocol->ReadSataPortNums(&gPortNums);
        if(EFI_ERROR(Status)) return;
        
        Status = PreInitializeTheBuffer(gMaxPortNum,gPortNums);
        if(EFI_ERROR(Status)) return;
    }
    
    //record the sata controller numbers
    gSataController++;
    
    //2, if is AHCI&RAID mode, handle ahci info,
    Status = InitialzieAHCIDiskRelatedProtocol(Controller,Mode,gMaxPortNum,gPortNums);
    
#if defined IdeBusSrc_SUPPORT && IdeBusSrc_SUPPORT
    //3, if is IDE mode , handle ide info.
    Status = InitialzieIDEDiskRelatedProtocol(Controller,Mode,gMaxPortNum,gPortNums);
#endif
    
    //4, if is raid mode, handle raid info.
    Status = OverrideDiskRelatedProtocol( );
    
    return ;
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
