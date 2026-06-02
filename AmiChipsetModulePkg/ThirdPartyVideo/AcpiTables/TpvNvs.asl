//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

  OperationRegion(TPNV,SystemMemory, 0xFFFF0000,0xAA55)
  Field(TPNV,AnyAcc,Lock,Preserve)
  {  
  Offset(0),   MXD1, 32, // Offset(0),     DID1 Mux Setting
  Offset(4),   MXD2, 32, // Offset(4),     DID2 Mux Setting
  Offset(8),   MXD3, 32, // Offset(8),     DID3 Mux Setting
  Offset(12),   MXD4, 32, // Offset(12),   DID4 Mux Setting
  Offset(16),   MXD5, 32, // Offset(16),   DID5 Mux Setting
  Offset(20),   MXD6, 32, // Offset(20),   DID6 Mux Setting
  Offset(24),   MXD7, 32, // Offset(24),   DID7 Mux Setting
  Offset(28),   MXD8, 32, // Offset(28),   DID8 Mux Setting
  Offset(32),   EBAS, 32, // Offset(32),   Endpoint PCIe Base Address
  Offset(36),   DGVS, 32, // Offset(36),   dGPU Vbios Size
  Offset(40),   DGVB, 32, // Offset(40),   dGPU Vbios Base Address
  Offset(44),   HYSS, 32, // Offset(44),   dGPU SSID for MSHyBrid restore
  Offset(48),   NVAF, 8,  // Offset(48),   Flag for judging enable/disable NVIDIA HD audio bit
  Offset(49),   DEID, 16,  // Offset(49),   Device ID of dGPU  
  }