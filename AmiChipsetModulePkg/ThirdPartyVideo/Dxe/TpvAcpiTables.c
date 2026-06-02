//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
/** @file SgTpvAcpiTables.c
    This file contains the routine LoadTpvAcpiTables which installs 
    Acpi Tables for Tpv's Switchable Graphics. 
    File is linked with Intel's SwitchableGraphicsDxe module

*/
#include <TpvDxe.h>

extern EFI_GUID       gSaNvsAreaProtocolGuid;

TPV_NVS_AREA_PROTOCOL             TpvNvsAreaProtocol;
SYSTEM_AGENT_NVS_AREA_PROTOCOL    *SaGlobalNvsArea;  
NVIDIA_OPREGION             NvidiaOpRegion;
AMD_OPREGION                AmdOpRegion;

UINT32                 EndpointBus;
UINT32                 RootPortDev;
UINT32                 RootPortFun;

VOID
EFIAPI
TpvAcpiTablesInit (
  IN EFI_EVENT Event, 
  IN VOID *Context        
  )        
{   
  UINTN                         VariableSize = 0;
  EFI_STATUS                    Status;
  EFI_EVENT                     gEvent;
  EFI_HANDLE                    Handle;  
  SA_SETUP                      SaSetup;
  UINT32                        Attributes = 0;
  EFI_PHYSICAL_ADDRESS          Address;
  UINTN                         Pages;  
  
  DEBUG ((DEBUG_INFO, "SG_TPV:: SgTpv SgTpvAcpiTablesInit \n"));
  
  ///
  ///  Locate the SA Global NVS Protocol.
  ///
  Status = pBS->LocateProtocol (
                  &gSaNvsAreaProtocolGuid,
                  NULL,
                  (VOID **) &SaGlobalNvsArea
                  );
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "SG_TPV:: Locate gSaGlobalNvsAreaProtocolGuid failed.  \n"));  
    return;
  }  
 
  // Initialize Setup Data 
  VariableSize  = sizeof (SA_SETUP);
  Status = pRS->GetVariable (
                  L"SaSetup",
                  &gSaSetupVariableGuid,
                  &Attributes,
                  &VariableSize,
                  &SaSetup
                  );
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "SG_TPV:: Get Setup variable failed.  \n"));  
    return;
  }  
    
  NvidiaOpRegion.NvIgOpRegion = NULL;
  AmdOpRegion.ApXmOpRegion = NULL;
  
  ///
  /// Install Tpv Global NVS protocol
  ///
  DEBUG ((DEBUG_INFO, "SG_TPV:: Install Tpv GNVS protocol\n")); 
  Pages = EFI_SIZE_TO_PAGES (sizeof (TPV_NVS_AREA));
  Address = 0xffffffff; // allocate address below 4G.

  Status  = pBS->AllocatePages (
                   AllocateMaxAddress,
                   EfiACPIMemoryNVS,
                   Pages,
                   &Address
                   );
  ASSERT_EFI_ERROR (Status);
  TpvNvsAreaProtocol.Area = (VOID *) (UINTN) Address;
  SetMem (TpvNvsAreaProtocol.Area, sizeof (TPV_NVS_AREA), 0);  
 
  TpvNvsAreaProtocol.Area->VbiosSize = 0;
  TpvNvsAreaProtocol.Area->SgMuxDid1 = SGMUXDID1;
  TpvNvsAreaProtocol.Area->SgMuxDid2 = SGMUXDID2;
  TpvNvsAreaProtocol.Area->SgMuxDid3 = SGMUXDID3;
  TpvNvsAreaProtocol.Area->SgMuxDid4 = SGMUXDID4;
  TpvNvsAreaProtocol.Area->SgMuxDid5 = SGMUXDID5;
  TpvNvsAreaProtocol.Area->SgMuxDid6 = SGMUXDID6;
  TpvNvsAreaProtocol.Area->SgMuxDid7 = SGMUXDID7;
  TpvNvsAreaProtocol.Area->SgMuxDid8 = SGMUXDID8;
 
  Handle = NULL;  
  Status = pBS->InstallMultipleProtocolInterfaces (
                  &Handle,
                  &gAmiTpvNvsAreaProtocolGuid,
                  &TpvNvsAreaProtocol,
                  NULL
                  );
  ASSERT_EFI_ERROR (Status);
  
#if defined(TPV_ACPITABLE_DSC_SUPPORT) && (TPV_ACPITABLE_DSC_SUPPORT == 1)
#if ((defined(TPV_DSC_SSDT_ATI_SUPPORT) && (TPV_DSC_SSDT_ATI_SUPPORT == 1)) || \
  (defined(TPV_DSC_SSDT_NVIDIA_SUPPORT) && (TPV_DSC_SSDT_NVIDIA_SUPPORT == 1)))
  if ((SaSetup.PrimaryDisplay == 1) || (SaSetup.PrimaryDisplay == 3)) {
  Status = CreateReadyToBootEvent(
               TPL_NOTIFY,
               LoadOemTpvAcpiTables,
               NULL,
               &gEvent
               );
      if (EFI_ERROR (Status)) {
          DEBUG ((DEBUG_ERROR, "SG_TPV:: Create ReadyToBoot Event for LoadOemTpvAcpiTables failed.\n"));  
          return;
      }
  }    
#endif
#endif  
  ///
  /// If Select SG mode
  /// 
  if (SaSetup.PrimaryDisplay == 4) {
    ///
    /// Create ReadyToBoot callback for SG
    ///
    Status = CreateReadyToBootEvent( 
               TPL_NOTIFY, 
               LoadSgTpvAcpiTables,
               NULL, 
               &gEvent 
               ); 
    if (EFI_ERROR (Status)) {
      DEBUG ((DEBUG_ERROR, "SG_TPV:: Create ReadyToBoot Event for LoadSgTpvAcpiTables failed.\n"));  
      return;
    }
  }
  return;
}


