//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file SbDxe.c
    This file contains code for Southbridge initialization
    in the DXE stage

**/

// Module specific Includes
#include "SbDxe.h"
//EIP578185 	[USI][Lenovo-AIO][M90a-2] ¡§Frozen Check with Storage Device¡¨test fail >>
#define V_PCH_SATA_SUB_CLASS_CODE_AHCI      0x06
#define V_PCH_SATA_SUB_CLASS_CODE_RAID      0x04
//EIP578185 	[USI][Lenovo-AIO][M90a-2] ¡§Frozen Check with Storage Device¡¨test fail <<


//---------------------------------------------------------------------------
// Variable and External Declaration(s)
//---------------------------------------------------------------------------
#if RUNTIME_ERROR_LOGGING_SUPPORT
#if SB_PCIE_ERROR_LOG_SUPPORT
DEVICES_AFTER_PCIIO gDevicesTable[] = {
    { 0,    0x1B,    0, NULL },
    { 0,    0x1B,    1, NULL },
    { 0,    0x1B,    2, NULL },
    { 0,    0x1B,    3, NULL },
    { 0,    0x1B,    4, NULL },
    { 0,    0x1B,    5, NULL },
    { 0,    0x1B,    6, NULL },
    { 0,    0x1B,    7, NULL },
    { 0,    0x1C,    0, NULL },
    { 0,    0x1C,    1, NULL },
    { 0,    0x1C,    2, NULL },
    { 0,    0x1C,    3, NULL },
    { 0,    0x1C,    4, NULL },
    { 0,    0x1C,    5, NULL },
    { 0,    0x1C,    6, NULL },
    { 0,    0x1C,    7, NULL },
    { 0,    0x1D,    0, NULL },
    { 0,    0x1D,    1, NULL },
    { 0,    0x1D,    2, NULL },
    { 0,    0x1D,    3, NULL },
    { 0,    0x1D,    4, NULL },
    { 0,    0x1D,    5, NULL },
    { 0,    0x1D,    6, NULL },
    { 0,    0x1D,    7, NULL }
};

UINTN gDevicesTableCount = sizeof(gDevicesTable) / sizeof(DEVICES_AFTER_PCIIO);

#endif
#endif

#if defined SB_WATCHDOG_TIMER_PROTOCOL_SUPPORT && SB_WATCHDOG_TIMER_PROTOCOL_SUPPORT == 1
EFI_EVENT 					mWatchdogEvent;
UINT64 						mWatchdogPeriod = 0;
EFI_WATCHDOG_TIMER_NOTIFY 	mWatchdogNotifyFunction = NULL;
#endif

#if defined SB_8259_PROTOCOL_SUPPORT && SB_8259_PROTOCOL_SUPPORT == 1
UINT8 gMasterBase;
UINT8 gSlaveBase;

// Initially in protected mode. (0 = Real, 1 = 32 bit protected)
UINT8 gMode = 1;

// Initially all Real IRQs masked, protected masked
UINT16 gIrqMask[2] = {0xffff, 0xffff};

// Initially all Real IRQs Edge, protected Edge.
UINT16 gIrqTrigger[2] = {0, 0};
#endif

EFI_S3_SAVE_STATE_PROTOCOL	*gBootScript = NULL;
VOID						*gSbInitNotifyReg = NULL;
VOID						*gCsmOpromReg = NULL;
VOID						*gSbSetupNvramUpdatedReg = NULL;
PCH_NVS_AREA_PROTOCOL		*gPchNvsAreaProtocol = NULL;
SB_NVS_AREA_PROTOCOL		gSbNvsAreaProtocol;

#if defined(LSIPCIEDEVICE_SUPPORT) && LSIPCIEDEVICE_SUPPORT == 1
VOID					*gLSINotifyReg = NULL;
EFI_EVENT				LSIDeviceEvent = NULL;
UINT32					*PciPcieAddr = NULL;
UINT32					LSIDeviceLength = 0;
#define LSI_VENDOR_ID	0x1000
#endif

// GUID Definition(s)
EFI_GUID gSetupGuid		 = SETUP_GUID;
#if defined(LSIPCIEDEVICE_SUPPORT) && LSIPCIEDEVICE_SUPPORT == 1
EFI_GUID gAmiLSIPathGuid = {0xC206DDF8, 0xB4D6, 0x4A5D, 0xB1, 0xE3, 0x74, 0x56, 0xEF, 0xB0, 0xB1, 0xF8};
#endif

#if (defined(AHCI_SUPPORT) && (AHCI_SUPPORT != 0))
static AHCI_PLATFORM_POLICY_PROTOCOL gAhciPlatformPolicy= {
    FALSE,                              // Legacy Raid option selected 
    TRUE,                               // AhciBus driver handles the ATAPI devices
    FALSE,                              // Drive LED on ATAPI Enable (DLAE)
#ifdef POWERUP_IN_STANDBY_SUPPORT
    POWERUP_IN_STANDBY_SUPPORT,         // PowerUpInStandby feature is supported or not
#else
    FALSE,
#endif
#ifdef POWERUP_IN_STANDBY_MODE
    POWERUP_IN_STANDBY_MODE,            // PowerUpInStandby mode
#else
    FALSE,
#endif
#ifdef DiPM_SUPPORT
    DiPM_SUPPORT,                       // Device Initiated power management
#else
    FALSE,
#endif
#ifdef ENABLE_DIPM
    ENABLE_DIPM,
#else
    FALSE,
#endif
    FALSE,                              // DeviceSleepSupport
    FALSE,                              // DeviceSleepEnable
#ifdef USE_PCIIO_MAP_ADDRESS_FOR_DATA_TRANSFER
    USE_PCIIO_MAP_ADDRESS_FOR_DATA_TRANSFER
#else
    FALSE
#endif
};
#endif

#if defined SB_WATCHDOG_TIMER_PROTOCOL_SUPPORT && SB_WATCHDOG_TIMER_PROTOCOL_SUPPORT == 1
EFI_WATCHDOG_TIMER_ARCH_PROTOCOL mWatchdog = {
    RegisterHandler,
    WatchdogSetTimerPeriod,
    WatchdogGetTimerPeriod
};
#endif

#if defined SB_8259_PROTOCOL_SUPPORT && SB_8259_PROTOCOL_SUPPORT == 1
EFI_LEGACY_8259_PROTOCOL gLegacy8259Protocol = {
    SetVectorBase,
    GetMask, 
    SetMask,
    SetMode,
    GetVector,
    EnableIrq, 
    DisableIrq,
    GetInterruptLine,
    EndOfInterrupt
};
#endif

//---------------------------------------------------------------------------
#if RaidDriver_SUPPORT
/**
    Install SATA UEFI RAID driver GUID for PCH SataDriver.

    @param VOID

    @retval VOID
**/
VOID
InstallPchSataUefiDriver (
    VOID
)
{
    SETUP_DATA  SetupData;
    PCH_SETUP   PchSetup;
    UINTN       Size;
#if defined(CSM_SUPPORT) && (CSM_SUPPORT == 1)
    UINT8       SecData = 0;
#endif // CSM_SUPPORT
    BOOLEAN     InstallRaidDriver = TRUE;
    EFI_HANDLE  Handle = NULL;
    EFI_STATUS  Status;
    EFI_GUID    PchEfiRaidDriverExecutionGuid = PCH_EFI_RAID_DRIVER_EXECUTION_GUID;

    Size = sizeof(SETUP_DATA);
    Status = pRS->GetVariable (L"Setup", &gSetupGuid, NULL, &Size, &SetupData);
    ASSERT_EFI_ERROR(Status);

    Size = sizeof(PCH_SETUP);
    Status = pRS->GetVariable (L"PchSetup", &gPchSetupVariableGuid, NULL, &Size, &PchSetup);
    ASSERT_EFI_ERROR(Status);

    if (PchSetup.SataInterfaceMode == SATA_MODE_RAID) {
#if defined(CSM_SUPPORT) && (CSM_SUPPORT == 1)
		Size = sizeof(UINT8);
		Status = pRS->GetVariable (L"SecureBoot", &gEfiGlobalVariableGuid, NULL, &Size, &SecData);

		if (!EFI_ERROR(Status) && (SecData != 0)) {
			// No CSM in secure boot mode
		} else {
			// If CsmSupport is 0, InstallRaidDriver is always TRUE.
			if ((SetupData.CsmSupport == 1) && (PchSetup.SataLegacyOrom == 1)) {
				InstallRaidDriver = FALSE;
			}
		}
#endif // CSM_SUPPORT

		DEBUG((DEBUG_INFO, "SB: InstallRaidDriver = %x\n", InstallRaidDriver));
		if (InstallRaidDriver) {
			Status = pBS->InstallProtocolInterface(
                      		&Handle,
                      		&PchEfiRaidDriverExecutionGuid,
                      		EFI_NATIVE_INTERFACE,
                      		NULL);
        	ASSERT_EFI_ERROR(Status);
#if (defined(AHCI_SUPPORT) && (AHCI_SUPPORT != 0))
        	//
        	// UEFI Raid driver enabled
        	//
        	gAhciPlatformPolicy.RaidDriverMode = TRUE;
        	//
        	// Uefi Raid driver supports the ATAPI device. So Ahcibus doesn't need to handle the ATAPI devices
        	//
        	gAhciPlatformPolicy.AhciBusAtapiSupport = FALSE;
#endif
    	}
	}
}
#endif

#if FORCE_USER_TO_SETUP_IF_CMOS_BAD                                  // [EIP88358] >>
/**
    BIOS force to enter setup if CMOS was bad.

    @param VOID

    @retval VOID
**/
VOID ForceSetupIfCmosBad (
	VOID
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    CMOS_BAD_HOB            *CmosBadHob;
    UINT32                  BootFlow = BOOT_FLOW_CONDITION_FIRST_BOOT;
    EFI_GUID                guidBootFlow = BOOT_FLOW_VARIABLE_GUID;
    EFI_GUID                ghoblistguid = HOB_LIST_GUID;
    EFI_GUID                CmosBadHobGuid = CMOS_BAD_HOB_GUID;

    CmosBadHob = GetEfiConfigurationTable(    //get hob list
                   pST,
                   &ghoblistguid);

    if(CmosBadHob == NULL) return;

    Status = FindNextHobByGuid (    //the hob exit when cmos is bad and creat hob success.
               &CmosBadHobGuid,
               (VOID **)&CmosBadHob);

    if(!EFI_ERROR(Status)) {
        DEBUG((DEBUG_INFO, "SB: Force to Setup.\n"));
        pRS->SetVariable(
               L"BootFlow",
               &guidBootFlow,
               EFI_VARIABLE_BOOTSERVICE_ACCESS,
               sizeof(BootFlow),
               &BootFlow);
    }
}
#endif                                                               // [EIP88358] <<

#if (ACPI_SUPPORT)
EFI_STATUS LocatePublishIdeSataAcpiTables(VOID); //EIP578185 	[USI][Lenovo-AIO][M90a-2] ¡§Frozen Check with Storage Device¡¨test fail >>

EFI_EVENT               mAcpiEvent;
VOID                    *mAcpiReg;
SB_ASL_BUFFER           *gSbAslBufPtr = NULL;
EFI_ACPI_TABLE_PROTOCOL *gAt;

/**
    This function will create all ACPI components for SB when
    ACPI table protocol is available.

    @param Event   - Event of callback
    @param Context - Context of callback.

    @retval VOID
**/

VOID
EFIAPI
CreateSbAcpiCallback (
    IN EFI_EVENT        Event,
    IN VOID             *Context
)
{
    EFI_STATUS  Status;

    // It must be only one instance of such protocol
    Status = pBS->LocateProtocol(&gEfiAcpiTableProtocolGuid, NULL, (VOID **)&gAt);
    DEBUG((DEBUG_INFO, "SbDxe: LocateProtocol(ACPITableProtocol) = %r\n", Status));
    if(EFI_ERROR(Status)) return;
//EIP578185 	[USI][Lenovo-AIO][M90a-2] ¡§Frozen Check with Storage Device¡¨test fail >>
    Status = LocatePublishIdeSataAcpiTables();
    ASSERT_EFI_ERROR(Status); 
   //EIP578185 	[USI][Lenovo-AIO][M90a-2] ¡§Frozen Check with Storage Device¡¨test fail << 
    Status = UpdateDsdtAcpiTable();
    ASSERT_EFI_ERROR(Status);

    // Kill the Event
    pBS->CloseEvent(Event);
}
//EIP578185 	[USI][Lenovo-AIO][M90a-2] ¡§Frozen Check with Storage Device¡¨test fail >>
/**
        This function  will locate and publish the IDE.asl or SATA.asl 
        depending upon the mode IDE/AHCI. 

        @param VOID
    
        @retval VOID

**/
EFI_STATUS LocatePublishIdeSataAcpiTables(VOID)
{
    EFI_STATUS                    Status;
    EFI_HANDLE                    *HandleBuffer;
    UINTN                         NumberOfHandles;
    EFI_FV_FILETYPE               FileType;
    UINT32                        FvStatus;
    EFI_FV_FILE_ATTRIBUTES        Attributes;
    UINTN                         Size;
    UINTN                         Index;
    EFI_FIRMWARE_VOLUME2_PROTOCOL *FwVol = NULL;

    INTN                          Instance;
    UINTN                         AcpiTableKey;
    EFI_ACPI_COMMON_HEADER        *CurrentTable;
    EFI_ACPI_DESCRIPTION_HEADER   *SataAcpiTable = NULL;

    UINT8                         Data;
    BOOLEAN                       AhciFlag = FALSE;

    //Read the Sub class code register to check for ide/Ahci mode.
    Data = READ_PCI8_SATA(0x0A);

    if (Data == V_PCH_SATA_SUB_CLASS_CODE_AHCI || \
        Data == V_PCH_SATA_SUB_CLASS_CODE_RAID)
      AhciFlag = TRUE;
    //
    // Locate protocol.
    // There is little chance we can't find an FV protocol
    //
    TRACE((-1, "Locate FirmwareVolume2\n"));
    Status = pBS->LocateHandleBuffer (
                    ByProtocol,
                    &gEfiFirmwareVolume2ProtocolGuid,
                    NULL,
                    &NumberOfHandles,
                    &HandleBuffer
                    );
    ASSERT_EFI_ERROR (Status);

    //
    // Looking for FV with ACPI storage file
    //
    for (Index = 0; Index < NumberOfHandles; Index++) {
      //
      // Get the protocol on this handle
      // This should not fail because of LocateHandleBuffer
      //
      Status = pBS->HandleProtocol (
                    HandleBuffer[Index],
                    &gEfiFirmwareVolume2ProtocolGuid,
                    &FwVol
                    );
      ASSERT_EFI_ERROR (Status);

      //
      // See if it has the ACPI storage file
      //
      Size      = 0;
      FvStatus  = 0;
      Status = FwVol->ReadFile (
                      FwVol,
                      &gIdeSataAcpiTableStorageGuid,
                      NULL,
                      &Size,
                      &FileType,
                      &Attributes,
                      &FvStatus
                      ); 
      //
      // If we found it, then we are done
      //
      if (Status == EFI_SUCCESS) {
        break;
      }
    }

    //
    // Our exit status is determined by the success of the previous operations
    // If the protocol was found, Instance already points to it.
    //
    //
    // Free any allocated buffers
    //
    pBS->FreePool (HandleBuffer);

    //
    // Sanity check that we found our data file
    //
    ASSERT (FwVol);

    //
    // Read tables from the storage file.
    //
    Instance = 0;
    CurrentTable = NULL;
    
    
    while (Status == EFI_SUCCESS) {
      Status = FwVol->ReadSection (
                        FwVol,
                        &gIdeSataAcpiTableStorageGuid,
                        EFI_SECTION_RAW,
                        Instance,
                        &CurrentTable,
                        &Size,
                        &FvStatus
                        );

      if (!EFI_ERROR (Status)) {
        SataAcpiTable = (EFI_ACPI_DESCRIPTION_HEADER *) CurrentTable;
        if(AhciFlag) {
          //AHCI mode is Enabled
          if (MemCmp (&SataAcpiTable->OemTableId, "SataTabl", 8) == 0) {
            TRACE((-1, "SataTabl.asl found!!\n"));
            break;
          }
        } 
        Instance++;
        CurrentTable = NULL;
      }
    }

    if (SataAcpiTable == NULL) return EFI_NOT_FOUND;

    //
    // Update the SSDT table in the ACPI tables.
    //
    TRACE((-1, "InstallAcpiTable Sata.asl\n"));
    AcpiTableKey = 0;
    Status = gAt->InstallAcpiTable (gAt, SataAcpiTable, SataAcpiTable->Length, &AcpiTableKey);
    TRACE((-1, "InstallAcpiTable() = %r\n", Status));
    ASSERT_EFI_ERROR (Status);
    pBS->FreePool (SataAcpiTable);

    return Status;
}
//EIP578185 	[USI][Lenovo-AIO][M90a-2] ¡§Frozen Check with Storage Device¡¨test fail >>
/**
  Retrieves address of NHLT table from XSDT/RSDT.

  @retval NHLT_ACPI_TABLE*  Pointer to NHLT table if found
  @retval NULL              NHLT could not be found
**/

