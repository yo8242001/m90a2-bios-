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
// $Header:LenovoPkg\Universal\OemExBootOrder\OemRaidDiskInfo.c  2015/07/17 15:42:37 IvanHu$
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
// Name:  OemRaidDiskInfo.c
//
// Description:	 Collect RAID Mode HDD info
//             
//
//<AMI_FHDR_END>
//*************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "OemRaidDiskInfo.h"
#include <Library\LEMCSPLib.h>
//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
EFI_GUID gOemRaidDiskInfoProtocolGuid = OEM_RAID_DISK_INFO_DRIVER_GUID ;

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
// Binding protocol
EFI_DRIVER_BINDING_PROTOCOL gOemRaidDiskInfoBinding = 
{
	OemRaidDiskInfoSupported,
	OemRaidDiskInfoStart,
	OemRaidDiskInfoStop,
    1,                              
    NULL,               
    NULL                
};

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    Takes a handle with BlockIo providing partition access and returns
    the handle with the BlockIo providing raw access to the drive that
    contains the partition.

    @param EFI_HANDLE BlockIoHandle
        Image handle with BlockIo partition access
    
    @retval EFI_HANDLE
        Handle with BlockIo that provides raw access to drive containing partition
    
**/
EFI_HANDLE 
GetPhysicalBlockIoHandle3 (
    IN EFI_HANDLE BlockIoHandle
)
{
    EFI_BLOCK_IO_PROTOCOL *BlkIo;
    EFI_DEVICE_PATH_PROTOCOL *DevicePath, *Dp;
    EFI_STATUS Status;
    EFI_HANDLE Handle = BlockIoHandle;

    Status=pBS->HandleProtocol(
               Handle, &gEfiBlockIoProtocolGuid, &BlkIo
           );
    if (EFI_ERROR(Status)) return Handle;
    if (!BlkIo->Media->LogicalPartition) return Handle;
    Status=pBS->HandleProtocol(
               Handle, &gEfiDevicePathProtocolGuid, &DevicePath
           );
    if (EFI_ERROR(Status)) return Handle;
    Dp=DevicePath;
    while (BlkIo->Media->LogicalPartition) {
        EFI_DEVICE_PATH_PROTOCOL *PrevDp=Dp;
        //We need to cut Devicepath node to get Phisycal Partition
        Dp=DPCut(PrevDp);
        if (PrevDp != DevicePath) pBS->FreePool(PrevDp);
        if (Dp == NULL) break;
        PrevDp=Dp;
        Status=pBS->LocateDevicePath(
                   &gEfiBlockIoProtocolGuid,&PrevDp,&Handle
               );
        if (EFI_ERROR(Status)) break;
        Status=pBS->HandleProtocol(
                   Handle, &gEfiBlockIoProtocolGuid, &BlkIo
               );
        if (EFI_ERROR(Status)) break;
    }
    if (Dp != NULL && Dp != DevicePath) pBS->FreePool(Dp);
    //if physical Block I/O handle is not found, return original handle
    return (BlkIo->Media->LogicalPartition) ? BlockIoHandle : Handle;
}

