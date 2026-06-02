//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//
// $Header: /Aptio/Projects/Venice(LENOVO)/IbexPeak/Lenovo/DMBM/DMBM.c 1     09/02/06 3:54p Charlschen $
//
//******************************************************************************
// Revision History
// ----------------
//
// 2    01/04/09 9:11a 
// Modify the code according to Lenovo Dual Mode BIOS Spec 1.4.doc.
//
// 6     12/05/07 10:11a Duly Du
// Modify to set para offset to normal boot at CMOS 70/71 offset bit5
//
// 5     11/05/07 7:34p Duly Du
// Modify that DMBM ROM should run every boot even if not any boot key pressed
//
// 4     08/28/07 9:39a Duly Du
// Fix issue that DMBM boot key can not be cleared every boot
// Add ClearBootKey module to clear boot key flag every boot
//
// 3     08/28/07 10:54a Duly Du
// Fix issue that USB keyboard can not be handled in DMBM AP
//
// 2     08/23/07 5:12p Duly Du
// Modify that even if there is not any key pressed, we still build table to F000
//
// 1     05/15/07 2:33p Chali Gu
// Create DMBM module for Lenovo's Dual-Mode Boot support (Leos)
//
//******************************************************************************

#include <Efi.h>
#include <AmiDxeLib.h>
#include <Token.h>
#include <Protocol/LegacyBios.h>
#include <Protocol/LegacyBiosExt.h>
#include <Protocol/LoadedImage.h>
#include <Protocol/DevicePath.h>
#include <Protocol/LegacyRegion2.h>
#include <Protocol/PciIo.h>
#include <protocol/BlockIo.h>
//#include <Protocol/PDiskInfo.h>
//#include <Protocol/PIDEController.h>
#include <Protocol\LEMDiskRelatedProtocol.h>
#include <Protocol/PciRootBridgeIo.h>
#include <Library/LEMCSPLib.h>
#include <GenericVar.h>
#include <Protocol/FirmwareVolume2.h>
#include <Library\OEMEMLib.h>

#include "DMBM.h"

//----------------------------------------------------------------------------

EFI_GUID mDmbmRomGuid = EFI_DMBM_GUID;

EFI_LEGACY_BIOS_PROTOCOL	    *mLegacyBios;
EFI_LEGACY_REGION2_PROTOCOL     *mLegacyRegion;
EFI_PCI_ROOT_BRIDGE_IO_PROTOCOL *mPciRootBridgeIo;

void	*gDMBMRomPtr = NULL;
UINTN	gDMBMRomSize = 0;

/**
    Procedure:   GetSataInfo
    Description: Get Ide Infomation for DMBM boot
        
    @param DMBM_PATA_TABLE *DMBMParaTablePtr                           
    
    @retval EFI_STATUS
    
**/
EFI_STATUS SetSataInfoTable (
    DMBM_PATA_TABLE *DMBMParaTablePtr )
{
    EFI_STATUS              Status = EFI_SUCCESS;
    UINT16                  PciData;
    SATA_INFORMATION_TABLE  SataInforTable;
    SATA_INFORMATION_TABLE  *SataInforTablePtr = NULL;
    VOID*                   legX16dest;
    UINTN                   legX16size;

    //
    //Table2 : SATA Information Table
    //
    //Set table default data 0.
    SataInforTablePtr = &SataInforTable;
    pBS->SetMem(SataInforTablePtr, sizeof(SATA_INFORMATION_TABLE), 0);

    mPciRootBridgeIo->Pci.Read(mPciRootBridgeIo,
                    EfiPciIoWidthUint16,
                    EFI_PCI_CFG_ADDRESS(L_SATA0_BUS, L_SATA0_DEV, L_SATA0_FUN, 0x10),
                    1,
                    &PciData );

	SataInforTablePtr->NativeSataPriCmdBlkBase8 = PciData & 0xfffe;

    mPciRootBridgeIo->Pci.Read(mPciRootBridgeIo,
                EfiPciIoWidthUint16,
                EFI_PCI_CFG_ADDRESS(L_SATA0_BUS, L_SATA0_DEV, L_SATA0_FUN, 0x14),
                1,
                &PciData );

    SataInforTablePtr->NativeSataPriCtlBlkBase4 = PciData & 0xfffe + 2;

    mPciRootBridgeIo->Pci.Read(mPciRootBridgeIo,
                EfiPciIoWidthUint16,
                EFI_PCI_CFG_ADDRESS(L_SATA0_BUS, L_SATA0_DEV, L_SATA0_FUN, 0x18),
                1,
                &PciData );

    SataInforTablePtr->NativeSataSecCmdBlkBase8 = PciData & 0xfffe;

    mPciRootBridgeIo->Pci.Read(mPciRootBridgeIo,
                    EfiPciIoWidthUint16,
                    EFI_PCI_CFG_ADDRESS(L_SATA0_BUS, L_SATA0_DEV, L_SATA0_FUN, 0x1c),
    				1,
    				&PciData );

    SataInforTablePtr->NativeSataSecCtlBlkBase4 = PciData & 0xfffe + 2;

    //copy SATA_INFORMATION_TABLE to F000.
    legX16dest = NULL;
    legX16size = sizeof(SATA_INFORMATION_TABLE);
    Status = mLegacyBios->GetLegacyRegion(mLegacyBios, legX16size+SEG_ALIGNMENT, F0000_BIT,
        SEG_ALIGNMENT, &legX16dest );
    if(!EFI_ERROR(Status)) 
    {
        mLegacyBios->CopyLegacyRegion(mLegacyBios, legX16size, legX16dest, SataInforTablePtr);
        DMBMParaTablePtr->SataTableOffset = (UINT16)legX16dest;
    }

    LEM_DEBUG (( DEBUG_VERBOSE, ".......SataInforTablePtr:%x Status:%r\n",legX16dest,Status));

    return Status;
}