NHLT_ACPI_TABLE *
LocateNhltAcpiTable (
	VOID
)
{
  EFI_ACPI_3_0_ROOT_SYSTEM_DESCRIPTION_POINTER  *Rsdp;
  EFI_ACPI_DESCRIPTION_HEADER                   *Xsdt;
  NHLT_ACPI_TABLE                               *Nhlt;
  UINTN                                         Index;
  UINT32                                        Data32;
  EFI_STATUS                                    Status;
  Rsdp  = NULL;
  Nhlt  = NULL;

  ///
  /// Find the AcpiSupport protocol returns RSDP (or RSD PTR) address.
  ///
  DEBUG((DEBUG_INFO, "LocateNhltAcpiTable() Start\n"));

  Status = EfiGetSystemConfigurationTable (&gEfiAcpiTableGuid, (VOID *) &Rsdp);
  if (EFI_ERROR (Status) || (Rsdp == NULL)) {
    DEBUG((DEBUG_ERROR, "EFI_ERROR or Rsdp == NULL\n"));
    return NULL;
  }

  Xsdt = (EFI_ACPI_DESCRIPTION_HEADER *)(UINTN) Rsdp->XsdtAddress;
  if (Xsdt == NULL || Xsdt->Signature != EFI_ACPI_5_0_EXTENDED_SYSTEM_DESCRIPTION_TABLE_SIGNATURE) {
    // If XSDT has not been found, check RSDT
    Xsdt = (EFI_ACPI_DESCRIPTION_HEADER *)(UINTN) Rsdp->RsdtAddress;
    if (Xsdt == NULL || Xsdt->Signature != EFI_ACPI_5_0_ROOT_SYSTEM_DESCRIPTION_TABLE_SIGNATURE) {
      DEBUG((DEBUG_ERROR, "XSDT/RSDT == NULL or wrong signature\n"));
      return NULL;
    }
  }

  for (Index = sizeof (EFI_ACPI_DESCRIPTION_HEADER); Index < Xsdt->Length; Index = Index + sizeof (UINT32)) {
    Data32  = *(UINT32 *) ((UINT8 *) Xsdt + Index);
    Nhlt    = (NHLT_ACPI_TABLE *) (UINT32 *) (UINTN) Data32;
    if (Nhlt->Header.Signature == NHLT_ACPI_TABLE_SIGNATURE) {
      break;
    }
  }

  if (Nhlt == NULL || Nhlt->Header.Signature != NHLT_ACPI_TABLE_SIGNATURE) {
    DEBUG((DEBUG_ERROR, "Nhlt == NULL or wrong signature\n"));
    return NULL;
  }

  DEBUG((DEBUG_INFO, "Found NhltTable, Address = 0x%x\n", Nhlt));

  return Nhlt;
}

/**
  Sets NVS ACPI variables for _DSM accordingly to policy.

**/
VOID
UpdateRcNhltAcpiData (
  VOID
)
{
  EFI_STATUS          Status;    
  NHLT_ACPI_TABLE     *NhltTable;
  PCH_NVS_AREA        *mPchNvsArea;

  DEBUG((DEBUG_INFO, "UpdateRcNhltAcpiData() Start\n"));

  NhltTable = LocateNhltAcpiTable();

  if (NhltTable != NULL) {
      if(gPchNvsAreaProtocol == NULL) {
         Status = pBS->LocateProtocol (&gPchNvsAreaProtocolGuid, NULL, (VOID **)&gPchNvsAreaProtocol);
         if (EFI_ERROR(Status)) return;
      }
      mPchNvsArea = gPchNvsAreaProtocol->Area;

      DEBUG((DEBUG_INFO, "UpdateRcNhltAcpiData():\n NHLT Address = 0x%08x\n", (UINT32)(UINTN)NhltTable));

      mPchNvsArea->NHLA = (UINT32)(UINTN)NhltTable;
//    mPchNvsAreaProtocol->Area->NHLL = (UINT32)(NhltTable->Header.Length);
  }
  DEBUG((DEBUG_INFO, "UpdateRcNhltAcpiData() End\n"));
}

/**
    Update DSDT ACPI table.

    @param VOID

    @retval EFI_STATUS
**/
EFI_STATUS UpdateDsdtAcpiTable (
	VOID
)
{
  EFI_STATUS            Status;
  EFI_ACPI_SDT_HEADER   *DsdtPtr = NULL;
  EFI_PHYSICAL_ADDRESS  DsdtAddr;

  // Find DSDT ACPI Table
  Status = LibGetDsdt(&DsdtAddr, EFI_ACPI_TABLE_VERSION_ALL);
  if (EFI_ERROR(Status)) {
      DEBUG((DEBUG_ERROR, "SBDXE: Fail to Get DSDT - returned %r\n", Status));
      ASSERT_EFI_ERROR(Status);
  }
  DsdtPtr = (EFI_ACPI_SDT_HEADER*)(UINTN)DsdtAddr;
  DEBUG((DEBUG_INFO, "SBDXE: Found DSDT Table at 0x%08X\n", DsdtPtr));

  // Update TRAD/ULT DSDT Table.
  // Some PCH doesn't support RP1, so port swap is enabled for an unsupported platform.
  RpFunctionSwapDsdtUpdate ( DsdtPtr );

  return Status;
}
#endif

/**
    This function will Enable/Disable onchip PCI device in SB
    depend on SETUP questions.

    @retval VOID

**/

VOID ConfigPciDevices (
    VOID
)
{

}

/**
    This function creates all ACPI components supported by SB.

    @param VOID

    @retval VOID
**/

VOID CreateSbAcpiComponent (
	VOID
)
{
#if (ACPI_SUPPORT)
    EFI_STATUS      Status;
    VOID            *ProtocolPointer;

    Status = RegisterProtocolCallback ( 
               &gEfiAcpiTableProtocolGuid,
               CreateSbAcpiCallback,
               NULL,
               &mAcpiEvent,
               &mAcpiReg 
               );
    
    ASSERT_EFI_ERROR(Status);
    
    // If AcpiSupport protocol has been installed we can use it rigth on the way
    Status = pBS->LocateProtocol (
                    &gEfiAcpiTableProtocolGuid,
                    NULL,
                    (VOID **)&ProtocolPointer
                    );
    if (!EFI_ERROR(Status)) pBS->SignalEvent(mAcpiEvent);
#endif
}

/**
    This function tries to find the specific PCI Express extended
    capabilities ID structure address.

    @param Bus       - The PCI Bus number.
    @param Dev       - The PCI Device number.
    @param Fun       - The PCI Function number.
    @param FindCapId - the specific extended capabilities ID will be
        found.


    @retval EFI_SUCCESS Found the extended capabilities structure
        successfully, the input CapPtr16 will
        have the structure address.
    @retval EFI_NOT_FOUND Not found the extended capabilities
        structure.
**/

EFI_STATUS GetExtCapStrucAddr (
    IN UINT8		Bus,
    IN UINT8		Dev,
    IN UINT8		Fun,
    IN UINT16		FindCapId,
    IN UINT16		*CapPtr16
)
{
    UINT32          Buffer32;

    *CapPtr16 = 0x100;

    Buffer32 = READ_PCI32(Bus, Dev, Fun, *CapPtr16);
    while (Buffer32 != 0xffffffff) {
        if ((UINT16)Buffer32 == FindCapId) return EFI_SUCCESS;
        *CapPtr16 = (UINT16)((Buffer32 >> 20) & 0xfffc);
        if (*CapPtr16 == 0) break;
        Buffer32 = READ_PCI32(Bus, Dev, Fun, *CapPtr16);
    }
    return EFI_NOT_FOUND;
}

/**
    This callback function is called when a PciEnumerationComplete Protocol is
    installed.

    @param Event   - Event of callback
    @param Context - Context of callback.

    @retval EFI_SUCCESS
**/

VOID
EFIAPI
SbPciEnumerationCompleteCallback (
    IN EFI_EVENT        Event,
    IN VOID             *Context
)
{
    EFI_STATUS          Status;
    VOID                *ProtocolPointer;

    Status = pBS->LocateProtocol (&gEfiPciEnumerationCompleteProtocolGuid, NULL, (VOID **) &ProtocolPointer);
    if (EFI_ERROR(Status)) {
      return;
    }
    
    // Intel RC save Io Port Base Address in a global variable "mSmbusIoBase".
    // The value of "mSmbusIoBase" save before PCI enumeration.
    // When RC get the Io Port Base Address , it will check whether "mSmbusIoBase" has value and use it as Io Port Base Address.
    // However, PCI bus will adjust resources when PCI enumeration.
    // Io base address is different between before and after PCI enumeration.
    // It will cause we always get 0xFF as the status value and then return TIMEOUT.
    // So set original Smbus address back to Pci device and PcdSmbusBaseAddress is reserved for chipset.
    // Note: Intel update PcdSmbusBaseAddress in EfiPciHostBridgeEndResourceAllocation phase.    
    if (READ_PCI16_SMBUS (R_SB_SMBUS_DEVID) != 0xFFFF) {
      WRITE_PCI16_SMBUS (R_SB_SMBUS_BASE_ADDR, PcdGet16 (PcdSmbusBaseAddress));
      DEBUG ((DEBUG_INFO, "SbDxe.c: Update SmBus Base Address = %x\n", READ_PCI16_SMBUS (R_SB_SMBUS_BASE_ADDR) & B_SMBUS_CFG_BASE_BAR));
    }
    
    pBS->CloseEvent(Event);        
}

/**
    This callback function is called when a PCI I/O Protocol is
    installed.

    @param Event   - Event of callback
    @param Context - Context of callback.

    @retval EFI_SUCCESS
**/

VOID
EFIAPI
SbInitAfterDeviceInstall (
    IN EFI_EVENT        Event,
    IN VOID             *Context
)
{
    EFI_STATUS              Status;
    UINTN                   BufferSize = sizeof(EFI_HANDLE);
    EFI_HANDLE              Handle;
    EFI_PCI_IO_PROTOCOL     *PciIo;
    PCI_STD_DEVICE          Pci;
    UINTN                   PciSeg;
    UINTN                   PciBus;
    UINTN                   PciDev;
    UINTN                   PciFun;
#if defined(SB_I2C_HID_SUPPORT) && (SB_I2C_HID_SUPPORT == 1)        
    static UINTN            gEventCount = 8;  // This value should be the same with function check.
#else   
    static UINTN            gEventCount = 2;  // This value should be the same with function check.
#endif    
    
    Status = pBS->LocateHandle (
                    ByRegisterNotify,
                    NULL,
                    gSbInitNotifyReg,
                    &BufferSize,
                    &Handle 
                    );
    ASSERT_EFI_ERROR(Status);
    if (EFI_ERROR(Status)) return;
    
    // Locate PciIo protocol installed on Handle
    Status = pBS->HandleProtocol (Handle, &gEfiPciIoProtocolGuid, (VOID **)&PciIo);
    ASSERT_EFI_ERROR(Status);

    // Get PCI Device Bus/Device/Function Numbers
    Status = PciIo->GetLocation (PciIo, &PciSeg, &PciBus, &PciDev, &PciFun);
    ASSERT_EFI_ERROR(Status);

    DEBUG ((DEBUG_INFO, "PCI Bus, Device, function = %X, %X,%X\n", PciBus, PciDev, PciFun));

    if ((PciBus == SB_SMBUS_BUS) && (PciDev == SB_SMBUS_DEV) && (PciFun == SB_SMBUS_FUN)) {
      if ((READ_PCI32_SMBUS(R_SB_SMBUS_MBASE0_ADDR) & 0xFFFFFFF0) &&        // PCI_BASE_ADDRESSREG_OFFSET
         ((READ_PCI8_SMBUS(PCI_COMMAND_OFFSET) & BIT1) == 0))
        SET_PCI8_SMBUS(PCI_COMMAND_OFFSET, BIT1);       // EFI_PCI_COMMAND_MEMORY_SPACE

      if ((READ_PCI16_SMBUS(R_SMBUS_CFG_BASE) & B_SMBUS_CFG_BASE_BAR) &&
         ((READ_PCI8_SMBUS(PCI_COMMAND_OFFSET) & BIT0) == 0))
        SET_PCI8_SMBUS(PCI_COMMAND_OFFSET, BIT0);       // EFI_PCI_COMMAND_IO_SPACE

      gEventCount -= 1;
    }

#if defined(SB_I2C_HID_SUPPORT) && (SB_I2C_HID_SUPPORT == 1)
    if (((UINT8)PciBus == SB_BUS) && \
        (((UINT8)PciDev == SB_SIO_I2C0_DEV) || ((UINT8)PciDev == SB_SIO_I2C1_DEV) || \
         ((UINT8)PciDev == SB_SIO_I2C2_DEV) || ((UINT8)PciDev == SB_SIO_I2C3_DEV)) && \
        (((UINT8)PciFun == SB_SIO_I2C0_FUN) || ((UINT8)PciFun == SB_SIO_I2C1_FUN) || \
         ((UINT8)PciFun == SB_SIO_I2C2_FUN) || ((UINT8)PciFun == SB_SIO_I2C3_FUN))) {
      WRITE_PCI8(PciBus, PciDev, PciFun, PCI_COMMAND_OFFSET, BIT2|BIT1); //EFI_PCI_COMMAND_BUS_MASTER, EFI_PCI_COMMAND_MEMORY_SPACE
      gEventCount -= 1;
    }

    if (((UINT8)PciBus == SB_BUS) && \
        (((UINT8)PciDev == SB_SIO_I2C4_DEV) || ((UINT8)PciDev == SB_SIO_I2C5_DEV)) && \
        (((UINT8)PciFun == SB_SIO_I2C4_FUN) || ((UINT8)PciFun == SB_SIO_I2C5_FUN))) {
      WRITE_PCI8(PciBus, PciDev, PciFun, PCI_COMMAND_OFFSET, BIT2|BIT1); //EFI_PCI_COMMAND_BUS_MASTER, EFI_PCI_COMMAND_MEMORY_SPACE
      gEventCount -= 1;
    }
#endif

    if ((PciBus == SB_SATA_BUS) && (PciDev == SB_SATA_DEV) && (PciFun == SB_SATA_FUN)) {
      Status = PciIo->Pci.Read (
                            PciIo,
                            EfiPciIoWidthUint32,
                            0,
                            sizeof (Pci) / sizeof (UINT32),
                            &Pci
                            );

      // Check for Onboard Raid controller and if's it's onboard install the Guid on that Handle.
      if (!EFI_ERROR (Status)) {
        if ((Pci.Header.ClassCode[1] == PCI_CL_MASS_STOR_SCL_RAID) &&
            (Pci.Header.VendorId == V_PCH_INTEL_VENDOR_ID)) {
          Status = pBS->InstallProtocolInterface(
                          &Handle,
                          &gAmiOnboardRaidControllerGuid,
                          EFI_NATIVE_INTERFACE,
                          NULL
                          );
          ASSERT_EFI_ERROR(Status);
        }
      }
      gEventCount -= 1;
    }

    // Kill the Event
    if (gEventCount == 0) {
      DEBUG ((DEBUG_INFO, "Close PCI I/O Protocol event\n"));
      pBS->CloseEvent(Event);
    }
}