//<AMI_THDR_START>
//----------------------------------------------------------------------------
// Procedure: NvidiaOpRegion & AmdOpRegion
//
// Description: Gfx Vendor specific OperationRegion data structures. 
//              Must match ones defined in Asl code
//
//----------------------------------------------------------------------------
//<AMI_THDR_END>
  
#if defined(TPV_ACPITABLE_DSC_SUPPORT) && TPV_ACPITABLE_DSC_SUPPORT == 1
EFI_STATUS
EFIAPI
InstallOemTpvAcpiTables (
  IN EFI_GUID   *OemRefAcpiTableGuid
  )
{
  EFI_STATUS                    Status;
  EFI_HANDLE                    *HandleBuffer;
  BOOLEAN                       LoadTable;
  UINTN                         NumberOfHandles;
  UINTN                         Index;
  INTN                          Instance;
  UINTN                         Size;
  UINT32                        FvStatus;
  UINTN                         TableHandle;
  EFI_FV_FILETYPE               FileType;
  EFI_FV_FILE_ATTRIBUTES        Attributes;
  EFI_FIRMWARE_VOLUME2_PROTOCOL *FwVol;
  EFI_ACPI_TABLE_PROTOCOL       *AcpiTable;
  EFI_ACPI_TABLE_VERSION        Version;
  EFI_ACPI_DESCRIPTION_HEADER   *TableHeader;
  EFI_ACPI_COMMON_HEADER        *Table;
  UINT32                        *Signature;
  UINT8                         *CurrPtr;
  UINT8                         *EndPtr;
    
  FwVol         = NULL;
  Table         = NULL;
  DEBUG ((DEBUG_INFO, "LoadOemTpvAcpiTables::LoadOemTpvAcpiTables start \n"));
  ///
  /// Locate FV protocol.
  ///
  Status = pBS->LocateHandleBuffer (
                  ByProtocol,
                  &gEfiFirmwareVolume2ProtocolGuid,
                  NULL,
                  &NumberOfHandles,
                  &HandleBuffer
                  );
  ASSERT_EFI_ERROR (Status);

  ///
  /// Look for FV with ACPI storage file
  ///
  for (Index = 0; Index < NumberOfHandles; Index++) {
    ///
    /// Get the protocol on this handle
    /// This should not fail because of LocateHandleBuffer
    ///
    Status = pBS->HandleProtocol (
                    HandleBuffer[Index],
                    &gEfiFirmwareVolume2ProtocolGuid,
                    (VOID **) &FwVol
                    );
    ASSERT_EFI_ERROR (Status);
    if (FwVol == NULL) {
      return Status;
    }
    ///
    /// See if it has the ACPI storage file
    ///
    Size      = 0;
    FvStatus  = 0;
    Status = FwVol->ReadFile (
                      FwVol,
                      OemRefAcpiTableGuid,
                      NULL,
                      &Size,
                      &FileType,
                      &Attributes,
                      &FvStatus
                      );

    ///
    /// If we found it, then we are done
    ///
    if (!EFI_ERROR (Status)) {
      DEBUG ((DEBUG_INFO, "LoadOemTpvAcpiTables::It has the ACPI storage file \n"));
      break;
    }
  } // for (Index = 0; Index < NumberOfHandles; Index++)
  ///
  /// Our exit status is determined by the success of the previous operations
  /// If the protocol was found, Instance already points to it.
  ///
  ///
  /// Free any allocated buffers
  ///
  (pBS->FreePool) (HandleBuffer);

  ///
  /// Sanity check that we found our data file
  ///
  ASSERT (FwVol);

  ///
  /// By default, a table belongs in all ACPI table versions published.
  ///
  Version = EFI_ACPI_TABLE_VERSION_1_0B | EFI_ACPI_TABLE_VERSION_2_0 | EFI_ACPI_TABLE_VERSION_3_0;

  ///
  /// Locate ACPI tables
  ///
  Status = pBS->LocateProtocol (&gEfiAcpiTableProtocolGuid, NULL, (VOID **) &AcpiTable);

  ///
  /// Read tables from the storage file.
  ///
  if (FwVol == NULL) {
    ASSERT_EFI_ERROR (EFI_NOT_FOUND);
    return Status;
  }
  Instance = 0;

  while (Status == EFI_SUCCESS) {
    ///
    /// Read the ACPI tables
    ///
    Status = FwVol->ReadSection (
                      FwVol,
                      OemRefAcpiTableGuid,
                      EFI_SECTION_RAW,
                      Instance,
                      (VOID **) &Table,
                      &Size,
                      &FvStatus
                      );
    if (!EFI_ERROR (Status)) {
      ///
      /// check and load SwitchableGraphics SSDT table
      ///
      LoadTable   = FALSE;
      TableHeader = (EFI_ACPI_DESCRIPTION_HEADER *) Table;
      CurrPtr = (UINT8 *) TableHeader;
      EndPtr  = CurrPtr + TableHeader->Length;
      
      if (((EFI_ACPI_DESCRIPTION_HEADER *) TableHeader)->OemTableId == SIGNATURE_64 (
          'O',
          'e',
          'm',
          'N',
          'v',
          'T',
          0,
          0
          )
          ) {
        DEBUG ((DEBUG_INFO, "LoadOemTpvAcpiTables:: Found out SSDT:OemNvt.\n"));
        LoadTable = TRUE;
        Status    = InstallNvidiaOpRegion ();
        if (EFI_ERROR (Status)) {
          return Status;
        }
      }
      if (((EFI_ACPI_DESCRIPTION_HEADER *) TableHeader)->OemTableId == SIGNATURE_64 (
          'O',
          'e',
          'm',
          'N',
          'v',
          '1',
          'T',
          0
          )
          ) {
        DEBUG ((DEBUG_INFO, "LoadOemTpvAcpiTables:: Found out SSDT:OemNvt.\n"));
        LoadTable = TRUE;
        Status    = InstallNvidiaOpRegion ();
        if (EFI_ERROR (Status)) {
          return Status;
        }
      }
      if (((EFI_ACPI_DESCRIPTION_HEADER *) TableHeader)->OemTableId == SIGNATURE_64 (
          'O',
          'e',
          'm',
          'A',
          't',
          'i',
          0,
          0
          )
          ) {
          DEBUG ((DEBUG_INFO, "LoadOemTpvAcpiTables:: Found out SSDT:OemAti.\n"));
          LoadTable = TRUE;
      }        	
      ///
      /// Add the table
      ///
      if (LoadTable) {
          for (; CurrPtr <= EndPtr; CurrPtr++) {
            Signature = (UINT32 *) (CurrPtr + 3);
            if (*Signature == SIGNATURE_32 ('T', 'P', 'N', 'V')) {
              ASSERT (*(UINT32 *) (CurrPtr + 3 + sizeof (*Signature) + 2) == 0xFFFF0000);
              ASSERT (*(UINT16 *) (CurrPtr + 3 + sizeof (*Signature) + 2 + sizeof (UINT32) + 1) == 0xAA55);
              ///
              /// TPV Global NVS Area address
              ///
              *(UINT32 *) (CurrPtr + 3 + sizeof (*Signature) + 2) = (UINT32) (UINTN) TpvNvsAreaProtocol.Area;
              ///
              /// TPV Global NVS Area size
              ///
              *(UINT16 *) (CurrPtr + 3 + sizeof (*Signature) + 2 + sizeof (UINT32) + 1) = sizeof (TPV_NVS_AREA);
                
              TableHandle = 0;
              Status = AcpiTable->InstallAcpiTable (
                                    AcpiTable,
                                    TableHeader,
                                    Table->Length,
                                    &TableHandle
                                    );        
              ASSERT_EFI_ERROR (Status);
              DEBUG ((DEBUG_INFO, "LoadOemTpvAcpiTables:: Dsc Nvidia SSDT ACPI Installed.\n"));
              break;
            } // if (*Signature == SIGNATURE_32 ('T', 'P', 'N', 'V'))
          } // for (; CurrPtr <= EndPtr; CurrPtr++)
      } // if (LoadTable)
      ///
      /// Increment the instance
      ///
      Instance++;
      Table = NULL;
    } // if (!EFI_ERROR (Status))
  } // while (Status == EFI_SUCCESS)
  DEBUG ((DEBUG_INFO, "LoadOemTpvAcpiTables::LoadOemTpvAcpiTables End \n"));
   
  return Status;
}

