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