/**
    This callback function is called before/after processing all
    PCI optonal ROM.

    @param Event   - Event of callback
    @param Context - Context of callback.

    @retval VOID
**/

VOID
EFIAPI
SbCheckOprom (
    IN EFI_EVENT   Event,
    IN VOID        *Context)
{
    EFI_STATUS                      Status;
    UINTN                           BufferSize = sizeof(EFI_HANDLE);
    EFI_HANDLE                      Handle;
    AMI_CSM_PLATFORM_POLICY_DATA    *CsmPolicyData;
    PCH_SETUP                       PchSetup;
    UINTN                           VariableSize;
    UINTN                           Seg;
    UINTN                           Bus;
    UINTN                           Dev;
    UINTN                           Fun;

    Status = pBS->LocateHandle (ByRegisterNotify, NULL, gCsmOpromReg, &BufferSize, &Handle);
    if (EFI_ERROR(Status)) return;

    Status = pBS->HandleProtocol(Handle, &gOpromStartEndProtocolGuid, (VOID **)&CsmPolicyData);
    if (EFI_ERROR(Status)) return;

    if (CsmPolicyData == NULL) return;  // PostProcessOpRom callback
    if (CsmPolicyData->PciIo == NULL) return;

    VariableSize = sizeof(PCH_SETUP);
    Status = pRS->GetVariable (L"PchSetup", &gPchSetupVariableGuid, NULL, &VariableSize, &PchSetup);
    if (EFI_ERROR(Status)) return;

    if (PchSetup.SataInterfaceMode == SATA_MODE_RAID) {
      Status = CsmPolicyData->PciIo->GetLocation (CsmPolicyData->PciIo, &Seg, &Bus, &Dev, &Fun);
      if (EFI_ERROR(Status)) return;

      if ((Bus == SB_SATA_BUS) && (Dev == SB_SATA_DEV) && (Fun == SB_SATA_FUN)) {
        if (PchSetup.SataLegacyOrom == 1)
          CsmPolicyData->ExecuteThisRom = TRUE;
        else
          CsmPolicyData->ExecuteThisRom = FALSE;

        DEBUG((DEBUG_INFO, "SbCheckOprom: ExecuteThisRom = %x\n", CsmPolicyData->ExecuteThisRom));
      }
    }
    else {
      //Close the event if needed.
      pBS->CloseEvent(Event);
    }
}

//**********************************************************************

BOOT_SCRIPT_SB_PCI_REG_SAVE gPciRegistersSave[] = {
    SB_LPC_REG(R_SB_LPC_GEN1_DEC)         , EfiBootScriptWidthUint32, 0xffffffff, // 0x84
    SB_LPC_REG(R_SB_LPC_GEN2_DEC)         , EfiBootScriptWidthUint32, 0xffffffff, // 0x88
    SB_LPC_REG(R_SB_LPC_GEN3_DEC)         , EfiBootScriptWidthUint32, 0xffffffff, // 0x8C
    SB_LPC_REG(R_SB_LPC_GEN4_DEC)         , EfiBootScriptWidthUint32, 0xffffffff, // 0x90

    SB_SMBUS_REG(R_SB_SMBUS_MBASE0_ADDR) , EfiBootScriptWidthUint32, 0xffffffff, // 0x10
    SB_SMBUS_REG(R_SB_SMBUS_MBASE1_ADDR) , EfiBootScriptWidthUint32, 0xffffffff, // 0x14
    SB_SMBUS_REG(R_SB_SMBUS_BASE_ADDR)   , EfiBootScriptWidthUint32, 0xffffffff, // 0x20
    SB_SMBUS_REG(R_SB_SMBUS_INTR_LN)     , EfiBootScriptWidthUint16, 0xffffffff, // 0x3C
    SB_SMBUS_REG(R_SB_SMBUS_PCICMD)      , EfiBootScriptWidthUint16, 0xffffffff, // 0x04
};

#if (defined(SMBIOS_SUPPORT) && (SMBIOS_SUPPORT == 1))
/**
    Build and fill SmBios type 0x88 for CRID.

    @retval EFI_STATUS EFI_SUCCESS.

**/
VOID
UpdateSmbios136Table (
	VOID
)
{
    EFI_STATUS                        Status;
    EFI_MISC_OEM_TYPE_0x88            Data88;
    AMI_SMBIOS_PROTOCOL               *AmiSmbiosProtocol = NULL;
    PCH_SETUP                         PchSetup;
    UINTN                             VariableSize;

    Status = pBS->LocateProtocol (&gAmiSmbiosProtocolGuid, NULL, (VOID **)&AmiSmbiosProtocol);
    if (EFI_ERROR(Status)) return;

    // Clear all data
    pBS->SetMem (&Data88, sizeof(EFI_MISC_OEM_TYPE_0x88), 0);

    Data88.Header.Type = 0x88;
    Data88.Header.Length = 6;
    Data88.Header.Handle = 0;

    VariableSize = sizeof(PCH_SETUP);
    Status = pRS->GetVariable (L"PchSetup", &gPchSetupVariableGuid, NULL, &VariableSize, &PchSetup);

    if (EFI_ERROR(Status)) return;

    DEBUG((DEBUG_INFO, "SbDxe.c :: PchCrid = %x\n", PchSetup.PchCrid));
    if (PchSetup.PchCrid == 1){
      Data88.OemInfo = 0x5a5a;
    }

    Status = AmiSmbiosProtocol->SmbiosAddStructure((UINT8 *)&Data88, sizeof(EFI_MISC_OEM_TYPE_0x88));
    ASSERT_EFI_ERROR(Status);
}
#endif

VOID
SbUpdateNvsArea (
	VOID
)
{
  /**
    AmiPxRcConfig[] table contains data for 8259 routing (how PIRQx is mapped to IRQy).
    This information is used by systems which choose to use legacy PIC
    interrupt controller. Only IRQ3-7,9-12,14,15 are valid. Values from this table
    will be programmed into ITSS.PxRC registers.
  **/
  UINT8 AmiPxRcConfig[] = AMI_LEGACY_INTERRUPT_CFG;     
      
  //
  // Update legacy 8259 PIC interrupt mapping (PIRQx -> IRQy)
  //
  CopyMem (
    gSbNvsAreaProtocol.Area->PIR,
    AmiPxRcConfig,
    sizeof (gSbNvsAreaProtocol.Area->PIR)
    );  
}

VOID
PatchSbNvsAreaAddress (
	VOID
)
{
  EFI_STATUS                            Status;
  UINT32                                Address;
  UINT16                                Length;

  Status = InitializeAslUpdateLib ();
  ASSERT_EFI_ERROR (Status);

  Address = (UINT32) (UINTN)(gSbNvsAreaProtocol.Area);
  Length  = (UINT16) sizeof (SB_NVS_AREA);
  DEBUG ((DEBUG_INFO, "PatchSbNvsAreaAddress: AMI SB NVS Address %x Length %x\n", Address, Length));
  Status  = UpdateNameAslCode (SIGNATURE_32 ('S','N','V','B'), &Address, sizeof (Address));
  ASSERT_EFI_ERROR (Status);
  Status  = UpdateNameAslCode (SIGNATURE_32 ('S','N','V','L'), &Length, sizeof (Length));
  ASSERT_EFI_ERROR (Status);
}

/**

    @param VOID

    @retval VOID
**/
VOID SbMiscProgramBootScript (
	VOID
)
{
    UINT32      i, Data32;
    EFI_STATUS    Status;    
    EFI_PCI_ROOT_BRIDGE_IO_PROTOCOL *PciRootBridgeIo;
#if RUNTIME_ERROR_LOGGING_SUPPORT
    SETUP_DATA    SetupData = {0};
    UINTN         Size = sizeof(SETUP_DATA);
#if SB_PCIE_ERROR_LOG_SUPPORT
    UINT8       Data8;  
#endif
#endif

    DEBUG((DEBUG_INFO, "SbMiscProgramBootScript - Start\n"));

    Status = pBS->LocateProtocol (
                    &gEfiPciRootBridgeIoProtocolGuid,
                    NULL,
                    (VOID **)&PciRootBridgeIo 
                    );
    ASSERT_EFI_ERROR(Status);
    if (EFI_ERROR(Status)) return;
    
    for (i = 0; i < (sizeof(gPciRegistersSave)/sizeof(BOOT_SCRIPT_SB_PCI_REG_SAVE)); ++i) {
        PciRootBridgeIo->Pci.Read (PciRootBridgeIo,
                                   EfiBootScriptWidthUint32,
                                   gPciRegistersSave[i].Address,
                                   1, 
                                   &Data32);
        if (Data32 == 0xFFFFFFFF) continue;

        PciRootBridgeIo->Pci.Read (PciRootBridgeIo,
                                   gPciRegistersSave[i].Width,
                                   gPciRegistersSave[i].Address,
                                   1, 
                                   &Data32);

        Data32 &= gPciRegistersSave[i].Mask;
        BOOT_SCRIPT_S3_PCI_CONFIG_WRITE_MACRO (gBootScript,
                                               gPciRegistersSave[i].Width,
                                               gPciRegistersSave[i].Address,
                                               1, 
                                               &Data32);
    } //  end for loop

#if RUNTIME_ERROR_LOGGING_SUPPORT
    Status = pRS->GetVariable ( 
                    L"Setup",
                    &gSetupGuid,
                    NULL,
                    &Size,
                    &SetupData 
                    );
    ASSERT_EFI_ERROR(Status);
    
    if (SetupData.RtSystemEnable) {
      if (SetupData.RtPciErrorEnable) {
        // if enable PCI SERR and PERR
#if SB_PCIE_ERROR_LOG_SUPPORT
		PCH_SETUP						  PchSetup;
		UINTN							  VariableSize;

		VariableSize = sizeof(PCH_SETUP);
		Status = pRS->GetVariable(L"PchSetup", &gPchSetupVariableGuid, NULL, &VariableSize, &PchSetup);
		if (EFI_ERROR(Status)) return;

        for (i = 0; i < gDevicesTableCount; i++) {
           UINT8       PchBus;
           UINT8       PchDev;
           UINT8       PchFun;
           PchBus = gDevicesTable[i].Bus;
           PchDev = gDevicesTable[i].Dev;
           PchFun = gDevicesTable[i].Fun;
           Data32 = READ_PCI32 (PchBus, PchDev, PchFun, PCI_VID);
           if (Data32 == 0xFFFFFFFF) continue;
           
           RootPortInitialize(TRUE, PchBus, PchDev, PchFun, gBootScript, &SetupData, &PchSetup);

           
        }

        Data8 = SW_SMI_SB_EL_S3;
        WRITE_IO8(SW_SMI_IO_ADDRESS, Data8 );
        BOOT_SCRIPT_S3_IO_WRITE_MACRO( gBootScript, \
                                   EfiBootScriptWidthUint8, \
                                   SW_SMI_IO_ADDRESS, \
                                   1, \
                                   &Data8);
#endif        
      }
    }//if (gSetupData.RtPciErrorEnable == 1)
#endif

    DEBUG((DEBUG_INFO, "SbMiscProgramBootScript - End\n"));
}

#if defined AMIUSB_SUPPORT && AMIUSB_SUPPORT == 1
#if defined CSM_SUPPORT && CSM_SUPPORT == 1
/**
  This function handles removing the flag USB_FLAG_CSM_ENABLED from global Usb Data at the end of DXE

  @param[in]  VOID
  
  @retval VOID

**/
VOID
RemoveUSBFlagCSMEnable(
   VOID
){
    EFI_STATUS          Status;    
    SETUP_DATA          mSetupData;
    UINTN               Size = sizeof(SETUP_DATA);
    EFI_USB_PROTOCOL    *gAmiUsbController;
    USB_GLOBAL_DATA     *gUsbData;

    Status = pRS->GetVariable ( 
                        L"Setup",
                        &gSetupGuid,
                        NULL,
                        &Size,
                        &mSetupData 
                        );
    if(!EFI_ERROR(Status) && (mSetupData.CsmSupport == 1)){
        // Find the AMI USB protocol.
        Status = pBS->LocateProtocol(&gEfiUsbProtocolGuid, NULL, (VOID**)&gAmiUsbController);
        if(!EFI_ERROR(Status)){
            DEBUG((DEBUG_INFO, "RemoveUSBFlagCSMEnable is done when CSM support is enabled\n"));
            gUsbData = gAmiUsbController->USBDataPtr;
            gUsbData->UsbStateFlag &= ~(USB_FLAG_CSM_ENABLED);
        }
    }
}
#endif
#endif

/**
  This function handles SbDxeInit task at the end of DXE

  @param[in]  Event
  @param[in]  *Context
**/
VOID
EFIAPI
SbInitEndOfDxe (
  IN EFI_EVENT Event,
  IN VOID      *Context
)
{
    DEBUG((DEBUG_INFO, "SBDXE: SbInitEndOfDxe\n"));

    SbUpdateNvsArea ();
    SbMiscProgramBootScript ();

#if defined AMIUSB_SUPPORT && AMIUSB_SUPPORT == 1
#if defined CSM_SUPPORT && CSM_SUPPORT == 1
    RemoveUSBFlagCSMEnable();
#endif
#endif

    //
    // Patch SbNvsArea Address
    //
    PatchSbNvsAreaAddress ();
    pBS->CloseEvent (Event);

    return;
}

