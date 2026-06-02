//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
/** @file SgTpvAcpiS3Save.c
    This file will save SG TPV related offset date for S3 resume restore.

*/
#include <TpvDxe.h>


//----------------------------------------------------------------------------
// Variable and External Declaration(s)
//----------------------------------------------------------------------------
// Variable Declaration(s)
EFI_EVENT                       gEvent;

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
//
// Procedure:   SgTpvAcpiS3Save
//
// Description: This callback function is called when ReadyToBoot is
//              installed.
//
// Input:       Event   - Event of callback
//              Context - Context of callback.
//
// Output:      EFI_SUCCESS
//----------------------------------------------------------------------------
//<AMI_PHDR_END>

VOID 
EFIAPI
SgTpvAcpiS3Save (
  IN EFI_EVENT        Event,
  IN VOID             *Context 
  )
{
  EFI_STATUS              Status;
  TPV_NVS_AREA_PROTOCOL             *TpvNvsAreaProtocol;  
  SYSTEM_AGENT_NVS_AREA_PROTOCOL    *SaGlobalNvsArea;     
  UINT16                  VendorId;
  UINT16                  DeviceId;
  UINT8                   EndpointBus;
  UINT16                  Data16;
  UINT32                  Data32;
  UINT16                  Count; 
  UINT8                   RootPortDev;
  UINT8                   RootPortFun;
  UINT8                   BoardId; //EIP603746+

  EFI_BOOT_SCRIPT_SAVE_PROTOCOL   *BootScriptSave;

  DEBUG ((DEBUG_INFO, "==============SgTpvAcpiS3Save==========\n"));
  //
  //  Locate the Platform Global NVS Protocol.
  //
  Status = pBS->LocateProtocol (
                  &gAmiTpvNvsAreaProtocolGuid,
                  NULL,
                  (VOID **)&TpvNvsAreaProtocol
                  );
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "SgTpvAcpiS3Save:: Locate gAmiTpvNvsAreaProtocolGuid failed.  \n"));  
    return ;
  }
  
  //
  //  Locate the SA Global NVS Protocol.
  //
  Status = pBS->LocateProtocol (
                  &gSaNvsAreaProtocolGuid,
                  NULL,
                  (VOID **)&SaGlobalNvsArea
                  );
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "SgTpvAcpiS3Save:: Locate gSaNvsAreaProtocolGuid failed.  \n"));  
    return ;
  }
  
  Status = pBS->LocateProtocol(
                  &gEfiS3SaveStateProtocolGuid,
                  NULL,
                  (VOID **)&BootScriptSave
                  );
  if (EFI_ERROR (Status)) {
    return ;
  }
      
  if (IsPchLp ()) {
    /// For SwitchableGraphics support the dGPU is present on PCH RootPort
    RootPortDev = SG_ULT_PORT_DEV;
    RootPortFun = SG_ULT_PORT_FUNC;
  } else {
    /// For SwitchableGraphics support the dGPU is present on PEG RootPort by default
    RootPortDev = SG_H_PORT_DEV;
    RootPortFun = SG_H_PORT_FUNC;	  
  }

  EndpointBus  = READ_PCI8 (0, RootPortDev, RootPortFun, PCI_BRIDGE_SECONDARY_BUS_REGISTER_OFFSET);
  //
  //  Endpoint Device Not found
  //
  if (EndpointBus == 0xFF) { 
    return ;
  }

  VendorId = READ_PCI16 (EndpointBus, 0, 0, PCI_VENDOR_ID_OFFSET); 
  DeviceId = READ_PCI16 (EndpointBus, 0, 0, PCI_DEVICE_ID_OFFSET); 
  //
  //  if Device Not found or Devide is not AMD and Nvidia VGA device
  //
  if (VendorId == 0xFFFF || ((VendorId != NVIDIA_VID) && (VendorId != AMD_VID))) { 
    return ;
  }

  //
  // Store the Root port Bus assignemnt for S3 resume path
  //
  Data32 = READ_PCI32 (0, RootPortDev, RootPortFun, PCI_BRIDGE_PRIMARY_BUS_REGISTER_OFFSET);
  BOOT_SCRIPT_S3_MEM_WRITE_MACRO (
    BootScriptSave, 
    EfiBootScriptWidthUint32, 
    NB_PCIE_CFG_ADDRESS(0, RootPortDev, RootPortFun, PCI_BRIDGE_PRIMARY_BUS_REGISTER_OFFSET),
    1,
    &Data32
    );

  Data16 = READ_PCI16 (0, RootPortDev, RootPortFun, R_BASE_ADDRESS_OFFSET_3);
  BOOT_SCRIPT_S3_MEM_WRITE_MACRO (
    BootScriptSave, 
    EfiBootScriptWidthUint16, 
    NB_PCIE_CFG_ADDRESS(0, RootPortDev, RootPortFun, R_BASE_ADDRESS_OFFSET_3),
    1,
    &Data16
    );

  //
  // Store the Generic PCI config space of dGPU for S3 resume path 
  //

  for (Count = 4; Count < 0x40; Count+=4) {
    Data32 = READ_PCI32 (EndpointBus, 0, 0, Count);
    BOOT_SCRIPT_S3_MEM_WRITE_MACRO (
      BootScriptSave, 
      EfiBootScriptWidthUint32, 
      NB_PCIE_CFG_ADDRESS(EndpointBus, 0, 0, Count),
      1,
      &Data32
      );
  } 

  switch(VendorId){
    //
    // If dGPU card vendor is NVIDIA.
    //  
    case NVIDIA_VID:
        //
        // Set a unique SSID on the Nv Optimus Graphics
        //
//EIP603746 >>*
      //-Data32 = SG_MUXLESS_SSVID_DID;        
        BoardId = OemGetBoardId();
        if ( 2 > BoardId)  // M90a-2
			Data32 = 0x31B817AA;
        else if (3 == BoardId) //M930z
			Data32 = 0x31B917AA;
        else // M838z
			Data32 = 0x32C117AA;	
//EIP603746 <<*
        WRITE_PCI32 (EndpointBus, 0, 0, NVOPT_SSID_OFFSET, Data32);
        
        TpvNvsAreaProtocol->Area->DgpuSsid = READ_PCI32 (EndpointBus, 0, 0, NVOPT_SSID_OFFSET); // DEBUG
        DEBUG ((DEBUG_INFO, "DgpuSsid in SgTpvAcpiS3Save =0x%X\n", TpvNvsAreaProtocol->Area->DgpuSsid));

        BOOT_SCRIPT_S3_MEM_WRITE_MACRO (
          BootScriptSave, 
          EfiBootScriptWidthUint32, 
          NB_PCIE_CFG_ADDRESS(EndpointBus, 0, 0, NVOPT_SSID_OFFSET),
          1,
          &Data32
          );
            if ((DeviceId >> 8) <= 0x1D) {// If it is N17 Serials
                Data16 = READ_PCI16(EndpointBus, 0, 0, PCI_COMMAND_OFFSET);
                Data16 = (Data16 & (!(BIT0+BIT1+BIT2)));
                Data16 = (Data16 | (BIT1+BIT2));
                WRITE_PCI16 (EndpointBus, 0, 0, PCI_COMMAND_OFFSET, Data16);
                BOOT_SCRIPT_S3_MEM_WRITE_MACRO (
                        BootScriptSave, 
                        EfiBootScriptWidthUint16, 
          NB_PCIE_CFG_ADDRESS(EndpointBus, 0, 0, PCI_COMMAND_OFFSET),
          1,
          &Data16
          );        

#if defined(NV_HDA_SUPPORT) && (NV_HDA_SUPPORT == 0)
        //
        // Disable Peg Endpoint Function 1
        //        
        Data32 = READ_PCI32 (EndpointBus, 0, 0, R_BASE_ADDRESS_OFFSET_0); // Resd Bar 0 MMIO address
        Data32 += 0x88488; 
        MmioAnd32(Data32, (UINT32)~BIT25);       // Clear Bit 25
        Data32 = ((SaGlobalNvsArea->Area->HgFeatureList & 0x2) << 24); // dGPUAudioCodec bit2
        BOOT_SCRIPT_S3_MEM_WRITE_MACRO (
          BootScriptSave, 
          EfiBootScriptWidthUint32, 
          NB_PCIE_CFG_ADDRESS(EndpointBus, 0, 0, 0x488),
          1,
          &Data32
          );
#endif        
      }
      break;
    //
    // If dGPU card vendor is AMD.
    //
    case AMD_VID:
      //
      // Set a unique SSID on the AMD MXM
      //
//EIP603746 >>*
      //-Data32 = SG_MUXLESS_SSVID_DID;        
      BoardId = OemGetBoardId();
      if (2 > BoardId)  // M90a-2
		Data32 = 0x31B817AA;
      else if (3 == BoardId) //M930z
		Data32 = 0x31B917AA;
      else // M838z
		Data32 = 0x32C117AA;	
//EIP603746 <<*
      WRITE_PCI32 (EndpointBus, 0, 0, AMD_SVID_OFFSET, Data32);        
      TpvNvsAreaProtocol->Area->DgpuSsid = READ_PCI32 (EndpointBus, 0, 0, AMD_SVID_OFFSET); // DEBUG
      DEBUG ((DEBUG_INFO, "DgpuSsid in SgTpvAcpiS3Save =0x%X\n", TpvNvsAreaProtocol->Area->DgpuSsid));

      BOOT_SCRIPT_S3_MEM_WRITE_MACRO (
        BootScriptSave, 
        EfiBootScriptWidthUint32, 
        NB_PCIE_CFG_ADDRESS(EndpointBus, 0, 0, AMD_SVID_OFFSET),
        1,
        &Data32
        );

      break;
    default:
      //
      // either means the Device ID is not on the list of devices we know - we return from this function
      //
      break;
  }

  pBS->CloseEvent(Event);
  
}