/**
    Procedure:   DmbmGetIdeInfo
    Description: Get Ide Infomation for DMBM boot
        
    @param DMBM_PATA_TABLE *DMBMParaTablePtr                           
    
    @retval EFI_STATUS
    
**/
EFI_STATUS 
DmbmGetIdeInfo (
  DMBM_PATA_TABLE *DMBMParaTablePtr 
)
{
    EFI_STATUS          Status = EFI_SUCCESS;
    UINT8               Index,Buffer8;
    UINTN               HandleCount;
    UINT32              IdeChannel;
    UINT32              IdeDevice;
    UINT32              BufferSize = 0;
    UINT64		        IDEPMNumSectors = 0; // Ide PM 
    UINT64              IDEPSNumSectors = 0; // Ide PS 
    UINT64		        IDESMNumSectors = 0; // Ide SM 
    UINT64              IDESSNumSectors = 0; // Ide SS 
    UINT64              Sata0NumSectors = 0; // Sata 0 
    UINT64              Sata1NumSectors = 0; // Sata 1 
    UINT64              Sata2NumSectors = 0; // Sata 2 
    UINT64              Sata3NumSectors = 0; // Sata 3
    UINT64              NumSectors = 0;
    UINT8               DeviceType,IsSupport48Bit;
    EFI_HANDLE          *HandleBuffer = NULL;
    IDENTIFY_DATA       *IdentifyDriveInfo = NULL;
    PCI_DEVICE_PATH     *PciDevicePath = NULL;
    HDD_SECTOR_TABLE    HDDSectorTable;
    HDD_SECTOR_TABLE    *HDDSectorTablePtr = NULL;
    VOID*               legX16dest;
    UINTN               legX16size;
    EFI_DISK_INFO_PROTOCOL      *mDiskInfo;
    EFI_DEVICE_PATH_PROTOCOL    *mDevicePath;
    EFI_DEVICE_PATH_PROTOCOL    *mDevicePathNode;
    UINT8                       TotalSectorParaTableFlag = 0;
						                //bit 0 - IDEPMHdTotalSector;
						                //bit 1 - IDEPSHdTotalSector;
						                //bit 2 - IDESMHdTotalSector;
						                //bit 3 - IDESSHdTotalSector;
						                //bit 4 - NativeSata0HdTotalSector;
						                //bit 5 - NativeSata1HdTotalSector;
						                //bit 6 - NativeSata2HdTotalSector;
						                //bit 7 - NativeSata3HdTotalSector;

    //
    // Table3 : Total Sector Para Table of IDE and SATA Native Mode
    //

    //Set table default data 0.
    HDDSectorTablePtr = &HDDSectorTable;
    pBS->SetMem (HDDSectorTablePtr, sizeof(HDD_SECTOR_TABLE), 0);

    // Get IDE Infomation
    Status = pBS->LocateHandleBuffer (ByProtocol, \
                                    &gEfiDiskInfoProtocolGuid, NULL, \
                                    &HandleCount, &HandleBuffer );
    if (EFI_ERROR(Status)) HandleCount = 0;

 	for (Index = 0; Index < HandleCount; Index++) {
        Status = pBS->HandleProtocol (HandleBuffer[Index], \
                     &gEfiDevicePathProtocolGuid, (VOID*)&mDevicePath );
        ASSERT_EFI_ERROR(Status);

        mDevicePathNode = mDevicePath;

        while (!isEndNode (mDevicePathNode)) {
            if ((mDevicePathNode->Type == HARDWARE_DEVICE_PATH) && \
                (mDevicePathNode->SubType == HW_PCI_DP)) {
                    PciDevicePath = (PCI_DEVICE_PATH *) mDevicePathNode;
                    break;
            }
  
            mDevicePathNode = NEXT_NODE (mDevicePathNode);
        } // End while

        if (PciDevicePath == NULL) continue;

        //Check Sata Controller.
        if (!(PciDevicePath->Device == L_SATA0_DEV && PciDevicePath->Function == L_SATA0_FUN) && \
            !(PciDevicePath->Device == L_SATA1_DEV && PciDevicePath->Function == L_SATA1_FUN))
            continue;

        Status = pBS->HandleProtocol (HandleBuffer[Index], \
                                    &gEfiDiskInfoProtocolGuid,
                                    &mDiskInfo );
        ASSERT_EFI_ERROR (Status);

        Status = mDiskInfo->WhichIde (mDiskInfo, &IdeChannel, \
                                    &IdeDevice );
        ASSERT_EFI_ERROR (Status);

        Status = pBS->AllocatePool(EfiBootServicesData, \
                                    sizeof (IDENTIFY_DATA), &IdentifyDriveInfo);
        ASSERT_EFI_ERROR (Status);

        pBS->SetMem(IdentifyDriveInfo, sizeof (IDENTIFY_DATA), 0); 

        BufferSize = sizeof (IDENTIFY_DATA);
        Status = mDiskInfo->Identify (mDiskInfo, IdentifyDriveInfo, \
                                  		&BufferSize );
        ASSERT_EFI_ERROR (Status);

        NumSectors = 0;
        DeviceType = 0;
        IsSupport48Bit = 0;
        if (!(IdentifyDriveInfo->General_Config_0 & ATAPI_DEVICE)) 
        {
            DeviceType = 1; //HDD
            if (IdentifyDriveInfo->Command_Set_Supported_83 & _48_BIT_ADDRESS_SUPPORTED ) { 
                NumSectors = IdentifyDriveInfo->LBA_48; 
                IsSupport48Bit = 1;
            }else {
                NumSectors = IdentifyDriveInfo->Addressable_Sector_60; 
                IsSupport48Bit = 0;
            }
        }else {
            DeviceType = 2; //not HDD       
        }

        if (IdentifyDriveInfo) 
        {
            pBS->FreePool (IdentifyDriveInfo);
            IdentifyDriveInfo = NULL;
        }


        if(PciDevicePath->Device == L_SATA0_DEV && PciDevicePath->Function == L_SATA0_FUN)
        {
            //check the PI.
            Buffer8 = 0;
            mPciRootBridgeIo->Pci.Read(mPciRootBridgeIo,
                                    EfiPciIoWidthUint8,
                                    EFI_PCI_CFG_ADDRESS(L_SATA0_BUS, L_SATA0_DEV, L_SATA0_FUN, 0x09),
    				                1,
    				                &Buffer8 );

            if((IdeChannel == 0) && (IdeDevice ==0 ))
            { 
                // PM
                if((Buffer8 & 0x01) == 0x01) 
                {
                    //Native Pci-mode
                    DMBMParaTablePtr->NativeSataPMInfo = DeviceType;
                    TotalSectorParaTableFlag |= 0x10;
                    Sata0NumSectors = NumSectors;
                    if(IsSupport48Bit) DMBMParaTablePtr->HDDFeatureFlag |= 0x10;
                }else{
                    //Compatibility mode
                    TotalSectorParaTableFlag |= 0x01;
                    IDEPMNumSectors = NumSectors; // Ide Size
                    if(IsSupport48Bit) DMBMParaTablePtr->HDDFeatureFlag |= 0x01;
                }
            } 
            else if((IdeChannel == 0) && (IdeDevice ==1 ))
            {
                // PS
                if((Buffer8 & 0x01) == 0x01) 
                {
                    //Native Pci-mode
                    DMBMParaTablePtr->NativeSataPSInfo = DeviceType;
                    TotalSectorParaTableFlag |= 0x20;
                    Sata1NumSectors = NumSectors;
                    if(IsSupport48Bit) DMBMParaTablePtr->HDDFeatureFlag |= 0x20;
                }else{
                    //Compatibility mode
                    TotalSectorParaTableFlag |= 0x02;
                    IDEPSNumSectors = NumSectors; 
                    if(IsSupport48Bit) DMBMParaTablePtr->HDDFeatureFlag |= 0x02;
                }
            }
            else if((IdeChannel == 1) && (IdeDevice ==0 ))
            {
                // SM
                if((Buffer8 & 0x04) == 0x04) 
                {
                    //Native Pci-mode
                    DMBMParaTablePtr->NativeSataSMInfo = DeviceType;
                    TotalSectorParaTableFlag |= 0x40;
                    Sata2NumSectors = NumSectors;
                    if(IsSupport48Bit) DMBMParaTablePtr->HDDFeatureFlag |= 0x40;
                }else{
                    //Compatibility mode                
                    TotalSectorParaTableFlag |= 0x04;
                    IDESMNumSectors = NumSectors; 
                    if(IsSupport48Bit) DMBMParaTablePtr->HDDFeatureFlag |= 0x04;
                }
            }
            else if((IdeChannel == 1) && (IdeDevice ==1 ))
            {
                // SS
                if((Buffer8 & 0x04) == 0x04) 
                {
                    //Native Pci-mode
                    DMBMParaTablePtr->NativeSataSSInfo = DeviceType;
                    TotalSectorParaTableFlag |= 0x80;
                    Sata3NumSectors = NumSectors;
                    if(IsSupport48Bit) DMBMParaTablePtr->HDDFeatureFlag |= 0x80;
                }else{
                    //Compatibility mode              
                    TotalSectorParaTableFlag |= 0x08;
                    IDESSNumSectors = NumSectors; 
                    if(IsSupport48Bit) DMBMParaTablePtr->HDDFeatureFlag |= 0x08;
                }
            }
        }
        else if(PciDevicePath->Device == L_SATA1_DEV && PciDevicePath->Function == L_SATA1_FUN) 
        { 
            //check the PI.
            Buffer8 = 0;
            mPciRootBridgeIo->Pci.Read(mPciRootBridgeIo,
                                    EfiPciIoWidthUint8,
                                    EFI_PCI_CFG_ADDRESS(L_SATA1_BUS, L_SATA1_DEV, L_SATA1_FUN, 0x09),
    				                1,
    				                &Buffer8 );
            if((IdeChannel == 0) && (IdeDevice ==0 ))
            { 
                // PM
                if((Buffer8 & 0x01) == 0x01) 
                {
                    //Native Pci-mode
                }else{
                    //Compatibility mode
                }
            } 
            else if((IdeChannel == 0) && (IdeDevice ==1 ))
            {
                // PS
                if((Buffer8 & 0x01) == 0x01) 
                {
                    //Native Pci-mode
                }else{
                    //Compatibility mode
                }
            }
            else if((IdeChannel == 1) && (IdeDevice ==0 ))
            {
                // SM
                if((Buffer8 & 0x04) == 0x04) 
                {
                    //Native Pci-mode
                }else{
                    //Compatibility mode                
                }
            }
            else if((IdeChannel == 1) && (IdeDevice ==1 ))
            {
                // SS
                if((Buffer8 & 0x04) == 0x04) 
                {
                    //Native Pci-mode
                }else{
                    //Compatibility mode              
                }
            }
        } 
    } // End for 

	if (HandleBuffer ) pBS->FreePool (HandleBuffer);

    //build SATA_INFORMATION_TABLE.
    Status = SetSataInfoTable (DMBMParaTablePtr );
    if(EFI_ERROR(Status)) {
        LEM_DEBUG (( DEBUG_VERBOSE, "Build SATA_INFORMATION_TABLE ERROR!!! \n"));
    }

	if(TotalSectorParaTableFlag )
    {
        //IDE_HDD0_Total_Sectors
        if(TotalSectorParaTableFlag & 0x01) {
			MemCpy (HDDSectorTablePtr->IDE_HDD0_Total_Sectors, \
                                    (UINT8 *)&IDEPMNumSectors, 8);
        } else if(TotalSectorParaTableFlag & 0x10) {
			MemCpy (HDDSectorTablePtr->IDE_HDD0_Total_Sectors, \
                                    (UINT8 *)&Sata0NumSectors, 8);   
        }

        //IDE_HDD1_Total_Sectors    
		if(TotalSectorParaTableFlag & 0x02) {
			MemCpy (HDDSectorTablePtr->IDE_HDD1_Total_Sectors, \
                                    (UINT8 *)&IDEPSNumSectors, 8);	
        } else if(TotalSectorParaTableFlag & 0x20) {
			MemCpy (HDDSectorTablePtr->IDE_HDD1_Total_Sectors, \
                                    (UINT8 *)&Sata1NumSectors, 8);
        }

        //IDE_HDD2_Total_Sectors
        if(TotalSectorParaTableFlag & 0x04) {
			MemCpy (HDDSectorTablePtr->IDE_HDD2_Total_Sectors, \
                                    (UINT8 *)&IDESMNumSectors, 8);
        } else if(TotalSectorParaTableFlag & 0x40) {
			MemCpy (HDDSectorTablePtr->IDE_HDD2_Total_Sectors, \
                                    (UINT8 *)&Sata2NumSectors, 8);
        }

        //IDE_HDD3_Total_Sectors        
		if(TotalSectorParaTableFlag & 0x08) {
			MemCpy (HDDSectorTablePtr->IDE_HDD3_Total_Sectors, \
                                    (UINT8 *)&IDESSNumSectors, 8);
        } else if(TotalSectorParaTableFlag & 0x80) {
			MemCpy (HDDSectorTablePtr->IDE_HDD3_Total_Sectors, \
                                    (UINT8 *)&Sata3NumSectors, 8);
        }
    }

    //copy HDD_SECTOR_TABLE to F000.
    legX16dest = NULL;
    legX16size = sizeof(HDD_SECTOR_TABLE);
    Status = mLegacyBios->GetLegacyRegion(mLegacyBios, legX16size+SEG_ALIGNMENT,F0000_BIT,
        SEG_ALIGNMENT, &legX16dest );
    if(!EFI_ERROR(Status)) 
    {
        mLegacyBios->CopyLegacyRegion(mLegacyBios, legX16size, legX16dest, HDDSectorTablePtr);
        DMBMParaTablePtr->IDEHDDTotalSectorOffset = (UINT16)legX16dest;
    }

    LEM_DEBUG (( DEBUG_VERBOSE, ".......HDDSectorTablePtr:%x Status:%r\n",legX16dest,Status));

	return Status;
}