/**
    This function can initialize any SB registers before DXE
    stage exiting.

    @param Event   - Event of callback
    @param Context - Context of callback.

    @retval VOID
**/

VOID
EFIAPI
InitSbRegsBeforeBoot (
    IN EFI_EVENT        Event,
    IN VOID             *Context
)
{
    DEBUG((DEBUG_INFO, "SBDXE: InitSbRegsBeforeBoot\n"));

#if (defined(SMBIOS_SUPPORT) && (SMBIOS_SUPPORT == 1))
    UpdateSmbios136Table ();
#endif

    // Trigger SWSMI to save bootscript.
    IoWrite8(SW_SMI_IO_ADDRESS, SW_SMI_SCRIPT_TABLE_SAVE);

    pBS->CloseEvent(Event);
}

#if defined AMIUSB_SUPPORT && AMIUSB_SUPPORT == 1
/**
    This callback function is called after USB Protocol is
    installed.

    @param Event   - Event of callback
    @param Context - Context of callback.

    @retval VOID
**/

VOID
EFIAPI
SbUsbProtocolCallback (
    IN EFI_EVENT    	Event,
    IN VOID         	*Context
)
{
    EFI_STATUS          Status;
    UINT8               Port;
    UINT8               IndexPort = 0;
    UINT8               SsPortIndex;
    USB_SKIP_LIST       *SkipOemMassTable;
    USB_SKIP_LIST       *PchSkipMassTable;
    PCH_SETUP           PchSetup;
    UINTN               VariableSize;
    PCH_SERIES          PCHSeries;
    EFI_USB_PROTOCOL    *UsbProtocol;
    USB_SKIP_LIST   	SkipPchHUSBMassTable[] = {
				            {0, SKIP_FLAG_SKIP_MULTI_LEVEL, 0xA0, 1, 0, 0x8},  // USB_P1
				            {0, SKIP_FLAG_SKIP_MULTI_LEVEL, 0xA0, 2, 0, 0x8},  // USB_P2
				            {0, SKIP_FLAG_SKIP_MULTI_LEVEL, 0xA0, 3, 0, 0x8},  // USB_P3
				            {0, SKIP_FLAG_SKIP_MULTI_LEVEL, 0xA0, 4, 0, 0x8},  // USB_P4
				            {0, SKIP_FLAG_SKIP_MULTI_LEVEL, 0xA0, 5, 0, 0x8},  // USB_P5
				            {0, SKIP_FLAG_SKIP_MULTI_LEVEL, 0xA0, 6, 0, 0x8},  // USB_P6
				            {0, SKIP_FLAG_SKIP_MULTI_LEVEL, 0xA0, 7, 0, 0x8},  // USB_P7
				            {0, SKIP_FLAG_SKIP_MULTI_LEVEL, 0xA0, 8, 0, 0x8},  // USB_P8
				            {0, SKIP_FLAG_SKIP_MULTI_LEVEL, 0xA0, 9, 0, 0x8},  // USB_P9
				            {0, SKIP_FLAG_SKIP_MULTI_LEVEL, 0xA0, 10, 0, 0x8}, // USB_P10
				            {0, SKIP_FLAG_SKIP_MULTI_LEVEL, 0xA0, 11, 0, 0x8}, // USB_P11
				            {0, SKIP_FLAG_SKIP_MULTI_LEVEL, 0xA0, 12, 0, 0x8}, // USB_P12
				            {0, SKIP_FLAG_SKIP_MULTI_LEVEL, 0xA0, 13, 0, 0x8}, // USB_P13
				            {0, SKIP_FLAG_SKIP_MULTI_LEVEL, 0xA0, 14, 0, 0x8}, // USB_P14
				            // ToDo: Should check compatible port offset by Chip.
				            {0, SKIP_FLAG_SKIP_MULTI_LEVEL, 0xA0, 17, 0, 0x8}, // USB3_P1
				            {0, SKIP_FLAG_SKIP_MULTI_LEVEL, 0xA0, 18, 0, 0x8}, // USB3_P2
				            {0, SKIP_FLAG_SKIP_MULTI_LEVEL, 0xA0, 19, 0, 0x8}, // USB3_P3
				            {0, SKIP_FLAG_SKIP_MULTI_LEVEL, 0xA0, 20, 0, 0x8}, // USB3_P4
				            {0, SKIP_FLAG_SKIP_MULTI_LEVEL, 0xA0, 21, 0, 0x8}, // USB3_P5
				            {0, SKIP_FLAG_SKIP_MULTI_LEVEL, 0xA0, 22, 0, 0x8}, // USB3_P6
				            {0, SKIP_FLAG_SKIP_MULTI_LEVEL, 0xA0, 23, 0, 0x8}, // USB3_P7
				            {0, SKIP_FLAG_SKIP_MULTI_LEVEL, 0xA0, 24, 0, 0x8}, // USB3_P8
				            {0, SKIP_FLAG_SKIP_MULTI_LEVEL, 0xA0, 25, 0, 0x8}, // USB3_P9
				            {0, SKIP_FLAG_SKIP_MULTI_LEVEL, 0xA0, 26, 0, 0x8}  // USB3_P10
    					};

    USB_SKIP_LIST   	SkipPchLpUSBMassTable[] = {
				            {0, SKIP_FLAG_SKIP_MULTI_LEVEL, 0xA0, 1, 0, 0x8},  // USB_P1
				            {0, SKIP_FLAG_SKIP_MULTI_LEVEL, 0xA0, 2, 0, 0x8},  // USB_P2
				            {0, SKIP_FLAG_SKIP_MULTI_LEVEL, 0xA0, 3, 0, 0x8},  // USB_P3
				            {0, SKIP_FLAG_SKIP_MULTI_LEVEL, 0xA0, 4, 0, 0x8},  // USB_P4
				            {0, SKIP_FLAG_SKIP_MULTI_LEVEL, 0xA0, 5, 0, 0x8},  // USB_P5
				            {0, SKIP_FLAG_SKIP_MULTI_LEVEL, 0xA0, 6, 0, 0x8},  // USB_P6
				            {0, SKIP_FLAG_SKIP_MULTI_LEVEL, 0xA0, 7, 0, 0x8},  // USB_P7
				            {0, SKIP_FLAG_SKIP_MULTI_LEVEL, 0xA0, 8, 0, 0x8},  // USB_P8
				            {0, SKIP_FLAG_SKIP_MULTI_LEVEL, 0xA0, 9, 0, 0x8},  // USB_P9
				            {0, SKIP_FLAG_SKIP_MULTI_LEVEL, 0xA0, 10, 0, 0x8}, // USB_P10
				            // ToDo: Should check compatible port offset by Chip.
				            {0, SKIP_FLAG_SKIP_MULTI_LEVEL, 0xA0, 13, 0, 0x8}, // USB3_P1
				            {0, SKIP_FLAG_SKIP_MULTI_LEVEL, 0xA0, 14, 0, 0x8}, // USB3_P2
				            {0, SKIP_FLAG_SKIP_MULTI_LEVEL, 0xA0, 15, 0, 0x8}, // USB3_P3
				            {0, SKIP_FLAG_SKIP_MULTI_LEVEL, 0xA0, 16, 0, 0x8}, // USB3_P4
				            {0, SKIP_FLAG_SKIP_MULTI_LEVEL, 0xA0, 17, 0, 0x8}, // USB3_P5
				            {0, SKIP_FLAG_SKIP_MULTI_LEVEL, 0xA0, 18, 0, 0x8}  // USB3_P6
						};
    UINT8   UsbSkipTableSize;

    Status = pBS->LocateProtocol(&gEfiUsbProtocolGuid, NULL, (VOID **)&UsbProtocol);

    if (EFI_ERROR(Status)) {
        return;
    }

    if (PcdGetBool(PcdAmiOemUsbPerPortDisableSupport) == TRUE) {
        //Report the SKIP USB port table for USB per-port disable
        VariableSize = sizeof(PCH_SETUP);
        Status = pRS->GetVariable(L"PchSetup", &gPchSetupVariableGuid, NULL, &VariableSize, &PchSetup);
        ASSERT_EFI_ERROR(Status);

        if(PchSetup.PchUsbPortDisable == 1){
            PCHSeries = PchSeries();
            if (PCHSeries == PCH_H) {
                SkipOemMassTable = MallocZ(sizeof(SkipPchHUSBMassTable) + sizeof (USB_SKIP_LIST));
                PchSkipMassTable = SkipPchHUSBMassTable;
            }
            else {
                SkipOemMassTable = MallocZ(sizeof(SkipPchLpUSBMassTable) + sizeof (USB_SKIP_LIST));
                PchSkipMassTable = SkipPchLpUSBMassTable;
            }
            ASSERT(SkipOemMassTable);

            // For USB per-port disable
            for (Port = 0; Port < GetPchUsb2MaxPhysicalPortNum(); Port++) {
                if (PchSetup.PchUsbHsPort[Port] == PCH_DEVICE_DISABLE) {
                    SkipOemMassTable[IndexPort++] = PchSkipMassTable[Port];
                    DEBUG((DEBUG_INFO, "Disable USB Port = %x\n", Port));
                }
            }

            SsPortIndex = GetPchUsb2MaxPhysicalPortNum();

            // For USB3 per-port disable
            for (Port = 0; Port < GetPchXhciMaxUsb3PortNum(); Port++) {
                if (PchSetup.PchUsbSsPort[Port] == PCH_DEVICE_DISABLE) {
                    SkipOemMassTable[IndexPort++] = PchSkipMassTable[Port + SsPortIndex];
                    DEBUG((DEBUG_INFO, "Disable USB3 Port = %x\n", Port));
                }
            }
    
            if (IndexPort != 0) {
                UsbSkipTableSize = IndexPort + 1;
                UsbProtocol->UsbCopySkipTable(SkipOemMassTable, &UsbSkipTableSize, FALSE);
            }
    
            pBS->FreePool(SkipOemMassTable);
        }
    }

    pBS->CloseEvent(Event);
}
#endif

/**
    This callback function is update global NVS area.

    @param Event   - Event of callback
    @param Context - Context of callback.

    @retval VOID
**/
VOID
EFIAPI
UpdateGlobalNvsAreaCallback (
    IN EFI_EVENT                    Event,
    IN VOID                         *Context
)
{
    EFI_STATUS    Status;
    PLATFORM_NVS_AREA_PROTOCOL  *PlatformNvsAreaProtocol;

    //
    // Locate the Global NVS Protocol.
    //
    Status = pBS->LocateProtocol (
                    &gPlatformNvsAreaProtocolGuid,
                    NULL,
                    (VOID **)&PlatformNvsAreaProtocol
                    );
    ASSERT_EFI_ERROR (Status);

    if (!EFI_ERROR(Status)) {
		//
		// Update PlatformNvsArea.
		//
    }
    pBS->CloseEvent(Event);
}

/**
    This function can disable USB PerPort before OS booting.

    @param Event   - Event of callback
    @param Context - Context of callback.

    @retval VOID
**/

