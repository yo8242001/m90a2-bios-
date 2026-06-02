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
  #include <NVGC6Elink.asl>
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