/**
    Raid LEGACY driver will override Pnp header->Reserved column,
    Then, use BBS table path protocol to get port map.

    @param EFI_HANDLE Handle,
        control handle
    @param UINT32 * DIDVID
    
    @retval UINT16
        Port map
    
**/
#if CSM_SUPPORT
UINT16
GetPortMapWithLegacyDrvier(
    EFI_HANDLE Handle,
    UINT32 * DIDVID
)
{
    EFI_STATUS Status ;
    EFI_LEGACY_BIOS_PROTOCOL *LegacyBios ;
    UINT16 HddCount;
    UINT16 BbsCount;
    UINT16 x ;
    HDD_INFO *HddInfo;
    BBS_TABLE *BbsTable;
    EFI_PCI_ROOT_BRIDGE_IO_PROTOCOL     *gPciRootBridgeIo;
    UINT32 PciBus, PciDevice, PciFunction;
    UINT32 PciData8;

    // If controller device path doesn't have sata path, use bbs table to get port map.
    Status = pBS->LocateProtocol(&gEfiLegacyBiosProtocolGuid, NULL, &LegacyBios);
    if (EFI_ERROR(Status)) return 0xffff ;
    
    Status = LegacyBios->GetBbsInfo(LegacyBios, &HddCount, &HddInfo, &BbsCount, &BbsTable);
    if (EFI_ERROR(Status)) return 0xffff ;
    
    Status = pBS->LocateProtocol(&gEfiPciRootBridgeIoProtocolGuid,NULL,&gPciRootBridgeIo);

    for ( x = 0 ; x < BbsCount ; x++ )
    {
        BBS_TABLE *BbsEntry = &BbsTable[x] ;
        EFI_HANDLE BlkHandle ;
        UINT8 *OpRom ;
        UINT16 Offset ;
        PCI_PNP_EXPANSION_HEADER *PnpHdr ;
        
        // No any device handle.
        if (!BbsEntry->IBV1) continue ;
        
        // Block IO handle not match.
        BlkHandle = GetPhysicalBlockIoHandle3(Handle) ; 
        if ( (EFI_HANDLE)BbsEntry->IBV1 != BlkHandle ) continue ;
        
        PciBus=BbsEntry->Bus;
        PciDevice=BbsEntry->Device;
        PciFunction=BbsEntry->Function;

        gPciRootBridgeIo->Pci.Read(
                            	gPciRootBridgeIo,
                            	EfiPciIoWidthUint32,
                            	EFI_PCI_CFG_ADDRESS(PciBus, PciDevice, PciFunction, 0x0),  //0A=PCI ClassCode Regsiter
                            	1,
                            	&PciData8 );
       
        // Get Legacy option rom address.
        OpRom = (UINT8*)((UINTN)BbsEntry->BootHandlerSegment << 4) ;
        Offset = *((UINT16*)(OpRom + 0x1A));// First PnP header offset.

        for (;;Offset = (UINT16)PnpHdr->NextHeaderOffset) 
        {
            // Get PnP header.
            PnpHdr = (PCI_PNP_EXPANSION_HEADER*)(OpRom + Offset);
            if (*((UINT32*)PnpHdr) != 0x506E5024) break;    // "$PnP"
            
            // Check bbs table match with PnP header.
            if ((PnpHdr->ProductNamePtr != BbsEntry->DescStringOffset)
                || (PnpHdr->MfgPtr != BbsEntry->MfgStringOffset))
                continue ;
            *DIDVID = PciData8;
            return PnpHdr->Reserved ; // Portmap will restored in Reserved column.
        }  
    }
    return 0xffff ;
}
#endif

/**
    Raid UEFI driver will override SATA_DEVICE_PATH,
    Then, use device path protocol to get port map.

    @param EFI_HANDLE Handle,
        control handle
    @param UINT32 * DIDVID
    
    @retval UINT16
        Port map
    
**/
UINT16
GetPortMapWithUefiDrvier(
    EFI_HANDLE Handle,
    UINT32 * DIDVID
)
{
    EFI_STATUS Status ;
    EFI_DEVICE_PATH_PROTOCOL *Dp ;
    UINT16 PortMap = 0xffff ;
    EFI_HANDLE DevHandle = NULL;
    EFI_PCI_IO_PROTOCOL *PciIo = NULL;
    UINT32 TempDIDVID =0;
    // Get device path protocol.
    Status = pBS->HandleProtocol(Handle,
                                 &gEfiDevicePathProtocolGuid,
                                 &Dp);
    if (EFI_ERROR(Status)) return 0xffff ;
       
    Status = pBS->LocateDevicePath (&gEfiPciIoProtocolGuid,&Dp,&DevHandle);

    Status = pBS->HandleProtocol (DevHandle, &gEfiPciIoProtocolGuid, &PciIo);
      
    Status = PciIo->Pci.Read (PciIo,
                              EfiPciIoWidthUint32,
                              0,
                              1,
                              &TempDIDVID);
    // Get Port map.
    while(!isEndNode(Dp))
    {
        if (Dp->Type == MESSAGING_DEVICE_PATH && Dp->SubType == MSG_SATA_DP)
        {
            // Check PMPort is 0x8000
            if (((SATA_DEVICE_PATH*)Dp)->PortMultiplierPortNumber == 0x8000)
                PortMap = ((SATA_DEVICE_PATH*)Dp)->HBAPortNumber ;
            break ;
        }
        Dp = NEXT_NODE(Dp) ;
    }
    
    if (PortMap != 0xffff)
    	* DIDVID =TempDIDVID ; 
    
    return PortMap ;
}