VOID
EFIAPI
USBPerPortDisableCallback (
    IN EFI_EVENT    Event,
    IN VOID         *Context
)
{
    static BOOLEAN      USBPerPortDisableDone = FALSE;
    EFI_STATUS          Status;
    UINTN               VariableSize;
    PCH_SETUP           PchSetup;
    UINT8               PortNum;
    UINTN               XhciMmioBase;
    UINT16              OrgXhciPciCmd;
    UINT32              Usb2Protocol;
    UINT8               Usb2PortOffset;
    UINT8               Usb2PortCount;
    UINT32              Usb3Protocol;
    UINT8               Usb3PortOffset;
    UINT8               Usb3PortCount;
    UINT32              Usb2DisabledPorts;
    UINT32              Usb3DisabledPorts;
    UINT32              Timeout;
    UINT32              PortStatus;
    UINT32              XhciUsb3PortsMask;
    UINT32              Data32;
#if defined AMIUSB_SUPPORT && AMIUSB_SUPPORT == 1
    EFI_HANDLE          UsbControllerHandle;
    EFI_HANDLE          *Handle;
    UINTN               NoHandles;
    UINTN               Index;
    EFI_PCI_IO_PROTOCOL *PciIo;
    UINTN               PciSeg;
    UINTN               PciBus;
    UINTN               PciDev;
    UINTN               PciFun;

    PciIo = NULL;
    UsbControllerHandle = NULL;
#endif

    //Make sure the processing is performed only once.
    if (USBPerPortDisableDone){
        pBS->CloseEvent(Event);
        return;
    }

    DEBUG((DEBUG_INFO, "OEM_USB_PER_PORT_DISABLE_SUPPORT - Start\n"));

    VariableSize = sizeof(PCH_SETUP);
    Status = pRS->GetVariable (L"PchSetup", &gPchSetupVariableGuid, NULL, &VariableSize, &PchSetup);
    ASSERT_EFI_ERROR(Status);

    // Xhci MMIO address
    XhciMmioBase = (UINTN)MMIO_READ32(SB_XHCI_MMIO_REG(PCI_BASE_ADDRESSREG_OFFSET));
    if (((XhciMmioBase & (BIT1 | BIT2)) == BIT2) && (sizeof(UINTN) == sizeof(UINT64))) {
        XhciMmioBase |= LShiftU64((UINTN)MMIO_READ32(SB_XHCI_MMIO_REG(PCI_BASE_ADDRESSREG_OFFSET + 0x04)), 32);        
    }

    XhciMmioBase &= (~0x0F);

    DEBUG((DEBUG_INFO, "Xhci Bar = %lx\n", XhciMmioBase));

    if (XhciMmioBase == 0) {
        XhciMmioBase = PcdGet32(PcdSiliconInitTempMemBaseAddr);
        MMIO_WRITE32(SB_XHCI_MMIO_REG(PCI_BASE_ADDRESSREG_OFFSET), (UINT32)XhciMmioBase);
    }

    OrgXhciPciCmd = MMIO_READ16(SB_XHCI_MMIO_REG(PCI_COMMAND_OFFSET));

    DEBUG((DEBUG_INFO, "Xhci PciCmd = %x\n", OrgXhciPciCmd));

    if ((OrgXhciPciCmd & (EFI_PCI_COMMAND_MEMORY_SPACE | EFI_PCI_COMMAND_BUS_MASTER)) !=
            (EFI_PCI_COMMAND_MEMORY_SPACE | EFI_PCI_COMMAND_BUS_MASTER)) {
        MMIO_WRITE16(SB_XHCI_MMIO_REG(PCI_COMMAND_OFFSET), EFI_PCI_COMMAND_MEMORY_SPACE | EFI_PCI_COMMAND_BUS_MASTER);
    }

    Usb2Protocol = MmioRead32(XhciMmioBase + R_XHCI_MEM_XECP_SUPP_USB2_2);
    Usb2PortOffset = (UINT8)(Usb2Protocol & 0x00FF);
    // Change to 0-base.
    Usb2PortOffset--;
    Usb2PortCount = GetPchUsb2MaxPhysicalPortNum();

    Usb3Protocol = MmioRead32(XhciMmioBase + R_XHCI_MEM_XECP_SUPP_USB3_2);
    Usb3PortOffset = (UINT8)(Usb3Protocol & 0x00FF);
    // Change to 0-base.
    Usb3PortOffset--;
    Usb3PortCount = GetPchXhciMaxUsb3PortNum();

    DEBUG((DEBUG_INFO, "Usb2PortCount %d Usb2PortOffset %x\n", Usb2PortCount, Usb2PortOffset));
    DEBUG((DEBUG_INFO, "Usb3PortCount %d Usb3PortOffset %x\n", Usb3PortCount, Usb3PortOffset));

#if defined AMIUSB_SUPPORT && AMIUSB_SUPPORT == 1
    //
    // Locate USB handle
    //
    Status = pBS->LocateHandleBuffer (ByProtocol, &gEfiPciIoProtocolGuid, NULL, &NoHandles, &Handle);
   
    if (EFI_ERROR (Status)) {
        return;
    }
    
    for (Index=0; Index < NoHandles; Index++) {
        Status = pBS->HandleProtocol (Handle[Index], &gEfiPciIoProtocolGuid, (VOID**)&PciIo);
        if (EFI_ERROR (Status)) continue;
        
        Status = PciIo->GetLocation (PciIo, &PciSeg, &PciBus, &PciDev, &PciFun);
        ASSERT_EFI_ERROR(Status);
        
        if ((PciBus == SB_XHCI_BUS) && (PciDev == SB_XHCI_DEV) && (PciFun == SB_XHCI_FUN)){
            UsbControllerHandle = Handle[Index];                        
            break;
        }
    }      
#endif

    // For USB2 per-port disable
    Usb2DisabledPorts = 0;
    for (PortNum = 0; PortNum < Usb2PortCount; PortNum++) {
        if (PchSetup.PchUsbHsPort[PortNum] == PCH_DEVICE_DISABLE) {
            DEBUG((DEBUG_INFO, "Disable USB Port = %x\n", PortNum));
            Usb2DisabledPorts |= (BIT0 << PortNum);
#if defined AMIUSB_SUPPORT && AMIUSB_SUPPORT == 1
            //
            // Disconnect USB2 Port driver, USB module uses 1 base for USB port. 
            //
            Status = UninstallUsbIo (
                       UsbControllerHandle,
                       (PortNum + Usb2PortOffset + 1),
                       0,
                       0,
                       NULL
                       );
#endif                 
        }
    }

    // For USB3 per-port disable
    Usb3DisabledPorts = 0;
    for (PortNum = 0; PortNum < Usb3PortCount; PortNum++) {
        if (PchSetup.PchUsbSsPort[PortNum] == PCH_DEVICE_DISABLE) {
            DEBUG((DEBUG_INFO, "Disable USB3 Port = %x\n", PortNum));
            Usb3DisabledPorts |= (BIT0 << PortNum);
#if defined AMIUSB_SUPPORT && AMIUSB_SUPPORT == 1
            //
            // Disconnect USB3 Port driver, USB module uses 1 base for USB port.
            //
            Status = UninstallUsbIo (
                       UsbControllerHandle,
                       (PortNum + Usb3PortOffset + 1),
                       0,
                       0,
                       NULL
                       );
#endif	
        }
    }

#if defined AMIUSB_SUPPORT && AMIUSB_SUPPORT == 1
    pBS->FreePool(Handle);
#endif

    UsbDisablePorts(XhciMmioBase, Usb2DisabledPorts, Usb3DisabledPorts);

    if (Usb3DisabledPorts != 0x0){
        XhciUsb3PortsMask = (UINT32)((1 << Usb3PortCount) - 1);
        Usb3DisabledPorts &= XhciUsb3PortsMask;
        Data32 = (~Usb3DisabledPorts) & XhciUsb3PortsMask;
    
        MmioAndThenOr32 (
            XhciMmioBase + R_XHCI_MEM_SSPE,
            (UINT32)~(XhciUsb3PortsMask),
            Data32
            );
    }

    for (PortNum = 0; PortNum < Usb2PortCount; PortNum++) {
        if (PchSetup.PchUsbHsPort[PortNum] == PCH_DEVICE_DISABLE) {
            PortStatus = MmioRead32(XhciMmioBase + R_XHCI_MEM_PORTSC_START_OFFSET
                    + Usb2PortOffset + S_XHCI_MEM_PORTSC_PORT_SPACING * PortNum);
            if (PortStatus & B_XHCI_MEM_PORTSCXUSB2_PED) {
                PortStatus = (B_XHCI_MEM_PORTSCXUSB2_PR | B_XHCI_MEM_PORTSCXUSB2_PP);
                MmioWrite32((XhciMmioBase + R_XHCI_MEM_PORTSC_START_OFFSET
                        + Usb2PortOffset + S_XHCI_MEM_PORTSC_PORT_SPACING * PortNum), PortStatus);
            }
        }
    }
    for (PortNum = 0; PortNum < Usb3PortCount; PortNum++) {
        if (PchSetup.PchUsbSsPort[PortNum] == PCH_DEVICE_DISABLE) {
            PortStatus = MmioRead32(XhciMmioBase + R_XHCI_MEM_PORTSC_START_OFFSET
                    + Usb3PortOffset + S_XHCI_MEM_PORTSC_PORT_SPACING * PortNum);
            if (PortStatus & B_XHCI_MEM_PORTSCXUSB3_PED) {
                PortStatus = (B_XHCI_MEM_PORTSCXUSB3_WPR | B_XHCI_MEM_PORTSCXUSB3_PP);
                MmioWrite32((XhciMmioBase + R_XHCI_MEM_PORTSC_START_OFFSET
                        + Usb2PortOffset + S_XHCI_MEM_PORTSC_PORT_SPACING * PortNum), PortStatus);
            }
        }
    }

    for (Timeout = 0; Timeout < OEM_USB_PER_PORT_DISABLE_TIMEOUT_MS; Timeout++) {
        for (PortNum = 0; PortNum < Usb2PortCount; PortNum++) {
            if (PchSetup.PchUsbHsPort[PortNum] == PCH_DEVICE_DISABLE) {
                PortStatus = MmioRead32(XhciMmioBase + R_XHCI_MEM_PORTSC_START_OFFSET
                            + Usb2PortOffset + S_XHCI_MEM_PORTSC_PORT_SPACING * PortNum);
                if (PortStatus & B_XHCI_MEM_PORTSCXUSB2_CCS) {
                    break;
                }
            }
        }
        if (PortNum != Usb2PortCount) {
            pBS->Stall(ONE_MILLISECOND);
            continue;
        }
        for (PortNum = 0; PortNum < Usb3PortCount; PortNum++) {
            if (PchSetup.PchUsbSsPort[PortNum] == PCH_DEVICE_DISABLE) {
                PortStatus = MmioRead32(XhciMmioBase + R_XHCI_MEM_PORTSC_START_OFFSET
                        + Usb3PortOffset + S_XHCI_MEM_PORTSC_PORT_SPACING * PortNum);
                if (PortStatus & B_XHCI_MEM_PORTSCXUSB2_CCS) {
                    break;
                }
            }
        }
        if (PortNum != Usb3PortCount) {
            pBS->Stall(ONE_MILLISECOND);
            continue;
        }
        break;
    }

    if ((OrgXhciPciCmd & (EFI_PCI_COMMAND_MEMORY_SPACE | EFI_PCI_COMMAND_BUS_MASTER)) !=
            (EFI_PCI_COMMAND_MEMORY_SPACE | EFI_PCI_COMMAND_BUS_MASTER)) {
        MMIO_WRITE16(SB_XHCI_MMIO_REG(PCI_COMMAND_OFFSET), OrgXhciPciCmd);
    }

    if (XhciMmioBase == PcdGet32(PcdSiliconInitTempMemBaseAddr)) {
        MMIO_WRITE32(SB_XHCI_MMIO_REG(R_XHCI_CFG_BAR0), 0);
    }

    USBPerPortDisableDone = TRUE;

    DEBUG((DEBUG_INFO, "OEM_USB_PER_PORT_DISABLE_SUPPORT - End\n"));

    pBS->CloseEvent(Event);
}

/**
    This callback function is called after Setup NVRAM variable
    being updated.

    @param Event   - Event of callback
    @param Context - Context of callback.

    @retval VOID
**/

VOID
EFIAPI
SbSetupNvramUpdatedCallback (
    IN EFI_EVENT		Event,
    IN VOID				*Context
)
{
#if defined(CSM_SUPPORT) && (CSM_SUPPORT == 1)
    EFI_STATUS          Status;
    SETUP_DATA          *SetupData = NULL;
    PCH_SETUP           *PchSetup = NULL;
    UINT32              Attributes = 0;
    UINTN               VarSize = 0;

    Status = GetEfiVariable(L"PchSetup", &gPchSetupVariableGuid, &Attributes, &VarSize, (VOID **)&PchSetup);
    ASSERT_EFI_ERROR(Status);
    
    Status = GetEfiVariable(L"Setup", &gSetupGuid, NULL, &VarSize, (VOID **)&SetupData);
    ASSERT_EFI_ERROR(Status);

    if (!EFI_ERROR(Status)) {
        if ((SetupData->CsmSupport == 0) && (PchSetup->SataLegacyOrom == 1)) {
            DEBUG((DEBUG_INFO, "SB: Set SataLegacyOrom to 0 if CsmSupport is 0.\n"));
            PchSetup->SataLegacyOrom = 0;
            Status = pRS->SetVariable (L"PchSetup", &gPchSetupVariableGuid, Attributes, sizeof(PCH_SETUP), PchSetup);
            ASSERT_EFI_ERROR (Status);
        }
    }
#endif

    pBS->CloseEvent(Event);
}

//----------------------------------------------------------------------------
// USUALLY NO PORTING REQUIRED FOR THE FOLLOWING ROUTINES
//----------------------------------------------------------------------------

/**
    This function check capsule hob is FMP ESRT firmware update capsule.

    @param VOID

    @retval TRUE  - capsule hob is FMP ESRT firmware update capsule
    @retval FALSE - capsule hob is not FMP ESRT firmware update capsule
**/
BOOLEAN CheckFmpCapsuleHobExist(VOID)
{
    VOID *HobStart;
    EFI_HOB_UEFI_CAPSULE *Hob;
    EFI_CAPSULE_HEADER *Capsule;
    BOOLEAN result = FALSE;

    HobStart = GetHobList ();
    if (HobStart == NULL)
        return result;

    do {
        Hob = (EFI_HOB_UEFI_CAPSULE *) GetNextHob (EFI_HOB_TYPE_UEFI_CAPSULE, HobStart);
        if (Hob != NULL) {
            Capsule = (EFI_CAPSULE_HEADER *) (VOID *) (UINTN) Hob->BaseAddress;
            if (CompareGuid (&(Capsule->CapsuleGuid), &gEfiFmpCapsuleGuid)) {
                result = TRUE;
                break;
            }
            
            if (AmiIsEsrtUpdateCapsule(Capsule)) {
                result = TRUE;
                break;
            }

            Hob = GET_NEXT_HOB (Hob);
        }
        HobStart = Hob;
    } while (HobStart != NULL);
    
    return result;
}

/**
    This function resets warm reset variable.

    @param VOID

    @retval VOID
**/

VOID ClearWarmResetFlag (
	VOID
)
{
    EFI_STATUS          Status;
    EFI_GUID            SbWarmResetGuid = SB_WARM_RESET_GUID;
    CHAR16              SbWarmResetVar[] = SB_WARM_RESET_VARIABLE;
    UINT32              SbWarmResetFlag = 0;
    UINTN               VarSize = sizeof(SbWarmResetFlag);
    static EFI_GUID     guidHob = HOB_LIST_GUID;
    EFI_HOB_HANDOFF_INFO_TABLE *pHit;

    Status = pRS->GetVariable( SbWarmResetVar, \
                               &SbWarmResetGuid, \
                               NULL, \
                               &VarSize, \
                               &SbWarmResetFlag );
    if ((!EFI_ERROR(Status)) && (SbWarmResetFlag == SB_WARM_RESET_TAG)) {
        SbWarmResetFlag ^= 0xffffffff;
        Status = pRS->SetVariable( SbWarmResetVar, \
                                   &SbWarmResetGuid, \
                                   EFI_VARIABLE_NON_VOLATILE | \
                                   EFI_VARIABLE_BOOTSERVICE_ACCESS | \
                                   EFI_VARIABLE_RUNTIME_ACCESS, \
                                   0, \
                                   &SbWarmResetFlag );
        if (EFI_ERROR(Status)){
            DEBUG((DEBUG_ERROR, "SetVariable SbWarmResetVar fails, Status : %r\n", Status));
        }
        
        if(CheckFmpCapsuleHobExist())
            return;
        
        //Get Boot Mode
        pHit = GetEfiConfigurationTable(pST, &guidHob);
        if (pHit && (pHit->BootMode != BOOT_ON_FLASH_UPDATE)) {
            // Reset if boot mode is not BOOT_ON_FLASH_UPDATE
            // and SbWarmResetFlag is SB_WARM_RESET_TAG.
            pRS->ResetSystem(EfiResetCold, EFI_SUCCESS, 0, NULL);
        }
    }
}

/**
    This function reports DXE_SB_ERROR code to system during SB
    DXE initialzation if needed.

    @param Status - EFI status.

    @retval VOID
**/

VOID ReportSBDxeError (
    IN EFI_STATUS	Status 
)
{
    if (Status != EFI_SUCCESS) {
        // Report Error code
        ERROR_CODE (DXE_SB_ERROR, EFI_ERROR_MAJOR);
        ASSERT_EFI_ERROR(Status);
    }
}

#if defined SB_WATCHDOG_TIMER_PROTOCOL_SUPPORT && SB_WATCHDOG_TIMER_PROTOCOL_SUPPORT == 1
/**
    This function is called when the watchdog timer event is
    signalled.  It calls the registered handler and then
    resets the system

    @param Event   - Watchdog event
    @param Context - Context pointer

    @retval VOID

**/

VOID
EFIAPI
WatchdogHandler (
    IN EFI_EVENT            Event,
    IN VOID                 *Context )
{
    // Call the registered handler if there is one
    if (mWatchdogNotifyFunction != NULL) {
        mWatchdogNotifyFunction (mWatchdogPeriod);
    }

    // Reset the system
    pRS->ResetSystem( EfiResetCold, EFI_TIMEOUT, 0, NULL );
}


/**
    This function registers a handler that is called when the
    Timer event has been signalled

    @param *This          - Pointer to the instance of the Architectural
        Protocol
    @param NotifyFunction - The function to call when the interrupt fires


    @retval EFI_SUCCESS When new handle is registered
    @retval EFI_ALREADY_STARTED If notify function is already
        defined
    @retval EFI_INVALID_PARAMETER If notify function is NULL
**/

