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
        "OptRf1",
        "Opt1Tabl",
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
  #if defined(ASL_NV_GC6v3_SUPPORT) && (ASL_NV_GC6v3_SUPPORT == 1)    
    Name(TDGC, Zero)
    Name(DGCX, Zero)
    Name(TGPC, Buffer(0x04)
    {
      0x00
    })
  #endif
  #endif
  
    PowerResource(PG00, 0, 0) {
      Name(_STA, One)
      Method(_ON, 0, Serialized) {
  #if NV_OP_SUPPORT == 1     
  #if defined(ASL_NV_GC6v3_SUPPORT) && (ASL_NV_GC6v3_SUPPORT == 1)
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
          }
          If(LEqual(VEID,0x1002))
          {
            Store(HYSS, ATID)
          }
          Store(One, _STA)
  #if NV_OP_SUPPORT == 1        
  #if defined(ASL_NV_GC6v3_SUPPORT) && (ASL_NV_GC6v3_SUPPORT == 1)
         }//Else
  #endif
  #endif
        }
      }
      Method(_OFF, 0, Serialized) {
  #if NV_OP_SUPPORT == 1    
  #if defined(ASL_NV_GC6v3_SUPPORT) && (ASL_NV_GC6v3_SUPPORT == 1)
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
  #if defined(ASL_NV_GC6v3_SUPPORT) && (ASL_NV_GC6v3_SUPPORT == 1)
          }
  #endif
  #endif
        }
      }
    } //End of PowerResource(PG00, 0, 0)
  
    Name(_PR0,Package(){PG00})
    Name(_PR2,Package(){PG00})
    Name(_PR3,Package(){PG00})
  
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
        If(LEqual(Arg0, ToUUID("D4A50B75-65C7-46F7-BFB7-41514CEA0244")))
        {
          Return(NBCI(Arg0, Arg1, Arg2, Arg3))
        }
        
  #if ASL_NV_GPS_SUPPORT == 1      
        If(LEqual(Arg0, ToUUID("A3132D01-8CDA-49BA-A52E-BC9D46DF6B81")))
        {
          Return(ASL_DGPU_SCOPE.GPS(Arg0, Arg1, Arg2, Arg3))
        }
  #endif
  
  #if ASL_NV_GC6v3_SUPPORT == 1       
        If(LEqual(Arg0, ToUUID("CBECA351-067B-4924-9CBD-B46B00B86F34")))
        {
          Return(ASL_DGPU_SCOPE.NVJT(Arg0, Arg1, Arg2, Arg3))
        }
  #endif      
        Name(SGCI, Zero)
        Name(NBC1, Zero)
        Name(OPCI, Zero)
        Name(BUFF, Zero)
        If(LEqual(Arg0, ToUUID("A486D8F8-0BDA-471B-A72B-6042A6B5BEE0")))
        {
          Store(One, OPCI)
        }
        If(LOr(OPCI, LOr(SGCI, NBC1)))
        {
          If(OPCI)
          {
            If(LNotEqual(Arg1, 0x0100))
            {
              Return(0x80000002)
            }
          }
          Else
          {
            If(LNotEqual(Arg1, 0x0102))
            {
              Return(0x80000002)
            }
          }
          If(LEqual(Arg2, Zero))
          {
            If(SGCI)
            {
              Return(Buffer(0x04)
              {
                0x7F, 0x00, 0x04, 0x00
              })
            }
            Else
            {
              If(NBC1)
              {
                Return(Buffer(0x04)              
                  ASL_NBCIv3_SUPPORT_FUNCTION
                )
              }
              Else
              {
                If(OPCI)
                {
                  Return(Buffer(0x04)
                  {
                    0x01, 0x00, 0x00, 0x0C
                  })
                }
              }
            }
          }
          If(LEqual(Arg2, One))
          {
            Name(TEMP, Buffer(0x04)
            {
              0x00, 0x00, 0x00, 0x00
            })
            CreateDWordField(TEMP, Zero, STS0)
            If(SGCI)
            {
              Or(STS0, 0x0B0000BF, STS0)
              Or(STS0, ShiftLeft(ASL_IGPU_SCOPE.SGNC, 0x08, ASL_IGPU_SCOPE.SGNC), STS0)
            }
            Else
            {
              Or(STS0, Zero, STS0)
            }
            Return(TEMP)
          }
          If(LEqual(Arg2, 0x02))
          {
            Name(TMP1, Buffer(0x04)
            {
              0x00, 0x00, 0x00, 0x00
            })
            CreateDWordField(TMP1, Zero, STS1)
            ToInteger(Arg3, Local0)
            And(Local0, 0x1F, Local0)
            If(And(Local0, 0x10))
            {
              And(Local0, 0x0F, Local0)
              Store(Local0, ASL_IGPU_SCOPE.GPSS)
              Notify(ASL_IGPU_SCOPE, 0xD9)
              Notify(ASL_PCI_SCOPE.WMI1, 0xD9)
            }
            Else
            {
              And(Local0, 0x0F, Local0)
              If(LEqual(ASL_IGPU_SCOPE.GPPO, One))
              {
                Store(ASL_IGPU_SCOPE.GPSS, Local0)
                Or(Local0, 0x10, Local0)
                Store(Zero, ASL_IGPU_SCOPE.GPPO)
              }
            }
            Or(STS1, Local0, STS1)
            Return(TMP1)
          }
          If(LEqual(Arg2, 0x03))
          {
            Name(TMP2, Buffer(0x04)
            {
              0x00, 0x00, 0x00, 0x00
            })
            CreateDWordField(TMP2, Zero, STS2)
            ToInteger(Arg3, Local0)
            And(Local0, 0x03, Local0)
            If(LEqual(Local0, Zero))
            {
              ASL_DGPU_SCOPE.SGST()
            }
            If(LEqual(Local0, One))
            {
              ASL_PCI_SCOPE.PGON(Zero)
            }
            If(LEqual(Local0, 0x02))
            {
              ASL_PCI_SCOPE.PGOF(Zero)
            }
            If(LEqual(ASL_DGPU_SCOPE.SGST(), 0x0F))
            {
              Or(STS2, One, STS2)
            }
            Return(TMP2)
          }
          If(LEqual(Arg2, 0x04))
          {
            Name(TMP3, Buffer(0x04)
            {
              0x00, 0x00, 0x00, 0x00
            })
            CreateDWordField(TMP3, Zero, STS3)
            ToInteger(Arg3, Local0)
            Store(Local0, Local1)
            ShiftRight(Local0, 0x10, Local0)
            And(Local0, One, ASL_IGPU_SCOPE.USPM)
            ShiftRight(Local1, 0x0D, Local1)
            And(Local1, 0x03, Local1)
            If(LNotEqual(Local1, ASL_IGPU_SCOPE.GPSP))
            {
              If(LEqual(ASL_IGPU_SCOPE.USPM, One))
              {
                Store(Local1, ASL_IGPU_SCOPE.GPSP)
              }
              Else
              {
                Store(ASL_IGPU_SCOPE.GPSP, Local1)
                Or(STS3, 0x8000, STS3)
              }
            }
            Or(STS3, ShiftLeft(Local1, 0x0D), STS3)
            Return(TMP3)
          }
          If(LEqual(Arg2, 0x05))
          {
            Name(TMP4, Buffer(0x04)
            {
              0x00, 0x00, 0x00, 0x00
            })
            CreateDWordField(TMP4, Zero, STS4)
            ToInteger(Arg3, Local0)
            If(And(Local0, 0x80000000))
            {
              Store(And(ShiftRight(Local0, 0x19), 0x1F), ASL_IGPU_SCOPE.TLSN)
              If(And(Local0, 0x40000000))
              {
                Store(One, ASL_IGPU_SCOPE.DOSF)
              }
            }
            If(And(Local0, 0x01000000))
            {
              Store(And(ShiftRight(Local0, 0x0C), 0x0FFF), ASL_IGPU_SCOPE.GACD)
              Store(And(Local0, 0x0FFF), ASL_IGPU_SCOPE.GATD)
              Store(ASL_IGPU_SCOPE.CTOI(ASL_IGPU_SCOPE.GACD), ASL_IGPU_SCOPE.TLSN)
              Increment(ASL_IGPU_SCOPE.TLSN)
              If(LGreater(ASL_IGPU_SCOPE.TLSN, 0x0D))
              {
                Store(One, ASL_IGPU_SCOPE.TLSN)
              }
              ASL_IGPU_SCOPE.SNXD(ASL_IGPU_SCOPE.TLSN)
            }
            Or(STS4, ShiftLeft(ASL_IGPU_SCOPE.DHPE, 0x15), STS4)
            Or(STS4, ShiftLeft(ASL_IGPU_SCOPE.DHPS, 0x14), STS4)
            Or(STS4, ShiftLeft(ASL_IGPU_SCOPE.TLSN, 0x08), STS4)
            Or(STS4, ShiftLeft(ASL_IGPU_SCOPE.DKST, 0x05), STS4)
            Or(STS4, ShiftLeft(ASL_IGPU_SCOPE.LDES, 0x04), STS4)
            Or(STS4, ASL_IGPU_SCOPE.DACE, STS4)
            Store(Zero, ASL_IGPU_SCOPE.LDES)
            Store(Zero, ASL_IGPU_SCOPE.DHPS)
            Store(Zero, ASL_IGPU_SCOPE.DHPE)
            Store(Zero, ASL_IGPU_SCOPE.DACE)
            Return(TMP4)
          }
          If(LEqual(Arg2, 0x06))
          {
            Return(ASL_IGPU_SCOPE.TLPK)
          }
          If(LEqual(Arg2, 0x10))
          {
            CreateWordField(Arg3, 0x02, USRG)
            Name(OPVK, Buffer(0x96)
            {
              0xE4, 0x57, 0x31, 0x0D, 0xD1, 0x7D, 0x49, 0x60, 
              0x4B, 0x56, 0x96, 0x00, 0x00, 0x00, 0x01, 0x00, 
              0x31, 0x35, 0x36, 0x32, 0x37, 0x33, 0x34, 0x36, 
              0x38, 0x37, 0x33, 0x39, 0x47, 0x65, 0x6E, 0x75, 
              0x69, 0x6E, 0x65, 0x20, 0x4E, 0x56, 0x49, 0x44, 
              0x49, 0x41, 0x20, 0x43, 0x65, 0x72, 0x74, 0x69, 
              0x66, 0x69, 0x65, 0x64, 0x20, 0x4F, 0x70, 0x74, 
              0x69, 0x6D, 0x75, 0x73, 0x20, 0x52, 0x65, 0x61, 
              0x64, 0x79, 0x20, 0x4D, 0x6F, 0x74, 0x68, 0x65, 
              0x72, 0x62, 0x6F, 0x61, 0x72, 0x64, 0x20, 0x2D, 
              0x20, 0x43, 0x6F, 0x70, 0x79, 0x72, 0x69, 0x67, 
              0x68, 0x74, 0x20, 0x32, 0x30, 0x31, 0x31, 0x20, 
              0x4E, 0x56, 0x49, 0x44, 0x49, 0x41, 0x20, 0x43, 
              0x6F, 0x72, 0x70, 0x6F, 0x72, 0x61, 0x74, 0x69, 
              0x6F, 0x6E, 0x20, 0x41, 0x6C, 0x6C, 0x20, 0x52, 
              0x69, 0x67, 0x68, 0x74, 0x73, 0x20, 0x52, 0x65, 
              0x73, 0x65, 0x72, 0x76, 0x65, 0x64, 0x2D, 0x31, 
              0x30, 0x33, 0x37, 0x35, 0x36, 0x33, 0x38, 0x35, 
              0x36, 0x35, 0x32, 0x28, 0x52, 0x29
            })
            If(LEqual(USRG, 0x564B))
            {
              Return(OPVK)
            }
            Return(Zero)
          }
          If(LEqual(Arg2, 0x11))
          {
            Return(Zero)
          }
          If(LEqual(Arg2, 0x12))
          {
            Return(Package(10)
            {
              0xD0, 
              ToUUID("921A2F40-0DC4-402D-AC18-B48444EF9ED2"), 
              0xD9, 
              ToUUID("C12AD361-9FA9-4C74-901F-95CB0945CF3E"), 
              0xDB, 
              ToUUID("42848006-8886-490E-8C72-2BDCA93A8A09"), 
              0xEF, 
              ToUUID("B3E485D2-3CC1-4B54-8F31-77BA2FDC9EBE"), 
              0xF0, 
              ToUUID("360D6FB6-1D4E-4FA6-B848-1BE33DD8EC7B")
            })
          }
          If(LEqual(Arg2, 0x1A))
          {
            CreateField(Arg3,0x18,0x02,OMPR)
            CreateField(Arg3,Zero,One,FLCH)
            CreateField(Arg3,One,One,DVSR)
            CreateField(Arg3,0x02,One,DVSC)
            If(ToInteger(FLCH))
            {
              Store(OMPR, ASL_DGPU_SCOPE.OPCE)
            }
            Store(Buffer(0x04)
            {
              0x00, 0x00, 0x00, 0x00
            }, Local0)
            CreateField(Local0,Zero,One,OPEN)
            CreateField(Local0,0x03,0x02,CGCS)
            CreateField(Local0,0x06,One,SHPC)
            CreateField(Local0,0x08,One,SNSR)
            CreateField(Local0,0x18,0x03,DGPC)
            CreateField(Local0,0x1B,0x02,HDAC)
            Store(One, OPEN)
            Store(One, SHPC)
            Store(0x03, HDAC)
            Store(One, DGPC)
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
            If(LNotEqual(ASL_DGPU_SCOPE.SGST(), Zero))
            {
              Store(0x03, CGCS)
            }
            Return(Local0)
          }
          If(LEqual(Arg2, 0x1B))
          {
            CreateField(Arg3,Zero,One,OACC)
            CreateField(Arg3,One,One,UOAC)
            CreateField(Arg3,0x02,0x08,OPDA)
            CreateField(Arg3,0x0A,One,OPDE)
            Store(Zero, Local1)
            Store(Zero, BUFF)
            If(ToInteger(UOAC))
            {
              If(ToInteger(OACC))
              {
                Store(One, BUFF)
              }
              Store(BUFF, HGFL)
            }
            Store(HGFL, Local1)
            Return(Local1)
          }
          Return(0x80000002)
        }
        Return(0x80000001)
      }
      Name(GSDR, Buffer(0xA1)
      {
        0x57, 0x74, 0xDC, 0x86, 0x75, 0x84, 0xEC, 0xE7, 
        0x52, 0x44, 0xA1, 0x00, 0x00, 0x00, 0x00, 0x01, 
        0x00, 0x00, 0x00, 0x00, 0xDE, 0x10, 0x00, 0x00, 
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
        0x09, 0x00, 0x00, 0x00, 0x00, 0x00, 0x34, 0x00, 
        0x00, 0x00, 0x01, 0x00, 0x47, 0x00, 0x00, 0x00, 
        0x02, 0x00, 0x45, 0x00, 0x00, 0x00, 0x03, 0x00, 
        0x51, 0x00, 0x00, 0x00, 0x04, 0x00, 0x4F, 0x00, 
        0x00, 0x00, 0x05, 0x00, 0x4D, 0x00, 0x00, 0x00, 
        0x06, 0x00, 0x4B, 0x00, 0x00, 0x00, 0x07, 0x00, 
        0x49, 0x00, 0x00, 0x00, 0x08, 0x00, 0x47, 0x00, 
        0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0xD9, 0x1C, 
        0x04, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 
        0x41, 0x5D, 0xC9, 0x00, 0x01, 0x24, 0x2E, 0x00, 
        0x02, 0x00, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x01, 
        0x00, 0x00, 0x00, 0xD9, 0x1C, 0x04, 0x00, 0x00, 
        0x00, 0x01, 0x00, 0x00, 0x00, 0x60, 0x68, 0x9E, 
        0x35, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 
        0x00
      })
      Method(NBCI, 4, Serialized)
      {
        Name(_T_0, Zero)
        If(LNotEqual(Arg1, 0x0102))
        {
          Return(0x80000002)
        }
        If(LEqual(Arg2, Zero))
        {
          Return(Buffer(0x04)
          {
            0x01, 0x00, 0x01, 0x00
          })
        }
        If(LEqual(Arg2, One))
        {
          Name(TEMP, Buffer(0x04)
          {
            0x00, 0x00, 0x00, 0x00
          })
          CreateDWordField(TEMP, Zero, STS0)
          Or(STS0, Zero, STS0)
          Return(TEMP)
        }
        If(LEqual(Arg2, 0x10))
        {
          CreateWordField(Arg3, 0x02, BFF0)
          If(LEqual(BFF0, 0x564B))
          {
          }
        }
        If(LEqual(BFF0, 0x4452))
        {
          Return(GSDR)
        }
        If(LEqual(Arg2, 0x14))
        {
          Return(Package(32)
          {
            0x8001A420, 0x0200, Zero, Zero, 0x05, One, 0xC8, 0x32, 0x03E8, 0x0B,
            0x32, 0x64, 0x96, 0xC8, 0x012C, 0x0190, 0x01FE, 0x0276, 0x02F8, 0x0366,
            0x03E8, Zero, 0x64, 0xC8, 0x012C, 0x0190, 0x01F4, 0x0258, 0x02BC,
            0x0320, 0x0384, 0x03E8
          })
        } 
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
  
  } // end ASL_IGPU_SCOPE scope

  //***********************************************************************
  //*                                                                     *
  //*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
  //*                                                                     *
  //*      All rights reserved. Subject to AMI licensing agreement.       *
  //*                                                                     *
  //***********************************************************************
  External(ASL_PEG_SCOPE.LREN)
  External(ASL_PEG_SCOPE.PEGP.LTRE)
  External(ASL_PEG_SCOPE.CEDR)
  External(ASL_PCI_SCOPE.P0LS)
  External(\_SB.GGIV, MethodObj)
  External(ASL_PEG_SCOPE.TGPC, IntObj)
  External(ASL_PEG_SCOPE.DGCX, IntObj)
  External(ASL_PEG_SCOPE.TDGC, IntObj)
  External(ASL_PCI_SCOPE.RTDS, MethodObj)
  External(ASL_PCI_SCOPE.RTEN, MethodObj)
  External(\_SB.GGOV, MethodObj)
  
  #define JT_REVISION_ID        0x00000200               // Revision number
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
      Store (ASL_PEG_SCOPE.LREN, ASL_PEG_SCOPE.PEGP.LTRE)
      ASL_PCI_SCOPE.RTDS(0x00) // Enter L2 for root port (assume PEG0)
      Sleep(0x0A)
      ASL_PCI_SCOPE.HGPO(SGGP, HRE0, HRG0, HRA0, 1) // Assert PEX_RST for RTD3 GC6 entry
      
    }
     Method(GC6O, 0, Serialized)
     {
      Store("<<< GC6O >>>", Debug)
      ASL_PCI_SCOPE.HGPO(SGGP, HRE0, HRG0, HRA0, 0) // De - assert PEX_RST for RTD3 GC6 entry
      Sleep(0x0A)
      ASL_PCI_SCOPE.RTEN(0x00) // Enter L0 for root port (assume PEG0)
      Or(ASL_PEG_SCOPE.CMDR, 0x4, ASL_PEG_SCOPE.CMDR)   // Bus Master Enable
      Store (ASL_PEG_SCOPE.PEGP.LTRE, ASL_PEG_SCOPE.LREN)
      Store (One, ASL_PEG_SCOPE.CEDR)
     }
  
  
       Method (NVJT, 4, NotSerialized)
      {
  
          Store("------- NV JT DSM --------", Debug)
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
              Store("JT fun0 JT_FUNC_SUPPORT", Debug)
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
  
                  Store("JT fun1 JT_FUNC_CAPS", Debug)
                  Name(JTCA, Buffer(0x4)
                  {
              0x00
                  })
          CreateField(JTCA,Zero,One,JTEN)
          CreateField(JTCA,One,0x02,SREN)
          CreateField(JTCA,0x03,0x02,PLPR)
          CreateField(JTCA,0x05,One,SRPR)
          CreateField(JTCA,0x06,0x02,FBPR)
          CreateField(JTCA,0x08,0x02,GUPR)
          CreateField(JTCA,0x0A,One,GC6R)
          CreateField(JTCA,0x0B,One,PTRH)
          CreateField(JTCA,0x0D,One,MHYB)
          CreateField(JTCA,0x0E,One,RPCL)
          CreateField(JTCA,0x0F,0x02,GC6V)
          CreateField(JTCA,0x11,One,GEIS)
          CreateField(JTCA,0x12,One,GSWS)
          CreateField(JTCA,0x14,0x0C,JTRV)
          Store(One, JTEN)     // JT enable
          Store(0, GC6R)     // GC6 integrated ROM
          Store(One, MHYB)
          Store(One, RPCL)
          Store(One, SREN)
          Store(Zero, FBPR)
          Store(One, MHYB)
          Store(0x02, GC6V)
          Store(JT_REVISION_ID, JTRV)  // JT rev
  
                  Return(JTCA)
              }
              //
              // Function 2:  
              //
            case(0x00000002)
          {
                  Store("JT fun2 JT_FUNC_POLICYSELECT", Debug)
                  return(0x80000002)
          }
              //
              // Function 3:  
              //
            case(0x00000003)
          {
                  Store("JT fun3 JT_FUNC_POWERCONTROL", Debug)
                  CreateField(Arg3,Zero,0x03,GUPC)
                  CreateField(Arg3,0x04,One,PLPC)
                  CreateField(Arg3,0x07,One,ECOC)
                  CreateField(Arg3,0x0E,0x02,DFGC)
                  CreateField(Arg3,0x10,0x03,GPCX)
                  Store(Arg3, ASL_PEG_SCOPE.TGPC)
                  //
                  // This's the error handle for the following MSHybrid GC6 cases
                  // 1. TDGC be cleared if driver call _GSS during GC6I --> GC6O. 
                  //    The Driver _DSM input : GUPC = 0, DFGC = 0
                  // 2. OS send the power-on IRP before the deferred GC6 entry be called. We added the WAR which is clearing the deferred immediately when driver request DFGC = 2 via the GC6 _DSM (original, we clear it when GC6O be executed).  
                  //    The Driver _DSM input : GUPC = 0, DFGC = 2
                  //
          If (LOr (LNotEqual (ToInteger (GUPC), Zero), LNotEqual (ToInteger (DFGC), Zero)))
          {
              Store (ToInteger (DFGC), TDGC)
              Store (ToInteger (GPCX), DGCX)                  
          }
          Name(JTPC, Buffer(0x04)
          {
            0x00
          })
          CreateField(JTPC,0x00,3,GUPS)
          CreateField(JTPC,0x03,1,GPWO)     // dGPU Power status 
          CreateField(JTPC,0x07,1,PLST)
          If(LNotEqual(ToInteger(DFGC), Zero))
          {
            Store(One, GPWO)
            Store(One, GUPS)
            Return(JTPC)
          }
          If(LEqual(ToInteger(GUPC), One))           // EGNS 
          {
            GC6I()
            Store(One, PLST)
            Store(Zero, GUPS)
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
              Store(Zero, GUPS)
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
                Store(One, GPWO)
                Store(One, GUPS)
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
                  Store(One, GPWO)
                  Store(One, GUPS)
                }
                Else
                {
                          Store("<<< GETS >>>", Debug)                        
                          If(LEqual(\_SB.GGOV(ASL_GPIO_dGPU_HOLD_RST), One))
                          {
                            Store("<<< GETS() return 0x1 >>>", Debug)
                            Store(One, GPWO)
                            Store(One, GUPS)
                          }
                          Else
                          {
                            Store("<<< GETS() return 0x3 >>>", Debug)
                            Store(Zero, GPWO)
                            Store(0x03, GUPS)
                          }
                }
              }
            }
          }
          Return(JTPC)
          }
              //
              // Function 4:  
              //
            case(JT_FUNC_PLATPOLICY)
          {
                  Store("   JT fun4 JT_FUNC_PLATPOLICY", Debug)
                  CreateField (Arg3, 2, 1, PAUD)      // AUD : Azalia Audio Device
                  CreateField (Arg3, 3, 1, PADM)      // ADM : Audio Disable Mask
                  CreateField (Arg3, 4, 4, PDGS)      // DGS : Driver expected State Mask
                      
                  Store(Zero, Local0)
                      
                  ShiftLeft(ASL_PEG_SCOPE.PEGP.NHDA, 0x02, Local0)   // Returns the currnet status of the audio device
                  Return (Local0)        
          }
          } // end of switch
  
          Return(0x80000002)
      } // end NVJT
  } // end ASL_DGPU_SCOPE scope

  //***********************************************************************
  //*                                                                     *
  //*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
  //*                                                                     *
  //*      All rights reserved. Subject to AMI licensing agreement.       *
  //*                                                                     *
  //***********************************************************************
  #define GPS_REVISION_ID        0x00000100               // Revision number
  #define GPS_ERROR_SUCCESS      0x00000000               // Generic Success
  #define GPS_ERROR_UNSPECIFIED  0x00000001               // Generic unspecified error code
  #define GPS_ERROR_UNSUPPORTED  0x00000002               // Sub-Function not supported
  
  #define GPS_FUNC_SUPPORT       0x00000000               // Bit list of supported functions
  #define GPS_FUNC_GETCALLBACKS  0x00000013               // Get system requested callback
  #define GPS_FUNC_PCONTROL  0x0000001C               // Get system requested callback
  #define GPS_FUNC_PSHARESTATUS  0x00000020               // Get system requested Power Steering Setting
  #define GPS_FUNC_PSHAREPARAMS  0x0000002A               // Get sensor information and capabilities
  
  Scope (ASL_DGPU_SCOPE)
  {
  
          Name(NLIM, Zero)                                // System parameter limit update
                                                          // 0: No new limits
                                                          // 1: System requesting new limits (GPU Boost will call GPS_FUNC_PSHAREPARAMS)
  
          Name(PSLS, Zero)                                // Power supply limit support
                                                          // 0: Basic AC/battery mode control only (default)
                                                          // 1: System uses both a GPIO and ACPI notification codes to set multiple GPU power limits (to support handling power supply overdraw events)
          Name(CTGP, Zero)                                // OEM_customize // Current GPU user opt-in configurable TGP mode status 
                                                          // 0: GPU user opt-in configurable TGP mode disabled
                                                          // 1: GPU user opt-in configurable TGP mode enabled                                                        
                                                          
          Name(VPSC, One)                                 // Sample flag for GPS_FUNC_PCONTROL, IBV_customize/OEM_customize can change the mechanism per design
          
          Name(GPSP, Buffer(0x24) {})
          CreateDWordField(GPSP, 0, RETN)
          CreateDWordField(GPSP, 4, VRV1)
          CreateDWordField(GPSP, 8, TGPU)
          CreateDWordField(GPSP, 12, PDTS)
          CreateDWordField(GPSP, 16, SFAN)
          CreateDWordField(GPSP, 20, SKNT)
          CreateDWordField(GPSP, 24, CPUE)
          CreateDWordField(GPSP, 28, TMP1)
          CreateDWordField(GPSP, 32, TMP2)
  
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
                              ASL_GPSv3_SUPPORT_FUNCTION
                          )
              }
              //
              // Function 19: GPS_FUNC_GETCALLBACKS, 
              //
  	        case(GPS_FUNC_GETCALLBACKS)
      		{
                  Store("GPS fun 19", Debug)
                  CreateDWordField(Arg3, Zero, TEMP)
                  If (LEqual(TEMP, Zero))                   // first call , sbios need set which event had callback.
                  {
                      Return(0x4)
                  }
                  And(TEMP, 0x0F, TEMP)                   // just mask bit 0-bit 3                            
                  If(LEqual(TEMP, 0x04))                  // bit 2 just for power state transition
                  {                          
                      // IBV_customize: EC flag. Need to release GPIO12                 
                      // Below is a sample code, customer needs further port it by its board's design.
                      // Store(0x2 ,\_ SB.PCI0.LPCB.H_EC.GPUP) 
                      Return(Arg3)
                  }
      		}
              //
              // Function 28: GPS_FUNC_PCONTROL, 
              //
              case(GPS_FUNC_PCONTROL)
              {
                  Store("   GPS fun 28", Debug)
                  CreateField(Arg3, Zero, 0x04, RTFS)
                  CreateField(Arg3, 0x08, 0x08, VPS0)
                  CreateField(Arg3, 0x24, 0x08, VPS1)
                  If(LEqual(ToInteger(RTFS), Zero))       //Responding to SBIOS event (GPS_NOTIFY_PCONTROL)
                  {
                      Store(0x02, Local0)                 //Request type=2; SBIOS request to set new vP-state
                      If(LEqual(VPSC, Zero))              //IBV_customize/OEM_customize, customer can change the mechanism per design
                      {
                          Or(0x0600, Local0, Local0)      //example to set max vP-state=6
                      }
                      Else
                      {
                          Or(Zero, Local0, Local0)        //example to set max vP-state=0
                      }
                      Return(Local0)
                  }
                  Else
                  {
                      If(LEqual(ToInteger(RTFS), 0x02))   //Responding to SBIOS request to set new vP-state
                      {               
                          Return(Zero)                    //After new vP-state set, driver will callback here
                      }
                  }
              
               }    		
              //
              // Function 32: GPS_FUNC_PSHARESTATUS, 
              //
  	        case(GPS_FUNC_PSHARESTATUS)
      		{
                  Store("GPS fun 32", Debug)
  
                  Name(RET1, Zero)                          //Notify dGPU 0xC0 then driver will query this sub-function
                  CreateBitField(Arg3, 2, SPBI)           //SMBPBI (SMBUS to GPU postbox registers) interface support (GPU side)
  
                  If (NLIM)
                  {
                      Or(RET1, 0x00000001, RET1)          // System requesting new limits
                  }
                  
                  If (PSLS)
                  {
                      Or(RET1, 0x00000002, RET1)          // System uses both a GPIO and ACPI notification codes to set multiple GPU power limits
                  }
                  
                  If (CTGP)
                  {
                      Or(RET1, 0x00400000, RET1)          // GPU user opt-in configurable TGP mode enabled.
                  }
  
                  Return(RET1)
      		}
  
              //
              // Function 42: GPS_FUNC_PSHAREPARAMS, Get Power Steering platform parameters
              //
  	        case(GPS_FUNC_PSHAREPARAMS)
      		{
                  Store("GPS fun 42", Debug)
  
                  CreateField    (Arg3,  0, 4, PSH0)
                  CreateBitField (Arg3,  8,    GPUT)
                  Store(0x00010000, VRV1)
                  Switch (ToInteger(PSH0))
                  {
                      Case(0)
                      {
                          Return(GPSP)
                      }
                      Case(1)
                      {
                          Store(0x00000100, RETN)
                          Or(RETN, ToInteger(PSH0), RETN)
                          Return(GPSP)
                      }
                      Case(2)
                      {
                          Store(0x102, RETN)              // [3:0]=2:Request system to provide current system requested limits.  [8] to limit GPU target temperature
                          Store(0x00000000, TGPU)         // The GPU Target Temperature must in range of "Product Specification". Set 'Zero' if no specific limit
                          Return(GPSP)
                      }
                  }                  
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
  

  //***********************************************************************
  //*                                                                     *
  //*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
  //*                                                                     *
  //*      All rights reserved. Subject to AMI licensing agreement.       *
  //*                                                                     *
  //***********************************************************************
  
      Scope (\_SB)
      {
          Device (NPCF)
          {
              Name (_HID, "NVDA0820")         // ACPI HW ID for NVPCF
              Name (_UID, "NPCF")
              Method (_DIS) {}                // _DIS: Method to disable PCF device
              Method (_DSM, 4, Serialized)
              {
                  // NVPCF_DSM_GUID =  36b49710-2483-11e7-9598-0800200c9a66
                  If(LEqual(Arg0, ToUUID("36b49710-2483-11e7-9598-0800200c9a66")))
                  {
                      Return (NPCF(Arg0, Arg1, Arg2, Arg3))
                  }
              }
              Method (NPCF, 4, Serialized)
              {
                  Store("------- NVPCF DSM --------", Debug)
                  If (LNotEqual(ToInteger(Arg1), 0x100))   // Revision check
                  {
                      Return(0x80000001)
                  }
                  Switch(ToInteger(Arg2))
                  {
                      //
                      // NVPCF_FUNC_GET_SUPPORTED
                      //
                      Case(0x0)
                      {
                          // sub-func: 0/1 supported
                          Store("   NVPCF sub-func#0", Debug)
                          Return (Buffer() {0x07, 0x00, 0x00, 0x00})  // sub-func#0,1,2 supported
                      }
                      //
                      // NVPCF_FUNC_GET_STATIC_CONFIG_TABLES
                      //
                      Case(0x1)
                      {
                          Store("   NVPCF sub-func#1", Debug)
                          //OEM_customize
                          Return (Buffer() {
                                           // Device header
                                           0x10,0x04,0x09,0x02,
                                           // Device object entry 0
                                           0x01,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
                                           // Device object entry 1
                                           0x02,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
                                           // Topology header
                                           0x10,0x04,0x05,0x05,
                                           // Topology object entry 0
                                           0x01,0x00,0x00,0x00,0x00,
                                           // Topology object entry 1
                                           0x02,0x01,0x00,0x00,0x00,
                                           // Topology object entry 2
                                           0x02,0x01,0x01,0x00,0x00,
                                           // Topology object entry 3
                                           0x02,0x01,0x02,0x00,0x00,
                                           // Topology object entry 4
                                           0x02,0x01,0x03,0x00,0x00,
                                           // Controller header
                                           0x10,0x06,0x23,0x01,
                                           0x64,0x00,
                                           // Controller object entry 0
                                           0x01,
                                           0x01,0x00,
                                           0x00,0xE8,0x00,0x00,
                                           0x01,0x02,0x03,0x04,
                                           0x00,0x00,0x00,0x00,
                                           0x2D,0x00,0x23,0x00,
                                           0x00,0xFF,0xFF,0xFF,
                                           0xFF,0xFF,0xFF,0xFF,
                                           0x66,0x0E,0x00,0x10,
                                           0x00,0x00,0x00,0x00,
                                           // Single byte checksum value
                                           0x4E
                          })
                      }
                      //
                      // NVPCF_FUNC_UPDATE_DYNAMIC_PARAMS
                      //
                      Case(0x2)
                      {
                          Store("   NVPCF sub-func#2", Debug)
                          Return (Buffer() {
                                           // Dynamic Params Table Header
                                           0x10,0x04,0x01,0x00,
                                           // Dynamic Params Table Entries
                                           0x01,0x00,0x00,0x00
                                           })
                      }
                  }
                  Return (0x80000002)
              }
          }
      }


  

} // end SSDT   