VOID
EFIAPI
LoadOemTpvAcpiTables (
  IN EFI_EVENT Event,
  IN VOID      *Context
  ) 
{
#if TPV_DSC_SSDT_NVIDIA_SUPPORT == 1 || TPV_DSC_SSDT_ATI_SUPPORT == 1    
  EFI_STATUS                    Status;
#endif  
#if defined(TPV_DSC_SSDT_NVIDIA_SUPPORT) && TPV_DSC_SSDT_NVIDIA_SUPPORT == 1  
  EFI_GUID                      gSgOemAcpiNvSsdtGuid = TPV_DSC_NV_SSDT_GUID;
  EFI_GUID                      gSgOemAcpiNvSsdt1Guid = TPV_DSC_NV_SSDT1_GUID;
#endif 
#if defined(TPV_DSC_SSDT_ATI_SUPPORT) && TPV_DSC_SSDT_ATI_SUPPORT == 1  
  EFI_GUID                      gSgOemAcpiAtiSsdtGuid = TPV_DSC_ATI_SSDT_GUID;
#endif  
  UINT16                        VendorId;
  UINT16                        DeviceId;
  
    DEBUG ((DEBUG_INFO, "SG_TPV:: SgTpv LoadOemTpvAcpiTables Callback enter. \n"));
    pBS->CloseEvent (Event);
    
    if (IsPchLp ()) {
      /// dGPU is present on PCH RootPort
      RootPortDev = SG_ULT_PORT_DEV;
      RootPortFun = SG_ULT_PORT_FUNC;
    } else {
      /// dGPU is present on PEG RootPort by default
      RootPortDev = SG_H_PORT_DEV;
      RootPortFun = SG_H_PORT_FUNC;
    }	  
    //
    // This sample is for NVIDIA dGPU only platform.
    // It assume your platform has NVIDIA dGPU on your platform as primary display card.
    //
    EndpointBus = MmioRead8 (MmPciBase (0, RootPortDev, RootPortFun) + PCI_BRIDGE_SECONDARY_BUS_REGISTER_OFFSET) ;
    //
    //  Endpoint Device Not found
    //
    if (EndpointBus == 0xFF) {	  
      DEBUG ((DEBUG_WARN, "LoadOemTpvAcpiTables:: Endpoint Device Not found NVIDIA card. \n"));
      return;
    }  
    VendorId = MmioRead16 (MmPciBase (EndpointBus, 0, 0) + PCI_VENDOR_ID_OFFSET) ;
    DeviceId = MmioRead16 (MmPciBase (EndpointBus, 0, 0) + PCI_DEVICE_ID_OFFSET) ;
    TpvNvsAreaProtocol.Area->DgpuDevId = MmioRead16 (MmPciBase (EndpointBus, 0, 0) + PCI_DEVICE_ID_OFFSET);
  
    if ( TpvNvsAreaProtocol.Area->EndpointBaseAddress == 0){
        TpvNvsAreaProtocol.Area->EndpointBaseAddress = (UINT32) MmPciBase (EndpointBus, 0, 0);
    }
  
    DEBUG ((DEBUG_INFO, "LoadOemTpvAcpiTables:: NDID:0x%x\n", SaGlobalNvsArea->Area->NumberOfValidDeviceId));
    DEBUG ((DEBUG_INFO, "LoadOemTpvAcpiTables:: DID1:0x%x\n", SaGlobalNvsArea->Area->DeviceId1));
    DEBUG ((DEBUG_INFO, "LoadOemTpvAcpiTables:: DID2:0x%x\n", SaGlobalNvsArea->Area->DeviceId2));
    DEBUG ((DEBUG_INFO, "LoadOemTpvAcpiTables:: DID3:0x%x\n", SaGlobalNvsArea->Area->DeviceId3));
    DEBUG ((DEBUG_INFO, "LoadOemTpvAcpiTables:: DID4:0x%x\n", SaGlobalNvsArea->Area->DeviceId4));
    DEBUG ((DEBUG_INFO, "LoadOemTpvAcpiTables:: DID5:0x%x\n", SaGlobalNvsArea->Area->DeviceId5));
    DEBUG ((DEBUG_INFO, "LoadOemTpvAcpiTables:: DID6:0x%x\n", SaGlobalNvsArea->Area->DeviceId6));
    DEBUG ((DEBUG_INFO, "LoadOemTpvAcpiTables:: DID7:0x%x\n", SaGlobalNvsArea->Area->DeviceId7));
    DEBUG ((DEBUG_INFO, "LoadOemTpvAcpiTables:: DID8:0x%x\n", SaGlobalNvsArea->Area->DeviceId8)); 
    
#if defined(TPV_DSC_SSDT_ATI_SUPPORT) && TPV_DSC_SSDT_ATI_SUPPORT == 1
  //    
  // If it is AMD dGPU
  //    
    if (VendorId == AMD_VID) {
        Status = InstallOemTpvAcpiTables(&gSgOemAcpiAtiSsdtGuid); 
    }
#endif
  
#if defined(TPV_DSC_SSDT_NVIDIA_SUPPORT) && TPV_DSC_SSDT_NVIDIA_SUPPORT == 1
    //    
    // If it is nVidia dGPU
    //    
    if (VendorId == NVIDIA_VID) {
        if ((DeviceId >> 8) <= 0x1D) { // If it is N17 Serials
            Status = InstallOemTpvAcpiTables(&gSgOemAcpiNvSsdtGuid);
        } else {
            Status = InstallOemTpvAcpiTables(&gSgOemAcpiNvSsdt1Guid);
        }
    }
#endif
   
  DEBUG ((DEBUG_INFO, "SG_TPV:: SgTpv LoadOemTpvAcpiTables Callback exit. \n"));
  return;
}
#endif    
//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure: LoadTpvAcpiTables
//
// Description:   Load Third part graphics vendor support SSDT Tables
//
// Input: VOID
//
// Output:   
//      EFI_SUCCESS     - SSDT Table load successful. 
//      EFI_UNSUPPORTED - Supported SSDT not found.
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
//EFI_STATUS
VOID
EFIAPI
LoadSgTpvAcpiTables (
  IN EFI_EVENT Event,
  IN VOID      *Context
  )        
{
  EFI_STATUS                    Status;
  EFI_HANDLE                    *HandleBuffer;
  BOOLEAN                       LoadTable;
  INTN                          Instance;
  UINTN                         NumberOfHandles;
  UINTN                         Index;
  UINTN                         Size;
  UINTN                         TableHandle;
  UINT32                        FvStatus;
  EFI_FIRMWARE_VOLUME2_PROTOCOL *FwVol;
  EFI_FV_FILETYPE               FileType;
  EFI_FV_FILE_ATTRIBUTES        Attributes;
  EFI_ACPI_DESCRIPTION_HEADER   *TableHeader;
  EFI_ACPI_TABLE_VERSION        Version;
  EFI_GUID                      SgTpvAcpiTableGuid;  
  EFI_GUID                      gSgTpvAcpiSsdtGuid= SGTPV_ACPI_SSDT_GUID;
  EFI_GUID                      gSgTpvAcpiPchSsdtGuid= SGTPV_ACPIPCH_SSDT_GUID;
  EFI_ACPI_TABLE_PROTOCOL       *AcpiTable;
  EFI_ACPI_COMMON_HEADER        *Table;
  UINT16                        VendorId;
  UINT16                        DeviceId;
  UINT32                        *Signature;  
  UINT8                         *CurrPtr;
  UINT8                         *EndPtr;  
  
  FwVol = NULL;
  Table = NULL;
  
  DEBUG ((DEBUG_INFO, "SG_TPV:: SgTpv LoadTpvAcpiTables Callback. \n"));
  pBS->CloseEvent (Event);

  if (IsPchLp ()) {
    /// For SwitchableGraphics support the dGPU is present on PCH RootPort
    RootPortDev = SG_ULT_PORT_DEV;
    RootPortFun = SG_ULT_PORT_FUNC;
    SgTpvAcpiTableGuid = gSgTpvAcpiPchSsdtGuid;
  } else {
    /// For SwitchableGraphics support the dGPU is present on PEG RootPort by default
    RootPortDev = SG_H_PORT_DEV;
    RootPortFun = SG_H_PORT_FUNC;
    SgTpvAcpiTableGuid  = gSgTpvAcpiSsdtGuid;
  }    
  
  EndpointBus = MmioRead8 (MmPciBase (0, RootPortDev, RootPortFun) + PCI_BRIDGE_SECONDARY_BUS_REGISTER_OFFSET) ;
  //
  //  Endpoint Device Not found
  //
  if (EndpointBus == 0xFF) {	  
    return ;
  }
  
  VendorId = MmioRead16 (MmPciBase (EndpointBus, 0, 0) + PCI_VENDOR_ID_OFFSET) ;
  DeviceId = MmioRead16 (MmPciBase (EndpointBus, 0, 0) + PCI_DEVICE_ID_OFFSET) ;
  TpvNvsAreaProtocol.Area->DgpuDevId = MmioRead16 (MmPciBase (EndpointBus, 0, 0) + PCI_DEVICE_ID_OFFSET);

  DEBUG ((DEBUG_INFO, "SG TPV Vendor ID %X\n", VendorId));
  
  if ( TpvNvsAreaProtocol.Area->EndpointBaseAddress == 0){
      TpvNvsAreaProtocol.Area->EndpointBaseAddress = (UINT32) MmPciBase (EndpointBus, 0, 0);
  }
  
  switch(VendorId){
    case NVIDIA_VID:
      if ( TpvNvsAreaProtocol.Area->DgpuSsid == 0){  
          TpvNvsAreaProtocol.Area->DgpuSsid =  MmioRead32( MmPciBase (EndpointBus, 0, 0)+ NVOPT_SSID_OFFSET);
      }
      //
      // Set VendorId if PEG is NVIDIA and supports HG
      //
      VendorId = NVIDIA_VID;
      break;
    case AMD_VID:
      if ( TpvNvsAreaProtocol.Area->DgpuSsid == 0){  
          TpvNvsAreaProtocol.Area->DgpuSsid =  MmioRead32( MmPciBase (EndpointBus, 0, 0)+ AMD_SVID_OFFSET);
      }
      //
      // Set VendorId if PEG is AMD and supports HG
      //
      VendorId = AMD_VID;
      break;
    default:
      //
      // either means the Device ID is not on the list of devices we know - we return from this function
      //
      DEBUG ((DEBUG_WARN, "SG TPV Unsupported Vendor ID\n"));
      return ;//EFI_UNSUPPORTED;
  }
  //
  // Locate FV protocol.
  //
  Status = pBS->LocateHandleBuffer (
                  ByProtocol,
                  &gEfiFirmwareVolume2ProtocolGuid,
                  NULL,
                  &NumberOfHandles,
                  &HandleBuffer
                  );
  ASSERT_EFI_ERROR (Status);

  //
  // Look for FV with ACPI storage file
  //
  for (Index = 0; Index < NumberOfHandles; Index++) {
    //
    // Get the protocol on this handle
    // This should not fail because of LocateHandleBuffer
    //
    Status = pBS->HandleProtocol (
                    HandleBuffer[Index],
                    &gEfiFirmwareVolume2ProtocolGuid,
                    (VOID **)&FwVol
                    );
    ASSERT_EFI_ERROR (Status);
    //
    // See if it has the ACPI storage file
    //
    Size      = 0;
    FvStatus  = 0;
    Status = FwVol->ReadFile (
                      FwVol,
                      &SgTpvAcpiTableGuid,
                      NULL,
                      &Size,
                      &FileType,
                      &Attributes,
                      &FvStatus
                      );
    //
    // If we found it, then we are done
    //
    if (!EFI_ERROR (Status)) {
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
  (pBS->FreePool) (HandleBuffer);

  //
  // Sanity check that we found our data file
  //
  ASSERT (FwVol);

  //
  // By default, a table belongs in all ACPI table versions published.
  //
  Version = EFI_ACPI_TABLE_VERSION_1_0B | EFI_ACPI_TABLE_VERSION_2_0 | EFI_ACPI_TABLE_VERSION_3_0;

  //
  // Locate ACPI tables
  //
  Status = pBS->LocateProtocol (
                  &gEfiAcpiTableProtocolGuid, 
                  NULL, 
                  (VOID **)&AcpiTable
                  );
  ASSERT_EFI_ERROR (Status);

  //
  // Read tables from the storage file.
  //
  Instance = 0;

  while (Status == EFI_SUCCESS) {
    //
    // Read the ACPI tables
    //
    Status = FwVol->ReadSection (
                      FwVol,
                      &SgTpvAcpiTableGuid,
                      EFI_SECTION_RAW,
                      Instance,
                      (VOID **)&Table,
                      &Size,
                      &FvStatus
                      );
    if (!EFI_ERROR (Status)) {
      //
      // check for SwitchableGraphics tables and decide which SSDT should be loaded
      //
      LoadTable   = FALSE;
      TableHeader = (EFI_ACPI_DESCRIPTION_HEADER *) Table;
      CurrPtr = (UINT8 *) TableHeader;
      EndPtr  = CurrPtr + TableHeader->Length;

      DEBUG ((DEBUG_INFO, "SG TPV SSDT TblID %X\n", TableHeader->OemTableId));

      switch (((EFI_ACPI_DESCRIPTION_HEADER *) TableHeader)->OemTableId) {
        case SIGNATURE_64 ('O', 'p', 't', 'T', 'a', 'b', 'l', 0):
          if ((VendorId != NVIDIA_VID) || 
              (SaGlobalNvsArea->Area->HgMode != HgModeMuxless) ||
              ((DeviceId >> 8) > 0x1D) ){ // Break if N18
            break;
          }
          DEBUG ((DEBUG_INFO, "SG TPV Nvidia Optimus Table\n"));
          //
          // This is nVidia Optimus SSDT
          //
          LoadTable = TRUE;
          Status = InstallNvidiaOpRegion();
          if (EFI_ERROR(Status)) {
            DEBUG ((DEBUG_ERROR, "InstallNvidiaOpRegion Status = %r\n",Status));		  
            return ;
          }
          break;
          
        case SIGNATURE_64 ('O', 'p', 't', '1', 'T', 'a', 'b', 'l'):
          if ((VendorId != NVIDIA_VID) || 
              (SaGlobalNvsArea->Area->HgMode != HgModeMuxless) ||
              ((DeviceId >> 8) <= 0x1D) ){ // Break if N17
            break;
          }  
          DEBUG ((DEBUG_INFO, "SG TPV Nvidia Optimus Table\n"));
          //
          // This is nVidia Optimus SSDT
          //
          LoadTable = TRUE;
          Status = InstallNvidiaOpRegion();
          if (EFI_ERROR(Status)) {
            DEBUG ((DEBUG_ERROR, "InstallNvidiaOpRegion Status = %r\n",Status));          
            return ;
          }
          break;

        case SIGNATURE_64 ('A', 'm', 'd', 'T', 'a', 'b', 'l', 0):
          if(VendorId != AMD_VID) {
            break;        	  
          }
          //
          // This is Amd SSDT
          //
          LoadTable = TRUE;
          Status    = InstallAmdOpRegion ();
          if (EFI_ERROR (Status)) {
            return ;
          }
          break;
        default:
          DEBUG ((DEBUG_WARN, "WARNING: SG TPV Unsupported SSDT Signature...\n"));
          break;
      }

      //
      // Add the table
      //
      if (LoadTable) {
        for (; CurrPtr <= EndPtr; CurrPtr++) {
          Signature = (UINT32 *) (CurrPtr + 3);
          if (*Signature == SIGNATURE_32 ('T', 'P', 'N', 'V')) {
            ASSERT (*(UINT32 *) (CurrPtr + 3 + sizeof (*Signature) + 2) == 0xFFFF0000);
            ASSERT (*(UINT16 *) (CurrPtr + 3 + sizeof (*Signature) + 2 + sizeof (UINT32) + 1) == 0xAA55);
            ///
            /// TPV Global NVS Area address
            ///
            *(UINT32 *) (CurrPtr + 3 + sizeof (*Signature) + 2) = (UINT32) (UINTN) TpvNvsAreaProtocol.Area;
            ///
            /// TPV Global NVS Area size
            ///
            *(UINT16 *) (CurrPtr + 3 + sizeof (*Signature) + 2 + sizeof (UINT32) + 1) = sizeof (TPV_NVS_AREA);
            
            TableHandle = 0;
            Status = AcpiTable->InstallAcpiTable (
                                  AcpiTable,
                                  TableHeader,
                                  Table->Length,
                                  &TableHandle
                                  );        
            ASSERT_EFI_ERROR (Status);
            DEBUG ((DEBUG_INFO, "LoadSgTpvAcpiTables:: ThirdPartyVideo SSDT ACPI Installed.\n"));
            break;  // only one ACPI SG/Optimus table should be loaded
          }
        }
      }
      //
      // Increment the instance
      //
      Instance++;
      Table = NULL;
    }
  }

  DEBUG ((DEBUG_INFO, "SGtpv:: NDID:0x%x\n", SaGlobalNvsArea->Area->NumberOfValidDeviceId));
  DEBUG ((DEBUG_INFO, "SGtpv:: DID1:0x%x\n", SaGlobalNvsArea->Area->DeviceId1));
  DEBUG ((DEBUG_INFO, "SGtpv:: DID2:0x%x\n", SaGlobalNvsArea->Area->DeviceId2));
  DEBUG ((DEBUG_INFO, "SGtpv:: DID3:0x%x\n", SaGlobalNvsArea->Area->DeviceId3));
  DEBUG ((DEBUG_INFO, "SGtpv:: DID4:0x%x\n", SaGlobalNvsArea->Area->DeviceId4));
  DEBUG ((DEBUG_INFO, "SGtpv:: DID5:0x%x\n", SaGlobalNvsArea->Area->DeviceId5));
  DEBUG ((DEBUG_INFO, "SGtpv:: DID6:0x%x\n", SaGlobalNvsArea->Area->DeviceId6));
  DEBUG ((DEBUG_INFO, "SGtpv:: DID7:0x%x\n", SaGlobalNvsArea->Area->DeviceId7));
  DEBUG ((DEBUG_INFO, "SGtpv:: DID8:0x%x\n", SaGlobalNvsArea->Area->DeviceId8));
  DEBUG ((DEBUG_INFO, "SG TPV Gfx acpi UPDATE - COMPLETED\n"));
  
  return ;
}


//<AMI_PHDR_START>
//----------------------------------------------------------------------------
//
//Procedure: InstallNvidiaOpRegion
//
//Description: Nvidia SG specific Asl OpRegion installation function.
//
//Input:
//
//  ImageHandle     Handle for this drivers loaded image protocol.
//  SystemTable     EFI system table.
//
//Output:
//
//  EFI_SUCCESS     The driver installed without error.
//  EFI_ABORTED     The driver encountered an error and could not complete
//                  installation of the ACPI tables.
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS
InstallNvidiaOpRegion (
  VOID
  )
{
  EFI_STATUS                    Status;
  UINTN                         Size;
  //
  // Allocate an ACPI NVS memory buffer as the Nvidia NVIG OpRegion, zero initialize
  // the entire 1K, and set the Nvidia NVIG OpRegion pointer in the Global NVS
  // area structure.
  //
  Size    = sizeof (NVIG_OPREGION);
  Status  = (pBS->AllocatePool) (
                    EfiACPIMemoryNVS, 
                    Size, 
                    (VOID **)&NvidiaOpRegion.NvIgOpRegion
                    );
  if (EFI_ERROR (Status)) {
    return Status;
  }

  (pBS->SetMem) (NvidiaOpRegion.NvIgOpRegion, Size, 0);
    
  //
  // Set up DeviceID values for _DOD.
  // Note that Display Subtype bits[15-12] and Port index bits[7:4] are set as per NV Switchable 3.0 spec.
  // Not used by Intel driver.
  //
  //
  // Display Type - CRT
  //
  SaGlobalNvsArea->Area->DeviceId1 = NV_DID1;
   
  //
  // Display type - LFP Device Sub Type - eDP
  //
  SaGlobalNvsArea->Area->DeviceId2 = NV_DID2;

  //
  // Display type - EFP  Device Sub type - DisplayPort 1.1
  //
  SaGlobalNvsArea->Area->DeviceId3 = NV_DID3 | ((TpvNvsAreaProtocol.Area->SgMuxDid3 & 0xFF00) << 10);
    
  //
  // Display type - EFP  Device Sub type - HDMI 1.2 or 1.3a
  //
  SaGlobalNvsArea->Area->DeviceId4 = NV_DID4 | ((TpvNvsAreaProtocol.Area->SgMuxDid4 & 0xFF00) << 10);
    
  //
  // Display type - EFP  Device Sub type - HDMI 1.2 or 1.3a
  //
  SaGlobalNvsArea->Area->DeviceId5 = NV_DID5 | ((TpvNvsAreaProtocol.Area->SgMuxDid5 & 0xFF00) << 10);
    
  //
  // Display type - EFP  Device Sub type - DisplayPort 1.1
  //
  SaGlobalNvsArea->Area->DeviceId6 = NV_DID6 | ((TpvNvsAreaProtocol.Area->SgMuxDid6 & 0xFF00) << 10);
    
  //
  // Display type - EFP  Device Sub type - HDMI 1.2 or 1.3a
  //
  SaGlobalNvsArea->Area->DeviceId7 = NV_DID7 | ((TpvNvsAreaProtocol.Area->SgMuxDid7 & 0xFF00) << 10);
    
  //
  // DeviceId8
  //
  SaGlobalNvsArea->Area->DeviceId8 = NV_DID8;
    
  //
  // NDID
  //
  SaGlobalNvsArea->Area->NumberOfValidDeviceId  = VALIDDIDS;
    
  //
  // NVIG
  //
  SaGlobalNvsArea->Area->NvIgOpRegionAddress = (UINT32)(UINTN)(NvidiaOpRegion.NvIgOpRegion);
    
  //
  // NVIG Header
  //
  (pBS->CopyMem) (NvidiaOpRegion.NvIgOpRegion->NISG, NVIG_HEADER_SIGNATURE, sizeof (NVIG_HEADER_SIGNATURE));
  NvidiaOpRegion.NvIgOpRegion->NISZ = NVIG_OPREGION_SIZE;
  NvidiaOpRegion.NvIgOpRegion->NIVR = NVIG_OPREGION_VER;
    
  //
  // Panel Scaling Preference
  //
  NvidiaOpRegion.NvIgOpRegion->GPSP = SaGlobalNvsArea->Area->IgdPanelScaling;
    
  // Save Link Control register
  NvidiaOpRegion.NvIgOpRegion->ELCL= MemoryRead16((UINTN)TpvNvsAreaProtocol.Area->EndpointBaseAddress + 0x10);
    
  //
  // Allocate an ACPI NVS memory buffer as the Nvidia NVHM OpRegion, zero initialize
  // the entire 62K, and set the Nvidia NVHM OpRegion pointer in the Global NVS
  // area structure.
  //
  Size    = sizeof (NVHM_OPREGION);
  Status  = (pBS->AllocatePool) (
                    EfiACPIMemoryNVS, 
                    Size, 
                    (VOID **)&NvidiaOpRegion.NvHmOpRegion
                    );
  if (EFI_ERROR (Status)) {
    (pBS->FreePool) (NvidiaOpRegion.NvIgOpRegion);
    return Status;
  }

  (pBS->SetMem) (NvidiaOpRegion.NvHmOpRegion, Size, 0);
    
  //
  // NVHM
  //
  SaGlobalNvsArea->Area->NvHmOpRegionAddress = (UINT32) (UINTN) (NvidiaOpRegion.NvHmOpRegion);

  //
  // Nvdia Audio Flag for enable/disable in _on/_off method.
  //  
  TpvNvsAreaProtocol.Area->NvdiaAudioFlag = NV_HDA_SUPPORT;  
  
  //
  // NVHM Header Signature, Size, Version
  //
  (pBS->CopyMem) (NvidiaOpRegion.NvHmOpRegion->NVSG, NVHM_HEADER_SIGNATURE, sizeof (NVHM_HEADER_SIGNATURE));
  NvidiaOpRegion.NvHmOpRegion->NVSZ = NVHM_OPREGION_SIZE;
  NvidiaOpRegion.NvHmOpRegion->NVVR = NVHM_OPREGION_VER;

  //
  // NVHM opregion address
  //
  NvidiaOpRegion.NvHmOpRegion->NVHO = (UINT32) (UINTN) (NvidiaOpRegion.NvHmOpRegion);
        
  //
  // Copy Oprom to allocated space in NV Opregion
  //
  NvidiaOpRegion.NvHmOpRegion->RVBS = TpvNvsAreaProtocol.Area->VbiosSize;
  (pBS->CopyMem) ((VOID *) (UINTN) NvidiaOpRegion.NvHmOpRegion->RBUF,  (VOID*)(UINTN)TpvNvsAreaProtocol.Area->VbiosAddress, TpvNvsAreaProtocol.Area->VbiosSize);
  DEBUG ((DEBUG_INFO, "VbiosSize %x\nVbiosAddress %x (%X)\n",  NvidiaOpRegion.NvHmOpRegion->RVBS, NvidiaOpRegion.NvHmOpRegion->RBUF, *(UINTN*)(NvidiaOpRegion.NvHmOpRegion->RBUF)));        
     
  if (Status != EFI_SUCCESS) {
    (pBS->FreePool) (NvidiaOpRegion.NvIgOpRegion);
    (pBS->FreePool) (NvidiaOpRegion.NvHmOpRegion);
  }    
  return Status;
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
//
//Procedure: InstallAmdOpRegion
//
//Description: Amd(ATI) SG specific Asl Graphics OpRegion installation function.
//
//Input:
//
//  ImageHandle     Handle for this drivers loaded image protocol.
//  SystemTable     EFI system table.
//
//Output:
//
//  EFI_SUCCESS     The driver installed without error.
//  EFI_ABORTED     The driver encountered an error and could not complete
//                  installation of the ACPI tables.
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS
InstallAmdOpRegion (
  VOID
  )
{
  EFI_STATUS                    Status;
  UINTN                         Size;
    
  //
  // Allocate an ACPI NVS memory buffer as the Amd APXM OpRegion, zero initialize
  // the entire 1K, and set the Amd APXM OpRegion pointer in the Global NVS
  // area structure.
  //
  Size    = sizeof (APXM_OPREGION);
  Status  = (pBS->AllocatePool) (
                    EfiACPIMemoryNVS, 
                    Size, 
                    (VOID **)&AmdOpRegion.ApXmOpRegion
                    );
  if (EFI_ERROR (Status)) {
    return Status;
  }

  (pBS->SetMem) (AmdOpRegion.ApXmOpRegion, Size, 0);

  //
  // APXM address
  //
  SaGlobalNvsArea->Area->ApXmOpRegionAddress  = (UINT32) (UINTN) (AmdOpRegion.ApXmOpRegion);
  AmdOpRegion.ApXmOpRegion->APXA            = (UINT32) (UINTN) (AmdOpRegion.ApXmOpRegion);

  //
  // Note. All fields in Amd OpRegion will be initialized with Zeroes. 
  //       Only update those that differ from 0.

  // Set up DIDx values for _DOD
  //
  // Device ID - CRT on IGPU
  //
  SaGlobalNvsArea->Area->DeviceId1 = ATI_DID1;

  //
  // Device ID - LFP (LVDS or eDP)
  //
  SaGlobalNvsArea->Area->DeviceId2 = ATI_DID2;

  //
  // Display type - EFP  Device Sub type - DisplayPort 1.1
  //
  SaGlobalNvsArea->Area->DeviceId3 = ATI_DID3;

  //
  // Display type - EFP  Device Sub type - HDMI 1.2 or 1.3a
  //
  SaGlobalNvsArea->Area->DeviceId4 = ATI_DID4;

  //
  // Display type - EFP  Device Sub type - HDMI 1.2 or 1.3a
  //
  SaGlobalNvsArea->Area->DeviceId5 = ATI_DID5;

  //
  // Display type - EFP  Device Sub type - DisplayPort 1.1
  //
  SaGlobalNvsArea->Area->DeviceId6 = ATI_DID6;

  //
  // Display type - EFP  Device Sub type - HDMI 1.2 or 1.3a
  //
  SaGlobalNvsArea->Area->DeviceId7 = ATI_DID7;
    
  //
  // DeviceId8
  //
  SaGlobalNvsArea->Area->DeviceId8 = ATI_DID8;

  //
  // NDID
  //
  SaGlobalNvsArea->Area->NumberOfValidDeviceId  = VALIDDIDS;

  //
  // APXM Header
  //
  (pBS->CopyMem) (AmdOpRegion.ApXmOpRegion->APSG, APXM_HEADER_SIGNATURE, sizeof (APXM_HEADER_SIGNATURE));
  AmdOpRegion.ApXmOpRegion->APSZ = APXM_OPREGION_SIZE;
  AmdOpRegion.ApXmOpRegion->APVR = APXM_OPREGION_VER;

  //
  // Total number of toggle list entries
  //
  AmdOpRegion.ApXmOpRegion->NTLE = 15;

  //
  // The display combinations in the list...
  //
  //
  // CRT
  //
  AmdOpRegion.ApXmOpRegion->TLEX[0] = 0x0002;
  //
  // LFP
  //
  AmdOpRegion.ApXmOpRegion->TLEX[1] = 0x0001;
  //
  // DP_B
  //
  AmdOpRegion.ApXmOpRegion->TLEX[2] = 0x0008;
  //
  // HDMI_B
  //
  AmdOpRegion.ApXmOpRegion->TLEX[3] = 0x0080;
  //
  // HDMI_C
  //
  AmdOpRegion.ApXmOpRegion->TLEX[4] = 0x0200;
  //
  // DP_D
  //
  AmdOpRegion.ApXmOpRegion->TLEX[5] = 0x0400;
  //
  // HDMI_D
  //
  AmdOpRegion.ApXmOpRegion->TLEX[6] = 0x0800;
  //
  // LFP+CRT
  //
  AmdOpRegion.ApXmOpRegion->TLEX[7] = 0x0003;
  //
  // LFP+DP_B
  //
  AmdOpRegion.ApXmOpRegion->TLEX[8] = 0x0009;
  //
  // LFP+HDMI_B
  //
  AmdOpRegion.ApXmOpRegion->TLEX[9] = 0x0081;
  //
  // LFP+HDMI_C
  //
  AmdOpRegion.ApXmOpRegion->TLEX[10] = 0x0201;
  //
  // LFP+DP_D
  //
  AmdOpRegion.ApXmOpRegion->TLEX[11] = 0x0401;
  //
  // LFP+HDMI_D
  //
  AmdOpRegion.ApXmOpRegion->TLEX[12] = 0x0801;
  //
  // Dummy 1
  //
  AmdOpRegion.ApXmOpRegion->TLEX[13] = 0x0;
  //
  // Dummy 2
  //
  AmdOpRegion.ApXmOpRegion->TLEX[14] = 0x0;

  //
  // Panel Scaling Preference
  //
  AmdOpRegion.ApXmOpRegion->EXPM = SaGlobalNvsArea->Area->IgdPanelScaling;

  // Save Link Control register
  AmdOpRegion.ApXmOpRegion->ELCL= MemoryRead16((UINTN)TpvNvsAreaProtocol.Area->EndpointBaseAddress + 0x10);

  //
  // Copy Oprom to allocated space in ATI Opregion
  //
  AmdOpRegion.ApXmOpRegion->RVBS = TpvNvsAreaProtocol.Area->VbiosSize;
  (pBS->CopyMem) ((VOID *) (UINTN) AmdOpRegion.ApXmOpRegion->RBUF, (VOID*)(UINTN)TpvNvsAreaProtocol.Area->VbiosAddress, TpvNvsAreaProtocol.Area->VbiosSize);
  DEBUG ((DEBUG_INFO, "VbiosSize %x, AMDbiosAddress %x (%X)\n",  AmdOpRegion.ApXmOpRegion->RVBS, AmdOpRegion.ApXmOpRegion->RBUF, *(UINTN*)(AmdOpRegion.ApXmOpRegion->RBUF))); 

  return Status;
}