/**
    Driver binding support function, check handle support 
    file system, device path, block IO protocol.

    @param EFI_DRIVER_BINDING_PROTOCOL      *This,
    @param EFI_HANDLE                       Controller,
    @param EFI_DEVICE_PATH_PROTOCOL         *RemainingDevicePath
    
    @retval EFI_STATUS
    
**/
EFI_STATUS 
OemRaidDiskInfoSupported (
    IN EFI_DRIVER_BINDING_PROTOCOL      *This,
    IN EFI_HANDLE                       Controller,
    IN EFI_DEVICE_PATH_PROTOCOL         *RemainingDevicePath )
{
    EFI_STATUS Status ;
    EFI_DEVICE_PATH_PROTOCOL *Dp ;
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[Lenovo Boot Sequence] RaidDiskInfoSupported start \n")) ;
    // Check install block IO protocol 
    Status = pBS->OpenProtocol(Controller,
                               &gEfiBlockIoProtocolGuid,
                               NULL,
                               This->DriverBindingHandle,
                               Controller,
                               EFI_OPEN_PROTOCOL_TEST_PROTOCOL);
    LEM_DEBUG (( DEBUG_VERBOSE, "  Open BlockIo %r \n",Status)) ;
    if (EFI_ERROR(Status)) return EFI_UNSUPPORTED;
    
    //Close the protocol because we don't use it here
    pBS->CloseProtocol(Controller, &gEfiBlockIoProtocolGuid, This->DriverBindingHandle, Controller);
    
    // Check install Disk Info with Raid handle,
    // If have been installed, return EFI_ALREADY_STARTED.
    Status = pBS->OpenProtocol(Controller,
                               &gOemRaidDiskInfoProtocolGuid,
                               NULL,
                               This->DriverBindingHandle,
                               Controller,
                               EFI_OPEN_PROTOCOL_TEST_PROTOCOL);
    LEM_DEBUG (( DEBUG_VERBOSE, "  Open OemRaidDiskInfo %r \n",Status)) ;
    if (!EFI_ERROR(Status)) return EFI_ALREADY_STARTED;

    //Close the protocol because we don't use it here
    pBS->CloseProtocol(Controller, &gOemRaidDiskInfoProtocolGuid, This->DriverBindingHandle, Controller);
    
    // Check install device path protocol 
    Status = pBS->OpenProtocol(Controller,
                               &gEfiDevicePathProtocolGuid,
                               &Dp,
                               This->DriverBindingHandle,
                               Controller,
                               EFI_OPEN_PROTOCOL_GET_PROTOCOL);
    LEM_DEBUG (( DEBUG_VERBOSE, "  Open DevicePath %r \n",Status)) ;
    if (EFI_ERROR(Status)) return EFI_UNSUPPORTED;
    else
    {
        // Check B/D/F Raid driver
        UINTN HandleCount = 0, x ;
        EFI_HANDLE *PciHandle = NULL ;
        
        // Check SATA Controller(D23 F0) PCI DP 
        while(!isEndNode(Dp))
        {
        	//porting start
            if ( Dp->Type == HARDWARE_DEVICE_PATH 
                 && Dp->SubType == HW_PCI_DP
                 && ((PCI_DEVICE_PATH*)Dp)->Device == L_SATA0_DEV
                 && ((PCI_DEVICE_PATH*)Dp)->Function == L_SATA0_FUN )
                break ;
            if ( Dp->Type == HARDWARE_DEVICE_PATH 
                 && Dp->SubType == HW_PCI_DP
                 && ((PCI_DEVICE_PATH*)Dp)->Device == L_SATA1_DEV
                 && ((PCI_DEVICE_PATH*)Dp)->Function == L_SATA1_FUN )
                break ;
 
            //porting end
            Dp = NEXT_NODE(Dp) ;
        }
        if (isEndNode(Dp)) return EFI_UNSUPPORTED;
        
        pBS->CloseProtocol(Controller, &gEfiDevicePathProtocolGuid, This->DriverBindingHandle, Controller);
        // Locate handles which install PCI IO protocol
        Status = pBS->LocateHandleBuffer (ByProtocol, 
                                          &gEfiPciIoProtocolGuid,
                                          NULL, 
                                          &HandleCount, 
                                          &PciHandle);
        LEM_DEBUG (( DEBUG_VERBOSE, "  LocateHandleBuffer PciIo %r \n",Status)) ;
        if (EFI_ERROR(Status)) return EFI_UNSUPPORTED;
        
        for ( x = 0 ; x < HandleCount ; x++ )
        {
            // Get PCI IO protocol and config
            EFI_PCI_IO_PROTOCOL *PciIo = NULL ; 
            UINTN Seg, Bus, Dev, Fun;
            UINT8 Config[256];
            
            Status = pBS->HandleProtocol(PciHandle[x], &gEfiPciIoProtocolGuid, &PciIo);
            if (EFI_ERROR(Status)) continue ;
            
            Status = PciIo->GetLocation(PciIo, &Seg, &Bus, &Dev, &Fun);
            if (EFI_ERROR(Status)) continue ;
            
            if (((PCI_DEVICE_PATH*)Dp)->Device == Dev
                && ((PCI_DEVICE_PATH*)Dp)->Function == Fun)
            {            
                Status = PciIo->Pci.Read ( PciIo,
                                           EfiPciIoWidthUint8,
                                           0,
                                           sizeof (Config),
                                           Config );
                if (EFI_ERROR(Status)) continue ;

                //Check Base Class Code and Sub Class Code.
                if ( Config[IDE_BASE_CLASS_CODE] == BASE_CODE_IDE_CONTROLLER
                     && Config[IDE_SUB_CLASS_CODE] == SCC_RAID_CONTROLLER )
                    break ;
            }
        }
        
        pBS->FreePool(PciHandle) ;
        if ( x >= HandleCount ) return EFI_UNSUPPORTED ;
    }
    
    return EFI_SUCCESS ;
}