/**
    Procedure:   InitDMBMPatameterTable
    Description: Initial DMBM Parameter Table!
        
    @param VOID                       
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
InitDMBMPatameterTable (
  VOID
)
{
	EFI_STATUS                      Status = EFI_SUCCESS;
	DMBM_PATA_TABLE                 DMBMParaTable;
    DMBM_PATA_TABLE                 *DMBMParaTablePtr;
//LEM_D20120727_LL_UEFIDMBM++>
    UINT8                           DMBMHOTKey;
//+<<
    VOID*                           legX16dest;
    UINTN                           legX16size;
    UINT8                           MfgFlag = 0;
    UINTN                           VariableSize;
    
    
    //Set table default data 0.
    DMBMParaTablePtr = &DMBMParaTable;
    pBS->SetMem (DMBMParaTablePtr, sizeof(DMBM_PATA_TABLE), 0);

	//SignStr[10]:Header String "LegendKirk"
	pBS->CopyMem (DMBMParaTablePtr->SignStr, "LegendKirk", sizeof(UINT8) * 10); 

	//TableSize:DMBM Para Table Size
	DMBMParaTablePtr->TableSize = sizeof(DMBM_PATA_TABLE);

    //Provider:Reserved (OEM BIOS Provider).
	DMBMParaTablePtr->OEMBIOSProvider = 0;

    //Resvd1[17]:
	MemSet (DMBMParaTablePtr->Resvd1, sizeof(UINT8) * 17, 0x00); 

    //CMOSParaOffset:
	DMBMParaTablePtr->CMOSParaOffset = CMOS_PARA_OFFSET;
    //clear cmos para in MFG. 
    VariableSize = sizeof(UINT8);
	Status = pRS->GetVariable( L"SMBIOSMFG",
			&gLenovoGlobalVariableGuid,
			NULL,
			&VariableSize,
			&MfgFlag
            );
    if((!EFI_ERROR(Status)) && (MfgFlag == 1)) {
        //clear cmos para
        IoWrite8(0x70, CMOS_PARA_OFFSET);
        IoWrite8(0x71, 0x00);
    }

    //Resvd3[1]:
	MemSet (DMBMParaTablePtr->Resvd3, sizeof(UINT16) * 1, 0x00); 

    //BootKey:Get Boot Key from hot key!
//LEM_D20120727_LL_UEFIDMBM+>>
    VariableSize = sizeof(UINT8);
	Status = pRS->GetVariable( L"DMBMHOTKey",
			&gLenovoDmVariableGuid,
			NULL,
			&VariableSize,
			&DMBMHOTKey
            );
    if(EFI_ERROR(Status)) DMBMHOTKey = 0;
	DMBMParaTablePtr->BootKey = DMBMHOTKey;
//+<<<
    //Resvd4[1];Resvd5[6];Resvd6[1];Resvd7[1];
	MemSet(DMBMParaTablePtr->Resvd4, sizeof(UINT8) * 9, 0x00); 

    //Resvd8[1]
	MemSet(DMBMParaTablePtr->Resvd8, sizeof(UINT8) * 1, 0x00); 

    //IDEHDDTotalSectorOffset:
	Status = DmbmGetIdeInfo(DMBMParaTablePtr);
    if(EFI_ERROR(Status)) {
        LEM_DEBUG (( DEBUG_VERBOSE, "Building DMBM_PATA_TABLE has some problem ... \n"));  
    }

    //copy DMBM_PATA_TABLE to F000.
    legX16dest = NULL;
    legX16size = sizeof(DMBM_PATA_TABLE);
    Status = mLegacyBios->GetLegacyRegion(mLegacyBios, legX16size+SEG_ALIGNMENT, F0000_BIT, 
        SEG_ALIGNMENT, &legX16dest );
    if(!EFI_ERROR(Status)) {
        mLegacyBios->CopyLegacyRegion(mLegacyBios, legX16size, legX16dest, DMBMParaTablePtr);
    }
    LEM_DEBUG (( DEBUG_VERBOSE, ".......DMBMParaTablePtr:%x Status:%r\n",legX16dest,Status));

	return Status;
} 

/**
    Procedure:   ProcessDMBMRom
    Description:  Executes Option ROMs that are not associated with PCI device,
                  e.g. PXE base code image.
                  
    @param[in] EFI_EVENT    Event,
    @param[in] VOID       *Context
    
    @retval EFI_STATUS
    
**/
VOID
ProcessDMBMRom (
    IN EFI_EVENT    Event,
    IN VOID       *Context
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    EFI_IA32_REGISTER_SET           RegSet;
    UINT8                           *RomImageStart, *TempPtr=NULL;
    UINT16 	                        RomImageSegment, RomImageOffset;
//LEM_D20120110_JW_DMBMRUNFLAG >>>
    UINTN                           VariableSize;	
    UINT8                           DMBMRunFlag = 0x00;
//LEM_D20150802_CZ_Win7PreloadFail start
    UINT32                          Granularity;
    
    
    PERF_START (NULL,"ProcessDMBMRom", NULL, 0);
    
    pBS->CloseEvent(Event);
//LEM_D20150802_CZ_Win7PreloadFail End
    
    VariableSize = sizeof(UINT8);
    Status = pRS->GetVariable( L"DMBMRunFlag",
                &gLenovoDmVariableGuid,
                NULL,
                &VariableSize,
                &DMBMRunFlag
                );
    if ((!EFI_ERROR(Status))&& DMBMRunFlag == 0x55) goto Exit;
    
    DMBMRunFlag = 0x55;
    Status = pRS->SetVariable( L"DMBMRunFlag",
                    &gLenovoDmVariableGuid,
                    EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_BOOTSERVICE_ACCESS,
                    VariableSize,
                    &DMBMRunFlag
                    );
    
//LEM_D20120110_JW_DMBMRUNFLAG <<<
    
    //store 0:500~A000:0
    TempPtr = NULL;
    Status = pBS->AllocatePool(EfiBootServicesData, (0xA0000 - 0x500), &TempPtr);
    pBS->CopyMem(TempPtr, (UINT8*)(UINTN)0x500, (0xA0000 - 0x500));
    
    RomImageStart = (UINT8 *)0x70000;
    pBS->CopyMem(RomImageStart, gDMBMRomPtr, gDMBMRomSize);
    
    // Run lenovo DMBM rom 
    RomImageSegment = (UINT16)((UINT32)RomImageStart>>4);
    RomImageOffset = 3;
    MemSet(&RegSet, sizeof (EFI_IA32_REGISTER_SET),0);
    
    Status = mLegacyRegion->UnLock( mLegacyRegion, 0xC0000, 0x40000, &Granularity);
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] DMBM UnLock = %r \n",Status));
    Status = mLegacyBios->FarCall86 (mLegacyBios, RomImageSegment, RomImageOffset, &RegSet, 0, 0);
    ASSERT_EFI_ERROR(Status);
    Status = mLegacyRegion->Lock( mLegacyRegion, 0xC0000, 0x40000, &Granularity );
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] DMBM Lock = %r \n",Status));
    
    //restore 0:500~EBDA Low base.
    if(TempPtr) {
        pBS->CopyMem((UINT8*)(UINTN)0x500, TempPtr, (((UINTN)(*(UINT16*)0x40e))<<4) - 0x500 );    
        pBS->FreePool (TempPtr);
    }
    