EFI_STATUS
EFIAPI
RegisterHandler (
    IN EFI_WATCHDOG_TIMER_ARCH_PROTOCOL  *This,
    IN EFI_WATCHDOG_TIMER_NOTIFY         NotifyFunction )
{
    // Only register the handler if it is still NULL
    if (NotifyFunction && mWatchdogNotifyFunction)
        return EFI_ALREADY_STARTED;
    if (!NotifyFunction && !mWatchdogNotifyFunction)
        return EFI_INVALID_PARAMETER;

    mWatchdogNotifyFunction = NotifyFunction;

    return EFI_SUCCESS;
}

/**
    This function sets the timer period before the watchdog goes
    off every TimerPeriod number of 100ns intervals, if the
    period is set to 0 the timer event is cancelled

    @param *This       - Pointer to the instance of the Architectural
        Protocol
    @param TimerPeriod - The number of 100ns intervals to which the
        watchdog will be programmed.


    @retval EFI_SUCCESS The event has been set to be
        signaled at the requested time.
    @retval EFI_INVALID_PARAMETER WatchdogEvent or TimerDelayType
        is not valid.
**/

EFI_STATUS
EFIAPI
WatchdogSetTimerPeriod (
    IN EFI_WATCHDOG_TIMER_ARCH_PROTOCOL  *This,
    IN UINT64                            TimerPeriod )
{
    EFI_TIMER_DELAY     TimerDelayType;

    // Store new timer length
    mWatchdogPeriod = TimerPeriod;

    // Cancel timer event if Timer Period is 0
    TimerDelayType = (TimerPeriod) ? TimerRelative : TimerCancel;

    // Set the timer for the event
    return pBS->SetTimer( mWatchdogEvent, TimerDelayType, mWatchdogPeriod );
}

/**
    This function returns the current watchdog timer period

    @param *This        - Pointer to the instance of the Architectural
        Protocol
    @param *TimerPeriod - Pointer to a memory location to load the
        current Timer period into

    @retval *TimerPeriod - Current Timer Period if function returns
        EFI_SUCCESS
**/

EFI_STATUS
EFIAPI
WatchdogGetTimerPeriod (
	IN EFI_WATCHDOG_TIMER_ARCH_PROTOCOL  *This,
	IN UINT64                            *TimerPeriod )
{
    // return the current Watchdog period
    *TimerPeriod = mWatchdogPeriod;

    return EFI_SUCCESS;
}

/**
    This function installs the the Watchdog Timer protocol on its
    handle, and initializes the Watchdog timer.

    @retval EFI_SUCCESS The Watchdog Timer protocol was
        installed.
    @retval EFI_OUT_OF_RESOURCES Space for a new handle could not
        be allocated.
    @retval EFI_INVALID_PARAMETER One of the parameters has an
        invalid value.
**/

EFI_STATUS 
WatchdogInit (
	IN EFI_HANDLE                 ImageHandle,
	IN EFI_SYSTEM_TABLE           *SystemTable
)
{
    EFI_STATUS  Status;
    EFI_HANDLE  WatchdogHandle = NULL;

    // Use the Timer event to trigger the Watchdog.  No specific hardware
    // exists for this
    Status = pBS->CreateEvent(
                    EVT_TIMER | EVT_NOTIFY_SIGNAL,
                    TPL_NOTIFY,
                    WatchdogHandler,
                    NULL,
                    &mWatchdogEvent
                    );

    ASSERT_EFI_ERROR(Status);

    // Create a handle for the ArchProtocol and install Watchdog Arch
    // Protocol on the handle
    Status = pBS->InstallProtocolInterface (
                    &WatchdogHandle,
                    &gEfiWatchdogTimerArchProtocolGuid,
                    EFI_NATIVE_INTERFACE,
                    &mWatchdog
                    );

    ASSERT_EFI_ERROR(Status);

    return Status;
}
#endif

#if defined HPET_PROTOCOL_SUPPORT && HPET_PROTOCOL_SUPPORT == 1
VOID TimerInit (
	VOID
)
{
    UINT8       Value;

    // Init default for Timer 1
    IoWrite8 (LEGACY_TIMER_CTRL, 0x36);
    IoWrite8 (LEGACY_TIMER_0_COUNT, 0);
    IoWrite8 (LEGACY_TIMER_0_COUNT, 0);
    // Add boot script programming
    Value = 0x36;
    BOOT_SCRIPT_S3_IO_WRITE_MACRO (gBootScript, EfiBootScriptWidthUint8, LEGACY_TIMER_CTRL, 1, &Value);
    Value = 0x0;
    BOOT_SCRIPT_S3_IO_WRITE_MACRO (gBootScript, EfiBootScriptWidthUint8, LEGACY_TIMER_0_COUNT, 1, &Value);
    BOOT_SCRIPT_S3_IO_WRITE_MACRO (gBootScript, EfiBootScriptWidthUint8, LEGACY_TIMER_0_COUNT, 1, &Value);

    //Program Timer1 to pass certain customer's test
    IoWrite8 (LEGACY_TIMER_CTRL, 0x54);
    IoWrite8 (LEGACY_TIMER_1_COUNT, 0x12);
    //add boot script programming
    Value = 0x54;
    BOOT_SCRIPT_S3_IO_WRITE_MACRO (gBootScript, EfiBootScriptWidthUint8, LEGACY_TIMER_CTRL, 1, &Value);
    Value = 0x12;
    BOOT_SCRIPT_S3_IO_WRITE_MACRO (gBootScript, EfiBootScriptWidthUint8, LEGACY_TIMER_1_COUNT, 1, &Value);
}
#endif

#if defined SB_8259_PROTOCOL_SUPPORT && SB_8259_PROTOCOL_SUPPORT == 1
/**
    Program the Irq Mask and Trigger.

    @param VOID

    @retval VOID

    @note  Here is the control flow of this function:
              1. Program Master Irq Mask.
              2. Program Slave Irq Mask.
              3. Program Trigger Level.
**/

VOID ProgramIrqMaskTrigger (
	VOID
)
{
    IoWrite8(LEGACY_8259_MASK_REGISTER_MASTER, (UINT8)gIrqMask[gMode]);
    IoWrite8(LEGACY_8259_MASK_REGISTER_SLAVE, (UINT8)(gIrqMask[gMode] >> 8));

    // 4d0 can not be accessed as by IoWrite16, we have to split
    IoWrite8(LEGACY_8259_EDGE_LEVEL_TRIGGERED_REGISTER_MASTER, \
                                            (UINT8)gIrqTrigger[gMode]);
    IoWrite8(LEGACY_8259_EDGE_LEVEL_TRIGGERED_REGISTER_SLAVE, \
                                            (UINT8)(gIrqTrigger[gMode] >> 8));
}

/**
    Initializes the interrupt controller and program the Irq
    Master and Slave Vector Base.

    @param *This      - Pointer to this object
    @param MasterBase - IRQ base for the master 8259 controller
    @param SlaveBase  - IRQ base for the slave 8259 controller

    @retval EFI_SUCCESS Interrupt on the interrupt controllers was
        enabled.

    @note  Here is the control flow of this function:
              1. If Master base is changed, initialize master 8259 setting
                  the interrupt offset.
              2. If Slave base is changed, initialize slave 8259 setting
                  the interrupt offset.
              3. Return EFI_SUCCESS.
**/

EFI_STATUS
EFIAPI
SetVectorBase (
    IN EFI_LEGACY_8259_PROTOCOL *This,
    IN UINT8                    MasterBase,
    IN UINT8                    SlaveBase
)
{
    // 8259 Master
    if (MasterBase != gMasterBase) {
        // Start 8259 Master Initialization.
        IoWrite8(LEGACY_8259_CONTROL_REGISTER_MASTER, ICW1); // 0x20
        // Set Interrupt Offset
        IoWrite8(LEGACY_8259_MASK_REGISTER_MASTER, MasterBase); // 0x21
        // Set Slave IRQ.
        IoWrite8(LEGACY_8259_MASK_REGISTER_MASTER, ICW3_M); // 0x21
        // Set 8259 mode. See ICW4 comments with #define.
        IoWrite8(LEGACY_8259_MASK_REGISTER_MASTER, ICW4); // 0x21
        gMasterBase = MasterBase;
    }

    // 8259 Slave
    if (SlaveBase != gSlaveBase) {
        // Start 8259 Slave  Initialization.
        IoWrite8(LEGACY_8259_CONTROL_REGISTER_SLAVE, ICW1); // 0xA0
        // Set Interrupt Offset
        IoWrite8(LEGACY_8259_MASK_REGISTER_SLAVE, SlaveBase); // 0xA1
        // Set Slave IRQ.
        IoWrite8(LEGACY_8259_MASK_REGISTER_SLAVE, ICW3_S); // 0xA1
        // Set 8259 mode. See ICW4 comments with #define.
        IoWrite8(LEGACY_8259_MASK_REGISTER_SLAVE, ICW4); // 0xA1
        gSlaveBase = SlaveBase;
    }

    return EFI_SUCCESS;
}

/**
    Get the Master/Slave Irq Mask, Irq Level for Legacy real
    mode and protected mode.

    @param *This               - Pointer to this object
    @param *LegacyMask         - Legacy mode interrupt mask
    @param *LegacyEdgeLevel    - Legacy mode edge/level trigger value
    @param *ProtectedMask      - Protected mode interrupt mask
    @param *ProtectedEdgeLevel - Protected mode edge/level trigger value

    @retval EFI_SUCCESS Returned irq mask/level.

    @note  Here is the control flow of this function:
              1. If *LegacyMask not NULL, get legacy Mask.
              2. If *LegacyEdgeLevel not NULL, get legacy Trigger Level.
              3. If *ProtectedMask not NULL, get protected Mask.
              4. If *ProtectedEdgeLevel not NULL, get protected trigger
                 level.
              5. Return EFI_SUCCESS.
**/

EFI_STATUS
EFIAPI
GetMask (
    IN EFI_LEGACY_8259_PROTOCOL *This,
    OUT UINT16                  *LegacyMask         OPTIONAL,
    OUT UINT16                  *LegacyEdgeLevel    OPTIONAL,
    OUT UINT16                  *ProtectedMask      OPTIONAL,
    OUT UINT16                  *ProtectedEdgeLevel OPTIONAL
)
{
    if (LegacyMask)         *LegacyMask         = gIrqMask[0];
    if (LegacyEdgeLevel)    *LegacyEdgeLevel    = gIrqTrigger[0];
    if (ProtectedMask)      *ProtectedMask      = gIrqMask[1];
    if (ProtectedEdgeLevel) *ProtectedEdgeLevel = gIrqTrigger[1];

    return EFI_SUCCESS;
}

/**
    Set the Master/Slave Irq Mask, Irq Level for Legacy real mode
    and protected mode.

    @param *This               - Pointer to this object
    @param *LegacyMask         - Legacy mode interrupt mask
    @param *LegacyEdgeLevel    - Legacy mode edge/level trigger value
    @param *ProtectedMask      - Protected mode interrupt mask
    @param *ProtectedEdgeLevel - Protected mode edge/level trigger value

    @retval EFI_SUCCESS Set irq mask/level.

    @note  Here is the control flow of this function:
              1. If *LegacyMask not NULL, set legacy mask variable.
              2. If *LegacyEdgeLevel not NULL, set legacy Trigger Level
                 variable.
              3. If *ProtectedMask not NULL, set protected mask variable.
              4. If *ProtectedEdgeLevel not NULL, set protected trigger
                 level variable.
              5. Call function to program 8259 with mask/trigger of
                 current mode.
              6. Return EFI_SUCCESS.
**/

EFI_STATUS
EFIAPI
SetMask (
    IN EFI_LEGACY_8259_PROTOCOL *This,
    IN UINT16                   *LegacyMask         OPTIONAL,
    IN UINT16                   *LegacyEdgeLevel    OPTIONAL,
    IN UINT16                   *ProtectedMask      OPTIONAL,
    IN UINT16                   *ProtectedEdgeLevel OPTIONAL
)
{
    if (LegacyMask)         gIrqMask[0]    = *LegacyMask;
    if (LegacyEdgeLevel)    gIrqTrigger[0] = *LegacyEdgeLevel;
    if (ProtectedMask)      gIrqMask[1]    = *ProtectedMask;
    if (ProtectedEdgeLevel) gIrqTrigger[1] = *ProtectedEdgeLevel;

    ProgramIrqMaskTrigger();

    return EFI_SUCCESS;
}

/**
    Sets the interrupt mode operation to legacy or protected.
    New mask and edge/level status can be provided as input

    @param *This      - Pointer to this object
    @param Mode       - Interrupt mode setting
    @param *Mask      - New interrupt mask for this mode
    @param *EdgeLevel - New edge/level trigger value for this mode

    @retval EFI_SUCCESS Set mode was successful

    @note  Here is the control flow of this function:
              1. If invalid mode, return EFI_INVALID_PARAMETER.
              2. If *Mask not NULL, set mode mask variable.
              3. If *EdgeLevel not NULL, set mode trigger level variable.
              4. Call function to program 8259 with mask/trigger of
                 current mode.
              5. Return EFI_SUCCESS.
**/

EFI_STATUS
EFIAPI
SetMode (
    IN EFI_LEGACY_8259_PROTOCOL *This,
    IN EFI_8259_MODE            Mode,
    IN UINT16                   *Mask       OPTIONAL,
    IN UINT16                   *EdgeLevel  OPTIONAL
)
{
    if (Mode >= Efi8259MaxMode) return EFI_INVALID_PARAMETER;

    gMode = Mode;
    if (Mask) gIrqMask[Mode] = *Mask;
    if (EdgeLevel) gIrqTrigger[Mode] = *EdgeLevel;

    ProgramIrqMaskTrigger();

    return EFI_SUCCESS;
}

/**
    Returns the vector number for the requested IRQ

    @param This   - Legacy8259 protocol object
    @param Irq    - IRQ number for which vector is needed
    @param Vector - Vector value is returned in this pointer


    @retval EFI_INVALID_PARAMETER Invalid IRQ.
    @retval EFI_SUCCESS Get Irq Vector for IRQ.

    @note  Here is the control flow of this function:
              1. If invalid IRQ, return EFI_INVALID_PARAMETER.
              2. If Set *Vector to Irq base + interrupt offset.
              3. Return EFI_SUCCESS.
**/

EFI_STATUS
EFIAPI
GetVector (
    IN EFI_LEGACY_8259_PROTOCOL *This,
    IN EFI_8259_IRQ             Irq,
    OUT UINT8                   *Vector
)
{
    if ((UINT8)Irq >= (UINT8)Efi8259IrqMax) return EFI_INVALID_PARAMETER;
    *Vector = (Irq <= Efi8259Irq7) ? (UINT8)(gMasterBase + Irq) : (UINT8)(gSlaveBase + Irq - 8);

    return EFI_SUCCESS;
}