/**
    Driver binding start function, install Raid disk info protocol.
    It only support Intel Raid Driver.

    @param EFI_DRIVER_BINDING_PROTOCOL      *This,
    @param EFI_HANDLE                       Controller,
    @param EFI_DEVICE_PATH_PROTOCOL         *RemainingDevicePath
    
    @retval EFI_STATUS
    
**/
EFI_STATUS 
OemRaidDiskInfoStart (
    IN EFI_DRIVER_BINDING_PROTOCOL      *This,
    IN EFI_HANDLE                       Controller,
    IN EFI_DEVICE_PATH_PROTOCOL         *RemainingDevicePath )
{
    EFI_STATUS Status ;
    OEM_RAID_DISK_INFO *RaidDiskInfo = NULL;
    EFI_HANDLE *Handle = NULL ;
    UINT16 PortMap = 0xffff ;
    UINTN HandleCount = 0, InfoCount = 0, x = 0, n = 0 ;
    EFI_PCI_IO_PROTOCOL            *PciIo = NULL;
    UINT32 TempDidVid = 0xffff ;
    UINT32 DidVid = 0xffee ;
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[Lenovo Boot Sequence] RaidDiskInfoStart \n")) ;
    PortMap = GetPortMapWithUefiDrvier(Controller,&DidVid) ;
#if CSM_SUPPORT
    if (PortMap == 0xffff)
        PortMap = GetPortMapWithLegacyDrvier(Controller,&DidVid) ;
#endif
    
    if (PortMap == 0xffff) return EFI_UNSUPPORTED ;
    
    // Get handles which install disk info protocol.
    Status = pBS->LocateHandleBuffer (ByProtocol,
                                      &gEfiDiskInfoProtocolGuid,
                                      NULL,
                                      &HandleCount,
                                      &Handle);
    if (EFI_ERROR(Status)) return EFI_UNSUPPORTED ;
    
    //patch from Lenovo , RAID Mode Reboot/S4 ,high fail rate 1962 no boot option fail
    pBS->Stall(150*1000); //0.15s
    
    // Use PortMap to match handle.
    for ( x = 0 ; x < 16 ; x++, PortMap >>= 0x1 )
    {
        if (PortMap & 0x1)
        {
            for ( n = 0 ; n < HandleCount ; n++ )
            {
                EFI_DISK_INFO_PROTOCOL *DiskInfo = NULL;
                
                Status = pBS->HandleProtocol(Handle[n], &gEfiDiskInfoProtocolGuid, &DiskInfo ) ;
                if (EFI_ERROR(Status)) continue ;
                
                // Check Ahci interface 
                if ( MemCmp(&DiskInfo->Interface,&gEfiDiskInfoAhciInterfaceGuid,sizeof(EFI_GUID)) )
                    continue ;

                PciIo = ((SATA_DISK_INFO*)DiskInfo)->SataDevInterface->AhciBusInterface->PciIO;
                
                PciIo->Pci.Read (PciIo,EfiPciIoWidthUint32,0,1,&TempDidVid);
                // Port match !!
                if ( x == ((SATA_DISK_INFO*)DiskInfo)->SataDevInterface->PortNumber &&  (TempDidVid == DidVid) )
                {
                    // Re allocate memory.
                	OEM_RAID_DISK_INFO *temp = MallocZ(sizeof(OEM_RAID_DISK_INFO) + InfoCount*sizeof(OEM_RAID_DISK_HANDLE_DIDVID));
                	
                    if (RaidDiskInfo)
                    {
                        MemCpy(temp, RaidDiskInfo, sizeof(OEM_RAID_DISK_INFO) + (InfoCount-1)*sizeof(OEM_RAID_DISK_HANDLE_DIDVID)) ;
                        pBS->FreePool(RaidDiskInfo);
                    }
                    
                    RaidDiskInfo = temp ;
                    RaidDiskInfo->Handle_DidVid[InfoCount].DIDVID = DidVid;
                    RaidDiskInfo->Handle_DidVid[InfoCount++].DiskInfoHandle = Handle[n];
                    RaidDiskInfo->HandleCount = InfoCount ;
                    break ;
                }
            }
        }
    }

    if (!RaidDiskInfo) return EFI_UNSUPPORTED ;
    
    Status = pBS->InstallMultipleProtocolInterfaces(
                                    &Controller,
                                    &gOemRaidDiskInfoProtocolGuid,
                                    RaidDiskInfo,
                                    NULL) ;
    ASSERT_EFI_ERROR(Status); 
    LEM_DEBUG (( DEBUG_VERBOSE, "  RaidDiskInfoStart Install success\n")) ;
    return EFI_SUCCESS ;
}