Exit:
    PERF_END (NULL,"ProcessDMBMRom", NULL, 0);
    
    return;
}

VOID SignalProtocolEvent(
  IN EFI_GUID *ProtocolGuid
)
{
    EFI_HANDLE  Handle = NULL;
    
    
    pBS->InstallProtocolInterface (
        &Handle, ProtocolGuid, EFI_NATIVE_INTERFACE,NULL
    );
    pBS->UninstallProtocolInterface (
        Handle, ProtocolGuid, NULL
    );
    
    return;
}

/**
    Procedure:   Boot_DMBM
    Description:  The real function of DMBM,it will run when Legacy boot event 
                  signaled(in legacyboot function in Csm.c ).

    @param[in] EFI_EVENT    Event,
    @param[in] VOID       *Context
    
    @retval VOID
    
**/
VOID PreBoot_DMBM (
    IN EFI_EVENT    Event,
    IN VOID       *Context
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
//LEM_D20150802_CZ_Win7PreloadFail start
    UINTN                           VariableSize;
    UINT8                           DMBMRunFlag = 0x00;
    
    UINT8                           CMOSPARAValue = 0;
    UINT8 	                        BootKey[7] = {6,8,0xa,0xc,0xd,0xf,0x10}; //DMBM_PATA_TABLE BootKey 
    UINT8                           i;
    UINT8                           DMBMHOTKey = 0;
    
    
    PERF_START (NULL,"PreBoot_DMBM", NULL, 0);
    pBS->CloseEvent(Event);
    
    VariableSize = sizeof(UINT8);
    Status = pRS->GetVariable( L"DMBMHOTKey",
                        &gLenovoDmVariableGuid,
                        NULL,
                        &VariableSize,
                        &DMBMHOTKey
                    );
    if(EFI_ERROR(Status)) DMBMRunFlag = 0x55;
   
    IoWrite8(0x70, CMOS_PARA_OFFSET);
    CMOSPARAValue = IoRead8(0x71);   
    for(i=0;i<sizeof(BootKey);i++){
        if(CMOSPARAValue == BootKey[i] || DMBMHOTKey == BootKey[i] ){
           break;
        }
    }
    if(i == sizeof(BootKey)) DMBMRunFlag = 0x55;
   
    if(DMBMRunFlag == 0x55){
        Status = pRS->SetVariable( L"DMBMRunFlag",
                            &gLenovoDmVariableGuid,
                            EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_BOOTSERVICE_ACCESS,
                            VariableSize,
                            &DMBMRunFlag
                        ); 
        goto Exit;
    }
//LEM_D20150802_CZ_Win7PreloadFail start End	            
    
    LEM_DEBUG (( DEBUG_VERBOSE, "----- PreBoot_DMBM start -----\n"));
    
    Status = pBS->LocateProtocol(&gEfiPciRootBridgeIoProtocolGuid, \
                                    NULL, &mPciRootBridgeIo);
    ASSERT_EFI_ERROR(Status);

    Status = pBS->LocateProtocol (&gEfiLegacyBiosProtocolGuid,\
                                    NULL, &mLegacyBios);
    ASSERT_EFI_ERROR(Status);
    
    Status = pBS->LocateProtocol (&gEfiLegacyRegion2ProtocolGuid, NULL, &mLegacyRegion);
    ASSERT_EFI_ERROR(Status);
    
    //Build DMBM Para Table Contents.
    Status = InitDMBMPatameterTable();
    if(EFI_ERROR(Status)) goto Exit;
    
#if defined LEMSAPAMLock_SUPPORT && LEMSAPAMLock_SUPPORT == 1
    SignalProtocolEvent(&gLenovoSkipSAPAMLockGuid);
#endif
    
Exit:
    PERF_END (NULL,"PreBoot_DMBM", NULL, 0);
    
    return;
}