/**
    Enable the Interrupt controllers to respond in a specific IRQ.

    @param This           - Legacy8259 protocol object
    @param Irq            - IRQ that has to be enabled
    @param LevelTriggered - Trigger mechanism (level or edge) for this
        IRQ


    @retval EFI_SUCCESS Interrupt on the interrupt
        controllers was enabled.
    @retval EFI_INVALID_PARAMETER Interrupt not existent.
        The 8259 master/slave supports
        IRQ 0-15.

    @note  Here is the control flow of this function:
              1. Check if IRQ is valid. If not, return EFI_INVALID_PARAMETER
              2. Clear interrupt mask bit in variable of current mode.
              3. Set/Clear bit of trigger level variable of current mode.
              4. Program mask/trigger.
              5. Return EFI_SUCCESS.
**/

EFI_STATUS
EFIAPI
EnableIrq (
    IN EFI_LEGACY_8259_PROTOCOL *This,
    IN EFI_8259_IRQ             Irq,
    IN BOOLEAN                  LevelTriggered
)
{
    if ((UINT8)Irq > (UINT8)15) return EFI_INVALID_PARAMETER;

    gIrqMask[gMode] &= (UINT16)(~(1 << Irq)); // Clear mask for the Irq.

    gIrqTrigger[gMode] &= (UINT16)(~(1 << Irq)); // Mask Irq to change.

    // Change irq bit, 0 = edge, 1 = level.
    if (LevelTriggered) gIrqTrigger[gMode] |= (1 << Irq);

    ProgramIrqMaskTrigger();

    return EFI_SUCCESS;
}

/**
    Disable the Interrupt controllers to stop responding to
    a specific IRQ.

    @param This - Legacy8259 protocol object
    @param Irq  - IRQ that has to be disabled


    @retval EFI_SUCCESS Interrupt on the interrupt
        controllers was enabled.
    @retval EFI_INVALID_PARAMETER Interrupt not existent.
        The 8259 master/slave supports
        IRQ 0-15.

    @note  Here is the control flow of this function:
              1. Check if IRQ is valid. If not, return EFI_INVALID_PARAMETER
              2. Set interrupt mask bit in variable of current mode.
              3. Program mask/trigger.
              4. Return EFI_SUCCESS.
**/

EFI_STATUS
EFIAPI
DisableIrq (
    IN EFI_LEGACY_8259_PROTOCOL *This,
    IN EFI_8259_IRQ             Irq
)
{
    if ((UINT8)Irq > (UINT8)15) return EFI_INVALID_PARAMETER;

    gIrqMask[gMode] |= (1 << Irq);  // Set mask for the IRQ.

    ProgramIrqMaskTrigger();

    return EFI_SUCCESS;
}

/**
    Get IRQ vector asigned to PCI card.

    @param This      - Pointer to this object
    @param PciHandle - PCI handle for this device
    @param Vector    - Interrupt vector this device


    @retval EFI_SUCCESS Vector returned.
    @retval EFI_INVALID_PARAMETER Invalid PciHandle.

    @note  Here is the control flow of this function:
              1. Get Handle of PciIo installed on PciHandle.
              2. If PciIo not installed, return EFI_INVALID_DEVICE.
              3. Set *vector to Irq vector programmed into card.
              4. Return EFI_SUCCESS.
**/

EFI_STATUS
EFIAPI
GetInterruptLine (
    IN EFI_LEGACY_8259_PROTOCOL *This,
    IN EFI_HANDLE               PciHandle,
    OUT UINT8                   *Vector
)
{
    EFI_STATUS              Status;
    EFI_PCI_IO_PROTOCOL     *PciIo;

    Status = pBS->HandleProtocol( PciHandle, \
                                  &gEfiPciIoProtocolGuid, \
                                  (VOID **)&PciIo );
    if (EFI_ERROR(Status)) return EFI_INVALID_PARAMETER;

    // Read vector from card.
    PciIo->Pci.Read( PciIo, \
                     EfiPciIoWidthUint8, \
                     PCI_INTLINE, \
                     1, \
                     Vector );

    return EFI_SUCCESS;
}

/**
    Send end of interrupt command to interrupt controller(s).

    @param This - Pointer to this object
    @param Irq  - IRQ number for this EOI has to be sent


    @retval EFI_SUCCESS EOI command sent to controller(s)
    @retval EFI_INVALID_PARAMETER Interrupt not existent. The 8259
        master/slave supports IRQ 0-15.

    @note  Here is the control flow of this function:
              1. Check if IRQ is valid. If not, return EFI_INVALID_PARAMETER
              2. If Irq >= 8, then Send EOI to slave controller.
              3. Send EOI to master controller. (This is for both master /
                 slave IRQs)
              4. Return EFI_SUCCESS.
**/

EFI_STATUS
EFIAPI
EndOfInterrupt (
    IN EFI_LEGACY_8259_PROTOCOL     *This,
    IN EFI_8259_IRQ                 Irq
)
{
    if (Irq > 15) return EFI_INVALID_PARAMETER;

    if (Irq >= 8) {                     // If Slave, send EOI to slave first.
        // Send Slave EOI
        IoWrite8 (LEGACY_8259_CONTROL_REGISTER_SLAVE, EOI_COMMAND);
    }
    // Send Master EOI
    IoWrite8 (LEGACY_8259_CONTROL_REGISTER_MASTER, EOI_COMMAND);

    return EFI_SUCCESS;
}

/**
    Initialize 8259 Interrupt Controller.
    
    @param ImageHandle - Image handle for this driver    

    @retval EFI_SUCCESS The legacy 8259 Protocols were
        installed.
    @retval EFI_ALREADY_STARTED The legacy 8259 Protocol was passed
        in that is already present in the
        handle database.
    @retval EFI_OUT_OF_RESOURCES There was not enought memory in
        pool to install all the protocols.

    @note  Here is the control flow of this function:
              1. Initialize the Cpu setting vector bases.
              2. Set Cpu Mode, mask, and trigger level.
              3. Install Legacy 8259 Interface.
**/

EFI_STATUS Initialize8259 (
    IN EFI_HANDLE        ImageHandle
)
{
    EFI_STATUS  Status;
    UINT16      Mask = 0xffff;      // Mask all interrupts.
    UINT16      EdgeLevel = 0x00;   // Set all edge.
    BOOLEAN     IntState = CPULib_GetInterruptState();

    CPULib_DisableInterrupt();

    // Set the protected mode vectors for MASTER and SLAVE PICs
    SetVectorBase (0, MASTER_INTERRUPT_BASE, SLAVE_INTERRUPT_BASE);
    SetMode (0, Efi8259ProtectedMode, &Mask, &EdgeLevel);

    // Install the Legacy8259Protocol
    Status = pBS->InstallProtocolInterface(
                    &ImageHandle,
                    &gEfiLegacy8259ProtocolGuid,
                    EFI_NATIVE_INTERFACE,
                    &gLegacy8259Protocol
                    );
    ASSERT_EFI_ERROR (Status);

    if (IntState) CPULib_EnableInterrupt();

    return Status;
}
#endif

/**
    Update the TRAD(PCH-H) ot ULT(PCH-LP) DSDT table

    @param DsdtTable   - The table points to DSDT table.

    @retval VOID

**/
VOID
RpFunctionSwapDsdtUpdate (
	IN EFI_ACPI_SDT_HEADER   *DsdtPtr
)
{
	EFI_STATUS  Status;
	UINT8       PchMaxPciePortNum;
	UINT8       Index;
	UINTN       RpDev;
	UINTN       RpFun;
	UINT8       RPFN[PCH_MAX_PCIE_ROOT_PORTS];
	UINT32      PcieDeviceName[PCH_MAX_PCIE_ROOT_PORTS];
	UINT8       AslRpNum;
	UINT8       UpdateNum;
	UINT8       *CurrPtr;
	UINT8       *DsdtPointer;
	UINT32      *Signature;

	//
	// Update ASL PCIE port address according to root port device and function
	//
	PchMaxPciePortNum = GetPchMaxPciePortNum();

	for (Index = 0; Index < PchMaxPciePortNum; Index++) {
		Status = GetPchPcieRpDevFun (Index, &RpDev, &RpFun);
		ASSERT_EFI_ERROR (Status);

		// Root port physical number. (0-based)
		RPFN[Index] = (UINT8)RpFun;

		// ASL PCIE port number. (1-based)
		AslRpNum = Index + 1;
		PcieDeviceName[Index] = EFI_SIGNATURE_32 ('R', 'P', '0', '0') | (EFI_SIGNATURE_16 ((AslRpNum / 10), (AslRpNum % 10)) << 16);
	}

	UpdateNum = 0;

	CurrPtr = (UINT8 *) DsdtPtr;
	for (DsdtPointer = CurrPtr;
		 DsdtPointer < (CurrPtr + ((EFI_ACPI_COMMON_HEADER *) CurrPtr)->Length);
		 DsdtPointer++) {
		Signature = (UINT32 *) DsdtPointer;

		// Compare Signature with ASL PCIE port number.
		for (Index = 0; Index < PchMaxPciePortNum; Index++) {
			if (*Signature == PcieDeviceName[Index]) {
				DsdtPointer = DsdtPointer + 5;
				Signature = (UINT32 *) DsdtPointer;
				if (*Signature == EFI_SIGNATURE_32 ('_', 'A', 'D', 'R')) {
					DsdtPointer = DsdtPointer + 5;
					*DsdtPointer = RPFN[Index];
					DEBUG((DEBUG_INFO, "SB: Update ASL PCIE port address to 0x%x for RP%02d\n", *(UINT32 *) DsdtPointer, (Index + 1)));

					UpdateNum++;
					break;
				}
			}
		}

		if (UpdateNum >= PchMaxPciePortNum) {
			break;
		}
	}

	if (UpdateNum < PchMaxPciePortNum) {
		DEBUG((DEBUG_ERROR, "SB: the number of PCIE devices in Sb.sdl is %d that does not match with the max Pcie port number.\n", UpdateNum));
		ASSERT (FALSE);
	}
}

/**
    This function can initialize any SB registers before legacy
    OS booting.

    @param Event   - Event of callback
    @param Context - Context of callback.

    @retval VOID
**/

VOID
EFIAPI
InitSbRegsBeforeLegacyBoot (
    IN EFI_EVENT	Event,
    IN VOID			*Context
)
{
    UpdateRcNhltAcpiData ();

    if (PcdGetBool(PcdAmiOemUsbPerPortDisableSupport) == TRUE) {
        USBPerPortDisableCallback(Event, Context);
    }

    pBS->CloseEvent(Event);
}

/**
    This function can initialize any SB registers before Exit
    Boot Services.

    @param Event   - Event of callback
    @param Context - Context of callback.

    @retval VOID
**/
VOID
EFIAPI
SbInExitBootServices (
	IN EFI_EVENT	Event,
	IN VOID         *Context
)
{
#if defined CMOS_CONTROL_TRACEHUB_MESSAGE && CMOS_CONTROL_TRACEHUB_MESSAGE == 1
    WriteCmos (TRACE_HUB_ENABLE_REG, 0);
#endif

    UpdateRcNhltAcpiData ();

    pBS->CloseEvent (Event);
}

VOID InitVariable (
	VOID
)
{
    EFI_STATUS                  Status;
    EFI_GUID                    SbWarmResetGuid = SB_WARM_RESET_GUID;
    CHAR16                      SbWarmResetVar[] = SB_WARM_RESET_VARIABLE;
    UINT32                      SbWarmResetFlag = 0;
    UINTN                       VarSize = sizeof(SbWarmResetFlag);
    static EFI_GUID             guidHob = HOB_LIST_GUID;
    EFI_HOB_HANDOFF_INFO_TABLE  *pHit;

    Status = pRS->GetVariable( SbWarmResetVar, \
                               &SbWarmResetGuid, \
                               NULL, \
                               &VarSize, \
                               &SbWarmResetFlag );
    if (EFI_ERROR(Status)) {
        SbWarmResetFlag = 0;
        pRS->SetVariable( SbWarmResetVar, \
                                   &SbWarmResetGuid, \
                                   EFI_VARIABLE_NON_VOLATILE | \
                                   EFI_VARIABLE_BOOTSERVICE_ACCESS | \
                                   EFI_VARIABLE_RUNTIME_ACCESS, \
                                   VarSize, \
                                   &SbWarmResetFlag );
        
    } else if (SbWarmResetFlag == SB_WARM_RESET_TAG) {
        SbWarmResetFlag = 0;
        Status = pRS->SetVariable( SbWarmResetVar, \
                                   &SbWarmResetGuid, \
                                   EFI_VARIABLE_NON_VOLATILE | \
                                   EFI_VARIABLE_BOOTSERVICE_ACCESS | \
                                   EFI_VARIABLE_RUNTIME_ACCESS, \
                                   VarSize, \
                                   &SbWarmResetFlag );
        
        if (EFI_ERROR(Status)) {
            DEBUG((DEBUG_ERROR, "SetVariable SbWarmResetVar fails, Status : %r\n", Status));
        }
        
        if(CheckFmpCapsuleHobExist())
            return;
        
        //Get Boot Mode
        pHit = GetEfiConfigurationTable(pST, &guidHob);
        if (pHit && (pHit->BootMode != BOOT_ON_FLASH_UPDATE)) {
            // Reset if boot mode is not BOOT_ON_FLASH_UPDATE
            // and SbWarmResetFlag is SB_WARM_RESET_TAG.
            pRS->ResetSystem(EfiResetCold, EFI_SUCCESS, 0, NULL);
        }
    }    
}

#if defined(LSIPCIEDEVICE_SUPPORT) && LSIPCIEDEVICE_SUPPORT == 1
/**
    StoreLSI All Device Path event when system is in ready-to-boot phase.

    @param [in]  EFI_EVENT
    @param [in]  VOID
    @retval None.

**/
VOID
EFIAPI
StoreLSIDevicePath (
    IN EFI_EVENT	Event,
    IN VOID			*Context
)
{
	EFI_STATUS               Status;
	UINT32                 	 Attributes;
	UINT32                 	 PathData = 0;
	UINTN                  	 DataSize = sizeof(UINT32);
	UINTN                  	 AddrTotalSize;
	UINT32                   *AddrPointer = NULL;
	UINT32 i;
	if(*(PciPcieAddr) != 0x0){
		AddrTotalSize = ((LSIDeviceLength + 1) * sizeof(UINT32));
		Status = pBS->AllocatePool (EfiReservedMemoryType, AddrTotalSize, (VOID**)&AddrPointer);
		ASSERT_EFI_ERROR(Status);

		MemSet(AddrPointer, AddrTotalSize, 0);
		MemCpy(AddrPointer, PciPcieAddr, AddrTotalSize);

		*(AddrPointer + LSIDeviceLength) = 0xFF; // Use to judge if this is final information.
		
		PathData = (UINT32) AddrPointer;
		Attributes = EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS;
		Status = pRS->SetVariable(L"LSIDevice", &gAmiLSIPathGuid, Attributes, DataSize, &PathData);
		ASSERT_EFI_ERROR(Status);
        	for(i = 0x0; i < LSIDeviceLength ; i++){
        		DEBUG((-1, "AddrPointer[%x] : %x\n",i, *(AddrPointer + i)));
        	}
	}
	// Free memory used
	pBS->FreePool(PciPcieAddr);

	// Kill the Event
	pBS->CloseEvent(LSIDeviceEvent);
	pBS->CloseEvent(Event);
}
#endif