/**
    Driver binding stop function, close and uninstall protocol.

    @param EFI_DRIVER_BINDING_PROTOCOL      *This,
    @param EFI_HANDLE                       Controller,
    @param INTN                            NumberOfChildren,
    @param EFI_HANDLE                       *ChildHandleBuffer
    
    @retval EFI_STATUS
    
**/
EFI_STATUS 
OemRaidDiskInfoStop (
    IN EFI_DRIVER_BINDING_PROTOCOL      *This,
    IN EFI_HANDLE                       Controller,
    IN UINTN                            NumberOfChildren,
    IN EFI_HANDLE                       *ChildHandleBuffer )
{
    EFI_STATUS Status ;
    OEM_RAID_DISK_INFO *RaidDiskInfo ;
    Status = pBS->OpenProtocol(Controller,
                               &gOemRaidDiskInfoProtocolGuid,
                               &RaidDiskInfo,
                               This->DriverBindingHandle,
                               Controller,
                               EFI_OPEN_PROTOCOL_GET_PROTOCOL);
    if (!EFI_ERROR(Status))
    {
        Status = pBS->UninstallMultipleProtocolInterfaces ( 
                            Controller,
                            &gOemRaidDiskInfoProtocolGuid, 
                            RaidDiskInfo,
                            NULL);
        ASSERT_EFI_ERROR(Status);
        return Status ;
    }
    return EFI_UNSUPPORTED ;
}

/**
    Driver Entry Point, check driver install or not.

    @param EFI_HANDLE        ImageHandle,
    @param EFI_SYSTEM_TABLE  *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS OemRaidDiskInfoEntry(
    IN EFI_HANDLE        ImageHandle,
    IN EFI_SYSTEM_TABLE  *SystemTable
  )
{
    EFI_STATUS Status ;
    
    gOemRaidDiskInfoBinding.ImageHandle = ImageHandle ;
    gOemRaidDiskInfoBinding.DriverBindingHandle = NULL ;
    
    InitAmiLib(ImageHandle, SystemTable);

    
    Status = pBS->InstallMultipleProtocolInterfaces(
                &gOemRaidDiskInfoBinding.DriverBindingHandle,
                &gEfiDriverBindingProtocolGuid,     // Install driver binding protocol
                &gOemRaidDiskInfoBinding,
                NULL);
    ASSERT_EFI_ERROR(Status);
    

    return EFI_SUCCESS ;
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