/**
    Procedure:   LocateAndLoadRawData
    Description:  This fills the PubKey and Marker structures of SLIC table.

    @param[in] EFI_GUID *FfsGuid,  - Pointer to GUID of the FFS file to read
    @param[in] VOID *Address,      - Address of the buffer to read data into
    @param[in] UINTN *Size,        - Size of the buffer
    
    @retval EFI_STATUS    - Successful
            EFI_NOT_FOUND - Couldn't find the binaries
**/
EFI_STATUS LocateAndLoadRawData(
    IN EFI_GUID *FfsGuid,
    IN VOID *Address,
    IN UINTN *Size )
{
    EFI_STATUS                   Status = EFI_SUCCESS;
    EFI_HANDLE                   *HandleBuffer = NULL;
    UINTN                        NumberOfHandles;
    UINTN                        Index;
    UINT32                       Authentication;
    EFI_FIRMWARE_VOLUME2_PROTOCOL *FwVolumeProtocol = NULL;
    
    
    // Locate the Firmware volume protocol
    Status = pBS->LocateHandleBuffer(
        ByProtocol,
        &gEfiFirmwareVolume2ProtocolGuid, 
        NULL,
        &NumberOfHandles,
        &HandleBuffer
    );
    if (EFI_ERROR(Status)) 
        return Status;
    
    // Find and read raw data
    for (Index = 0; Index < NumberOfHandles; Index++) {

        Status = pBS->HandleProtocol(
            HandleBuffer[Index],
            &gEfiFirmwareVolume2ProtocolGuid,
            &FwVolumeProtocol
        );
        if (EFI_ERROR(Status)) 
            continue;
        
        Status = FwVolumeProtocol->ReadSection(
            FwVolumeProtocol,
            FfsGuid,
            EFI_SECTION_RAW,
            0x0,
            Address,
            Size,
            &Authentication
        );
        if (Status == EFI_SUCCESS) 
            break;
    }
    
    pBS->FreePool(HandleBuffer);
    return Status;
}

