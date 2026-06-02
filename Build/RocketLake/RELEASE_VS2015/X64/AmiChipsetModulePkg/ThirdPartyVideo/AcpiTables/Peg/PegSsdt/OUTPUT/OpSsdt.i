#undef MIN
#undef MAX
//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

DefinitionBlock (
        "NvOpt.aml",
        "SSDT",
        1,
        "OptRef",
        "OptTabl",
        0x1000
        ) {       

#define OPTIMUS_DSM_GUID 1
#define NBCI_DSM_GUID 1

External(P8XH, MethodObj) 
#if defined(ASL_SGTPV_ASL_DEBUG) && (ASL_SGTPV_ASL_DEBUG ==1)
#define P8DB(arg0, arg1, arg2) P8XH (0, arg1) P8XH (1, arg0) sleep(arg2)
#else
#define P8DB(arg0, arg1, arg2)
#endif


External(ASL_PCI_SCOPE, DeviceObj)
External(ASL_PEG_SCOPE, DeviceObj)
External(ASL_DGPU_SCOPE, DeviceObj)
External(ASL_IGPU_SCOPE, DeviceObj)
External(ASL_DGPU_SCOPE._ADR, DeviceObj)
External(ASL_IGPU_SCOPE._DSM, MethodObj)
External(ASL_DGPU_SCOPE.PVID)
External(ASL_PCI_SCOPE.PGON, MethodObj)
External(ASL_PCI_SCOPE.PGOF, MethodObj)
External(ASL_PCI_SCOPE.HGPI, MethodObj)
External(ASL_PCI_SCOPE.HGPO, MethodObj)
External(\HRE0)
External(\HRG0)
External(\HRA0)
External(\PWE0)
External(\PWG0)
External(\PWA0)
External(\SGGP)
External(\HGMD)
External(\HGFL)
External(\SSMP)

#define NV_OP_SUPPORT 1

  #if (NV_OP_SUPPORT == 1)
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
  //***********************************************************************
  //*                                                                     *
  //*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
  //*                                                                     *
  //*      All rights reserved. Subject to AMI licensing agreement.       *
  //*                                                                     *
  //***********************************************************************
  
  External(ASL_SG_ULT_RP_ADR)
  External(\OSYS)
  External(\EBAS)
  External(\XBAS)
  External(\HYSS)
  External(\NVAF)
  
  Scope(ASL_PEG_SCOPE) {
    OperationRegion (MSID, SystemMemory, EBAS, 0x500)
    Field(MSID, DWordAcc, Lock, Preserve)
    {
      VEID, 16,
      offset(0x40),
      NVID, 32,
      offset(0x4c),
      ATID, 32,
      Offset(0x48B),
      , 1,
      NHDA, 1,
    }
    OperationRegion(RPCX,SystemMemory,Add(Add(\XBAS,ShiftLeft(ASL_SG_H_PORT_DEV,0xF)),ShiftLeft(ASL_SG_H_PORT_FUNC,12)),0x1000)
    Field(RPCX,ByteAcc,NoLock,Preserve)
    {
      offset(0x4),
      CMDR, 8,
      offset(0x19),
      PRBN,   8,              // Primary Bus Number
      offset(0x84),
      D0ST, 2,
      offset(0xAA),
      CEDR,   1,
      offset(0xB0),   // Link control
      ASPM,   2,
          ,   2,
      LNKD,   1,
      Offset (0xC9),
          ,   2,
      LREN,   1,
      Offset(0x216),  // Link status
      LNKS,   4,
    }
  #if NV_OP_SUPPORT == 1  
  #if defined(ASL_NV_GC6v2_SUPPORT) && (ASL_NV_GC6v2_SUPPORT == 1)    
    Name(TDGC, Zero)
    Name(DGCX, Zero)
    Name(TGPC, Buffer(0x04)
    {
      0x00
    })
  #endif
  #endif
  //EIP562161 [USI][Lenovo-AIO][M90a-2] AMD GPU Card can't work. >>*
    //PowerResource(PG00, 0, 0) {
    PowerResource(PG01, 0, 0) {
  //EIP562161 [USI][Lenovo-AIO][M90a-2] AMD GPU Card can't work. <<*  
      Name(_STA, One)
      Method(_ON, 0, Serialized) {
  #if NV_OP_SUPPORT == 1     
  #if defined(ASL_NV_GC6v2_SUPPORT) && (ASL_NV_GC6v2_SUPPORT == 1)
          If(LEqual(ASL_PEG_SCOPE.TDGC, One))
          {
            If(LEqual(ASL_PEG_SCOPE.DGCX, 0x03))
            {
              ASL_DGPU_SCOPE.GC6O()
            }
            Else
            {
              If(LEqual(ASL_PEG_SCOPE.DGCX, 0x04))
              {
                ASL_DGPU_SCOPE.GC6O()
              }
            } 
            Store(Zero, ASL_PEG_SCOPE.TDGC)
            Store(Zero, ASL_PEG_SCOPE.DGCX)
            Store(One, _STA)
          }
          Else{
  #endif
  #endif
        If(LGreater(OSYS,2009)) {
          PGON(ASL_SG_H_PORT_FUNC)          
          Or(CMDR, 0x07, CMDR) // Fixed Hi bytes be write to zero.
          Store(0, D0ST)
          If(LEqual(VEID,0x10DE))
          {
            Store(HYSS, NVID)
  #if defined(ASL_NV_GC6v2_SUPPORT) && (ASL_NV_GC6v2_SUPPORT == 1)
            If (LEqual(NVAF,One))      //IBV_customize: for hybrid with display platform, read the CMOS flag to determine if dGPU HDA device should be en/dis, default is to disable HDA
            {
              Store(One, NHDA)
            }
            Else
            {
              Store(Zero, NHDA)
            }
  #endif          
          }
          If(LEqual(VEID,0x1002))
          {
            Store(HYSS, ATID)
          }
          Store(One, _STA)
  #if NV_OP_SUPPORT == 1        
  #if defined(ASL_NV_GC6v2_SUPPORT) && (ASL_NV_GC6v2_SUPPORT == 1)
         }//Else
  #endif
  #endif
        }
      }
      Method(_OFF, 0, Serialized) {
  #if NV_OP_SUPPORT == 1    
  #if defined(ASL_NV_GC6v2_SUPPORT) && (ASL_NV_GC6v2_SUPPORT == 1)
          If(LEqual(ASL_PEG_SCOPE.TDGC, One))
          {
            CreateField(ASL_PEG_SCOPE.TGPC,Zero,0x03,GUPC)
            If(LEqual(ToInteger(GUPC), One))
            {
              ASL_DGPU_SCOPE.GC6I()
            }
            Else
            {
              If(LEqual(ToInteger(GUPC), 0x02))
              {
                ASL_DGPU_SCOPE.GC6I()
              }
            }
          }
          Else
          {
  #endif
  #endif
        If(LGreater(OSYS,2009)) {
          PGOF(ASL_SG_H_PORT_FUNC)
          Store(Zero, _STA)
  #if NV_OP_SUPPORT == 1          
  #if defined(ASL_NV_GC6v2_SUPPORT) && (ASL_NV_GC6v2_SUPPORT == 1)
          }
  #endif
  #endif
        }
      }
    } //End of PowerResource(PG00, 0, 0)
  //EIP562161 [USI][Lenovo-AIO][M90a-2] AMD GPU Card can't work. >>*
    //Name(_PR0,Package(){PG00})
    //Name(_PR2,Package(){PG00})
    //Name(_PR3,Package(){PG00})
    Name(_PR0,Package(){PG01})
    Name(_PR2,Package(){PG01})
    Name(_PR3,Package(){PG01})
  //EIP562161 [USI][Lenovo-AIO][M90a-2] AMD GPU Card can't work. <<*  
  #if ASL_NV_XUSB_SUPPORT == 1   
    Device(NXHC)
    {
              Name(_ADR, 0x02)
              Device(NHUB)
              {
                  Name(_ADR, Zero)
                  Device(SS01)
                  {
                      Name(_ADR, One)
                      Method(_UPC, 0, Serialized)
                      {
                          Name(NUPC, Package(4) {Zero, 0xFF, Zero, Zero}) //byte0: Connectable=no, byte1: Type=Proprietary
                          Return(NUPC)
                      }
                      Method(_PLD) { Return (NPLD(0, 1)) }
                  }
                  Device(SS02)
                  {
                      Name(_ADR, 0x02)
                      Method(_UPC, 0, Serialized)
                      {
                          Name(NUPC, Package(4) {Zero, 0xFF, Zero, Zero}) //byte0: Connectable=no, byte1: Type=Proprietary
                          Return(NUPC)
                      }
                      Method(_PLD) { Return (NPLD(0, 2)) }
                  }
                  Device(SS03)
                  {
                      Name(_ADR, 0x03)
                      Method(_UPC, 0, Serialized)
                      {
                          Name(NUPC, Package(4) {Zero, 0xFF, Zero, Zero}) //byte0: Connectable=no, byte1: Type=Proprietary
                          Return(NUPC)
                      }
                      Method(_PLD) { Return (NPLD(0, 3)) }
                  }
                  Device(SS04)
                  {
                      Name(_ADR, 0x04)
                      Method(_UPC, 0, Serialized)
                      {
                          Name(NUPC, Package(4) {Zero, 0xFF, Zero, Zero}) //byte0: Connectable=no, byte1: Type=Proprietary
                          Return(NUPC)
                      }
                      Method(_PLD) { Return (NPLD(0, 4)) }
                  }
                  Device(SS05)
                  {
                      Name(_ADR, 0x05)
                      Method(_UPC, 0, Serialized)
                      {
                          Name(NUPC, Package(4) {Zero, 0xFF, Zero, Zero}) //byte0: Connectable=no, byte1: Type=Proprietary
                          Return(NUPC)
                      }
                      Method(_PLD) { Return (NPLD(0, 5)) }
                  }
                  Device(SS06)
                  {
                      Name(_ADR, 0x06)
                      Method(_UPC, 0, Serialized)
                      {
                          Name(NUPC, Package(4) {Zero, 0xFF, Zero, Zero}) //byte0: Connectable=no, byte1: Type=Proprietary
                          Return(NUPC)
                      }
                      Method(_PLD) { Return (NPLD(0, 6)) }
                  }
              }
  
              Method(NPLD, 2, Serialized)
              {
                  Name(PCKG, Package(1)
                  {
                      Buffer(0x10){}
                  })
                  CreateField(DerefOf(Index(PCKG, Zero)),Zero,0x07,REV)
                  Store(One, REV)
                  CreateField(DerefOf(Index(PCKG, Zero)),0x40,One,VISI)
                  Store(Arg0, VISI)
                  CreateField(DerefOf(Index(PCKG, Zero)),0x57,0x08,GPOS)
                  Store(Arg1, GPOS)
                  Return(PCKG)
              }
    } // Device(NXHC)
  #endif
    
  }
  

  //***********************************************************************
  //*                                                                     *
  //*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
  //*                                                                     *
  //*      All rights reserved. Subject to AMI licensing agreement.       *
  //*                                                                     *
  //***********************************************************************
  External(NVHA)
  
  #ifdef OPTIMUS_DSM_GUID
  Scope(ASL_PCI_SCOPE){
  
      Name(OTM, "OTMACPI 2010-Mar-09 12:08:26")       // OTMACPIP build time stamp.
  } // end of Scope
  #endif
  
  Scope(ASL_DGPU_SCOPE)
  {       
  //<AMI_SHDR_START>
  //------------------------------------------------------------------------
  //
  // Procedure: PCI2   
  //
  // Description: For save/store PCIE NV PCI register from 0 to 256 byte by Dword access while do _ON & OFF
  //
  //-------------------------------------------------------------------------
  //<AMI_SHDR_END>
      OperationRegion (PCI2, SystemMemory, EBAS, 0x500)
      Field(PCI2, DWordAcc, Lock, Preserve)
      {
  	Offset(0x4),
  	CMDR, 8,
  	VGAR, 2000,
  	Offset(0x48B),
  	, 1,
  	NHDA, 1,
      } 
      Name(VGAB, Buffer(0xFA)
      {
  	0x00
      })
      Name(GPRF, Zero)
      
  //<AMI_SHDR_START>
  //------------------------------------------------------------------------
  //
  // Procedure:    NVHM
  //
  // Description:  Nvidia NVHG (dGPU) OperationRegion
  //               OpRegion address (NVHA)is defined in IDG Nvs OpRegion
  //
  //-------------------------------------------------------------------------
  //<AMI_SHDR_END>    
      OperationRegion(NVHM,SystemMemory, NVHA, 0x30400)
      Field(NVHM, DWordAcc, NoLock, Preserve)
      {
          // OpRegion Header
  
          NVSG,   0x80,  // (000h) Signature-"NVSG".
          NVSZ,   0x20,  // (010h) OpRegion Size in KB.
          NVVR,   0x20,  // (014h) OpRegion Version.
  
          // NVHG data
  
          NVHO,   0x20,   // (018h)NVHM opregion address
          RVBS,   0x20,   // (01Ch)NVIDIA VBIOS image size
                          // (020h)for _ROM 
          RBF1,   0x40000, // 0x8000 bytes in bits
          RBF2,   0x40000, // 0x8000 bytes in bits
          RBF3,   0x40000, // 0x8000 bytes in bits
          RBF4,   0x40000, // 0x8000 bytes in bits
          RBF5,   0x40000, // 0x8000 bytes in bits
          RBF6,   0x40000, // 0x8000 bytes in bits
          MXML,   0x20,    // Mxm3 buffer length
  #if MXM30_SUPPORT
          MXM3,   MXM_ROM_MAX_SIZE_bits // MXM 3.0 Data buffer
  #else
          MXM3,   0x640 // MXM 3.0 Data buffer
  #endif
  
      }
  
      Name(OPCE, 2)   // Optimus Power-Control ENABLE
                      // 2: The platform should not power down the GPU subsystem 
                      //    in the _PS3 method (Default)
                      // 3: The platform should power down the GPU subsystem
                      //    at the end of the _PS3 ACPI method
  
      Name(DGPS, Zero)// Power State. dummy control field. Can be a GPIO in EC or PCH
  //<AMI_PHDR_START>
  //------------------------------------------------------------------------
  //
  // Procedure:    SGST
  //
  // Description:  
  //
  //-------------------------------------------------------------------------
  //<AMI_PHDR_END>
    Method(SGST,0,Serialized)
    {
        //
        // Check SGMode and dGPU Present Detect GPIO for SG system
        //
        If(And(HGMD,0x0F))
        {
          If(LNotEqual(SGGP,0x01))
          {
             Return(0x0F)
          }
          Return(0x00)
        }
        //
        // For non-SG system check for valid Vendor Id
        //
        If(LNotEqual(PVID,0xFFFF))
        {
            Return(0x0F)
        }
        Return(0x00)      
    }
  
  #ifdef OPTIMUS_DSM_GUID
  
  //If dGPU power control is available....
  
  //<AMI_PHDR_START>
  //------------------------------------------------------------------------
  //
  // Procedure:    _PSC
  //
  // Description:  Curent dGPU power state, 0-D0, 3-D3, etc.
  //
  //-------------------------------------------------------------------------
  //<AMI_PHDR_END>
     Name(_PSC, Zero)
  
  //<AMI_PHDR_START>
  //------------------------------------------------------------------------
  //
  // Procedure:    _PS0
  //
  // Description:  dGPU power ON control method
  //
  //-------------------------------------------------------------------------
  //<AMI_PHDR_END>
  
      Method(_PS0, 0, NotSerialized)
      {
      P8DB(0xB0, OPCE, 2000)
          Store(Zero, _PSC)
          If(LNotEqual(DGPS, Zero))
          {
              _ON()   // with Optimus w/a
              Store(Zero, DGPS)
          }
      }
  
      Method(_PS1, 0x0, NotSerialized)
      {
          Store(One, _PSC)
      }
  
  //<AMI_PHDR_START>
  //------------------------------------------------------------------------
  //
  // Procedure:    _PS3
  //
  // Description:  dGPU power OFF control method
  //
  //-------------------------------------------------------------------------
  //<AMI_PHDR_END>
  
      Method(_PS3, 0, NotSerialized)
      {
      P8DB(0xB3, OPCE, 2000)
          If(LEqual(OPCE, 0x3)) 
          {
              If(LEqual(DGPS, Zero))
              {
                  _OFF()   // w Optimus w/a
                  Store(One, DGPS)
              }
              Store(0x2, OPCE) // Reset NV GPU power down flag
          }
          Store(0x3, _PSC)
      }
  
  
  //<AMI_PHDR_START>
  //------------------------------------------------------------------------
  //
  // Procedure:    _STA
  //
  // Description:  dGPU power status.
  //
  //-------------------------------------------------------------------------
  //<AMI_PHDR_END>
  //    Method(_STA,0x0)
  //    {
  //        Return(0x0F)                             // Always return DGPU is powered-ON
  //    }
  
  #endif // OPTIMUS_DSM_GUID
  
  #if HYBRID_DSM_GUID || MXM_DSM_GUID
  // NON-OPTIMUS mode - MUXed
  
  //<AMI_PHDR_START>
  //------------------------------------------------------------------------
  //
  // Procedure:    _ON
  //
  // Description:  dGPU power ON control method
  //
  //-------------------------------------------------------------------------
  //<AMI_PHDR_END>    
      Method(_ON,0,Serialized)
      {
          ASL_PCI_SCOPE.PGON(ASL_SG_H_PORT_FUNC)    // OEM Mxm Power On
          //Ask OS to do a PnP rescan
          Notify(ASL_PEG_SCOPE,0)
      }
  
  //<AMI_PHDR_START>
  //------------------------------------------------------------------------
  //
  // Procedure:    _OFF
  //
  // Description:  dGPU power OFF control method
  //
  //-------------------------------------------------------------------------
  //<AMI_PHDR_END>    
      Method(_OFF,0,Serialized)
      {
          ASL_PCI_SCOPE.PGOF(ASL_SG_H_PORT_FUNC)  // OEM Mxm Power On
  
          //Ask OS to do a PnP rescan
          Notify(ASL_PEG_SCOPE,0)
      }
  
  //<AMI_PHDR_START>
  //------------------------------------------------------------------------
  //
  // Procedure:    _STA
  //
  // Description:  Returns curent dGPU power/presence state
  //
  //-------------------------------------------------------------------------
  //<AMI_PHDR_END>    
      Method(_STA,0,Serialized)
      {
          Return(SGST())  // OEM Mxm Power status 
      }
  
  //<AMI_PHDR_START>
  //------------------------------------------------------------------------
  //
  // Procedure:    MXMX
  //
  // Description:  Display DDC Mux Control
  //
  // Input:
  // Arg0: Get/Set DDC/Aux Mux State
  //  0- Acquire DDC/Aux Mux on this GPU
  //  1- Release Mux from this GPU
  //  2- Get Mux state
  //
  // Output:
  //    0, Not Acquired.
  //       if Arg0 = 0 or 1, Non-Zero return indicates success acquiring MUX 
  //          (and MUX has switched to this output)
  //       if Arg0 = 2, Non-Zero return indicates MUX is currently set to this output
  //-------------------------------------------------------------------------
  //<AMI_PHDR_END> 
      Method (MXMX, 1, Serialized) 
      {
  
          If (LEqual (Arg0, 0)) 
          {
              P8XH (One, 0x99)
              P8XH (Zero, Zero)
              Return(1)
          }
              
          If (LEqual (Arg0, 1)) 
          {
              P8XH (One, 0x99)
              P8XH (Zero, One)
              Return(0x1)
  
          }
  
          If (LEqual (Arg0, 2))
          {
              P8XH (One, 0x99)
              P8XH (Zero, 0x02)
          }
  
          Return(0x0) // mutex not acquired
      }
  
  //<AMI_PHDR_START>
  //------------------------------------------------------------------------
  //
  // Procedure:    MXDS
  //
  // Description:  Display output MUX control
  //
  // Input:
  // Arg0:
  // 0 - Get Mux state
  // 1 - Set Display to active on this GPU
  // 2 - Set Backlight control to active on this GPU
  // 3 - Set Display & Backlight to active on this GPU 
  //
  // Output:
  //  If Arg0 = 0, Error = Display is not MUXed
  //  Else return value of the state of the MUX
  //-------------------------------------------------------------------------
  //<AMI_PHDR_END>    
      Method(MXDS, 1, Serialized)
      {
          If (LEqual (Arg0, Zero)) {}
          If (LEqual (Arg0, One)) {}
          Return (Zero)
      }
  #endif // MXM && HYBRID
  
  //<AMI_PHDR_START>
  //------------------------------------------------------------------------
  //
  // Procedure:    _ROM
  //
  // Description:  Video ROM data buffer
  //
  // Input:
  //          Arg0:   Integer     Offset of the graphics device ROM data
  //          Arg1:   Integer     Size of the buffer to fill in (up to 4K)
  //
  //  Output:
  //          Buffer      Buffer of requested video ROM bytes
  //-------------------------------------------------------------------------
  //<AMI_PHDR_END> 
      Method(_ROM,2)
      {
  
          Store (Arg0, Local0)
          Store (Arg1, Local1)
  
      P8DB(0x44, Local1, 100)
  
    
          If (LGreater (Local1, 0x1000))
          {
                  Store (0x1000, Local1)
          }
          If (LGreater (Local0, 0x30000))
          {
                  Return(Buffer(Local1){0})
          }
  
          
          Multiply (Local1, 0x08, Local3)
          Name (ROM1, Buffer (0x8000) {0})
          Name (ROM2, Buffer (Local1) {0})
  
          If(LLess(Local0, 0x8000)){
              Store(RBF1, ROM1)
          }
          ElseIf(LLess(Local0, 0x10000)){
              Subtract(Local0,0x8000,Local0)
              Store(RBF2, ROM1)
          }
          ElseIf(LLess(Local0, 0x18000)){
              Subtract(Local0,0x10000,Local0)
              Store(RBF3, ROM1)
          }
          ElseIf(LLess(Local0, 0x20000)){
              Subtract(Local0,0x18000,Local0)
              Store(RBF4, ROM1)
          }
         ElseIf(LLess(Local0, 0x28000)){
              Subtract(Local0,0x20000,Local0)
              Store(RBF5, ROM1)
         }
         ElseIf(LLess(Local0, 0x30000)){
              Subtract(Local0,0x28000,Local0)
              Store(RBF6, ROM1)
         }
     
          Multiply (Local0, 0x08, Local2)
          CreateField (ROM1, Local2, Local3, TMPB)
          Store (TMPB, ROM2)
          Return (ROM2)
      }
  
  //
  // Check for Nvidia _DSM  UUIDs
  //
  //<AMI_PHDR_START>
  //------------------------------------------------------------------------
  //
  // Procedure:    HDSM
  //
  // Description:  Device Specific Methods for Hybrid dGPU (may be invoked from iGD as well)
  //               Implements Mxm and SG specific callback functions
  //
  // Input:
  // Arg0:   UUID      Unique function identifier. 
  //                   nVidia
  //                         MXM dGPU GUID :9D95A0A0-0060-4D48-B34D-7E5FEA129FD4
  //
  // Arg1:   Integer   Revision Level
  // Arg2:   Integer   Function Index (0 = Return Supported Functions)
  // Arg3:   Package   Parameters
  //
  // Output:
  //  Sub-function 0 and unsupported function calls always returns a buffer. 
  //  Other subfunctions may return a buffer or a package as defined in the function.
  //  When a single DWord is returned the following values have special meaning,
  //  controlled by reserved Bit31 as follows:
  //      MXM_ERROR_SUCCESS 0x00000000 Success
  //      MXM_ERROR_UNSPECIFIED 0x80000001 Generic unspecified error code
  //      MXM_ERROR_UNSUPPORTED 0x80000002 FunctionCode or SubFunctionCode not
  //          supported by this system
  //-------------------------------------------------------------------------
  //<AMI_PHDR_END>    
      Method(HDSM, 4, SERIALIZED)
      {      
  
  #ifdef MXM_DSM_GUID
  
          If(LEqual(Arg0, ToUUID("4004A400-917D-4cf2-B89C-79B62FD55665")))
          {
  
          P8DB(0xEE, Arg2, 1000)
  
              Switch(ToInteger(Arg2))
              {
                  //
                  // Function 0: MXM_FUNC_MXSS
                  //
                  case (0)
                  {
                      //Sub-Functions 0,16,24 are supported
                      Return(ToBuffer(0x01010001))
                  }
          
                  //
                  // Function 24: MXM_FUNC_MXMI
                  //
                  case (24)
                  {
                      Return(ToBuffer(0x300)) // MXM 1.101 defines revision as 0x300
          //                    Return(ToBuffer(0x30)) // MXM 1.101 defines revision as 0x300
                  }
          
                  //
                  // Function 16: MXM_FUNC_MXMS
                  //
                  case (16)
                  {
                      If(LEqual (Arg1, 0x300)) // MXM 1.101 defines revision as 0x300
                      {   
  #if MXM30_SUPPORT
                          // calculate true length of MXM block
                          CreateWordField(MXM3, 6, MXLN)
                          Add(MXLN, 8, Local0)            // Add length of MXM header
                          CreateField(MXM3, 0, Local0, MXM)
                          Return(ToBuffer(MXM))
  #else
                          // ElkCreek 4 Mxm data structure
                          Name(MXM3, Buffer()
                          {
                              0x4d, 0x58, 0x4d, 0x5f, 0x03, 0x00, 0x5d, 0x00,
                              0x30, 0x11, 0xb8, 0xff, 0xf9, 0x3e, 0x00, 0x00,
                              0x00, 0x00, 0x0a, 0xf0, 0xf9, 0x3e, 0x00, 0x00,
                              0x60, 0xe9, 0xd0, 0xfe, 0xf9, 0x3e, 0x00, 0x00,
                              0x60, 0x6a, 0xda, 0xfe, 0xf9, 0x3e, 0x00, 0x00, 
                              0x20, 0x2b, 0xe2, 0xfe, 0xf9, 0x3e, 0x00, 0x00,
                              0x60, 0x6c, 0xea, 0xfe, 0xf9, 0x3e, 0x00, 0x00,
                              0x20, 0x6a, 0xda, 0xfe, 0xf9, 0x3e, 0x00, 0x00,
                              0x20, 0x6c, 0xea, 0xfe, 0xf9, 0x3e, 0x00, 0x00,
                              0x01, 0x90, 0x01, 0x00, 0x03, 0x00, 0x90, 0x01,
                              0x13, 0x00, 0x90, 0x01, 0xe5, 0x0d, 0x01, 0x01,
                              0x01, 0x00, 0x00, 0x00, 0xe5, 0x0d, 0x01, 0x03,
                              0x00, 0x90, 0xd8, 0x09, 0x11, 0x0a
                          })
                          Return(MXM3)
  #endif
                      }
                  }       
              } // switch 
              Return(0x80000002)          //MXM_ERROR_UNSUPPORTED - FunctionCode or SubfunctionCode not supported
          } // "4004A400-917D-4cf2-B89C-79B62FD55665"
  
  #endif //  MXM_DSM_GUID
  
          Return (0x80000001)             //MXM_ERROR_UNSPECIFIED
      }
  
  //<AMI_PHDR_START>
  //------------------------------------------------------------------------
  //
  // Procedure:    _DSM Device Specific Method for dGPU device 
  //
  // Description:  Implement Mxm and SG specific callback functions
  //
  // Input:
  // Arg0:   UUID      Unique function identifier. 
  //                         MXM dGPU GUID :9D95A0A0-0060-4D48-B34D-7E5FEA129FD4
  //                          NBCI    GUID :D4A50B75-65C7-46F7-BfB7-41514CEA0244
  //                          Ventura GUID :95DB88FD-940A-4253-A446-70CE0504AEDF
  //                      Optimus DSM_GUID :A486D8F8-0BDA-471B-A72B-6042A6B5BEE0
  //
  // Arg1:   Integer   Revision Level
  // Arg2:   Integer   Function Index (0 = Return Supported Functions)
  // Arg3:   Package   Parameters
  //
  // Output:
  //  Sub-function 0 and unsupported function calls always returns a buffer. 
  //  Other subfunctions may return a buffer or a package as defined in the function.
  //  When a single DWord is returned the following values have special meaning,
  //  controlled by reserved Bit31 as follows:
  //      MXM_ERROR_SUCCESS 0x00000000 Success
  //      MXM_ERROR_UNSPECIFIED 0x80000001 Generic unspecified error code
  //      MXM_ERROR_UNSUPPORTED 0x80000002 FunctionCode or SubFunctionCode not
  //          supported by this system
  //-------------------------------------------------------------------------
  //<AMI_PHDR_END>
      Method(_DSM,4,SERIALIZED)
      {
          CreateByteField (Arg0, 3, GUID)
          P8DB(0xDD, GUID, 1000)
          //
          // Check for Nvidia _DSM  UUIDs
          //
          // common _DSM for dGPU and iGPU: NBCI, SG DSM, Ventura
          return(ASL_IGPU_SCOPE.HDSM(Arg0, Arg1, Arg2, Arg3))     
      }
  
  
  #ifdef OPTIMUS_DSM_GUID
  ///////////////////////////////////////////////////////////////////
  // Nvidia Optimus driver w/a. Save PCI context of PEG Video card
  ///////////////////////////////////////////////////////////////////
  
  // TEST !!! TEST !!! TEST !!!!
  // NvOptimus should not be be using _ON and _OFF methods for power cycling 
  // Used here for testing with Intel ElkCreek Mxm interposer
  // 
      Name(CTXT, Zero)// Save Context flag
  
  //<AMI_PHDR_START>
  //------------------------------------------------------------------------
  //
  // Procedure:    _ON
  //
  // Description:  Optimus w/a for before dGPU _ON
  //
  //-------------------------------------------------------------------------
  //<AMI_PHDR_END> 
  
      Method(_ON, 0, Serialized)
      {
          P8DB(0x01, 0x11, 2000)
          // OEM Mxm Power status 
          ASL_PCI_SCOPE.PGON(ASL_SG_H_PORT_FUNC)
      
      // Nvidia Optimus driver w/a. Restore saved PCI context of PEG Video card
      // Skip restore resource if GPRF = 1 
          If(LNotEqual(GPRF, One))
          {
              Store(CMDR,local0)
              Store(Zero, CMDR)
              Store(VGAB, VGAR)
              Store(0x06, CMDR)
  #if defined(ASL_NV_GC6v2_SUPPORT) && (ASL_NV_GC6v2_SUPPORT == 1)            
              Store(0x0,NHDA)  //NV HDMI audio did not need enable
  #endif            
  	    Store(local0,CMDR)
          }
  
  //        Store(1, RETR)   // retrain PCI-E bus
  //+<
  // doesn't look like we need delay here...
  //        Sleep(0x64)
  
      }
  
  //<AMI_PHDR_START>
  //------------------------------------------------------------------------
  //
  // Procedure:    _OFF
  //
  // Description:  Optimus w/a before dGPU _OFF
  //
  //-------------------------------------------------------------------------
  //<AMI_PHDR_END> 
  
      Method(_OFF, 0, Serialized)
      {
  
          P8DB(0x0F, 0xFF, 2000)
      // store PCI context only once
          If(LEqual(CTXT, Zero))
          {
      // Nvidia Optimus driver w/a. Save PCI context of PEG Video card
          //+ for GC6 , need to de-assert EC FB_CLAMP
                     
              //- 
              // Skip restore resource if GPRF = 1
              If(LNotEqual(GPRF, One))
              {
                  Store(VGAR, VGAB)
              }
              Store(1, CTXT)
          }
  
          PGOF(ASL_SG_H_PORT_FUNC)
  
      }
  #endif
  } // end Scope(ASL_DGPU_SCOPE)

  //***********************************************************************
  //*                                                                     *
  //*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
  //*                                                                     *
  //*      All rights reserved. Subject to AMI licensing agreement.       *
  //*                                                                     *
  //***********************************************************************
  
  External(NVGA)
  External(NXD1)
  External(NXD2)
  External(NXD3)
  External(NXD4)
  External(NXD5)
  External(NXD6)
  External(NXD7)
  External(NXD8)
  External(DID1)
  External(DID2)
  External(DID3)
  External(DID4)
  External(DID5)
  External(DID6)
  External(DID7)
  External(DID8)
  
  Scope (ASL_IGPU_SCOPE)
  {
  
      Method(_INI,0)
      {
          //DIDx values have been changed in MxmAcpiTables.c 
          //Port - D to be used for eDP only and not as DFP. Hence generating a new toggle list
          Store(DID1, Index(TLPK,0))      // CRT
          Store(DID2, Index(TLPK,2))      // LFP 
          Store(DID3, Index(TLPK,4))      // DP_B
          Store(DID4, Index(TLPK,6))      // HDMI_B 
          Store(DID5, Index(TLPK,8))      // HDMI_C
          Store(DID6, Index(TLPK,10))     // DP_D
          Store(DID7, Index(TLPK,12))     // HDMI_D             
          Store(DID2, Index(TLPK,14))     // LFP+CRT                 
          Store(DID1, Index(TLPK,15))
          Store(DID2, Index(TLPK,17))     // LFP+DP_B                
          Store(DID3, Index(TLPK,18))
          Store(DID2, Index(TLPK,20))     // LFP+HDMI_B                
          Store(DID4, Index(TLPK,21))
          Store(DID2, Index(TLPK,23))     // LFP+HDMI_C              
          Store(DID5, Index(TLPK,24))
          Store(DID2, Index(TLPK,26))     // LFP+DP_D                
          Store(DID6, Index(TLPK,27))
          Store(DID2, Index(TLPK,29))     // LFP+HDMI_D
          Store(DID7, Index(TLPK,30))       
      }
  
  //
  // MXMX method is dupplicated under GFX0 scope in INTELGFX.ASL
  // need to replace it with method in this file.
  //
  #ifndef OPTIMUS_DSM_GUID
  //<AMI_PHDR_START>
  //------------------------------------------------------------------------
  //
  // Procedure:    MXMX
  //
  // Description:  Display DDC Mux Control
  //
  // Input:
  // Arg0: Get/Set DDC/Aux Mux State
  //  0- Acquire DDC/Aux Mux on this GPU
  //  1- Release Mux from this GPU
  //  2- Get Mux state
  //
  // Output:
  //    0, Not Acquired.
  //       if Arg0 = 0 or 1, Non-Zero return indicates success acquiring MUX 
  //          (and MUX has switched to this output)
  //       if Arg0 = 2, Non-Zero return indicates MUX is currently set to this output
  //-------------------------------------------------------------------------
  //<AMI_PHDR_END> 
      Method (MXMX, 1, Serialized) 
      {
          P8DB(0x77, Arg0, 2000)
  
          If (LEqual (Arg0, 0)) 
          {
              P8XH (One, 0x77)
              P8XH (Zero, Zero)
              Return (One)
          }
              
          If (LEqual (Arg0, 1)) 
          {
              P8XH (One, 0x77)
              P8XH (Zero, One)
              Return (One)
          }
  
          If (LEqual (Arg0, 2))
          {
              P8XH (One, 0x77)
              P8XH (Zero, 0x02)
          }
  
          Return(0x0) // mutex not acquired
      }
  
  
  //<AMI_PHDR_START>
  //------------------------------------------------------------------------
  //
  // Procedure:    MXDS
  //
  // Description:  Display output MUX control
  //
  // Input:
  // Arg0:
  // 0 - Get Mux state
  // 1 - Set Display to active on this GPU
  // 2 - Set Backlight control to active on this GPU
  // 3 - Set Display & Backlight to active on this GPU 
  //
  // Output:
  //  If Arg0 = 0, Error = Display is not MUXed
  //  Else return value of the state of the MUX
  //-------------------------------------------------------------------------
  //<AMI_PHDR_END>    
      Method(MXDS, 1, Serialized)
      {
          If (LEqual (Arg0, Zero)) {}
          If (LEqual (Arg0, One)) {}
          Return (Zero)
      }
  
  #endif // OPTIMUS_DSM_GUID
  
  //<AMI_SHDR_START>
  //------------------------------------------------------------------------
  //
  // Procedure:    NVIG
  //
  // Description:  Nvidia NVIG (iGPU) OperationRegion
  //
  //-------------------------------------------------------------------------
  //<AMI_SHDR_END>    
      OperationRegion(NVIG,SystemMemory,NVGA,0x45)
      Field(NVIG, DWordAcc, NoLock, Preserve)
      {
          // OpRegion Header
  
          NISG,   0x80,          // (000h) Signature-"NVSG-IGD-DSM-VAR".
          NISZ,   0x20,          // (010h) OpRegion Size in KB.
          NIVR,   0x20,          // (014h) OpRegion Version.
  
          // OpRegion Data
          GPSS,   0x20,           // Policy Selection Switch Status (Policy selection)
          GACD,   0x10,           // Active Displays
          GATD,   0x10,           // Attached Displays
          LDES,   0x08,           // Lid Event State
          DKST,   0x08,           // Dock State
          DACE,   0x08,           // Display ACPI event
          DHPE,   0x08,           // Display Hot-Plug Event
          DHPS,   0x08,           // Display Hot-Plug Status
          SGNC,   0x08,           // Notify Code (Cause of Notify(..,0xD0))
          GPPO,   0x08,           // Policy Override (Temporary ASL variables)
          USPM,   0x08,           // Update Scaling Preference Mask (Temporary ASL variable)
          GPSP,   0x08,           // Panel Scaling Preference
          TLSN,   0x08,           // Toggle List Sequence Number
          DOSF,   0x08,           // Flag for _DOS
          ELCL,   0x10,           // Endpoint Link Contol Register Value
      }
      
      // Toggle List Package
      Name(TLPK,Package()
      {
          //fix this toggle list. DIDx values have been changed in MxmAcpiTables.c 
          0xFFFFFFFF, 0x2C,                           // CRT
          0xFFFFFFFF, 0x2C,                           // LFP
          0xFFFFFFFF, 0x2C,                           // DP_B
          0xFFFFFFFF, 0x2C,                           // HDMI_B
          0xFFFFFFFF, 0x2C,                           // HDMI_C
          0xFFFFFFFF, 0x2C,                           // DP_D
          0xFFFFFFFF, 0x2C,                           // HDMI_D
          0xFFFFFFFF, 0xFFFFFFFF, 0x2C,               // LFP+CRT
          0xFFFFFFFF, 0xFFFFFFFF, 0x2C,               // LFP+DP_B
          0xFFFFFFFF, 0xFFFFFFFF, 0x2C,               // LFP+HDMI_B
          0xFFFFFFFF, 0xFFFFFFFF, 0x2C,               // LFP+HDMI_C
          0xFFFFFFFF, 0xFFFFFFFF, 0x2C,               // LFP+DP_D
          0xFFFFFFFF, 0xFFFFFFFF, 0x2C,               // LFP+HDMI_D
  
      })
    
  //<AMI_PHDR_START>
  //------------------------------------------------------------------------
  //
  // Procedure:    INDL
  //
  // Description:  Initialize Global Next active device list.
  //
  // Input: None
  //
  // Output: None
  //-------------------------------------------------------------------------
  //<AMI_PHDR_END>    
      Method(INDL, 0, Serialized)
      {
              Store(0, NXD1)
              Store(0, NXD2)
              Store(0, NXD3)
              Store(0, NXD4)
              Store(0, NXD5)
              Store(0, NXD6)
              Store(0, NXD7)
              Store(0, NXD8)
      }
  
  //<AMI_PHDR_START>
  //------------------------------------------------------------------------
  //
  // Procedure:    SND1
  //
  // Description:  Set Next active device for a single device
  //
  // Input: 
  //  Arg0 : Device ID of the device that's to be set as next active device.
  //
  // Output: None
  //-------------------------------------------------------------------------
  //<AMI_PHDR_END>    
      Method(SND1, 1, Serialized)
      {
          If(LEqual(Arg0, DID1))
          {
                  Store(1, NXD1)
          }
          If(LEqual(Arg0, DID2))
          {
                  Store(1, NXD2)
          }
          If(LEqual(Arg0, DID3))
          {
                  Store(1, NXD3)
          }
          If(LEqual(Arg0, DID4))
          {
                  Store(1, NXD4)
          }
          If(LEqual(Arg0, DID5))
          {
                  Store(1, NXD5)
          }
          If(LEqual(Arg0, DID6))
          {
                  Store(1, NXD6)
          }
          If(LEqual(Arg0, DID7))
          {
                  Store(1, NXD7)
          }
          If(LEqual(Arg0, DID8))
          {
                  Store(1, NXD8)
          }
                  
      }
  
  //<AMI_PHDR_START>
  //------------------------------------------------------------------------
  //
  // Procedure:    SNXD
  //
  // Description:  Set Next active device
  //
  // Input: 
  //      Arg0 TLSN
  //
  // Output: None
  //-------------------------------------------------------------------------
  //<AMI_PHDR_END>    
      Method(SNXD, 1, Serialized)
      {
          INDL()
          
          //
          // Locate the toggle table entry corresponding to TLSN value
          // Toggle list entries are separated by 0x2C.
          //
          
          Store(1, Local0)  // Local0 to track entries. Point to the first entry (TLSN starts from 1)
          Store(0, Local1)  // Local1 to track elements inside the TLPK package (ACPI IDs and '0x2C')
  
          while(LLess(Local0, Arg0))  // TLSN start from 1!!
          {
              if(LEqual(DeRefOf(Index(TLPK,Local1)), 0x2C))
              {
                  Increment(Local0)
              }
              Increment(Local1) 
              
          }
  
          SND1(DeRefOf(Index(TLPK, Local1)))      // 1 st ACPI ID in the entry corresponding to TLSN
          Increment(Local1)
          if(LNotEqual(DeRefOf(Index(TLPK,Local1)), 0x2C))  // Check for separator
          {
              SND1(DeRefOf(Index(TLPK, Local1)))  // 2 nd ACPI ID in the entry corresponding to TLSN
          }
          
      }
  
  //<AMI_PHDR_START>
  //------------------------------------------------------------------------
  //
  // Procedure:    CTOI
  //
  // Description:  Convert _DOD indices-> MDTL index
  //
  // Input: 
  //          Arg 0 is the currently active display list
  //
  // Output: None
  //-------------------------------------------------------------------------
  //<AMI_PHDR_END>    
      Method(CTOI,1, Serialized)
      {
          Switch(ToInteger(Arg0))        //Arg 0 is the currently active display list
          {
              //_DOD indices-> MDTL index
              case(0x1)       {Return(1)}     //CRT
              case(0x2)       {Return(2)}     //LFP
              case(0x4)       {Return(3)}     //DP_B
              case(0x8)       {Return(4)}     //HDMI_B
              case(0x10)      {Return(5)}     //HDMI_C           
              case(0x20)      {Return(6)}     //DP_D
              case(0x40)      {Return(7)}     //HDMI_D
              case(0x3)       {Return(8)}     //LFP+CRT
              case(0x6)       {Return(9)}     //LFP+DP_B
              case(0xA)       {Return(10)}    //LFP+HDMI_B
              case(0x12)      {Return(11)}    //LFP+HDMI_C
              case(0x22)      {Return(12)}    //LFP+DP_D
              case(0x42)      {Return(13)}    //LFP+HDMI_D
              Default         {Return(1)}
          }
      }
  
  // Check for Nvidia _DSM  UUIDs
  //
  //<AMI_PHDR_START>
  //------------------------------------------------------------------------
  //
  // Procedure:    HDSM
  //
  // Description:  Device Specific Methods for Hybrid GPU (may be invoked from dGP and iGD)
  //               Implements Mxm and SG specific callback functions
  //
  // Input:
  // Arg0:   UUID      Unique function identifier. 
  //                   nVidia
  //                         SG dGPU  GUID :9D95A0A0-0060-4D48-B34D-7E5FEA129FD4
  //                          NBCI    GUID :D4A50B75-65C7-46F7-BfB7-41514CEA0244
  //                          Ventura GUID :95DB88FD-940A-4253-A446-70CE0504AEDF
  //                      Optimus DSM_GUID :A486D8F8-0BDA-471B-A72B-6042A6B5BEE0
  //
  // Arg1:   Integer   Revision Level
  // Arg2:   Integer   Function Index (0 = Return Supported Functions)
  // Arg3:   Package   Parameters
  //
  // Output:
  //  Sub-function 0 and unsupported function calls always returns a buffer. 
  //  Other subfunctions may return a buffer or a package as defined in the function.
  //  When a single DWord is returned the following values have special meaning,
  //  controlled by reserved Bit31 as follows:
  //      MXM_ERROR_SUCCESS 0x00000000 Success
  //      MXM_ERROR_UNSPECIFIED 0x80000001 Generic unspecified error code
  //      MXM_ERROR_UNSUPPORTED 0x80000002 FunctionCode or SubFunctionCode not
  //          supported by this system
  //-------------------------------------------------------------------------
  //<AMI_PHDR_END>    
      Method(HDSM, 4, SERIALIZED)
      {      
  
  #if ASL_NV_VENTURA_SUPPORT == 1
          //SPB_DSM_GUID     {95DB88FD-940A-4253-A446-70CE0504AEDF}
  //x     if(CMPB(Arg0, Buffer(){0xFD,0x88,0xDB,0x95,0x0A,0x94,0x53,0x42,0xA4,0x46,0x70,0xCE,0x05,0x04,0xAE,0xDF}))
          If(LEqual(Arg0, ToUUID("95DB88FD-940A-4253-A446-70CE0504AEDF")))
          {
              return ( ASL_DGPU_SCOPE.SPB(Arg0, Arg1, Arg2, Arg3))
          }
  #endif
  
  #if ASL_NV_GPS_SUPPORT == 1
          If(LEqual(Arg0, ToUUID("A3132D01-8CDA-49BA-A52E-BC9D46DF6B81")))
          {
              return ( ASL_DGPU_SCOPE.GPS(Arg0, Arg1, Arg2, Arg3))
          }
  #endif
  
  #if ASL_NV_GC6v2_SUPPORT == 1 
          If(LEqual(Arg0, ToUUID("CBECA351-067B-4924-9CBD-B46B00B86F34")))
          {
              return ( ASL_DGPU_SCOPE.NGC6(Arg0, Arg1, Arg2, Arg3))                 
          }
  #endif
  
  #if HYBRID_DSM_GUID || NBCI_DSM_GUID || OPTIMUS_DSM_GUID
  
          Name(SGCI, 0)   // SG Common Interface
          Name(NBCI, 0)   // Notebok Common Interface
          Name(OPCI, 0)   // Optimus Common Interface
          Name(BUFF, 0)   // Buff Parameter
  
  // Hybrid Graphics Methods supported only if MUXed mode is selected
  #ifdef HYBRID_DSM_GUID
          If(LEqual(Arg0, ToUUID("9D95A0A0-0060-4D48-B34D-7E5FEA129FD4")))
          {
              Store(1, SGCI)
          }
  #endif
  // NBCI Methods can be querried in botd MUXed and MUXless modes
  #ifdef NBCI_DSM_GUID
          if(LEqual(Arg0, ToUUID("D4A50B75-65C7-46F7-BfB7-41514CEA0244")))
          {
              Store(1, NBCI)
          }
  #endif
  // Optimus Methods can be querried in botd MUXed and MUXless modes
  #ifdef OPTIMUS_DSM_GUID
          If(LEqual(Arg0, ToUUID("A486D8F8-0BDA-471B-A72B-6042A6B5BEE0")))
          {
              Store(1, OPCI)
          }
  #endif
  
          If(LOr(OPCI, LOr( SGCI, NBCI)) )
          { 
  
          P8DB(0xEE, Arg2, 1000)
  
              if(OPCI) {
                  if(LNotEqual(Arg1, 0x100)) {
                      Return(0x80000002)
                  }
              }
              else { // NBCI & SGCI
                  If(LNotEqual(Arg1,0x0102))
                  {
                      Return(0x80000002)
                  }
              }
              //
              // Function 0: NVSG_FUNC_SUPPORT - Return Supported Functions
              //
              // Returns:
              // SGCI: Functions 0-6,18 are supported
              // NBCI: Functions 0,4-6,18 are supported
              // OPCI: Functions 0,5,6,12,13,16,17,26,27
              //
              If(LEqual(Arg2,0))
              {
                  if(SGCI){
                      Return(Buffer(){0x7F, 0x00, 0x04, 0x00})
                  } else { 
                      if(NBCI){
                          Return(Buffer()ASL_NBCI_SUPPORT_FUNCTION)
                      }
                      else {
                          if(OPCI){
                          //Sub-Functions 0,16,17,26 are supported
      //                    Return(ToBuffer(0x04030001))
                          //Sub-Functions 0,5, 6, 12, 13, 16, 17, 26,27 are supported
      //                     Return(ToBuffer(0x0c031861))
      // Follow nVidia's suggetion, Optimus displayless platform has no used for other sub-functions.
                            #if NV_OPTIMUS_DISPLAYLESS == 1
                              Return(Buffer(){0x01, 0x00, 0x03, 0x04})
                            #else
                              Return(Buffer(){0x61, 0x18, 0x03, 0x0C})
                            #endif
                          //Sub-Functions 0,16 26,27 are supported
  //                            Return(ToBuffer(0x0c010001))
  
                          }
                      }
                  }
              }
      
              //
              // Function 1: NVSG_FUNC_CAP
              //
              // Returns the capabilities of the Switchable Graphics
              // implementation on the platform
              //
              If(LEqual(Arg2,1))
              {
                  Name (TEMP, Buffer () {0x00, 0x00, 0x00, 0x00})
                  CreateDwordField(TEMP,0,STS0)
                  if(SGCI){          
                      // Return status (bit0-1 Hybrid enabled) and indicate Hybrid power On/Off
              
                      // 0 HG Enable Status           = 1
                      // 1 GPU Output MUX Capabilities= 1
                      // 2 GPU Policy Selector Capabilities = 1
                      // 3-4 GPU Control Status       = 3
                      // 5 GPU Reset Control          = 1
                      // 6 MUX'ed Hot-Plug Capabilities = 0
                      // 7 MUX'ed DDC/AUX Capabilities  = 1
                      // 8-10 Notify Codes
                      //    0= Not a Notify(0xD0)
                      //    1= POLICYSELECT change
                      //    2= PLATPOLICY change
                      //    3= DISPLAYSTATUS change
                      // 11-12 EC Notify code
                      // 14-15 Eject Capabilities     = 0
                      // 16    Mux'd backlight cap    = 0
                      // 17-23 Hybrid EC version      = 0
                      // 24-26 HG capability          = 3 (Power saver & Boost performance)
                      // 27-28 HG switch              = 1 (hot-key or stateless button) 
                      // 29 Fasl LCD swithing         = 0
                      // 31 = 0
         
                  // Switchable caps
                      Or(STS0,0x0B0000BF,STS0)
          
                  // Switchable Notify Code (Cause of Notify(..,0xD0))
                      Or(STS0,ShiftLeft(SGNC,8,SGNC),STS0)
                  } else {
              // NBCI
                      // 0..3 Reserved=00
                      // 4 Aux Power States
                      // 6:5 LID State Event
                      //   0= Use the event List to determine support
                      //   1= Force use of Generic Hot-Plug Notify(0x81)
                      //   2= Force use of Specific Lid Event, e.g. Notify (0xDB)
                      //   3= Reserved for future use
                      // 7:8 LID State Enumeration
                      //   0= Use _DCS under _LCD device(default)
                      //   1= Provides status DISPLAYSTATUS Bit[4], for single pannel systems only(recommended)
                      //   2,3= Reserved
                      // 9 Dock State Enumerartion
                      //   0= Doesn't have a Dock(or _DCS under device reflects attachments-via-dock (default)
                      //   1= Provides dock status info via DISPLAYSTATUS Bit[5] (recommended)
                      // 10:30 Reserved
                      // 31 = 0
  
                      // use all defaults for now        
                      Or(STS0,0x00000,STS0)
                  }
                  return(TEMP)
              }
      
              //
              // Function 2: NVSG_FUNC_SELECTOR
              // 
              // Returns device preference between iGPU and dGPU
              //
              If(LEqual(Arg2,2))
              {
                  Name (TMP1, Buffer () {0x00, 0x00, 0x00, 0x00})
                  CreateDwordField(TMP1,0,STS1)
      
                  //Ignore bits[6:5] since we are not supporting Switchable enable/disable policy selection
                  //Only Switchable policy selection is supported via CAS+F6 hotkey
      
                  //bugbug:Proxy is sending Arg3 as Buffer and not package! 
                  //ToInteger(DerefOf(Index(Arg3,0)), Local0)
                  ToInteger(Arg3, Local0)
                  And(Local0, 0x1F, Local0)
                                
                  If(And(Local0,0x10))    //If Switchable policy update bit is set
                  {
                      And(Local0,0xF,Local0)
                      Store(Local0,GPSS)
                      Notify(ASL_IGPU_SCOPE,0xD9)     //Broadcast "policy completed" notification
                      Notify(ASL_PCI_SCOPE.WMI1, 0xD9)    // Mirror Notify on WMI1
      
                  }
                  Else
                  {
                      And(Local0,0xF,Local0)
                      If(LEqual(GPPO,1))
                      {
                          // Retrieve the setting from NVS
                          Store(GPSS,Local0)
                          Or(Local0,0x10,Local0)
                          Store(0,GPPO)
                      }
                  }
      
                  Or(STS1,Local0,STS1)
      
                  Return(TMP1)
              }
      
              //
              // Function 3: NVSG_FUNC_POWERCONTROL
              //
              // Allows control of dGPU power methods from the iGPU
              //
              If(LEqual(Arg2,3))
              {
                  Name (TMP2, Buffer () {0x00, 0x00, 0x00, 0x00})
                  CreateDwordField(TMP2,0,STS2)
      
                  // GPU Power Control
                  //bugbug:Proxy is sending Arg3 as Buffer and not package! 
                  //ToInteger(DerefOf(Index(Arg3,0)), Local0)
                  ToInteger(Arg3, Local0)
                  And(Local0, 0x3, Local0)
      
                  If(LEqual(Local0,0))
                  {
                      ASL_DGPU_SCOPE.SGST()
                  }
      
                  If(LEqual(Local0,1))
                  {
                      ASL_PCI_SCOPE.PGON(ASL_SG_H_PORT_FUNC)
                  }
      
                  If(LEqual(Local0,2))
                  {
                      ASL_PCI_SCOPE.PGOF(ASL_SG_H_PORT_FUNC)
                  }
      
                  //dGPU_PWROK is not working. Using dGPU_PWR_EN# instead as w/a
                  //Or(STS2,ASL_DGPU_SCOPE.MPOK,STS2)
                  If(LEqual(ASL_DGPU_SCOPE.SGST(), 0xF))
                  {
                      Or(STS2,0x1,STS2)
                  }
                  //else do nothing since STS2 is already 0
                  Return(TMP2)
              }
      
              //
              // Function 4: NVSG_FUNC_PLATPOLICY
              // 
              // Sets or Returns the current System Policy settings
              //
              If(LEqual(Arg2,4))
              {
  
  // common for SGCI and NBCI
                  Name (TMP3, Buffer () {0x00, 0x00, 0x00, 0x00})
                  CreateDwordField(TMP3,0,STS3)
                  
                  // Panel Scaling Preference
      
                  //bugbug:Proxy is sending Arg3 as Buffer and not package! 
                  //ToInteger(DerefOf(Index(Arg3,0)), Local0)
                  ToInteger(Arg3, Local0)
                  Store(Local0, Local1)
                  ShiftRight(Local0, 16, Local0)
                  And(Local0, 0x1, USPM)
      
                  ShiftRight(Local1, 13, Local1)
                  And(Local1, 0x3, Local1)
      
      
                  If(LNotEqual(Local1,GPSP))
                  {
                      If(LEqual(USPM,1))
                      {
                          Store(Local1,GPSP)
                      }
                      Else
                      {
                          // Retrieve the setting from NVS
                          Store(GPSP,Local1)
                          Or(STS3,0x8000,STS3)    // Set Panel Scaling override
                      }
                  }
                  Or(STS3,ShiftLeft(Local1,13),STS3)
      
      
                  Return(TMP3)
              }
      
              //
              // Function 5: NVSG_FUNC_DISPLAYSTATUS
              // 
              // Sets or Returns the current display detection,
              // hot-key toggle sequence
              //
              If(LEqual(Arg2,5))
              {
  // common for SGCI and NBCI
                  Name (TMP4, Buffer () {0x00, 0x00, 0x00, 0x00})
                  CreateDwordField(TMP4,0,STS4)
      
                  //bugbug:Proxy is sending Arg3 as Buffer and not package! 
                  //ToInteger(Derefof(Index(Arg3,0)), Local0)    //Store input field in local0
                  ToInteger(Arg3, Local0)                    
      
                  // Next Combination Sequence
      
                  If(And(Local0,0x80000000))      //If Bit31 is set
                  {
                      Store(And(ShiftRight(Local0,25),0x1F),TLSN)
                  
                      If(And(Local0,0x40000000))   //If Bit30 is set
                      {                           
                          Store(1,DOSF)
                      }
                  }
      
                  // Display Mask for Attached and Active Displays
      
                  If(And(Local0,0x01000000))       //If Bit24 is set
                  {
                      Store(And(ShiftRight(Local0,12),0xFFF),GACD)
                      Store(And(Local0,0xFFF),GATD)
                      
                      //Get current toggle list index based on currently active display list
                      Store(CTOI(GACD),TLSN)
                      Increment(TLSN)
      
                      If(LGreater(TLSN, 13))        //For Huron River ,13 is the number of entries in the toggle list 
                      {
                          Store(1, TLSN)
                      }
      
                      SNXD(TLSN)                  //This is optional for NV SG
                  }
      
                  // Display Hot-Plug Event/Status
                  Or(STS4,ShiftLeft(DHPE,21),STS4)
                  Or(STS4,ShiftLeft(DHPS,20),STS4)
      
                  // Toggle Sequence number
                  Or(STS4,ShiftLeft(TLSN,8),STS4)
      
                  // Dock State                
                  Or(STS4,ShiftLeft(DKST,5),STS4)
      
                  // Lid Event State
                  Or(STS4,ShiftLeft(LDES,4),STS4)
      
                  // Display ACPI Event(SGCI only)
                  Or(STS4,DACE,STS4)
      
                  Store(0,LDES)
                  Store(0,DHPS)
                  Store(0,DHPE)
                  Store(0,DACE)
      
                  Return(TMP4)
              }
      
              //
              // Function 6: NVSG_FUNC_MDTL - Returns Hot-Key display switch toggle sequence
              //
              // Returns:
              //   Returns Hot-Key display switch toggle sequence
              //
              If(LEqual(Arg2,6))
              {
  // common for SGCI and NBCI
                  Return(TLPK)
              }
              //
              // Function 16:  
              //
              If(LEqual(Arg2,16))
              {
                  CreateWordField(Arg3, 2, USRG)          // Object type signature passed in by driver.  
                         
                  Name(GSV1, Buffer(0x01)
                  {
                      0xff
                  })
                 Name(GSV2, Buffer(0x01)
                 {
                      0xff
                 })
                                  
                  Name(OPVK, Buffer()
                  // Customer need to ask NVIDIA PM to get the key
                  // Customer need to put the key in between labels "// key start -" and
                  //  "// key end -". Please consult NVIDIA PM if any issues
                  // Key start -
                  ASL_NV_NBCI_PEG_DR_KEY
                  // Key end -
                  )
                  If(LEqual(USRG, 0x564B)) {              
                      // OEM_customize: VK Key is an object per panel/GPU/HostBridge. OEM SBIOS need to check corresponding info then pick correct VK object to return.                
                     Return(GSV1)
                  }                
                  If(LEqual(USRG, 0x4452)) {              
                      // OEM_customize: DR Key is an data Object which might vary on different eDP panel. OEM SBIOS need to check corresponding info then pick correct VK object to return.                
                     Return(OPVK)
                  }
                  Return(Zero)
              }
              //
              // Function 17 NVOP_FUNC_GETALLOBJECTS
              //
              If(LEqual(Arg2,17))
  
              {
                  Return(Zero)
              }
              //
              // Function 18: NVSG_FUNC_GETEVENTLIST
              //
              // Returns:
              //   Returns list of notifiers and their meanings
              //
              If(LEqual(Arg2,18))
              {
  // common for SGCI and NBCI
                  return(Package(){
                      0xD0, ToUUID("921A2F40-0DC4-402d-AC18-B48444EF9ED2"), // Policy request
                      0xD9, ToUUID("C12AD361-9FA9-4C74-901F-95CB0945CF3E"), // Policy set
                      0xDB, ToUUID("42848006-8886-490E-8C72-2BDCA93A8A09"), // Display scaling
  
                      0xEF, ToUUID("B3E485D2-3CC1-4B54-8F31-77BA2FDC9EBE"), // Policy change
                      0xF0, ToUUID("360d6fb6-1d4e-4fa6-b848-1be33dd8ec7b"), // Display status
          
              // unfinished list of events. we do not need this Func18 unless event notifiers differ from standard ones defined in BWG. 
                      })
              }
              If(LEqual(Arg2, 0x14))              // NBCI_FUNC_GETBACKLIGHT
              {
                  Return (Package (0x20)                
                  // OEM_customize: Package returned in this interface is panel related. OEM SBIOS need to follow definition in NBSI Spec to reflect real panel feature in this pacakge. 
                  //  Programming by OEM board design
                  ASL_NV_NBCI_PEG_GETBACKLIGHT
                  )
              }            
              //
              // Function 26: NVOP_FUNC_OPTIMUSCAPS
              //
              If(LEqual(Arg2,26))
              {
                  // On Input
                  //Bit25-24 Power Control Enable
                  // 2-Platform should not power down GPU in the _PS3 method(default)
                  // 3-Platform should power down GPU in the _PS3 method(default)
                  // Bit0 No flag upd present in this call (SBIOS returns curent status)
                  //
                  CreateField(Arg3,24,2,OMPR)
                  CreateField(Arg3,0,1,FLCH)
  		//#define NVOP_FUNC_OPTIMUSCAPS_CFG_SPACE_OWNER_TARGET                                1:1
  		//#define NVOP_FUNC_OPTIMUSCAPS_CFG_SPACE_OWNER_TARGET_SBIOS                   0x00000000
  		//#define NVOP_FUNC_OPTIMUSCAPS_CFG_SPACE_OWNER_TARGET_DRIVER                  0x00000001
  		//#define NVOP_FUNC_OPTIMUSCAPS_CFG_SPACE_OWNER_WR_EN                                 2:2
  		//#define NVOP_FUNC_OPTIMUSCAPS_CFG_SPACE_OWNER_WR_EN_FALSE                    0x00000000
  		//#define NVOP_FUNC_OPTIMUSCAPS_CFG_SPACE_OWNER_WR_EN_TRUE                     0x00000001
  		CreateField(Arg3,One,One,DVSR)
  		CreateField(Arg3,0x02,One,DVSC)
                  If(ToInteger(FLCH))
                  {
                      Store(OMPR, ASL_DGPU_SCOPE.OPCE)                   // Optimus Power Control Enable - From DD
                  }
                  // On return
                  // Bit 24:26 Capabilities
                  //  0: No special platf cap
                  //  1: Platform has dynamic GPU power control
                  // Bit6 GPU Display Hot Plug NEW Optimus BWG v02
                  // Bit4:3 Current GPU Control status
                  //  0: GPU is powered off
                  //  1: GPU is powered on and enabled
                  //  2: reserved
                  //  3: GPU Power has stabilized
                  // Bit0  
                  //  0:Optimus Disabled
                  //  1:Optimus Enabled
                  Store(Buffer(4) {0, 0, 0, 0}, Local0)
                  CreateField(Local0,0,1,OPEN)
                  CreateField(Local0,3,2,CGCS)
                  CreateField(Local0,6,1,SHPC)
  		//#define NVOP_FUNC_OPTIMUSCAPS_CFG_SPACE_OWNER_ACTUAL                                8:8
  		//#define NVOP_FUNC_OPTIMUSCAPS_CFG_SPACE_OWNER_ACTUAL_SBIOS                   0x00000000
  		//#define NVOP_FUNC_OPTIMUSCAPS_CFG_SPACE_OWNER_ACTUAL_DRIVER                  0x00000001
     		        CreateField(Local0,0x08,One,SNSR)
                  CreateField(Local0,24,3,DGPC)           // Optimus Power Capabilities
                  CreateField(Local0,27,2,OHAC)           // Optimus HD Audio Codec Capabilities
  
                  Store(One, OPEN)                        // Optimus Enabled
  
                  Store(One, SHPC)                        // GPU Display Hotplug Supported
                  Store(One, DGPC)                        // Optimus Power Capabilities
                                                                   // 0 : No special platform capabilities
                                                                   // 1 : Dynamic GPU Power Control
                  Store(0x2, OHAC)                        // Optimus HD Audio Codec Capabilities
                                                                   // 0: No audio codec-related capabilities
                                                                   // 1: Platform does not use HD audio (SBIOS will always disable audio codecs)
                                                                   // 2: Optimus dynamic codec control
                                                                   // 3: Dynamic power state reporting
                                                                   
  		//if (NVOP_FUNC_OPTIMUSCAPS_CFG_SPACE_OWNER_WR_EN is set)
  		//{
  		//    GPRF = NVOP_FUNC_OPTIMUSCAPS_CFG_SPACE_OWNER_TARGET
  		//}
  		//NVOP_FUNC_OPTIMUSCAPS_CFG_SPACE_OWNER_ACTUAL = GPRF
  		If(ToInteger(DVSC))
  		{
  			If(ToInteger(DVSR))
  			{
  				Store(One, ASL_DGPU_SCOPE.GPRF)
  			}
  			Else
  			{
  				Store(Zero, ASL_DGPU_SCOPE.GPRF)
  			}
                  } 
  		Store(ASL_DGPU_SCOPE.GPRF, SNSR)
                  If(LNotEqual(ASL_DGPU_SCOPE.SGST(), 0))
                  {
                      Store(0x3, CGCS)                    // Current GPU Control status
                  }
    		        Return(Local0)
  
              }//case (26)
              //
              // Function 27: NVOP_FUNC_OPTIMUSFLAGS
              //
              If(LEqual(Arg2,27))
              {
                  //bugbug:Proxy is sending Arg3 as Buffer and not package! 
                  //ToInteger(Derefof(Index(Arg3,0)), Local0)    //Store input field in local0
                  ToInteger(Arg3, Local0)    
  //                Store(Arg3, Local0)
  //                CreateField(Local0,0,1,OPFL)
  //                CreateField(Local0,1,1,OPVL)
                  If(And(Local0,0x00000002))
                  {
                      Store(Zero, BUFF)
                      If(And(Local0,0x00000001))
                      {
                          Store(One, BUFF)
                      }
                  }
                  And(HGFL, Not(0x2), HGFL)
                  Or(HGFL, ShiftLeft(BUFF,1), HGFL)
  //                Store(ASL_SWSMI_NVOEM_CMOS_W, SSMP)  // Set Audio Codec flag to CMOS
                  Return(Local0)
              }
              // FunctionCode or SubFunctionCode not supported
              Return(0x80000002)  // OTHER ARGUMENTS NOT SUPPORTED
          } 
  #endif // common scope for Hybrid/Nbci/Optimus
  
          // Check for common with dGPU _DSM  UUIDs
  //      return (ASL_DGPU_SCOPE.HDSM(Arg0, Arg1, Arg2, Arg3))
        Return (0x80000001)
      }
  } // end ASL_IGPU_SCOPE scope

  //***********************************************************************
  //*                                                                     *
  //*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
  //*                                                                     *
  //*      All rights reserved. Subject to AMI licensing agreement.       *
  //*                                                                     *
  //***********************************************************************
  External(ASL_PCI_SCOPE.P0LD)
  External(ASL_PEG_SCOPE.LREN)
  External(ASL_PEG_SCOPE.PEGP.LTRE)
  External(ASL_PCI_SCOPE.P0RM)
  External(ASL_PCI_SCOPE.P0AP)
  External(ASL_PEG_SCOPE.CEDR)
  External(ASL_PCI_SCOPE.P0LS)
  External(\_SB.GGIV, MethodObj)
  External(ASL_PEG_SCOPE.TGPC, IntObj)
  External(ASL_PEG_SCOPE.DGCX, IntObj)
  External(ASL_PEG_SCOPE.TDGC, IntObj)
  
  #define JT_REVISION_ID        0x00000103               // Revision number
  #define JT_FUNC_SUPPORT       0x00000000               // Function is supported?
  #define JT_FUNC_CAPS          0x00000001               // Capabilities
  #define JT_FUNC_POWERCONTROL  0x00000003               // dGPU Power Control
  #define JT_FUNC_PLATPOLICY    0x00000004               // Platform Policy
  #define JT_FUNC_DISPLAYSTATUS 0x00000005               // Query the Display Hot-Key
  #define JT_FUNC_MDTK          0x00000006               // Display Hot-Key Toggle List
  
  Scope (ASL_DGPU_SCOPE)
  {
  #if ASL_GC6_ELINK_METHOD_SUPPORT == 1
    //***********************************************************************
    //*                                                                     *
    //*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
    //*                                                                     *
    //*      All rights reserved. Subject to AMI licensing agreement.       *
    //*                                                                     *
    //***********************************************************************
    /** @file NvGC6ElinkSample.asl
        Sample code for OEM to modify for their requirement when enter/exit 
        GC6I/GC6O, and replace the path in the TOKEN "GC6_ELINK_METHOD_PATH"
    
    */
    
    //               
    // Input:
    // Arg0: 0: Enter GC6I
    //       1: Exit GC6I
    //       2: Enter GC6O
    //       3: Exit GC6O
    // Output:
    //  None 
    //
    Method(G6EL,1)
    {
      If (LEqual(Arg0,0)){
      // Enter GC6I
      // Porting by OEM.  
      }
      ElseIf (LEqual(Arg0,1)){
      // Exit GC6I
      // Porting by OEM.
      } 
      ElseIf (LEqual(Arg0,2)){
      // Enter GC6O
      // Porting by OEM.
      }  
      ElseIf (LEqual(Arg0,3)){
      // Exit GC6O
      // Porting by OEM.
      }                       
    }

  #endif 
    Method(GC6I, 0, Serialized)
    {
      Store("<<< GC6I >>>", Debug)
  #if ASL_GC6_ELINK_METHOD_SUPPORT == 1
      G6EL(0)
  #endif    
      Store (ASL_PEG_SCOPE.LREN, ASL_PEG_SCOPE.PEGP.LTRE)
      // Disable PCIE_Link    
      Store (One, ASL_PCI_SCOPE.P0LD)
      // Access P0RM/P0AP after Link Disable successfully
      Store (One, ASL_PCI_SCOPE.P0RM)
      Store (0x03, ASL_PCI_SCOPE.P0AP)
      // Sensing GC6_FB_EN = 1    
      While(LNotEqual(\_SB.GGIV (ASL_GPIO_GC6_FB_EN), One))
      {
        Sleep(One)
      }
  #if ASL_GC6_ELINK_METHOD_SUPPORT == 1
      G6EL(1)
  #endif			
    }
     Method(GC6O, 0, Serialized)
     {
      Store("<<< GC6O >>>", Debug)
  #if ASL_GC6_ELINK_METHOD_SUPPORT == 1
      G6EL(2)
  #endif     
      // Access P0RM/P0AP before Link enable
      Store (Zero, ASL_PCI_SCOPE.P0RM)
      Store (Zero, ASL_PCI_SCOPE.P0AP)
      // Enable PCIE_Link            
      Store(Zero, ASL_PCI_SCOPE.P0LD)         //  PCIE link enabling
      If(LEqual(\_SB.GGIV(ASL_GPIO_GC6_FB_EN), One))
      {
        // Asserts GPU_EVENT#
        ASL_PCI_SCOPE.HGPO(SGGP, ASL_EXPANDER_GPU_EVENT, ASL_GPIO_GPU_EVENT, ASL_ACTIVE_GPU_EVENT, One)
        // Sensing GC6_FB_EN = 0
        While(LNotEqual(\_SB.GGIV (ASL_GPIO_GC6_FB_EN), Zero))
        {
          Sleep(One)      // Wait for FB_EN to de-assert
        }
        // De-asserts GPU_EVENT#      
        ASL_PCI_SCOPE.HGPO(SGGP, ASL_EXPANDER_GPU_EVENT, ASL_GPIO_GPU_EVENT, ASL_ACTIVE_GPU_EVENT, Zero)
      }
  
      While (LLess (ASL_PCI_SCOPE.P0LS, 0x07))
      {
        Sleep(One)
      }
      Store (ASL_PEG_SCOPE.PEGP.LTRE, ASL_PEG_SCOPE.LREN)
      Store (One, ASL_PEG_SCOPE.CEDR)
  #if ASL_GC6_ELINK_METHOD_SUPPORT == 1
      G6EL(3)
  #endif
     }
  
     Method(GETS, 0, Serialized)
     {
            If(LEqual(\_SB.GGIV(ASL_GPIO_GC6_FB_EN), Zero))
            {
                  Store("<<< GETS() return 0x1 >>>", Debug)
                  Return(One)
            }Else
            {
                  Store("<<< GETS() return 0x3 >>>", Debug)
                  Return(0x03)
            }
     }
  
  
  //<AMI_PHDR_START>
  //------------------------------------------------------------------------
  //
  // Procedure:    NGC6
  //
  // Description:  Called from _DSM -Device Specific Method for dGPU device.
  //               Implement Ventura specific callback functions
  //
  // Input:
  // Arg0:   UUID      Unique function identifier. 
  //               Ventura DSM_GUID CBECA351-067B4924-9CBDB46B00B86F34
  // Arg1:   Integer   Revision Level
  // Arg2:   Integer   Function Index (0 = Return Supported Functions)
  // Arg3:   Package   Parameters
  //
  // Output:
  //  Sub-function 0 and unsupported function calls always returns a buffer. 
  //  Other subfunctions may return a buffer or a package as defined in the function.
  //  When a single DWord is returned the following values have special meaning,
  //  controlled by reserved Bit31 as follows:
  //      MXM_ERROR_SUCCESS 0x00000000 Success
  //      MXM_ERROR_UNSPECIFIED 0x80000001 Generic unspecified error code
  //      MXM_ERROR_UNSUPPORTED 0x80000002 FunctionCode or SubFunctionCode not
  //          supported by this system
  //-------------------------------------------------------------------------
  //<AMI_PHDR_END>
      Method (NGC6, 4, NotSerialized)
      {
  
          Store("------- GC6 DSM --------", Debug)
          // Only Interface Revision 0x0100 is supported
          If (LLess(Arg1, 0x100))
          {
                  Return(0x80000001)
          }
  
          // (Arg2) Sub-Function
          Switch (ToInteger(Arg2))
          {
              //
              // Function 0:  
              //
              case (JT_FUNC_SUPPORT)
              {
  				Return(Buffer(0x04)
  				{
  					0x1B, 0x00, 0x00, 0x00
  				})
              }
              //
              // Function 1:  
              //
              case (JT_FUNC_CAPS)
              {
  
                  Name(JTB1, Buffer(0x4)
                  {
      				0x00
                  })
  				CreateField(JTB1,Zero,One,JTEN)
  				CreateField(JTB1,One,0x02,SREN)
  				CreateField(JTB1,0x03,0x03,PLPR)
  				CreateField(JTB1,0x06,0x02,FBPR)
  				CreateField(JTB1,0x08,0x02,GUPR)
  				CreateField(JTB1,0x0A,One,GC6R)
  				CreateField(JTB1,0x0B,One,PTRH)
  				CreateField(JTB1,0x0D,One,MHYB)
  				CreateField(JTB1,0x0E,One,RPCL)
                                  CreateField(JTB1,0x0F,0x02,GC6M)
  				CreateField(JTB1,0x14,0x0C,JTRV)
  				Store(One, JTEN)     // JT enable
  				Store(One, GC6R)     // GC6 integrated ROM
  				Store(One, PTRH)     // No SMI Handler
                                  Store(One, GC6M)
  				Store(One, SREN)     // Disable NVSR
  				If(\_OSI("Windows 2013"))
  				{
  					Store(One, MHYB)
  				}
  				Store(JT_REVISION_ID, JTRV)  // JT rev
  
                  Return(JTB1)
              }
              //
              // Function 2:  
              //
  	        case(0x00000002)
      		{
                  Store("GPS fun 19", Debug)
                  return(arg3)
      		}
              //
              // Function 3:  
              //
  	        case(0x00000003)
      		{
  				CreateField(Arg3,Zero,0x03,GUPC)
  				CreateField(Arg3,0x04,One,PLPC)
  				CreateField(Arg3,0x0E,0x02,DFGC)
  				CreateField(Arg3,0x10,0x03,GPCX)
                                                                  Store (Arg3, ASL_PEG_SCOPE.TGPC)
  								//
  								// This's the error handle for the following MSHybrid GC6 cases
  								// 1. TDGC be cleared if driver call _GSS during GC6I --> GC6O. 
  								//    The Driver _DSM input : GUPC = 0, DFGC = 0
  								// 2. OS send the power-on IRP before the deferred GC6 entry be called. We added the WAR which is clearing the deferred immediately when driver request DFGC = 2 via the GC6 _DSM (original, we clear it when GC6O be executed).  
  								//    The Driver _DSM input : GUPC = 0, DFGC = 2
  								//
                                                                  If (LOr (LNotEqual (ToInteger (GUPC), Zero), LNotEqual (ToInteger (DFGC), Zero)))
                                                                  {
                                                                                 Store (ToInteger (DFGC), ASL_PEG_SCOPE.TDGC)
                                                                                 Store (ToInteger (GPCX), ASL_PEG_SCOPE.DGCX)
  									
  				}
  				Name(JTB3, Buffer(0x04)
  				{
  					0x00
  				})
  				CreateField(JTB3,Zero,0x03,GUPS)
  				CreateField(JTB3,0x03,One,GPGS)	    // dGPU Power status 
  				CreateField(JTB3,0x07,One,PLST)
  				If(LNotEqual(ToInteger(DFGC), Zero))
  				{
  					Store(One, GPGS)
  					Store(One, GUPS)
  					Return(JTB3)
  				}
  				If(LEqual(ToInteger(GUPC), One))           // EGNS 
  				{
  					GC6I()
  					Store(One, PLST)
  				}
  				Else
  				{
  					If(LEqual(ToInteger(GUPC), 0x02))  // EGIS 
  					{
                                                  GC6I()
  						If(LEqual(ToInteger(PLPC), Zero))
  						{
  							Store(Zero, PLST)
  						}
  					}
  					Else
  					{
  						If(LEqual(ToInteger(GUPC), 0x03)) // XGXS 
  						{
  							GC6O()
  							If(LNotEqual(ToInteger(PLPC), Zero))
  							{
  								Store(Zero, PLST)
  							}
  						}						
  						Else
  						{
  							If(LEqual(ToInteger(GUPC), 0x04)) // XGIS
  							{
  								GC6O()
  								If(LNotEqual(ToInteger(PLPC), Zero))
  								{
  									Store(Zero, PLST)
  								}
  							}
  							Else
  							{
  								If(LEqual(ToInteger(GUPC), Zero)) 
  								{
  									Store(GETS(), GUPS)
  									If(LEqual(ToInteger(GUPS), 0x01)) 
  									{
                                    					   Store(One, GPGS)       // dGPU power status is Power OK
  									}
  									Else
  									{
  									    Store(Zero, GPGS)       // dGPU power status is Power off
  									} 
  								  }
  								  Else 
  								  {
  								      If(LEqual(ToInteger(GUPC), 0x6))  
  								      { 
  								   
  								  } 
  								}
  							}
  						}
  					}
  				}
  				Return(JTB3)
      		}
              //
              // Function 4:  
              //
  	        case(JT_FUNC_PLATPOLICY)
      		{
                  Return(0x80000002)
      		}
  
          } // end of switch
  
          Return(0x80000002)
      } // end NGC6
  } // end ASL_DGPU_SCOPE scope

  //***********************************************************************
  //*                                                                     *
  //*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
  //*                                                                     *
  //*      All rights reserved. Subject to AMI licensing agreement.       *
  //*                                                                     *
  //***********************************************************************
  External(\_SB.PR00._PSS, MethodObj)
  External(\_SB.CPPC, IntObj)
  External(ASL_NV_GPS_TEMP)    // CPU GT VR (IMVP) Temperature
  External(PNOT, MethodObj)
  External(\_SB.PR00._TSS, MethodObj)
  External(\_SB.HWPV)
  
  #define GPS_REVISION_ID        0x00000100               // Revision number
  #define GPS_ERROR_SUCCESS      0x00000000               // Generic Success
  #define GPS_ERROR_UNSPECIFIED  0x00000001               // Generic unspecified error code
  #define GPS_ERROR_UNSUPPORTED  0x00000002               // Sub-Function not supported
  
  #define GPS_FUNC_SUPPORT       0x00000000               // Bit list of supported functions
  #define GPS_FUNC_GETCALLBACKS  0x00000013               // Get system requested callback
  #define GPS_FUNC_PSHARESTATUS  0x00000020               // Get system requested Power Steering Setting
  #define GPS_FUNC_GETPSS        0x00000021               // Get _PSS object
  #define GPS_FUNC_SETPPC        0x00000022               // Set _PCC object
  #define GPS_FUNC_GETPPC        0x00000023               // Get _PCC object
  #define GPS_FUNC_PSHAREPARAMS  0x0000002A               // Get sensor information and capabilities
  
  Scope (ASL_DGPU_SCOPE)
  {
  
  Name(PSAP, Zero)
        Name(GPSP, Buffer(36) {})
          CreateDWordField(GPSP, 0, RETN)
          CreateDWordField(GPSP, 4, VRV1)
          CreateDWordField(GPSP, 8, TGPU)
          CreateDWordField(GPSP, 12, PDTS)
          CreateDWordField(GPSP, 16, SFAN)
          CreateDWordField(GPSP, 20, SKNT)
          CreateDWordField(GPSP, 24, CPUE)
          CreateDWordField(GPSP, 28, TMP1)
          CreateDWordField(GPSP, 32, TMP2)
  
  Name(NLIM, 0) // Set one flag for GPS_EVENT_STATUS_CHANGE
                // 1: will update parameter
                // 0: just call function 0x1c _PCONTROL
  
  //<AMI_PHDR_START>
  //------------------------------------------------------------------------
  //
  // Procedure:    GPS
  //
  // Description:  Called from _DSM -Device Specific Method for dGPU device.
  //               Implement Ventura specific callback functions
  //
  // Input:
  // Arg0:   UUID      Unique function identifier. 
  //               Ventura DSM_GUID A3132D01-8CDA-49BA-A52E-BC9D46DF6B81
  // Arg1:   Integer   Revision Level
  // Arg2:   Integer   Function Index (0 = Return Supported Functions)
  // Arg3:   Package   Parameters
  //
  // Output:
  //  Sub-function 0 and unsupported function calls always returns a buffer. 
  //  Other subfunctions may return a buffer or a package as defined in the function.
  //  When a single DWord is returned the following values have special meaning,
  //  controlled by reserved Bit31 as follows:
  //      MXM_ERROR_SUCCESS 0x00000000 Success
  //      MXM_ERROR_UNSPECIFIED 0x80000001 Generic unspecified error code
  //      MXM_ERROR_UNSUPPORTED 0x80000002 FunctionCode or SubFunctionCode not
  //          supported by this system
  //-------------------------------------------------------------------------
  //<AMI_PHDR_END>
      Method (GPS, 4, NotSerialized)
      {
  
          Store("<<< GPS >>>", Debug)
          // Only Interface Revision 0x0100 is supported
          If (LNotEqual(Arg1, 0x100))
          {
                  Return(0x80000002)
          }
  
          P8DB(0xDD, Arg2, 1000)
          // (Arg2) Sub-Function
          Switch (ToInteger(Arg2))
          {
  
              case (GPS_FUNC_SUPPORT)
              {
                Store("GPS fun 0", Debug)
                  return (Buffer (0x08)                        
                              ASL_GPS_SUPPORT_FUNCTION
                          )
              }
              //
              // Function 19: GPS_FUNC_GETCALLBACKS, 
              //
  	        case(GPS_FUNC_GETCALLBACKS)
      		{
                  Store("GPS fun 19", Debug)
                  return(arg3)
      		}
              //
              // Function 32: GPS_FUNC_PSHARESTATUS, 
              //
  	        case(GPS_FUNC_PSHARESTATUS)
      		{
                  Store("GPS fun 32", Debug)
  
                  Name(RET1, Zero)
                  CreateBitField(Arg3,24,NRIT) //new request new IGP turbo state(bit 24 is valid)
                  CreateBitField(Arg3,25,NRIS) //request new IGP turbo state
                     if (NRIS){
                        if(NRIT){
                         Or(RET1, 0x01000000, RET1)       
                        }else
                          {
                        //help disable IGP turbo boost
                        And(RET1, 0xFeFFFFFF, RET1)
                          }
                        }
                  Or(RET1, 0x40000000, RET1)  // if this machine support GPS
         
                  if(NLIM){
                     Or(RET1, 0x00000001, RET1)  // if NLIM falg is set, set bit0 =1
                  }
                  Store("== GPS: HWPV ==", Debug)
                  Store(\_SB.HWPV, Debug)
                  If(And(\_SB.HWPV, 0x2)) 
                  {
  	                Or(RET1, 0x800000, RET1)      // If yes, Return Bit 23 to 1
                  }                       
  
                  Return(RET1)
      		}
              //
              // Function 33: GPS_FUNC_GETPSS, Get CPU _PSS structure
              //
  	        case(GPS_FUNC_GETPSS)
      		{
                  Store("GPS fun 21", Debug)
                  Return(\_SB.PR00._PSS)
      		}
              //
              // Function 34: GPS_FUNC_SETPPC, Set current CPU _PPC limit
              //
  	        case(GPS_FUNC_SETPPC)
      		{
                  CreateBYTEField(Arg3, 0, PCAP)
                  Store(PCAP, \_SB.CPPC)
                  PNOT()
                  store(PCAP, PSAP)
                  Return(PCAP)
      		}
              //
              // Function 35: GPS_FUNC_GETPPC, Get current CPU _PPC limit
              //    
  	        case(GPS_FUNC_GETPPC)
      		{
                  Store("GPS fun 23", Debug)
                  Return(PSAP)
      		}
  
              //
              // Function 42: GPS_FUNC_PSHAREPARAMS, Get Power Steering platform parameters
              //
  	        case(GPS_FUNC_PSHAREPARAMS)
      		{
                  Store("GPS fun 42", Debug)
  
                  CreateBYTEField(Arg3,0,PSH0)
                  CreateBYTEField(Arg3,1,PSH1)
                  CreateBitField(Arg3,8,GPUT)
                  CreateBitField(Arg3,9,CPUT)
                  CreateBitField(Arg3,10,FANS)
                  CreateBitField(Arg3,11,SKIN)
                  CreateBitField(Arg3,12,ENGR)
                  CreateBitField(Arg3,13,SEN1)
                  CreateBitField(Arg3,14,SEN2)
                  Store(0x00010000, VRV1)
                     switch (ToInteger(PSH0)){
                        case(0){
                          if(CPUT){
                          store(0x00000200, RETN)
                          Or(RETN, PSH0, RETN)
                       // Please return CPU or EC tempture to PDTS
                          store(ASL_NV_GPS_TEMP,PDTS)            
                          }
                  	    return(GPSP)
                         } //case(0)
  
                        case(1){
                          store(0x00000300, RETN) //need to return CPU and GPU status bits for Querytype1
                          Or(RETN, PSH0, RETN)
                          store(1000,PDTS)
                          return(GPSP)
                        } //case(1)
  
                        case(2){
                          store(0x0102, RETN)    //RETN[0:3] need to be the same as input argument,  bit8 is GPU temp status bit
                          store(0x0000005C, TGPU)
                          store(0x00000000, PDTS)
                          store(0x00000000, SFAN)
                          store(0x00000000, CPUE)
                          store(0x00000000, SKNT)
                          store(0x00000000, TMP1)
                          store(0x00000000, TMP2)            
                          return(GPSP)          
                        } //case(2)
                     } // PSH0 of switch
                     Return (0x80000002)
      		}
          } // end of switch
  
          Return(0x80000002)
      } // end GPS
  
  
  } // end ASL_DGPU_SCOPE scope
  //***********************************************************************
  //*                                                                     *
  //*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
  //*                                                                     *
  //*      All rights reserved. Subject to AMI licensing agreement.       *
  //*                                                                     *
  //***********************************************************************
   Scope(ASL_PCI_SCOPE) 
   {
          Device (WMI2)
          {
              Name  (_HID,  "PNP0C14")
              Name (_UID, "OPTM")
              Name (_WDG,  Buffer (0x28)
              {
                  //{ CA4982BF-C230-458E-B12F-6F16475F-351B} WMI GUID
                  // 0x4F, 0x50      OBJECT ID (OP)
                  // 0x01   Instance count
                  // 0x02   Flags (WMIACPI_REFLAG_METHOD)
                  /* 0000 */    0xBF, 0x82, 0x49, 0xCA, 0x30, 0xC2, 0x8E, 0x45,
                  /* 0008 */    0XB1, 0x2F, 0x6F, 0x16, 0x47, 0x5F, 0x35, 0x1B,
                  /* 0010 */    0x4F, 0x50, 0x01, 0x02,
                  //{ A486D8F8-0BDA-471B-A72B-6042A6B5-BEE0} _DSM GUID
                  // 0x53, 0x4D      OBJECT ID (SM)
                  // 0x01   Instance count
                  // 0x00   Flags
                  /* 0000 */    0xF8, 0xD8, 0x86, 0xA4, 0xDA, 0x0B, 0x1B, 0x47,
                  /* 0008 */    0XA7, 0x2B, 0x60, 0x42, 0xA6, 0xB5, 0xBE, 0xE0,
                  /* 0010 */    0x53, 0x4D, 0x01, 0x00,
              })
              // WMOP ZPB specific method
              //  Arg0:  Instance being queried.
              //  Arg1:  Method Id
              //  Arg2:  Data
              Method (WMOP, 3, NotSerialized)
              {
                  If (LEqual(Arg1, One))
                  {
                      // Power on DGPU
                      ASL_PEG_SCOPE.PEGP._PS0()                      // IBV_customize: root port path
                      // Send notification to OS thru. GPU parent bridge.
                      Notify (ASL_PEG_SCOPE, 0)
                      Return(Zero)
                  }
                  If (LEqual (Arg1, 2) )
                  {
                      // Returns GPU Power state from OPTIMUSCAPS state[4:3]
                      If (LEqual (ASL_PEG_SCOPE.PEGP.DGPS, Zero))    // IBV_customize: root port path
                      {
                          Return(0x10)
                      } 
                      Else
                      {
                          Return(0x20)
                      }
                  }
              }
              Method (WQSM,1) 
              {
                  Return(ATSM)
              }
              Name (ATSM, Buffer ()
              {
                /* 0000 */    0x52, 0xAA, 0x89, 0xC5, 0x44, 0xCE, 0xC3, 0x3A, 
                /* 0008 */    0x4B, 0x56, 0xE2, 0x00, 0x00, 0x00, 0x01, 0x00, 
                /* 0010 */    0x32, 0x37, 0x34, 0x35, 0x39, 0x31, 0x32, 0x35, 
                /* 0018 */    0x33, 0x36, 0x38, 0x37, 0x47, 0x65, 0x6E, 0x75, 
                /* 0020 */    0x69, 0x6E, 0x65, 0x20, 0x4E, 0x56, 0x49, 0x44, 
                /* 0028 */    0x49, 0x41, 0x20, 0x43, 0x65, 0x72, 0x74, 0x69, 
                /* 0030 */    0x66, 0x69, 0x65, 0x64, 0x20, 0x4F, 0x70, 0x74, 
                /* 0038 */    0x69, 0x6D, 0x75, 0x73, 0x20, 0x52, 0x65, 0x61, 
                /* 0040 */    0x64, 0x79, 0x20, 0x4D, 0x6F, 0x74, 0x68, 0x65, 
                /* 0048 */    0x72, 0x62, 0x6F, 0x61, 0x72, 0x64, 0x20, 0x66, 
                /* 0050 */    0x6F, 0x72, 0x20, 0x63, 0x6F, 0x6F, 0x6B, 0x69, 
                /* 0058 */    0x65, 0x20, 0x66, 0x6F, 0x72, 0x20, 0x75, 0x6C, 
                /* 0060 */    0x35, 0x30, 0x20, 0x75, 0x73, 0x69, 0x6E, 0x20, 
                /* 0068 */    0x2D, 0x20, 0x5E, 0x57, 0x3C, 0x4A, 0x3D, 0x41, 
                /* 0070 */    0x24, 0x4C, 0x3A, 0x4B, 0x38, 0x32, 0x26, 0x51, 
                /* 0078 */    0x48, 0x35, 0x4C, 0x3E, 0x2B, 0x33, 0x52, 0x2B, 
                /* 0080 */    0x54, 0x35, 0x2A, 0x52, 0x29, 0x3A, 0x5B, 0x4C, 
                /* 0088 */    0x4A, 0x3E, 0x36, 0x48, 0x22, 0x48, 0x41, 0x50, 
                /* 0090 */    0x47, 0x39, 0x5A, 0x39, 0x5E, 0x3E, 0x44, 0x53, 
                /* 0098 */    0x54, 0x3C, 0x20, 0x2D, 0x20, 0x43, 0x6F, 0x70, 
                /* 00A0 */    0x79, 0x72, 0x69, 0x67, 0x68, 0x74, 0x20, 0x32, 
                /* 00A8 */    0x30, 0x30, 0x39, 0x20, 0x4E, 0x56, 0x49, 0x44, 
                /* 00B0 */    0x49, 0x41, 0x20, 0x43, 0x6F, 0x72, 0x70, 0x6F, 
                /* 00B8 */    0x72, 0x61, 0x74, 0x69, 0x6F, 0x6E, 0x20, 0x41, 
                /* 00C0 */    0x6C, 0x6C, 0x20, 0x52, 0x69, 0x67, 0x68, 0x74, 
                /* 00C8 */    0x73, 0x20, 0x52, 0x65, 0x73, 0x65, 0x72, 0x76, 
                /* 00D0 */    0x65, 0x64, 0x2D, 0x32, 0x37, 0x34, 0x35, 0x39, 
                /* 00D8 */    0x31, 0x32, 0x35, 0x33, 0x36, 0x38, 0x37, 0x28, 
                /* 00E0 */    0x52, 0x29       
              })
          } 
  //<AMI_PHDR_START>
  //------------------------------------------------------------------------
  //
  // Procedure:    WMI1
  //
  // Description:  WMI MXM Mapper. ASL Device is used to acccess Nv Optimus native method via WMI API
  //
  //-------------------------------------------------------------------------
  //<AMI_PHDR_END> 
      Device(WMI1) // placed within PCI Bus scope parallel to iGPU 
      { 
          Name(_HID, "PNP0C14")
          Name(_UID, "OPT1")    
     
          Name(_WDG, Buffer() 
          {
              // Methods GUID {F6CB5C3C-9CAE-4ebd-B577-931EA32A2CC0}
              0x3C, 0x5C, 0xCB, 0xF6, 0xAE, 0x9C, 0xbd, 0x4e, 0xB5, 0x77, 0x93, 0x1E,
              0xA3, 0x2A, 0x2C, 0xC0,
              0x4D, 0x58, // Object ID "MX" = method "WMMX"
              1,          // Instance Count
              0x02,       // Flags (WMIACPI_REGFLAG_METHOD)        
          }) // End of _WDG
  
  //<AMI_PHDR_START>
  //------------------------------------------------------------------------
  //
  // Procedure:    WMMX
  //
  // Description:  WMI Method execution tunnel. MXM Native methods are called via WMMX index.
  //
  // Input:
  //          Arg1:   Integer     GPU index. 0x10-iGPU, 0x100+PCIe Bus number for the GPU
  //
  //  Output:
  //          Buffer      specific to the funcion being called
  //-------------------------------------------------------------------------
  //<AMI_PHDR_END> 
          Method(WMMX, 3)
          {
  
              //Arg1 = 0x10 indicates iGPU, 0x100+PCIe Bus number for the GPU
              // 
              CreateDwordField(Arg2, 0, FUNC)                 // Get the function name
  
              If (LEqual(FUNC, 0x534F525F))                   // "_ROM"
              {
                  If (LGreaterEqual(SizeOf(Arg2), 8))
                  {
                      CreateDwordField(Arg2, 4, ARGS)
                      CreateDwordField(Arg2, 8, XARG)
                      Return(ASL_DGPU_SCOPE._ROM(ARGS, XARG))
                  }
              }            
  
              If (LEqual(FUNC, 0x4D53445F))                   // "_DSM"
              {
                  If (LGreaterEqual(SizeOf(Arg2), 28))
                  {
                      CreateField(Arg2, 0, 128, MUID)
                      CreateDwordField(Arg2, 16, REVI)
                      CreateDwordField(Arg2, 20, SFNC)
                      CreateField(Arg2, 0xe0, 0x20, XRG0)
                      
  //                    If(LNotEqual(Arg1,0x10))          
  //                    {
                      If (CondRefOf(ASL_IGPU_SCOPE._DSM)) // common with dGPU DSM functions
                      {
                          Return(ASL_IGPU_SCOPE._DSM(MUID, REVI, SFNC, XRG0))
                      }
  //                    }
                  }
              }            
              Return(0)
          } // End of WMMX
     } // End of WMI1 Device
   } // end scope ASL_PCI_SCOPE
  

  #else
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
  //***********************************************************************
  //*                                                                     *
  //*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
  //*                                                                     *
  //*      All rights reserved. Subject to AMI licensing agreement.       *
  //*                                                                     *
  //***********************************************************************
  
  External(ASL_SG_ULT_RP_ADR)
  External(\OSYS)
  External(\EBAS)
  External(\XBAS)
  External(\HYSS)
  External(\NVAF)
  
  Scope(ASL_PEG_SCOPE) {
    OperationRegion (MSID, SystemMemory, EBAS, 0x500)
    Field(MSID, DWordAcc, Lock, Preserve)
    {
      VEID, 16,
      offset(0x40),
      NVID, 32,
      offset(0x4c),
      ATID, 32,
      Offset(0x48B),
      , 1,
      NHDA, 1,
    }
    OperationRegion(RPCX,SystemMemory,Add(Add(\XBAS,ShiftLeft(ASL_SG_H_PORT_DEV,0xF)),ShiftLeft(ASL_SG_H_PORT_FUNC,12)),0x1000)
    Field(RPCX,ByteAcc,NoLock,Preserve)
    {
      offset(0x4),
      CMDR, 8,
      offset(0x19),
      PRBN,   8,              // Primary Bus Number
      offset(0x84),
      D0ST, 2,
      offset(0xAA),
      CEDR,   1,
      offset(0xB0),   // Link control
      ASPM,   2,
          ,   2,
      LNKD,   1,
      Offset (0xC9),
          ,   2,
      LREN,   1,
      Offset(0x216),  // Link status
      LNKS,   4,
    }
  #if NV_OP_SUPPORT == 1  
  #if defined(ASL_NV_GC6v2_SUPPORT) && (ASL_NV_GC6v2_SUPPORT == 1)    
    Name(TDGC, Zero)
    Name(DGCX, Zero)
    Name(TGPC, Buffer(0x04)
    {
      0x00
    })
  #endif
  #endif
  //EIP562161 [USI][Lenovo-AIO][M90a-2] AMD GPU Card can't work. >>*
    //PowerResource(PG00, 0, 0) {
    PowerResource(PG01, 0, 0) {
  //EIP562161 [USI][Lenovo-AIO][M90a-2] AMD GPU Card can't work. <<*  
      Name(_STA, One)
      Method(_ON, 0, Serialized) {
  #if NV_OP_SUPPORT == 1     
  #if defined(ASL_NV_GC6v2_SUPPORT) && (ASL_NV_GC6v2_SUPPORT == 1)
          If(LEqual(ASL_PEG_SCOPE.TDGC, One))
          {
            If(LEqual(ASL_PEG_SCOPE.DGCX, 0x03))
            {
              ASL_DGPU_SCOPE.GC6O()
            }
            Else
            {
              If(LEqual(ASL_PEG_SCOPE.DGCX, 0x04))
              {
                ASL_DGPU_SCOPE.GC6O()
              }
            } 
            Store(Zero, ASL_PEG_SCOPE.TDGC)
            Store(Zero, ASL_PEG_SCOPE.DGCX)
            Store(One, _STA)
          }
          Else{
  #endif
  #endif
        If(LGreater(OSYS,2009)) {
          PGON(ASL_SG_H_PORT_FUNC)          
          Or(CMDR, 0x07, CMDR) // Fixed Hi bytes be write to zero.
          Store(0, D0ST)
          If(LEqual(VEID,0x10DE))
          {
            Store(HYSS, NVID)
  #if defined(ASL_NV_GC6v2_SUPPORT) && (ASL_NV_GC6v2_SUPPORT == 1)
            If (LEqual(NVAF,One))      //IBV_customize: for hybrid with display platform, read the CMOS flag to determine if dGPU HDA device should be en/dis, default is to disable HDA
            {
              Store(One, NHDA)
            }
            Else
            {
              Store(Zero, NHDA)
            }
  #endif          
          }
          If(LEqual(VEID,0x1002))
          {
            Store(HYSS, ATID)
          }
          Store(One, _STA)
  #if NV_OP_SUPPORT == 1        
  #if defined(ASL_NV_GC6v2_SUPPORT) && (ASL_NV_GC6v2_SUPPORT == 1)
         }//Else
  #endif
  #endif
        }
      }
      Method(_OFF, 0, Serialized) {
  #if NV_OP_SUPPORT == 1    
  #if defined(ASL_NV_GC6v2_SUPPORT) && (ASL_NV_GC6v2_SUPPORT == 1)
          If(LEqual(ASL_PEG_SCOPE.TDGC, One))
          {
            CreateField(ASL_PEG_SCOPE.TGPC,Zero,0x03,GUPC)
            If(LEqual(ToInteger(GUPC), One))
            {
              ASL_DGPU_SCOPE.GC6I()
            }
            Else
            {
              If(LEqual(ToInteger(GUPC), 0x02))
              {
                ASL_DGPU_SCOPE.GC6I()
              }
            }
          }
          Else
          {
  #endif
  #endif
        If(LGreater(OSYS,2009)) {
          PGOF(ASL_SG_H_PORT_FUNC)
          Store(Zero, _STA)
  #if NV_OP_SUPPORT == 1          
  #if defined(ASL_NV_GC6v2_SUPPORT) && (ASL_NV_GC6v2_SUPPORT == 1)
          }
  #endif
  #endif
        }
      }
    } //End of PowerResource(PG00, 0, 0)
  //EIP562161 [USI][Lenovo-AIO][M90a-2] AMD GPU Card can't work. >>*
    //Name(_PR0,Package(){PG00})
    //Name(_PR2,Package(){PG00})
    //Name(_PR3,Package(){PG00})
    Name(_PR0,Package(){PG01})
    Name(_PR2,Package(){PG01})
    Name(_PR3,Package(){PG01})
  //EIP562161 [USI][Lenovo-AIO][M90a-2] AMD GPU Card can't work. <<*  
  #if ASL_NV_XUSB_SUPPORT == 1   
    Device(NXHC)
    {
              Name(_ADR, 0x02)
              Device(NHUB)
              {
                  Name(_ADR, Zero)
                  Device(SS01)
                  {
                      Name(_ADR, One)
                      Method(_UPC, 0, Serialized)
                      {
                          Name(NUPC, Package(4) {Zero, 0xFF, Zero, Zero}) //byte0: Connectable=no, byte1: Type=Proprietary
                          Return(NUPC)
                      }
                      Method(_PLD) { Return (NPLD(0, 1)) }
                  }
                  Device(SS02)
                  {
                      Name(_ADR, 0x02)
                      Method(_UPC, 0, Serialized)
                      {
                          Name(NUPC, Package(4) {Zero, 0xFF, Zero, Zero}) //byte0: Connectable=no, byte1: Type=Proprietary
                          Return(NUPC)
                      }
                      Method(_PLD) { Return (NPLD(0, 2)) }
                  }
                  Device(SS03)
                  {
                      Name(_ADR, 0x03)
                      Method(_UPC, 0, Serialized)
                      {
                          Name(NUPC, Package(4) {Zero, 0xFF, Zero, Zero}) //byte0: Connectable=no, byte1: Type=Proprietary
                          Return(NUPC)
                      }
                      Method(_PLD) { Return (NPLD(0, 3)) }
                  }
                  Device(SS04)
                  {
                      Name(_ADR, 0x04)
                      Method(_UPC, 0, Serialized)
                      {
                          Name(NUPC, Package(4) {Zero, 0xFF, Zero, Zero}) //byte0: Connectable=no, byte1: Type=Proprietary
                          Return(NUPC)
                      }
                      Method(_PLD) { Return (NPLD(0, 4)) }
                  }
                  Device(SS05)
                  {
                      Name(_ADR, 0x05)
                      Method(_UPC, 0, Serialized)
                      {
                          Name(NUPC, Package(4) {Zero, 0xFF, Zero, Zero}) //byte0: Connectable=no, byte1: Type=Proprietary
                          Return(NUPC)
                      }
                      Method(_PLD) { Return (NPLD(0, 5)) }
                  }
                  Device(SS06)
                  {
                      Name(_ADR, 0x06)
                      Method(_UPC, 0, Serialized)
                      {
                          Name(NUPC, Package(4) {Zero, 0xFF, Zero, Zero}) //byte0: Connectable=no, byte1: Type=Proprietary
                          Return(NUPC)
                      }
                      Method(_PLD) { Return (NPLD(0, 6)) }
                  }
              }
  
              Method(NPLD, 2, Serialized)
              {
                  Name(PCKG, Package(1)
                  {
                      Buffer(0x10){}
                  })
                  CreateField(DerefOf(Index(PCKG, Zero)),Zero,0x07,REV)
                  Store(One, REV)
                  CreateField(DerefOf(Index(PCKG, Zero)),0x40,One,VISI)
                  Store(Arg0, VISI)
                  CreateField(DerefOf(Index(PCKG, Zero)),0x57,0x08,GPOS)
                  Store(Arg1, GPOS)
                  Return(PCKG)
              }
    } // Device(NXHC)
  #endif
    
  }
  

  //***********************************************************************
  //*                                                                     *
  //*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
  //*                                                                     *
  //*      All rights reserved. Subject to AMI licensing agreement.       *
  //*                                                                     *
  //***********************************************************************
  Scope(ASL_DGPU_SCOPE)
  {   
  //    OperationRegion (PEGR, PCI_Config, 0, 0x100)
  //    Field(PEGR, DWordAcc, Lock, Preserve)
  //    {
  //        Offset(0x4C),
  //        SSID, 32,
  //    }        
  
  //<AMI_PHDR_START>
  //------------------------------------------------------------------------
  //
  // Procedure:    _ON
  //
  // Description:  dGPU power ON control method
  //
  //-------------------------------------------------------------------------
  //<AMI_PHDR_END>    
      Method(_ON,0,Serialized)
      {
          ASL_PCI_SCOPE.PGON(ASL_SG_H_PORT_FUNC)  // OEM Mxm Power On
  
          //Set the SSID for the ATI MXM
  //        Store(MXM_SSVID_DID, SSID)
  
          //Ask OS to do a PnP rescan
          Notify(ASL_PEG_SCOPE,0)                      
      }
  
  //<AMI_PHDR_START>
  //------------------------------------------------------------------------
  //
  // Procedure:    _OFF
  //
  // Description:  dGPU power OFF control method
  //
  //-------------------------------------------------------------------------
  //<AMI_PHDR_END>    
      Method(_OFF,0,Serialized)
      {
          ASL_PCI_SCOPE.PGOF(ASL_SG_H_PORT_FUNC)  // OEM Mxm Power On
  
          //Ask OS to do a PnP rescan
          Notify(ASL_PEG_SCOPE,0)
      }
  
  //<AMI_PHDR_START>
  //------------------------------------------------------------------------
  //
  // Procedure:    _INI
  //
  // Description:  dGPU Init control method. Used to force dGPU _ADR to return proper PCI address
  //
  //-------------------------------------------------------------------------
  //<AMI_PHDR_END>    
  //    Method (_INI)
  //    {       
  // should already be set by now...
  ////        Store(MXM_SSVID_DID, SSID) //Set the SSID for the ATI MXM
  //        Store(0x0, ASL_DGPU_SCOPE._ADR) //make sure PEGP address returns 0x00000000
  //    }
  
  } // end Scope(ASL_DGPU_SCOPE)
  

  //***********************************************************************
  //*                                                                     *
  //*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
  //*                                                                     *
  //*      All rights reserved. Subject to AMI licensing agreement.       *
  //*                                                                     *
  //***********************************************************************
  External(\ECON, IntObj) // Embedded Controller Availability Flag.
  External(ASL_PCI_SCOPE.LPCB.H_EC.LSTE)
  External(MXD1)
  External(MXD2)
  External(MXD3)
  External(MXD4)
  External(MXD5)
  External(MXD6)
  External(MXD7)
  External(MXD8)
  
  External(NXD1)
  External(NXD2)
  External(NXD3)
  External(NXD4)
  External(NXD5)
  External(NXD6)
  External(NXD7)
  External(NXD8)
  
  External(AMDA)
  External(HGMD)
  External(HGFL)
  
  Scope (ASL_IGPU_SCOPE)
  {
  /*
      Method(_INI,0)
      {
  // Init all scratch pad fields if not already done so in OpRegion Init 
      }
  */
  
  //<AMI_SHDR_START>
  //------------------------------------------------------------------------
  //
  // Procedure:    APXM
  //
  // Description:  AMD PowerExpress OperationRegion. 
  //               OpRegion address (AMDA)is defined in IDG Nvs OpRegion
  //
  //-------------------------------------------------------------------------
  //<AMI_SHDR_END>    
      OperationRegion(APXM,SystemMemory,AMDA,0x10400)
      Field(APXM, AnyAcc, NoLock, Preserve)
      {
          // OpRegion Header
  
          APSG,   0x80,    // (000h) Signature-"AMD--PowerXpress".
          APSZ,   0x20,    // (010h) OpRegion Size.
          APVR,   0x20,    // (014h) OpRegion Version.
  
          // OpRegion Data
          APXA,   0x20,    // PX opregion address
          RVBS,   0x20,    // PX Runtime VBIOS image size
          NTLE,   0x10,    // Total number of toggle list entries
          TLE1,   0x10,    // The display combinations in the list...
          TLE2,   0x10,
          TLE3,   0x10,
          TLE4,   0x10,
          TLE5,   0x10,
          TLE6,   0x10,
          TLE7,   0x10,
          TLE8,   0x10,
          TLE9,   0x10,
          TL10,   0x10,
          TL11,   0x10,
          TL12,   0x10,
          TL13,   0x10,
          TL14,   0x10,
          TL15,   0x10,
          TGXA,   0x10,    // Target GFX adapter as notified by ATPX function 5
          AGXA,   0x10,    // Active GFX adapter as notified by ATPX function 6
          GSTP,   0x08,    // GPU switch transition in progress
          DSWR,   0x08,    // Display switch request
          EMDR,   0x08,    // Expansion mode change request
          PXGS,   0x08,    // PowerXpress graphics switch toggle request
          CACD,   0x10,    // Currently active displays
          CCND,   0x10,    // Currently connected displays
          NACD,   0x10,    // Next active displays
          EXPM,   0x08,    // Expansion Mode
          TLSN,   0x10,    // Toggle list sequence index
          ELCL,   0x10,    // Endpoint Link Contol Register Value
  	// for ATRM (_ROM equivalent) data
          RBF1,   0x40000, // 0x8000 bytes in bits
          RBF2,   0x40000  // 0x8000 bytes in bits
      }
  
  //<AMI_PHDR_START>
  //------------------------------------------------------------------------
  //
  // Procedure:    ADPM
  //
  // Description:  ADPM -> ATPX Fn 8 Digital port mux mode
  //
  // Input:
  //      Arg0 : Integer   User selected option (via., setup 0 -> Shared, 1 -> iGPU Only, 2 -> dGPU Only)
  //      Arg1 : 1 -> iGPU connector record, 2->dgpu connector record
  //
  // Output: 
  // 		Flag value for ATPX Fn 8. 
  //          Bit0-> display can be driven by the GPU  
  //          Bit1-> HPD can be detected by the GPU
  //          Bit2-> AUX/DDC can be driven by the GPU    
  //
  //-------------------------------------------------------------------------
  //<AMI_PHDR_END>    
      Method(ADPM, 2, Serialized) 
      {
          Store(0, Local1)
  
          // AUX/DDC Mux settings
          ShiftRight(Arg0, 16, Local0)
  
          if(LEqual(Arg1, 1))  // If iGPU connector record
          {
              Or (And(Local0, 0x1), Local1, Local1)
          }
          else // If dGPU connector record
          {
              Or (ShiftRight(And(Local0, 0x2),1), Local1, Local1)
          }
          ShiftLeft(Local1, 1, Local1)
  
  
          // HPD Mux settings
          ShiftRight(Arg0, 24, Local0)
  
          if(LEqual(Arg1, 1))  // If iGPU connector record
          {
              Or (And(Local0, 0x1), Local1, Local1)
          }
          else // If dGPU connector record
          {
              Or (ShiftRight(And(Local0, 0x2),1), Local1, Local1)
          }
          ShiftLeft(Local1, 1, Local1)
  
  
          // Display Mux settings
          ShiftRight(Arg0, 8, Local0)
  
          if(LEqual(Arg1, 1))  // If iGPU connector record
          {
              Or (And(Local0, 0x1), Local1, Local1)
          }
          else // If dGPU connector record
          {
              Or (ShiftRight(And(Local0, 0x2),1), Local1, Local1)
          }
  
          Return (Local1)
  
      }
  
  //<AMI_PHDR_START>
  //------------------------------------------------------------------------
  //
  // Procedure:    ATPX
  //
  // Description:  ATI PowerXpress (PX) Contrl Method: Revision 0.19
  //	            PX specific Control Method used by integrated graphics
  //              or discrete graphics driver on PX enabled platforms.
  //
  // Input:
  //		Arg0:	Integer     Function code.
  //		Arg1:   Buffer      Parameter buffer, 256 bytes
  //
  //  Output:
  //		Returns Buffer      256 bytes
  //-------------------------------------------------------------------------
  //<AMI_PHDR_END> 
      Method(ATPX,2,Serialized)
      {
          P8DB(0xA1, Arg0, 2000)
          //
          // Function 0: Verify PowerXpress Interface
          //
          // Returns the PX interface version and
          // functions supported by PX System BIOS
          //
          If(LEqual(Arg0,0))
          {
              Name(TMP1,Buffer(256) {0x00})
              CreateWordField ( TMP1, 0, F0SS)
              CreateWordField ( TMP1, 2, F0IV)
              CreateDwordField( TMP1, 4, F0SF)
           
              Store(0x0008,F0SS)
              Store(0x0001,F0IV)
              Store(0x000000BF,F0SF)
  
              // For Muxless: Support only Fun1, Fun2, Fun5 and Fun6
              If(LEqual(HGMD,0x2))
              {
  
                Store(0x00000033,F0SF)
  /*
  	        	If (LEqual(PXDY, 0x01)) {	// PX Dynamic Mode Switch Enabled
  		        And(F0SF, 0xFFFFFFFD, F0SF)			// Don't support PX02
  		        }
    		        If (LAnd(LEqual(PXDY, 0x01), // Support both Dynamic and Fixed PX switch
                           LEqual(PXFX, 0x01))) {
  		        Or(F0SF, 0x2, F0SF)				 // Support PX02
  		        }
  */
              }
  
              Return(TMP1)
          }
      
          //
          // Function 1: Get PowerXpress Parameters
          //
          // Returns various PX related platform parameters
          //
          If(LEqual(Arg0,1))
          {
              Name(TMP2,Buffer(256) {0x00})
              CreateWordField ( TMP2, 0, F1SS)
              CreateDwordField ( TMP2, 2, F1VM)
              CreateDwordField( TMP2, 6, F1FG)
              Store(0x000A,F1SS)	//Structure size of return package
  //            Store(0x000007FF,F1VM)	// Bit[10:0]Mask used for valid bit fields
              Store(0x00007FFF,F1VM)  // Bit[12:0]Mask used for valid bit fields            
          
              // Bit0=1: LVDS I2C is accessible to both graphics controllers.
  			// Bit1=1: CRT1 I2C is accessible to both graphics controllers.
  			// Bit2=0: DVI1 I2C is accessible to both graphics controllers.
  			// Bit3=1: CRT1 RGB signals are multiplexed.
  			// Bit4=0: TV1 signals are multiplexed.
  			// Bit5=0: DFP1 signals are multiplexed.
  			// Bit6=1: Indicates that a separate multiplexer control for I2C/Aux/HPD exists.
  			// Bit7=1: Indicates that a "dynamic" PX scheme is supported.
  			// Bit8=x: Reserved.
  			// Bit9=1: Indicates that gfixedh scheme is not supported, if set to one.
  			// Bit10=1: Indicates that full dGPU power off in gdynamich scheme is supported, if set to one.
  			// Bits[31:11]: Reserved (must be zero).    
  
              // For Muxless: Set BIT7 for dynamic" PX scheme is supported
              If(LEqual(HGMD,0x2))
              {
                Store(0x00004680,F1FG) 
                If(LLess(OSYS,2013)) {
                  Store(0x00001E80,F1FG)      // dGPU Power off under the Dynamic Scheme 
                }
              }
             Else
             {
               // For Muxed: Set BIT6  to Indicates that a separate multiplexer control for I2C/Aux/HPD exists 
               //   and is controlled by function 4 (Monitor I2C Control).
               Store(0x00000040,F1FG)	// Actual PX parameters field
             }
  
              Return(TMP2)
          }
      
          //
          // Function 2: Power Control
          //
          // Powers on/off the discrete graphics
          //
          If(LEqual(Arg0,2))
          {            
              CreateWordField(Arg1,0,FN2S)
              CreateByteField(Arg1,2,DGPR)
      
              If(LEqual(DGPR,0))	// Powers off discrete graphics
              {
                  ASL_DGPU_SCOPE._OFF()
              }
              If(LEqual(DGPR,1))	// Powers on discrete graphics
              {
                  ASL_DGPU_SCOPE._ON()
              }
              Return(0)
          }
      
          //
          // Function 3: Display Multiplexer Control
          //
          // Controls display multiplexers
          //
          If(LEqual(Arg0,3))
          {            
              CreateWordField(Arg1,0,FN3S)
              CreateWordField(Arg1,2,SDMG)
  
              // Display Multiplexer Control
              If(LEqual(SDMG,0))	// Switch Display Muxes to iGFX
              {
  //                ASL_DGPU_SCOPE.SGPO(DSEL, 0)
              }
              If(LEqual(SDMG,1))	// Switch Display Muxes to dGFX
              {
  //                ASL_DGPU_SCOPE.SGPO(SSEL, 1)
              }
  
              Return(0)
          }
      
          //
          // Function 4: Monitor I2C Control
          //
          // Controls monitor I2C lines
          //
          If(LEqual(Arg0,4))
          {
              CreateWordField(Arg1,0,FN4S)
              CreateWordField(Arg1,2,SIMG)
  
              // I2C Multiplexer Control
              If(LEqual(SIMG,0))	// Switch I2C Muxes to iGFX
              {
  //                ASL_DGPU_SCOPE.SGPO(ESEL, 0)
              }
              If(LEqual(SIMG,1))	// Switch I2C Muxes to dGFX
              {
  //                ASL_DGPU_SCOPE.SGPO(ESEL, 1)
              }
  
              Return(0)
          }
  
          //
          // Function 5: Graphics Device Switch Start Notification
          //
          // Notifies SBIOS that GFX device switch process has been started
          //
          If(LEqual(Arg0,5))
          {           
              CreateWordField(Arg1,0,FN5S)
              CreateWordField(Arg1,2,TGFX)
              Store(TGFX,TGXA)
              Store(1,GSTP)
  
              Return(0)
          }
  
          //
          // Function 6: Graphics Device Switch End Notification
          //
          // Notifies SBIOS that GFX device switch process has been completed
          //
          If(LEqual(Arg0,6))
          {           
              CreateWordField(Arg1,0,FN6S)
              CreateWordField(Arg1,2,AGFX)
              Store(AGFX,AGXA)
              Store(0,GSTP)
  
              Return(0)
          }
  
          //
          // Function 8: Get Display Connectors mapping
          //
          If(LEqual(Arg0,8))
          {         
              Name(TMP3,Buffer(256) {
              0x0e,0x00,        //Number of reported display connectors        
              0x46,0x00,        //Total Connector structure size in bytes (num of structures * structure size)             
              0x07,0x01,0x00,0x00,0x01,   //Connector structure 1 - CRT on iGPU
              0x07,0x01,0x01,0x00,0x01,   //Connector structure 2 - CRT on dGPU
              0x05,0x00,0x00,0x00,0x04,   //Connector structure 3 - LFP on iGPU
              0x05,0x00,0x01,0x10,0x01,   //Connector structure 4 - LFP on dGPU
  
              // Digital port mapping on EC4
              // 
              // Intel        ATI         EC4 output
              // Port B ->    Port B      DP
              // Port C ->    Port C      HDMI
              // Port D ->    Port D      DP
              //
  
              0x07,0x03,0x00,0x00,0x03, //Connector structure 5 - DisplayPort_B on iGPU
              0x07,0x03,0x01,0x10,0x02, //Connector structure 6 - DP on dGPU (MXM port B on EC4)
              0x07,0x07,0x00,0x01,0x03, //Connector structure 7 - HDMI/DVI dongle on port B
              0x07,0x07,0x01,0x10,0x02, //Connector structure 8 - HDMI/DVI dongle on dGPU (MXM port B on EC4)
              0x07,0x09,0x00,0x02,0x03, //Connector structure 9 - HDMI_C on iGPU
              0x07,0x09,0x01,0x20,0x02, //Connector structure 10 - HDMI on dGPU (MXM port C on EC4)
              0x07,0x0a,0x00,0x03,0x03, //Connector structure 11 - DisplayPort_D on iGPU
              0x07,0x0a,0x01,0x30,0x02, //Connector structure 12 - DP on dGPU (MXM port B. Not routed to EC4)
              0x07,0x0b,0x00,0x04,0x03, //Connector structure 13 - HDMI/DVI dongle on port D
              0x07,0x0b,0x01,0x30,0x02, //Connector structure 14 - HDMI/DVI dongle on dGPU (MXM port B. Not routed to EC4)
              0x07,0x0C,0x00,0x06,0x03, //Connector structure 15 - Place holder for Intel Wireless Display
              })
          
              CreateWordField (TMP3, 0, ATNO)
              CreateWordField (TMP3, 2, ATSZ)
  
              //Modify the display, HPD and Aux/DDC flag in the connector structure based on iGPU Digital port setup option            
  
              //Connector structure 3 - LFP on iGPU
              Store(ADPM(MXD2, 1), Index(TMP3, 14))
  
              //Connector structure 4 - LFP on dGPU
              Store(ADPM(MXD2, 1), Index(TMP3, 19))
  
              //Connector structure 5 - DisplayPort_B on iGPU
              Store(ADPM(MXD3, 1), Index(TMP3, 24))
      
              //Connector structure 6 - DP on dGPU
              Store(ADPM(MXD3, 2), Index(TMP3, 29))
  
              //Connector structure 7 - HDMI/DVI dongle on port B
              Store(ADPM(MXD4, 1), Index(TMP3, 34))
  
              //Connector structure 8 - HDMI/DVI dongle on dGPU
              Store(ADPM(MXD4, 2), Index(TMP3, 39))
  
              //Connector structure 9 - HDMI_C on iGPU
              Store(ADPM(MXD5, 1), Index(TMP3, 44))
      
              //Connector structure 10 - HDMI on dGPU
              Store(ADPM(MXD5, 2), Index(TMP3, 49))
              
              //Connector structure 11 - DisplayPort_D on iGPU
              Store(ADPM(MXD6, 1), Index(TMP3, 54))
  
              //Connector structure 12 - DP on dGPU
              Store(ADPM(MXD6, 2), Index(TMP3, 59))
  
              //Connector structure 13 - HDMI/DVI dongle on port D
              Store(ADPM(MXD7, 1), Index(TMP3, 64))
  
              //Connector structure 14 - HDMI/DVI dongle on dGPU
              Store(ADPM(MXD7, 2), Index(TMP3, 69))
              
              If(And(HGFL, 0x01))
              {
                Store(Add(ATNO, 0x1), ATNO)
                Store(Add(ATSZ, 0x5), ATSZ)
              }
  
              Return(TMP3)
          }
  
          Return(0)   //End of ATPX
      }
      
  //<AMI_PHDR_START>
  //------------------------------------------------------------------------
  //
  // Procedure:    ATRM
  //
  // Description:  ATI PowerXpress (PX) get ROM Method: Revision 0.19
  //	            PX specific Control Method used by discrete graphics driver
  //              on PX enabled platforms to get a runtime modified copy of
  //              the discrete graphics device ROM data (Video BIOS).
  //
  // Input:
  //          Arg0:   Integer     Offset of the graphics device ROM data
  //          Arg1:   Integer     Size of the buffer to fill in (up to 4K)
  //
  //  Output:
  //          Buffer      Buffer of requested video ROM bytes
  //-------------------------------------------------------------------------
  //<AMI_PHDR_END> 
     
      Method(ATRM,2,Serialized)
      {
          Store(Arg0,Local0)
          Store(Arg1,Local1)
  
          P8DB(0x44, ShiftRight(Local0, 8), 1000)
  
          If(LGreater(Local1,0x1000))
          {
              Store(0x1000,Local1)
          }
          If(LGreater(Local0,0x10000))
          {
              Return(Buffer(Local1){0})
          }
          If(LGreater(Local0,RVBS))
          {
              Return(Buffer(Local1){0})
          }
  //	If (LGreater (Add (Local0, Local1), RVBS))
  //	{
  //		Store (0x00, Local0)
  //	}
  
          Multiply(Local1,0x08,Local3)
          Name(ROM1,Buffer(0x8000){0})
          Name(ROM2,Buffer(Local1){0})
  
          If(LLess(Local0,0x8000))
          {
              Store(RBF1,ROM1)
          }
          Else
          {
              Subtract(Local0,0x8000,Local0)
              Store(RBF2,ROM1)
          }
          Multiply(Local0,0x08,Local2)
          CreateField(ROM1,Local2,Local3,TMPB)
          Store(TMPB,ROM2)
          Return(ROM2)
  
      }
      //
      // INDL : Initialize Global Next active device list.
      //
      // Argments : None.
      //
      // returns : None.
      //
      Method(INDL, 0, Serialized)
      {
          Store(0, NXD1)
          Store(0, NXD2)
          Store(0, NXD3)
          Store(0, NXD4)
          Store(0, NXD5)
          Store(0, NXD6)
          Store(0, NXD7)
          Store(0, NXD8)
      }
      //
      // SNXD -> Set Next active device.
      //
      // Arg0 : Display vector of devices that will be activated
      //
      // Returns : None.
      //
      Method(SNXD, 1, Serialized)
      {
          INDL()
  
          Store(Arg0, Local0)
          If(And(Local0, ShiftLeft(1, 1)))  // 1-> BIT1 CRT1
          {
              Store(1, NXD1)  // NXD1 -> CRT
          }
          If(And(Local0, ShiftLeft(1, 0)))  // 0 -> BIT2 LCD1
          {
              Store(1, NXD2)  // NXD2 -> LCD
          }
          If(And(Local0, ShiftLeft(1, 3)))  // 3 -> BIT3 DFP1 (DP_B)
          {
              Store(1, NXD3)  // NXD3 -> Display port B
          }
          If(And(Local0, ShiftLeft(1, 7)))  // 7 -> BIT7 DFP2 (HDMI_B)
          {
              Store(1, NXD4)  // NXD4 -> HDMI B
          }
          If(And(Local0, ShiftLeft(1, 9)))  // 9 -> BIT9 DFP3 (HDMI_C)
          {
              Store(1, NXD5)  // NXD5 -> HDMI C
          }
          If(And(Local0, ShiftLeft(1, 10)))  // 10 -> BIT10 DFP4 (DP_D)
          {
              Store(1, NXD6)  // NXD6 -> Display port D
          }
          If(And(Local0, ShiftLeft(1, 11)))  // 11 -> BIT11 DFP5 (HDMI_D)
          {
              Store(1, NXD7)  // NXD7 -> HDMI D
          }
  
          //NXD8 is not used since there are only 7 entries in _DOD
      }
  
  //<AMI_PHDR_START>
  //------------------------------------------------------------------------
  //
  // Procedure:    ATIF
  //
  // Description:  ATI GFX Interface.Provides ATI specific GFX functionality on mobile platforms.
  //
  // Input:
  //      Arg0:    Integer    Function code.
  //      Arg1:    Package    Parameter buffer, 256 bytes
  //
  //
  // Output:
  //      Returns Buffer, 256 bytes
  //-------------------------------------------------------------------------
  //<AMI_PHDR_END>    
      Method(ATIF,2,Serialized)
      {
          P8DB(0xAF, Arg0, 2000)
  
          //
          // Function 0: Verify Interface
          //
          // Returns the interface version and
          // functions/notifications supported by System BIOS
          //
          If(LEqual(Arg0,0))
          {
              Name(TMP0,Buffer(256) {0x00})
              CreateWordField (TMP0, 0, F0SS)
              CreateWordField (TMP0, 2, F0IV)
              CreateDwordField (TMP0, 4, F0SN)
              CreateDwordField (TMP0, 8, F0SF)
  
              // Size of return structure=12
              Store(0x000C,F0SS)
  
              // Interface version
              Store(0x0001,F0IV)
  
              // Supported Notifications Mask
              Store(0x00000041,F0SN)	// Display switch request and PowerXpress graphics switch toggle request supported
  //            Store(0x00000001,F0SN)	//<Overriding as per edited ATIF spec 0.22- only display switch request supported>>
  
              //Supported Functions Bit Vector
              Store(0x00000007,F0SF)
  
  /*
              // For Muxless: No ATIF Fn supported
              If(LEqual(HGMD,0x2))
              {
                Store(0x00000000,F0SN)
                Store(0x00000000,F0SF)
              }
  */
              Return(TMP0)
          }
  
          //
          // Function 1: Get System Parameters
          //
          // Returns various system parameters
          //
          If(LEqual(Arg0,1))
          {
              Name(TMP1,Buffer(256) {0x0})
              CreateWordField  (TMP1, 0, F1SS)
              CreateDwordField (TMP1, 2, F1VF) 
              CreateDwordField (TMP1, 6, F1FG)
  
              // Size of return structure=10
              Store(0x000A, F1SS)
  
              // Valid Fields Mask
              Store(0x00000003,F1VF)
  
              // Flags
              Store(0x00000001,F1FG)	// Notify (VGA, 0x81) is used as a general purpose notification
              Return(TMP1)
          }
  
          //
          // Function 2: Get System BIOS Requests
          //
          // Reports pending system BIOS requests
          //
          // Invoked whenever driver receives Notify(VGA,0x81) and
          // the Notify is designated as a general purpose notification
          // in the function "Get System Parameters"
          //
          If(LEqual(Arg0,2))
          {
              Name(TMP2,Buffer(256) {0x0})
              CreateWordField (TMP2, 0 , F2SS)
              CreateDwordField (TMP2, 2 , F2PR)
              CreateByteField (TMP2, 6, F2EM)
              CreateByteField (TMP2, 7, F2TG)
              CreateByteField (TMP2, 8, F2SI)
              CreateByteField (TMP2, 9, F2FG)
              CreateByteField (TMP2, 10, F2FI)
              CreateByteField (TMP2, 11, F2SP)
  
              // Size of return structure=11
  //            Store(0x000A,F2SS)
              Store(0x000B,F2SS)
  
              // Initialize Pending System BIOS Requests field
              Name(STS2,0x00000000)
  
              // Display switch request
              Or(DSWR,STS2,STS2)
              // PowerXpress graphics switch toggle request
              Or(ShiftLeft(PXGS,6),STS2,STS2)
  
  //<Overriding as per edited ATIF spec 0.22- only display switch request supported>>
  //    Expansion Mode
  //    Or(ShiftLeft(EMDR,1),STS2,STS2)
  //    Store(EXPM,F2EM)
  //
  //    // Thermal State: Target Graphics Controller
  //    Or(ShiftLeft(TSTR,2),STS2,STS2)
  //        Store(TSTG,F2TG)
  //        // Thermal State: State Id
  //        Store(TSSI,F2SI)
  //
  //        // Forced Power State: Target Graphics Controller
  //	Or(ShiftLeft(FPSR,3),STS2,STS2)
  //        Store(FPTG,F2FG)
  //        // Forced Power State: State Id
  //        Store(FPSI,F2FI)
  //
  //        // System Power Source
  //	Or(ShiftLeft(SPSR,4),STS2,STS2)
  //        Store(SPWS,F2SP)
  //
  //	// Display configuration change request
  //	Or(ShiftLeft(DCFR,5),STS2,STS2)
  
              Store(STS2,F2PR)
              Store(0,DSWR)	// Clear Display switch request
              Store(0,PXGS)	// Clear PowerXpress graphics switch toggle request
  
  //<Overriding as per edited ATIF spec 0.22- only display switch request supported>>
  //	Store(0,EMDR)	// Clear Expansion mode change request indicator
  //	Store(0,TSTR)	// Clear Thermal state change request indicator
  //	Store(0,FPSR)	// Clear Forced power state change request indicator
  //	Store(0,SPSR)	// Clear System power source change request indicator
  //	Store(0,DCFR)	// Clear Display configuration change request indicator
  //	Store(0,LDST)	// Clear Lid switch toggle
  
              Return(TMP2)
          }
  
          //
          // Function 3: Select Active Displays
          //
          // Returns displays to be selected in reposnse to
          // a display switch request notification
          //
          If(LEqual(Arg0,3))
          {
              Name(TMP3,Buffer(256) {0x0})
              CreateWordField (TMP3, 0, F3SS)
              CreateWordField (TMP3, 2, F3SD) 
              CreateWordField(Arg1,0,AI3S)
              CreateWordField(Arg1,2,SLDS)
              CreateWordField(Arg1,4,CODS)
              Store(SLDS,CACD)
              Store(CODS,CCND)
  
              If (\ECON)
              {
                 If(LEqual(ASL_PCI_SCOPE.LPCB.H_EC.LSTE,1))
                 {
                   Or(CCND,0x0001,CCND)    // ATI does not send LFP as connected when not LFP is not active. This is as per design
                 }
              }
  
              // Size of return structure=4
              Store(0x0004,F3SS)
  
              // Next Displays to be Selected
              // Populate next displays based on Currently Connected and Active displays and the Toggle List Index
              // CCND, CACD, TLSN, 
              Store(CTOI(CACD),TLSN)      // Get current toggle index based on currently Active display vector
              Store(CACD, Local1)         // Initialize Local1 to a safe value   
              Store(NTLE, Local0)         // Total number of toggle list entries
              While(Local0)
              {                           
                  Store(NATL(TLSN),Local1)    // Get the next combination from toggle list into Local1              
  
                  If(LNotEqual(Local1, 0))             //If next toggle list entry is not empty, then
                  {
                      If(LEqual(And(Local1,CCND),Local1))	// If entries in the next combination are actually connected..
                      {
                          Store(1,Local0)                 // Exit since we got the next active list
                      }
                  }                                               
                  Decrement(Local0)       // Decrement toggle list sequence counter
  
                  Increment(TLSN)                 // Increment toggle list number to point to next active list
                  If(LGreater(TLSN, NTLE))        // If sequence index currently points to last entry....
                  {
                      Store(1,TLSN)           // Roll-up to the start of the toggle list
                  }
              }
              SNXD(Local1)                // Set the selected displays as the next active for _DGS
              Store(Local1,NACD)          // The next active toggle list - put it on Opregion
              Store(NACD,F3SD)            // Store it in the return buffer
              Return(TMP3)
          }
  
  //<Overriding as per edited ATIF spec 0.22- only Functions 0,1,2,3 supported>
  //    //
  //    // Function 5: Get TV Standard from CMOS
  //    //
  //    // Retrieves current TV standard
  //    //
  //    If(LEqual(Arg0,5))
  //    {
  //	Name(TMP5,Buffer(256) {0x0})
  //	CreateWordField (TMP5, 0, F5SS)
  //
  //        // Size of return structure
  //        Store(0x0004,F5SS)
  //
  //        // TV Standard Encoding Format
  //        Store(0x00,Index(TMP5,2))
  //
  //        // TV Standard
  //        Store(TVSD,Index(TMP5,3))
  //
  //        Return(TMP5)
  //
  //    }
      //
  //    //
  //    // Function 6: Set TV Standard in CMOS
  //    //
  //    // Records current TV standard in CMOS
  //    //
  //    If(LEqual(Arg0,6))
  //    {
  //        Name(TMP6,Buffer(256) {0x0})
  //
  //    	CreateWordField(Arg1,0,AI6S)
  //    	CreateByteField(Arg1,2,TSEF)
  //    	CreateByteField(Arg1,3,TVST)
  //	
  //	// Records current TV standard in CMOS
  //	Store(TVST,TVSD)
  //
  //        Return(TMP6)
  //
  //    }
  //
  //    //
  //    // Function 7: Get Panel Expansion Mode from CMOS
  //    //
  //    // Retrieves built-in panel expansion mode
  //    //
  //    If(LEqual(Arg0,7))
  //    {
  //	Name(TMP7,Buffer(256) {0x0})
  //	CreateWordField (TMP7, 0 , F7SS)
  //
  //        // Size of return structure
  //        Store(0x0003,F7SS)
      //
  //        // Expansion Mode
  //        Store(EXPM,Index(TMP7,2))
      //
  //        Return(TMP7)
      //
  //    }
      //
  //    //
  //    // Function 8: Set Panel Expansion Mode in CMOS
  //    //
  //    // Records built-in panel expansion mode in CMOS
  //    //
  //    If(LEqual(Arg0,8))
  //    {
  //        Name(TMP8,Buffer(256) {0x0})
      //
  //    	CreateWordField(Arg1,0,AI8S)
  //    	CreateByteField(Arg1,2,EMCM)
      //
  //	// Record Expansion Mode in CMOS
  //	Store(EMCM,EXPM)
      //
  //        Return(TMP8)
  //    }
      //
  //    //
  //    // Function 9: Get Selected Displays from CMOS
  //    //
  //    // Retrieves Selected Displays
  //    //
  //    If(LEqual(Arg0,9))
  //    {
  //	Name(TMP9,Buffer(256) {0x0})
  //	CreateWordField (TMP5, 0, F9SS)
  //	CreateWordField (TMP5, 2, F9SD)
  //	CreateWordField (TMP5, 4, F9DV)
      //
  //        // Size of return structure
  //        Store(0x0006,F9SS)
      //
  //        // Supported Displays Mask
  //        Store(BSPD,F9SD)
      //
  //        // Selected Displays Vector
  //        Store(And(BPSD,3),F9DV)	// Only LFP, CRT supported by IGD in PX
      //
  //        Return(TMP9)
  //    }
      //
  //    //
  //    // Function 10: Set Selected Displays in CMOS
  //    //
  //    // Records Selected Displays in CMOS
  //    //
  //    If(LEqual(Arg0,0xA))
  //    {
  //        Name(TMPA,Buffer(256) {0x0})
      //
  //    	CreateWordField(Arg1,0,AIAS)
  //    	CreateWordField(Arg1,2,SDCM)
      //
  //	// Records Selected Displays in CMOS
  //	Store(And(SDCM,3),BPSD)	// Only LFP, CRT supported by IGD in PX
      //
  //        Return(TMPA)
  //    }
      //
  //    //
  //    // Function 12: Thermal Change Notification
  //    //
  //    // GPU temperature threshold related function
  //    //
  //    If(LEqual(Arg0,0xC))
  //    {
  //        Name(TMPC,Package() {0xFFFF,0xFFFFFFFF,0xFF,0xFF,0xFF,0xFF})
  //
  //        // Size of return structure
  //        Store(0x000A,Index(TMPC,0))
  //
  //        // Flags
  //        Store(0x00000003,Index(TMPC,1))
  //
  //        // High Temperature Threshold
  ///        Store(0x00,Index(TMPC,2))
  //
  //        // Low Temperature Threshold
  //        Store(0x00,Index(TMPC,3))
  //
  //        // Thermal State At High Temperature Threshold
  //        Store(0x00,Index(TMPC,4))
  //
  //        // Thermal State At Low Temperature Threshold
  //        Store(0x00,Index(TMPC,5))
  //
  //        Return(TMPC)
  //    }
      //
  //    //
  //    // Function 13: Temperature Change Notification
  //    //
  //    // GPU temperature threshold related function
  //    //
  //	If(LEqual(Arg0,0xD))
  //	{
  //	        Name(TMPD,Package() {0xFFFF,0xFFFFFFFF,0xFF,0xFF,0xFF,0xFF})
  //	    	CreateWordField(Arg1,0,AIDS)
  //	    	CreateWordField(Arg1,2,TGCI)
  //	    	CreateByteField(Arg1,4,CGPT)
      //
  //	        Return(TMPD)
  //	}
  //    //
  //    // Function 15: Get Graphics Device Types
  //    //
  //    // This function reports all graphics devices and XGP ports supported by a given platform
  //    //
  //	If(LEqual(Arg0,0xF))
  //	{
  //            Name(TMPF,Buffer(256) {0x0})
  //            CreateWordField (TMPF, 0, FFND)
  //            CreateWordField (TMPF, 2, FFDS)
  //            CreateDwordField (TMPF, 4, FFFG) 
  //            CreateWordField (TMPF, 8, FFBS)
  //            CreateWordField (TMPF, 10, FFDV)
  //	    Return(TMPF)
  //	}
  
  
  
              Return (0)
      }
  
      Method(CTOI,1)
      {
          If(LNotEqual(NTLE, Zero))
          {
              If(LEqual(TLE1, Arg0))
              {
                  Return(1)
              }
              If(LEqual(TLE2, Arg0))
              {
                  Return(2)
              }
              If(LEqual(TLE3, Arg0))
              {
                  Return(3)
              }
              If(LEqual(TLE4, Arg0))
              {
                  Return(4)
              }
              If(LEqual(TLE5, Arg0))
              {
                  Return(5)
              }
              If(LEqual(TLE6, Arg0))
              {
                  Return(6)
              }
              If(LEqual(TLE7, Arg0))
              {
                  Return(7)
              }
              If(LEqual(TLE8, Arg0))
              {
                  Return(8)
              }
              If(LEqual(TLE9, Arg0))
              {
                  Return(9)
              }
              If(LEqual(TL10, Arg0))
              {
                  Return(10)
              }
              If(LEqual(TL11, Arg0))
              {
                  Return(11)
              }
              If(LEqual(TL12, Arg0))
              {
                  Return(12)
              }
              If(LEqual(TL13, Arg0))
              {
                  Return(13)
              }
              If(LEqual(TL14, Arg0))
              {
                  Return(14)
              }
              If(LEqual(TL15, Arg0))
              {
                  Return(15)
              }
          }
          Return(1)   //If no match, then set TLSN to 1
      }
  
      Method(NATL,1)
      {
          If(LNotEqual(NTLE, Zero))
          {
              If(LEqual(Arg0,1))
              {
                  Return(TLE2)
              }
              If(LEqual(Arg0,2))
              {
                  Return(TLE3)
              }
              If(LEqual(Arg0,3))
              {
                  Return(TLE4)
              }
              If(LEqual(Arg0,4))
              {
                  Return(TLE5)
              }
              If(LEqual(Arg0,5))
              {
                  Return(TLE6)
              }
              If(LEqual(Arg0,6))
              {
                  Return(TLE7)
              }
              If(LEqual(Arg0,7))
              {
                  Return(TLE8)
              }
              If(LEqual(Arg0,8))
              {
                  Return(TLE9)
              }
              If(LEqual(Arg0,9))
              {
                  Return(TL10)
              }
              If(LEqual(Arg0,10))
              {
                  Return(TL11)
              }
              If(LEqual(Arg0,11))
              {
                  Return(TL12)
              }
              If(LEqual(Arg0,12))
              {
                  Return(TL13)
              }
              If(LEqual(Arg0,13))
              {
                  Return(TL14)
              }
              If(LEqual(Arg0,14))
              {
                  Return(TL15)
              }
              If(LEqual(Arg0,15))
              {
                  Return(TLE1)
              }
          }
          Return(0)
      }
  } // end ASL_IGPU_SCOPE scope
  

  //***********************************************************************
  //*                                                                     *
  //*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
  //*                                                                     *
  //*      All rights reserved. Subject to AMI licensing agreement.       *
  //*                                                                     *
  //***********************************************************************
  
  External(DSEN)
  External(ASL_IGPU_SCOPE.AINT, MethodObj)
  External(ASL_DGPU_SCOPE.DD02)
  External(ASL_IGPU_SCOPE.IDAB, MethodObj)
  
  //Do not remove this function.
  Method(IDAB, 0, Serialized)
  {
      If (CondRefOf(ASL_IGPU_SCOPE.IDAB))
      {
          ASL_IGPU_SCOPE.IDAB()
      }
  }
  
  
  //<AMI_PHDR_START>
  //------------------------------------------------------------------------
  //
  // Procedure:    HGAS
  //
  // Description:  HG Adaptor select, notify
  //
  //-------------------------------------------------------------------------
  //<AMI_PHDR_END> 
  Method(HGAS)        // HG Adaptor Select
  {
      // Toggle GFX Adapter.
      Store(1,ASL_IGPU_SCOPE.PXGS)
      Notify(ASL_IGPU_SCOPE,0x81)
  }
  
  //<AMI_PHDR_START>
  //------------------------------------------------------------------------
  //
  // Procedure:    HBRT
  //
  // Description:  Send backlight notifications to the DGPU LFP device
  //              This is required for Win7 and is backward compatible with Vista
  //
  // Input:       Arg0 - 4 - Brightnes Down, 3- Up
  //-------------------------------------------------------------------------
  //<AMI_PHDR_END> 
  Method(HBRT, 1 , Serialized)
  {
    
      If(And(4,DSEN))     //Note: DSEN variable is expected to be set by IGD miniport only.
      {
          If(LEqual(Arg0,4))
          {   
              Notify(ASL_DGPU_SCOPE.DD02,0x87)  //Note: DD02 is hardcoded as the LFP device in intelgfx.asl
          }
          If(LEqual(Arg0,3))
          {
              Notify(ASL_DGPU_SCOPE.DD02,0x86)
          }
      }       
      
  }
  
  //<AMI_PHDR_START>
  //------------------------------------------------------------------------
  //
  // Procedure:    HPFS
  //
  // Description:  Panel Fitting Hot Key
  //
  // Input:       None
  //-------------------------------------------------------------------------
  //<AMI_PHDR_END> 
  Method(HPFS, 0, Serialized)     //Panel Fitting Hot Key
  {
      If(LNotEqual(ASL_IGPU_SCOPE.GSTP,1))
      {
  
          //
          // HG Handling of Panel Fitting Switch
          //
          If(LEqual(ASL_IGPU_SCOPE.AGXA,0))
          {
              ASL_IGPU_SCOPE.AINT(2, 0)
          }
          Else
          {
              Store(1,ASL_IGPU_SCOPE.EMDR)
  
              //
              // Expansion Mode toggling
              //
              If(LEqual(ASL_IGPU_SCOPE.EXPM,2))
              {
                  Store(0,ASL_IGPU_SCOPE.EXPM)
              }
              Else
              {
                  Increment(ASL_IGPU_SCOPE.EXPM)
              }
              Notify(ASL_IGPU_SCOPE,0x81)
          }
      }
  }
  
  //<AMI_PHDR_START>
  //------------------------------------------------------------------------
  //
  // Procedure:    HNOT
  //
  // Description:  Notification handler for Switchable graphics. Called from GNOT()
  //
  // Input:	Arg0 = Current event type:
  //			1 = display switch
  //			2 = lid
  //			3 = dock (!!!!!Calpella ref code, Method(GDCK)sends 4 for Dock notifications )
  //-------------------------------------------------------------------------
  //<AMI_PHDR_END> 
  Method (HNOT, 1, Serialized)
  {
      
      Switch(ToInteger(Arg0))
      {
          case(1) //Display Switch event
          {
              If(LNotEqual(ASL_IGPU_SCOPE.GSTP,1))
              {
                  //
                  // HG Handling of Display Switch Event
                  //
                  // Muxless?                              
                  If(LEqual(HGMD,0x2))
                  {
                       If(LEqual(ASL_IGPU_SCOPE.AGXA,0))
                       {
                        Notify(ASL_IGPU_SCOPE,0x80)
                       }
  
                       If(LEqual(ASL_IGPU_SCOPE.AGXA,1))
                       {
                        Notify(ASL_DGPU_SCOPE,0x80)
                       }
                  }
                  Else
                  {   
                      Store(1,ASL_IGPU_SCOPE.DSWR)
                      Notify(ASL_IGPU_SCOPE,0x81)
                  }                
              }
          }
          case (2) //Lid switch event
          {
              // Muxless?                              
              If(LEqual(HGMD,0x2))
              {
                   If(LEqual(ASL_IGPU_SCOPE.AGXA,0))
                   {
                    Notify(ASL_IGPU_SCOPE,0x80)
                   }
  
                   If(LEqual(ASL_IGPU_SCOPE.AGXA,1))
                   {
                    Notify(ASL_DGPU_SCOPE,0x80)
                   }
              }
              Else
              {
                  Notify(ASL_IGPU_SCOPE,0x80)         //Placeholder for LID event
              }
          }
  //        case (3) //Dock event
          case (4) //Dock event
          {
              // Muxless?                              
              If(LEqual(HGMD,0x2))
              {
                   If(LEqual(ASL_IGPU_SCOPE.AGXA,0))
                   {
                    Notify(ASL_IGPU_SCOPE,0x80)
                   }
  
                   If(LEqual(ASL_IGPU_SCOPE.AGXA,1))
                   {
                    Notify(ASL_DGPU_SCOPE,0x80)
                   }
              }
              Else
              {
               Notify(ASL_IGPU_SCOPE,0x80)     //Placeholder for handling dock event
              }
          }
          Default 
          {
              Notify(ASL_IGPU_SCOPE,0x80)
          }
          
      }
  
  }
  

  #endif

  

} // end SSDT   
