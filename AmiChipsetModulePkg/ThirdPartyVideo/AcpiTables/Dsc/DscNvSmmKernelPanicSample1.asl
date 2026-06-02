//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
External(\_SB.GGIV, MethodObj)
External(ASL_PEG_SCOPE.PRBN, IntObj)
External(ASL_PEG_SCOPE.LREN, IntObj)
External(ASL_PEG_SCOPE.CEDR, IntObj)
External(ASL_PEG_SCOPE.PEGP.LTRE, IntObj)
External(ASL_PCI_SCOPE.RTDS, MethodObj)
External(ASL_PCI_SCOPE.RTEN, MethodObj)

    
    Scope (ASL_PEG_SCOPE.PEGP)
    {
        

        // NVIDIA NVJT related start
        Method (NVJT, 4, SERIALIZED)
        {
            Store("------- NV JT DSM --------", Debug)
            If (LLess(Arg1, 0x100))
            {
                Return(0x80000001)
            }
            Switch (ToInteger (Arg2))
            {
                case (Zero)
                {
                    //
                    // JT support function
                    // Sub-Functions 0,1,3,4,5 are supported
                    //
                    Store("JT fun0 JT_FUNC_SUPPORT", Debug)
                    Return (Buffer(4) {0x7B, 0x00, 0x00, 0x00})
                }
                case (One)
                {
                    Store("JT fun1 JT_FUNC_CAPS", Debug)
                    Name (JTCA, Buffer(4) {0x00})
                    CreateField (JTCA, 0,  1,  JTEN) // JT Enable
                    CreateField (JTCA, 1,  2,  SREN) // NVSR Enable
                    CreateField (JTCA, 3,  2,  PLPR) // Panel Power Rail
                    CreateField (JTCA, 5,  1,  SRPR) // Self-Refresh Controller Power Rail
                    CreateField (JTCA, 6,  2,  FBPR) // FB Power Rail
                    CreateField (JTCA, 8,  2,  GUPR) // GPU Power Rail
                    CreateField (JTCA, 10, 1,  GC6R) // GC6 ROM
                    CreateField (JTCA, 11, 1,  PTRH) // Panic Trap Handler
                    CreateField (JTCA, 13, 1,  MHYB) // MS Hybrid supported
                    CreateField (JTCA, 14, 1,  RPCL) // Root Port control
                    CreateField (JTCA, 15, 2,  GC6V) // GC6 Version
                    CreateField (JTCA, 17, 1,  GEIS) // GC6 Exit ISR Support flag
                    CreateField (JTCA, 18, 1,  GSWS) // GC6 Self Wakeup Support
                    CreateField (JTCA, 20, 12, JTRV) // JT Revision

                    Store (0x1,  JTEN)
                    Store (0x0,  GC6R)      // IBV_customize/OEM_customize: 0: External SPI ROM; 1: Integrated ROM
                    Store (0x1,  RPCL)      // Supports fine grain Root Port Control PLON, PRPC
                    Store (0x1,  SREN)      // 1 = NVSR Disabled.
                    Store (0x0,  FBPR)
                    Store (0x1,  MHYB)      // IBV_customize/OEM_customize: 0: discrete NVSR support, 1: MShybrid
                                                    // Supports deferred GC6Enter/Exit in _PSx/_PRx, as per DFGC bits
                    
                    Store (0x02, GC6V) // Support GC6-R
                    Store (0x200, JTRV)
                    
                    Return (JTCA)
                }
                case (0x02)
                {
                    Store("JT fun2 JT_FUNC_POLICYSELECT", Debug)
                    Return (0x80000002)
                }
                case (0x03)
                {
                    Store("JT fun3 JT_FUNC_POWERCONTROL", Debug)
                    CreateField (Arg3, 0x00, 0x03, GUPC)    // GPU Power Control
                    CreateField (Arg3, 0x04, 0x01, PLPC)    // Panel Power Control
                    CreateField (Arg3, 0x07, 0x01, ECOC)    // Notify on complete
                    CreateField (Arg3, 0x0E, 0x02, DFGC)    // Defer GC6 Enter/Exit until D3-Cold
                    CreateField (Arg3, 0x10, 0x03, GPCX)    // Deferred GC6 Exit Control
                    Store(Arg3, ASL_PEG_SCOPE.TGPC)

                    If (LOr (LNotEqual (ToInteger (GUPC), Zero), LNotEqual (ToInteger (DFGC), Zero)))
                    {
                        Store(ToInteger(DFGC), ASL_PEG_SCOPE.TDGC)    // Defer GPC & GPCX to be processed when setting Device Power State (D0/D3-Hot/Cold)
                        Store(ToInteger(GPCX), ASL_PEG_SCOPE.DGCX)
                    }   

                    Name (JTPC, Buffer(4) {0x00})
                    CreateField (JTPC, 0, 3, GUPS)      // dGPU Power Status
                    CreateField (JTPC, 3, 1, GPWO)      // dGPU Power OK Status
                    CreateField (JTPC, 7, 1, PLST)      // Panel State

                    If (LNotEqual (ToInteger(DFGC), 0x0))
                    {
                        // dGPU On
                        Store (One, GPWO)
                        Store (One, GUPS) 
                        Return (JTPC)
                    }

                    If (LEqual (ToInteger(GUPC), One))
                    {
                        //
                        // Enter GC6 and no Panel Self-Refresh
                        // Panel is powered down with GPU
                        //
                        GC6I () // dGPU enter GC6 entry
                        // Panel Status is powered off
                        Store (One, PLST)
                        // dGPU Status is Completely Off
                        Store (Zero, GUPS) 
                    }
                    ElseIf (LEqual (ToInteger(GUPC), 0x02))
                    {
                        //
                        // Enter GC6 and stay in Panel Self-Refresh
                        // Panel and FB remain powered while GPU is shutdown
                        //
                        GC6I () // dGPU through EC enter GC6
                        // Panel remains powered while GPU is in GC6
                        If (LEqual (ToInteger(PLPC), Zero)) 
                        {
                            // Panel Status is powered on
                            Store (Zero, PLST)
                        }
                        // GC6 (dGPU off w/FB_CLAMP assert)
                        Store (Zero, GUPS) 
                    }
                    ElseIf (LEqual (ToInteger(GUPC), 0x03))
                    {
                        //
                        // Exit GC6 and exit Self-Refresh
                        // GPU is powered on, modeset and link train, GPU drives FB to the screen
                        //
                        GC6O () // dGPU through EC exit GC6

                        If (LNotEqual (ToInteger(PLPC), 0x00)) // Panel remains powered while GPU is in GC6
                        {
                            // Panel is powered on
                            Store (Zero, PLST) 
                        }
                        // dGPU On
                        Store (One, GPWO)
                        Store (One, GUPS)
                    }
                    ElseIf (LEqual (ToInteger(GUPC), 0x04))
                    {
                        //
                        // Exit GC6 but remain in Self-Refresh
                        // GPU is powered on, modeset and link train, SRC continues to drive the screen
                        //
                        //
                        // According section 1.5, SBIOS turn-on the dGPU and let dGPU to control SRC.
                        // 
                        GC6O () // dGPU through EC exit GC6

                        If (LNotEqual (ToInteger(PLPC), Zero)) // Panel remains powered while GPU is in GC6
                        {
                            // Panel is powered on
                            Store (0, PLST)
                        }
                        // dGPU On
                        Store (One, GPWO)
                        Store (One, GUPS)
                    }
                    Else
                    {
                        //
                        // Get the current GPU GCx Sleep Status
                        //
                        Store("<<< GETS >>>", Debug)
                        If(LEqual(\_SB.GGIV (ASL_GPIO_GC6_PGOOD), One))
                        {
                            Store("<<< GETS() return 0x1 >>>", Debug)
                            Store (One, GPWO)
                            Store (One, GUPS)
                        }
                        Else
                        {
                            Store("<<< GETS() return 0x3 >>>", Debug)
                            Store (Zero, GPWO)
                            Store (0x3, GUPS)
                        }
                    }
                    Return (JTPC)
                }
                case (0x04)
                {
                    Store("JT fun4 JT_FUNC_PLATPOLICY", Debug)
                    CreateField (Arg3, 2, 1, PAUD)      // AUD : Azalia Audio Device
                    CreateField (Arg3, 3, 1, PADM)      // ADM : Audio Disable Mask
                    CreateField (Arg3, 4, 4, PDGS)      // DGS : Driver expected State Mask
                    
                    Store(Zero, Local0)                    
                    ShiftLeft(ASL_PEG_SCOPE.PEGP.NHDA, 0x02, Local0)   // Returns the currnet status of the audio device
                    Return (Local0)
                }
            } // end of switch
            Return(0x80000002)
        } // end of NVJT
        
        Method (GC6I, 0, Serialized)
        {
            Store("<<< GC6I >>>", Debug)
            
            Store (ASL_PEG_SCOPE.LREN, ASL_PEG_SCOPE.PEGP.LTRE)
            ASL_PCI_SCOPE.RTDS(0x00) // Enter L2 for root port (assume PEG0)
            Sleep(0x0A)
            ASL_PCI_SCOPE.HGPO(SGGP, HRE0, HRG0, HRA0, 1) // Assert PEX_RST for RTD3 GC6 entry
        }

        Method (GC6O, 0, Serialized)
        {
            Store("<<< GC6O >>>", Debug)
            ASL_PCI_SCOPE.RTEN (0x00)                       // Enter L0 for root port (assume PEG0)
            Sleep (0x0A)            
            ASL_PCI_SCOPE.HGPO(SGGP, HRE0, HRG0, HRA0, 0) // De - assert PEX_RST for RTD3 GC6 entry
            Sleep(One)
            Or(ASL_PEG_SCOPE.CMDR, 0x4, ASL_PEG_SCOPE.CMDR)   // Bus Master Enable
            Store (ASL_PEG_SCOPE.PEGP.LTRE, ASL_PEG_SCOPE.LREN)
            Store (One, ASL_PEG_SCOPE.CEDR)
        }
        // NVIDIA JT related end
    }