/**
    Procedure:   DMBM_EntryPoint
    Description:  DMBM driver entry point
        
    @param[in]EFI_HANDLE         ImageHandle,
    @param[in]EFI_SYSTEM_TABLE   *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS DMBM_EntryPoint(
    IN EFI_HANDLE         ImageHandle,
    IN EFI_SYSTEM_TABLE   *SystemTable )
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    EFI_EVENT                       gLegacyBootEvent;
    UINTN                           MemoryBlockAddress;
//LEM_D20120110_JW_DMBMRUNFLAG >>>
    UINTN                           VariableSize;
    UINT8                           DMBMRunFlag = 0x00;
//LEM_D20120110_JW_DMBMRUNFLAG <<<
    
    
    InitAmiLib(ImageHandle, SystemTable);	
    
//LenovoSupport_CSMOnOff >>>    if(LEMIsCsmOff()) return EFI_UNSUPPORTED;
//LenovoSupport_CSMOnOff <<<
    
    //MemoryBlockAddress
    MemoryBlockAddress = 0x800000;
    Status = pBS->AllocatePages(
                    AllocateAddress,
                    EfiBootServicesData,
                    256,
                    (EFI_PHYSICAL_ADDRESS*)&MemoryBlockAddress
                );
    if(EFI_ERROR(Status)){
        MemoryBlockAddress = 0;
        LEM_DEBUG (( DEBUG_VERBOSE, "AllocatePages MemoryBlockAddress Status:%r \n"));
    }
    
    Status = LocateAndLoadRawData(
            &mDmbmRomGuid,
            &gDMBMRomPtr,
            &gDMBMRomSize);
    if(EFI_ERROR(Status)) return Status;
    
    // Install call back function for DMBM on legacy boot event
    Status = CreateLegacyBootEvent(
                EFI_TPL_NOTIFY,
                PreBoot_DMBM,
                NULL,
                &gLegacyBootEvent);
    ASSERT_EFI_ERROR(Status);
    
//J_20100628_005 >>
//
{
    EFI_EVENT   Event;
    VOID        *Registration;
    EFI_GUID    guidRealLegacyBoot2 = {0x120d28aa, 0x6630, 0x46f0, 0x81, 0x57, 0xc0, 0xad, 0xc2, 0x38, 0x3b, 0xf5};

    RegisterProtocolCallback(
        &guidRealLegacyBoot2, ProcessDMBMRom,
        NULL,&Event, &Registration
        );
}
//J_20100628_005 <<
    
//LEM_D20120110_JW_DMBMRUNFLAG >>>
    VariableSize = sizeof(UINT8);
    Status = pRS->SetVariable( L"DMBMRunFlag",
                    &gLenovoDmVariableGuid,
                    EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_BOOTSERVICE_ACCESS,
                    VariableSize,
                    &DMBMRunFlag
                    );
//LEM_D20120110_JW_DMBMRUNFLAG <<<
    
    return Status;
}

//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