#if defined(LSIPCIEDEVICE_SUPPORT) && LSIPCIEDEVICE_SUPPORT == 1
/**
    This callback function is called when a PCI I/O Protocol is
    installed.

    @param Event   - Event of callback
    @param Context - Context of callback.

    @retval EFI_SUCCESS
**/
VOID
EFIAPI
GetStorageLSIAllDevicePath (
    IN EFI_EVENT	Event,
    IN VOID			*Context
)
{
	EFI_STATUS                  Status;
	EFI_HANDLE                  Handle;
	UINTN                       BufferSize = 20 * sizeof(EFI_HANDLE);
	UINT32                      Count = 0x1;
	UINTN                       PciSeg, PciBus, PciDev, PciFun;
	EFI_PCI_IO_PROTOCOL         *PciIo;
	UINT16					    VendorId;
	EFI_DEVICE_PATH_PROTOCOL    *DevicePath;
	EFI_DEVICE_PATH_PROTOCOL    *CurrentDevPath;
	UINTN                       RootbridgeDevPathLength;

	Status = pBS->LocateHandle( ByRegisterNotify, \
			NULL, \
			gLSINotifyReg, \
			&BufferSize, \
			&Handle );
	ASSERT_EFI_ERROR(Status);
	if (EFI_ERROR(Status)) return;
	//
	// Locate PciIo protocol installed on Handle
	//
	Status = pBS->HandleProtocol( Handle, &gEfiPciIoProtocolGuid, (VOID **)&PciIo );
	ASSERT_EFI_ERROR(Status);
	if (EFI_ERROR(Status)) return;

	// Get PCI Device Bus/Device/Function Numbers
	Status = PciIo->GetLocation( PciIo, &PciSeg, &PciBus, &PciDev, &PciFun );
	ASSERT_EFI_ERROR(Status);
	if (EFI_ERROR(Status)) return;

	if (PciBus != 0){
		DEBUG((-1, "Current Device SegNum :  %x, BusNum :  %x, DevNum :  %x, FunNum :  %x\n",PciSeg, PciBus, PciDev, PciFun));

		//Check if it is LSI's VendorID 0x1000
		Status = PciIo->Pci.Read(PciIo, EfiPciIoWidthUint16, 0, 1, &VendorId);
		if ((!EFI_ERROR(Status)) && (VendorId == LSI_VENDOR_ID)){

			// PciPcieAddr Structure for one LSI Device :  (_1_) (_2_) ... (_N_)
			// (1) Device Path Length
			// (2) LSI Device (Bus/Dev/Fun)
			//   :
			// (N) Parent Bridge (Bus/Dev/Fun)
			*(PciPcieAddr + (LSIDeviceLength +Count)) =(UINT32) ((PciBus << 16) + (PciDev << 8) + PciFun);

			Status = pBS->HandleProtocol (Handle, &gEfiDevicePathProtocolGuid, (VOID **)&DevicePath);

			//Find handle of the second bridge or more bridge from Device Path and Get its path (Bus Dev Fun)
			RootbridgeDevPathLength = sizeof(ACPI_HID_DEVICE_PATH) + sizeof(PCI_DEVICE_PATH) + sizeof(EFI_DEVICE_PATH_PROTOCOL);
			while (DPLength(DevicePath) > RootbridgeDevPathLength)
			{
				DevicePath = DPCut(DevicePath);
				CurrentDevPath = DevicePath;

				Status = pBS->LocateDevicePath (
					&gEfiPciIoProtocolGuid,
					&CurrentDevPath,
					&Handle );
				if (!EFI_ERROR (Status)){
					Count++;
					Status = pBS->HandleProtocol (Handle, &gEfiPciIoProtocolGuid, (VOID**)&PciIo);
					ASSERT_EFI_ERROR(Status);
					Status = PciIo->GetLocation(PciIo, &PciSeg, &PciBus, &PciDev, &PciFun);
					ASSERT_EFI_ERROR(Status);
					DEBUG((-1, "%xth BusNum : %x DevNum : %x FunNum : %x\n", (Count-1), PciBus, PciDev, PciFun));
					*(PciPcieAddr + (LSIDeviceLength + Count)) =(UINT32) ((PciBus << 16) + (PciDev << 8) + PciFun);
					DEBUG((-1, "PciPcieAddr[%x] : %x\n", Count, *(PciPcieAddr + (LSIDeviceLength + Count))));
				}
			}
			*(PciPcieAddr + LSIDeviceLength) = ++Count;
			DEBUG((-1, "LSIDeviceLength : %x Count : %x\n", LSIDeviceLength, Count));
			LSIDeviceLength = LSIDeviceLength + *(PciPcieAddr + LSIDeviceLength);
			DEBUG((-1, "Total LSIDeviceLength : %x\n", LSIDeviceLength));
		}
	}
}
#endif

/**
    This function is the entry point for this DXE. This function
    initializes the chipset SB

    @param ImageHandle Image handle
    @param SystemTable Pointer to the system table

    @retval Return Status based on errors that occurred while waiting for
        time to expire.

**/
EFI_STATUS
EFIAPI
SbDxeInit (
    IN EFI_HANDLE           ImageHandle,
    IN EFI_SYSTEM_TABLE     *SystemTable 
)
{
    EFI_STATUS              Status;
    EFI_EVENT               Event;
    EFI_EVENT               SbExitBootServicesEvent;
    EFI_EVENT               EndOfDxeEvent;
    EFI_EVENT               BeforeBootEvent;
#if CSM_SUPPORT
    EFI_EVENT               LegacyBootEvent;
#endif
    EFI_EVENT               ReadyToBoot;
    EFI_HANDLE              Handle;
    EFI_PHYSICAL_ADDRESS    Address;
    UINTN                   Pages;
    VOID                    *Registration = NULL;
#if defined(LSIPCIEDEVICE_SUPPORT) && LSIPCIEDEVICE_SUPPORT == 1
    UINTN                   PciPcieAddrSize;
#endif
#if (defined(AHCI_SUPPORT) && (AHCI_SUPPORT != 0))
    UINT8                   PortIndex;
    EFI_HANDLE              AhciHandle = NULL;
    EFI_PEI_HOB_POINTERS    HobPtr;
    PCH_CONFIG_HOB          *PchConfigHob;
    EFI_GUID                PchConfigHobGuid = {0x524ed3ca, 0xb250, 0x49f5, {0x94, 0xd9, 0xa2, 0xba, 0xff, 0xc7, 0x0e, 0x14}};
#endif
#if defined AMIUSB_SUPPORT && AMIUSB_SUPPORT == 1
    EFI_EVENT               EvtUsbProtocol;
    VOID                    *RegUsbProtocol;
#endif
    AMI_CSP_GLOBALNVS_AREA_PROTOCOL     *AmiCspGlobalNvsAreaProtocol;

    InitAmiLib(ImageHandle, SystemTable);

    PROGRESS_CODE (DXE_SB_INIT);

#if defined RESERVE_SBWARMRESETVAR && RESERVE_SBWARMRESETVAR == 1
    InitVariable();
#else
    ClearWarmResetFlag ();
#endif

    Status = pBS->LocateProtocol (
                    &gEfiS3SaveStateProtocolGuid,
                    NULL,
                    (VOID **)&gBootScript 
                    );
    ReportSBDxeError(Status);

#if defined SB_8259_PROTOCOL_SUPPORT && SB_8259_PROTOCOL_SUPPORT == 1
    // Install 8259 services
    Initialize8259 (ImageHandle);
#endif

#if defined SB_WATCHDOG_TIMER_PROTOCOL_SUPPORT && SB_WATCHDOG_TIMER_PROTOCOL_SUPPORT == 1
    // Install watchdog timer services
    WatchdogInit(ImageHandle, SystemTable);
#endif

#if defined HPET_PROTOCOL_SUPPORT && HPET_PROTOCOL_SUPPORT == 1
    TimerInit ();
#endif

    //
    // Enable or Disable the Devices depending upon the Setup.
    //
    PROGRESS_CODE (DXE_SB_DEVICES_INIT);

    ConfigPciDevices ();

    CreateSbAcpiComponent();

#if RaidDriver_SUPPORT
    InstallPchSataUefiDriver();
#endif

#if (defined(AHCI_SUPPORT) && (AHCI_SUPPORT != 0))
    //
    // Get PCH Data HOB.
    //
    HobPtr.Guid = GetFirstGuidHob(&PchConfigHobGuid);
    ASSERT(HobPtr.Guid != NULL);
    PchConfigHob = (PCH_CONFIG_HOB *)GET_GUID_HOB_DATA(HobPtr.Guid);

    for (PortIndex = 0; PortIndex < MaxSataPortNum(SATA_1_CONTROLLER_INDEX); PortIndex++) {
        if (PchConfigHob->Sata[SATA_1_CONTROLLER_INDEX].PortSettings[PortIndex].DevSlp != 0) {
            // Enable DeviceSleepSupport and DeviceSleepEnable while PxDevSlp is enabled.
            gAhciPlatformPolicy.DeviceSleepSupport = TRUE;
            gAhciPlatformPolicy.DeviceSleepEnable  = TRUE;
            break;
        }
    }

    Status = pBS->InstallProtocolInterface(
                &AhciHandle,
                &gAmiAhciPlatformPolicyProtocolGuid,
                EFI_NATIVE_INTERFACE,
                &gAhciPlatformPolicy
                );
	ReportSBDxeError(Status);
#endif

#if FORCE_USER_TO_SETUP_IF_CMOS_BAD
    ForceSetupIfCmosBad();
#endif

    // Set NotifyTpl to TPL_NOTIFY to run callback ASAP.
    EfiCreateProtocolNotifyEvent (
      &gEfiPciEnumerationCompleteProtocolGuid,
      TPL_NOTIFY,
      SbPciEnumerationCompleteCallback,
      NULL,
      &Registration
      );

    Status = RegisterProtocolCallback (
               &gEfiPciIoProtocolGuid,
               SbInitAfterDeviceInstall,
               NULL,
               &Event,
               &gSbInitNotifyReg
               );
    ReportSBDxeError( Status );

    Status = RegisterProtocolCallback (
               &gOpromStartEndProtocolGuid,
               SbCheckOprom,
               NULL,
               &Event,
               &gCsmOpromReg
               );
    ReportSBDxeError( Status );

    Status = RegisterProtocolCallback (
               &gAmiTseNVRAMUpdateGuid,
               SbSetupNvramUpdatedCallback,
               NULL,
               &Event,
               &gSbSetupNvramUpdatedReg
               );
    ReportSBDxeError( Status );

#if defined AMIUSB_SUPPORT && AMIUSB_SUPPORT == 1
    Status = RegisterProtocolCallback (
               &gEfiUsbProtocolGuid,
               SbUsbProtocolCallback,
               NULL,
               &EvtUsbProtocol,
               &RegUsbProtocol
               );
    ReportSBDxeError(Status);
    if (!EFI_ERROR(Status)) {
        pBS->SignalEvent(EvtUsbProtocol);
    }
#endif

    ///
    /// Install SB Global NVS protocol
    ///
    DEBUG ((DEBUG_INFO, "SbDxeInit:: Install SB GNVS protocol\n")); 
    Pages = EFI_SIZE_TO_PAGES (sizeof (SB_NVS_AREA));
    Address = 0xffffffff; // allocate address below 4G.

    Status  = pBS->AllocatePages (
                     AllocateMaxAddress,
                     EfiACPIMemoryNVS,
                     Pages,
                     &Address
                     );
    ASSERT_EFI_ERROR (Status);
    gSbNvsAreaProtocol.Area = (VOID *) (UINTN) Address;
    SetMem (gSbNvsAreaProtocol.Area, sizeof (SB_NVS_AREA), 0);

    Handle = NULL;
    Status = pBS->InstallMultipleProtocolInterfaces (
                    &Handle,
                    &gAmiSbNvsAreaProtocolGuid,
                    &gSbNvsAreaProtocol,
                    NULL
                    );
    ASSERT_EFI_ERROR (Status);

    Status = pBS->CreateEventEx (
                    EVT_NOTIFY_SIGNAL,
                    TPL_CALLBACK,
                    SbInitEndOfDxe,
                    NULL,
                    &gEfiEndOfDxeEventGroupGuid,
                    &EndOfDxeEvent
                    );
    ReportSBDxeError(Status);

    Status = CreateReadyToBootEvent(
               TPL_NOTIFY,
               InitSbRegsBeforeBoot,
               NULL,
               &BeforeBootEvent
               );
    ReportSBDxeError(Status);

#if CSM_SUPPORT
    Status = CreateLegacyBootEvent (
               TPL_CALLBACK,
               InitSbRegsBeforeLegacyBoot,
               NULL,
               &LegacyBootEvent
               );
    ReportSBDxeError(Status);
#endif

    Status = pBS->CreateEvent (
                    EVT_SIGNAL_EXIT_BOOT_SERVICES,
                    TPL_CALLBACK,
                    SbInExitBootServices,
                    NULL,
                    &SbExitBootServicesEvent
                    );
    ReportSBDxeError(Status);

    if (PcdGetBool(PcdAmiOemUsbPerPortDisableSupport) == TRUE) {
        Status = EfiCreateEventReadyToBootEx(
                   TPL_NOTIFY,
                   USBPerPortDisableCallback,
                   NULL, 
                   &ReadyToBoot);
        ReportSBDxeError(Status);
    }

    Status = RegisterProtocolCallback(
               &gPlatformNvsAreaProtocolGuid,
               UpdateGlobalNvsAreaCallback,
               NULL,
               &Event,
               &Registration
               );
    ReportSBDxeError(Status);

#if defined(LSIPCIEDEVICE_SUPPORT) && LSIPCIEDEVICE_SUPPORT == 1
    PciPcieAddrSize = 100 * sizeof(UINT32);
    Status = pBS->AllocatePool(EfiReservedMemoryType, PciPcieAddrSize,  (VOID **)&PciPcieAddr);
    ReportSBDxeError(Status);

    if (EFI_ERROR(Status)) {
        return Status;
    }
    MemSet(PciPcieAddr, PciPcieAddrSize, 0);

    RegisterProtocolCallback(
		    &gEfiPciIoProtocolGuid,
		    GetStorageLSIAllDevicePath,
		    NULL, &LSIDeviceEvent, &gLSINotifyReg);

    Status = EfiCreateEventReadyToBootEx (
	        TPL_NOTIFY,
	        (EFI_EVENT_NOTIFY)StoreLSIDevicePath,
	        NULL,
	        &Event);
	ReportSBDxeError(Status);
#endif
    
    Status = pBS->LocateProtocol(
                    &gAmiCspGlobalNvsAreaProtocolGuid,
                    NULL,
                    (VOID **)&AmiCspGlobalNvsAreaProtocol
                    );
    if (!EFI_ERROR(Status)) {
        AmiCspGlobalNvsAreaProtocol->Area->NotifyPowerBtn = PcdGet8(AmiPcdCspNvsNtpb);
    } else {
        ReportSBDxeError(Status);
    }

    return EFI_SUCCESS;
}
