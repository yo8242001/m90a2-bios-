//*************************************************************************
//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009 Lenovo Group                   **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                            **
//*************************************************************************
//*************************************************************************
//
// $Header: \LenovoPkg\Universal\WMISwSmi\WMISwSmi.asl $
//
//******************************************************************************
// Revision History
// ----------------
// 1     2013/11/08 10:09 Ivan Gu
// Create WMI module for Lenovo's reques under OS
//******************************************************************************
//2      2020/ 1/03 9:59 Chasen Li
//About the interface for tool use in ASL code :
//CFGWinGUI use OPcode interface to pass the password 
//  opcode store the password in PSTR directly ,and for the first time that Admin 
//  password was needed ,the input password was stored in WPAP , and for the second 
//  time that the current password was needed ,the input password was stored in WPAS
//CFGWin and other tools like .vbs ,use the other interface ,and these kind of 
//  interface  except 'SetBiosPassword 'use CPAS function to store password when execute 
//  action like 'SetBiosSettings'.
//  The password format for SetBiosSettings KINDs , should be like 'pwd ,ascii ,us',
//  This kind of action use CPAS and this version change the buffer from WPAS to WPAP ,
//  now the WPAP only store the password for the privilege , while WPAS only store the current
//  password when modify the password no matter the OPCode or SetBiosPassword.
//  and 'SetBiosPassword' format use SPAS , only for the other tools using SetBiosPassword
//  functions
//******************************************************************************

Device(WMI1)
    {
        // PNP0C14 is Plug and Play ID assigned to WMI mapper
        Name(_HID, EISAID("PNP0C14"))
        Name(_UID, 1)

	Name(WMIO, 0x55aaaa55)    // !!!Don't change this!!!\Default value of ACPI TYPE 4 NVS Memory Base of WMI OpRegion.

    //
    // SMI trap port for S/W SMI
    //
    OperationRegion( SMI1, SystemIO, LSMB, 0x04 )
    Field( SMI1, DwordAcc, NoLock, Preserve ) {
        APM2, 32
    }

    OperationRegion( WMIN, SystemMemory, WMIO, 0x0A )      
    Field( WMIN, AnyAcc, NoLock, Preserve ) {
        CMD7,   8,
        STUS,   8,
        DATA,   64,
    }

// _SL_ Debug CMOS
    OperationRegion( CMOS, SystemIO, 0x70, 0x02 )
    Field( CMOS, ByteAcc, NoLock, Preserve ) {
        CMSX, 8,
        CMSD, 8,
    }
    Method(CMSW, 2) {
        Store(ARG0, CMSX)
        Store(ARG1, CMSD)
    }
// _SL_ Debug CMOS

    //
    // SMI trap port for S/W SMI
    //
    //ZDF DEBUG start
    OperationRegion( IO80, SystemIO, 0x80, 0x01 )
    Field( IO80, ByteAcc, NoLock, Preserve ) {
        DBGP, 8
    }

    OperationRegion( SMI0, SystemIO, LSMB, 0x01 )
    Field( SMI0, ByteAcc, NoLock, Preserve ) {
        APMC, 8
    }

    // Use NVS Area for the parameter passing
    //
    //  *** NOTE ***
    //
    //   This 'MNVS' is the keyword. Don't delete this
    //   operation region definition.
    //
    //

    // NOTE: The following NVS address value will be overwritten by POST code.
    //       You can not debug by AML file with any additional memory.
    //
    // NOTE: If you want to debug AML by loading file image, the following
    //       default address must be set to actual size of the system memory.
    //
 
    OperationRegion( WMIM, SystemMemory, WMIO, WMSZ )              

    //
    // SMI-AML Transfer Data. This is placed in NVS area.
    //
    Field( WMIM, AnyAcc, NoLock, Preserve ) {
        CMD,     8,
        ERR ,   32,
        PAR0,   32,
        PAR1,   32,
        PAR2,   32,
        PAR3,   32,
    }

    //
    // ASL-SMI parameter block in NVS (non-volatile storage)
    //
    Field(WMIM, ByteAcc, NoLock, Preserve) {
        Offset( 0x15 ),
        WITM, 8,       // Item Index
        WSEL, 8,       // Selection Index
      //  WLS0, 8,       // List data 0
      //  WLS1, 8,       // List data 1
      //  WLS2, 8,       // List data 2
      //  WLS3, 8,       // List data 3
      //  WLS4, 8,       // List data 4
      //  WLS5, 8,       // List data 5
      //  INCL, 8,       // record numbers of include item
        
        WENC, 8,       // Encoding (ascii or scancode)
        WKBD, 8,       // Keyboard type (us/fr/gr)
        WPTY, 8,       // Password type
        OPTY, 8,       // Opcode type
        UMTY, 8,       // HDP Password type
        TPTY, 8,       // Tpm type
        WPAS, 1032,    // Password 1 (128 char + null)
        WPNW, 1032,    // New password 1 (128 char + null)
        WPAP, 1032,    // /admin password buff
        BTST, 1032,    // Battery Information
        UMOP, 1032,    // Password 2 (128 char + null)      //OldMhdp
        UMNP, 1032,    // New password 2 (128 char + null)  //NewMhdp
//        BSST, 2048, 
        WSPM, 8,       // Password mode                                 //@WMI16
        WSPS, 8,       // Password state                                //@WMI16
        WSMN, 8,       // Minimum password length                       //@WMI16
        WSMX, 8,       // Maximum password length                       //@WMI16
        WSEN, 8,       // Supported encode                              //@WMI16
        WSKB, 8,       // Supported keyboard type                       //@WMI16
        
//Highlight !!! : the total HDxx size MUST equal to WMISwSmi.h HDPS[]
//-----------------------------------------------------------------------------------------
        HDUP, 32,       //HardDiskUserPasswordState
        HDMP, 32,       //HardDiskMasterPasswordState
        NUPS, 32,       //NvmeUserPasswordState
        NMPS, 32,       //NvmeMasterPasswordState
        
        BSTL, 1032,     //Boot Sequence Type List
        
        BID,  8,        //board id
        RTC0, 8,        //Year
        RTC1, 8,        //Month
        RTC2, 8,        //Day

        RTC3, 8,        //Hour
        RTC4, 8,        //Minute
        RTC5, 8,        //Second

        RTC6, 8,        //User Defined Hour
        RTC7, 8,        //User Defined Minute
        RTC8, 8,        //User Defined Second
	TMCG, 8,
	DTCG, 8,
        UMCG, 8
    }

    //
    // Mutex for SMI Parameter area.
    //
    Mutex( MSMI,7 )

    Mutex( RSMI,7 )

    //
    // SMIK()   Common SMI Call
    //
    //     Return  : Data if exist
    //
    Method(SMIK, 0) {
        Acquire( RSMI, 0xFFFF )         // Start NVS access
        Store( 0x534D01EF, APM2 )    
        Release( RSMI )                 // End of NVS access
    }
    //
    // SMI()   Common SMI Call
    //
    //     Argument: ARG0 - Command ID
    //               ARG1 - Parameter 0
    //               ARG2 - Parameter 1
    //               ARG3 - Parameter 2
    //               ARG4 - Parameter 3
    //
    //     Return  : Data if exist
    //
    Method( SMI, 5 ) {
        Acquire( MSMI, 0xFFFF )        // Start NVS access
        Store( ARG0, CMD )             // Set command ID
        Store( ARG1, PAR0 )            // Set Parameter
        Store( ARG2, PAR1 )
        Store( ARG3, PAR2 )
        Store( ARG4, PAR3 )
        Store( 0xE2, APMC )            // WMISwSmiValue
        While( LEqual( ERR, 1 ) ) {    // Retry if pending error
            Sleep( 100 )
            Store( 0xE2, APMC )        // WMISwSmiValue
        }
        Store( PAR0, Local0 )          //
        Release( MSMI )                // End of NVS access
        Return( Local0 )               // Return data
    }


//-----------------------------------------------------------------------------
//
// Command 0x0E :  WMI service
//
//-----------------------------------------------------------------------------

    //
    // WMIS    WMI related SMI service
    //
    //     Return  : Status
    //
    Method( WMIS, 2 ){
        Return( SMI( 0x10,              // Command : 0x10 - WMI related service
             Arg0,                      // Para0   : Function
             Arg1,                      // Para1   : Instance Index
             0,0
             ) )
    }

//-----------------------------------------------------------------------------
//
// Command 0x0F :  PMON service
//
//-----------------------------------------------------------------------------

    //
    // PMON    PMON debug service
    //
    //     Argument: ARG0 - String for debug message
    //               ARG1 - Value 1 to show
    //               ARG2 - Value 2 to show
    //
    Method( PMON, 3 ){

        Return( SMI( 0x11,              // Command : 0x11 - WMI related service
             Arg1, Arg2, 0, 0
             ) )
    }


        //
        // _WDG evaluates to a data structure that specifies the data
        // blocks supported by the ACPI device.
        //
        Name(_WDG, Buffer() {

            // -------- Data block for Lenovo_BiosSetting
            0x0e, 0x23, 0xf5, 0x51, 0x77, 0x96, 0xcd, 0x46, 0xa1, 0xcf,
            0xc0, 0xb2, 0x3e, 0xe3, 0x4d, 0xb7,
            65, 48,        // Object ID (A0)
            255,           // Instance Count
            0x05,          // Flags WMIACPI_REGFLAG_EXPENSIVE & STRING
            
            // -------- Data block for Lenovo_BatteryInformation
            0x76, 0x37, 0xa0, 0xc3, 0xac, 0x51, 0xaa, 0x49, 0xad, 0x0f,
            0xf2, 0xf7, 0xd6, 0x2c, 0x3f, 0x3c,
            65, 68,        // Object ID (AD)
            6,             // Instance Count
            0x05,          // Flags WMIACPI_REGFLAG_EXPENSIVE & STRING

            // -------- Method execution for Lenovo_SetBiosSetting
            0x64, 0x9a, 0x47, 0x98, 0xf5, 0x33, 0x33, 0x4e, 0xa7, 0x07,
            0x8e, 0x25, 0x1e, 0xbb, 0xc3, 0xa1,
            65, 49,        // Object ID (A1)
            1,             // Instance Count
            0x06,          // Flags WMIACPI_REGFLAG_METHOD & STRING

            // -------- Method execution for Lenovo_SaveBiosSetting
            0xef, 0x54, 0x4b, 0x6a, 0xed, 0xa5, 0x33, 0x4d, 0x94, 0x55,
            0xb0, 0xd9, 0xb4, 0x8d, 0xf4, 0xb3,
            65, 50,        // Object ID (A2)
            1,             // Instance Count
            0x06,          // Flags WMIACPI_REGFLAG_METHOD & STRING
 
            // -------- Method execution for Lenovo_DiscardBiosSetting
            0xb6, 0xeb, 0xf1, 0x74, 0x7a, 0x92, 0x7d, 0x4c, 0x95, 0xdf,
            0x69, 0x8e, 0x21, 0xe8, 0x0e, 0xb5,
            65, 51,        // Object ID (A3)
            1,             // Instance Count
            0x06,          // Flags WMIACPI_REGFLAG_METHOD & STRING

            // -------- Method execution for Lenovo_LoadDefaultSetting
            0xff, 0x04, 0xef, 0x7e, 0x28, 0x43, 0x7c, 0x44, 0xb5, 0xbb,
            0xd4, 0x49, 0x92, 0x5d, 0x53, 0x8d,
            65, 52,        // Object ID (A4)
            1,             // Instance Count
            0x06,          // Flags WMIACPI_REGFLAG_METHOD & STRING

            // -------- Data block for Lenovo_BiosPasswordSettings
            0x9e, 0x15, 0xdb, 0x8a, 0x32, 0x1e, 0x5c, 0x45, 0xbc, 0x93,
            0x30, 0x8a, 0x7e, 0xd9, 0x82, 0x46,
            65, 53,        // Object ID (A5)
            1,             // Instance Count                            //@WMI16
            0x01,          // Flags WMIACPI_REGFLAG_EXPENSIVE           //@WMI16

            // -------- Method execution for Lenovo_SetBiosPassword
            0xfd, 0xd9, 0x51, 0x26, 0x1c, 0x91, 0x69, 0x4b, 0xb9, 0x4e,
            0xd0, 0xde, 0xd5, 0x96, 0x3b, 0xd7,
            65, 54,        // Object ID (A6)
            1,             // Instance Count
            0x06,          // Flags WMIACPI_REGFLAG_METHOD & STRING
            
            //GUID("DFDDEF2C-57D4-48ce-B196-0FB787D90836"),
            // -------- Method execution for Lenovo_WmiOpcodeInterface
            0x2c, 0xef, 0xdd, 0xdf, 0xd4, 0x57, 0xce, 0x48, 0xb1, 0x96,
            0x0f, 0xb7, 0x87, 0xd9, 0x08, 0x36,
            65, 55,        // Object ID (A7)
            1,             // Instance Count
            0x06,          // Flags WMIACPI_REGFLAG_METHOD & STRING
            //Lenovo_WmiOpcodeInterface end
            
            //7FF47003-3B6C-4e5e-A227-E979824A85D1
            // -------- Method execution for Lenovo_SetPlatformSetting
            0x03, 0x70, 0xF4, 0x7F, 0x6C, 0x3B, 0x5e, 0x4e, 0xA2, 0x27,
            0xE9, 0x79, 0x82, 0x4A, 0x85, 0xD1,
            65, 56,        // Object ID (A8)
            1,             // Instance Count
            0x06,          // Flags WMIACPI_REGFLAG_METHOD & STRING
            //Lenovo_SetPlatformSetting end
            
            //7430019A-DCE9-4548-BAB0-9FDE0935CAFF
            // -------- Data block for Lenovo_PlatformSetting
            0x9A, 0x01, 0x30, 0x74, 0xE9, 0xDC, 0x48, 0x45, 0xBA, 0xB0,
            0x9F, 0xDE, 0x09, 0x35, 0xCA, 0xFF,
            65, 67,        // Object ID (AC)
            1,             // Instance Count
            0x05,          // Flags WMIACPI_REGFLAG_EXPENSIVE & STRING
            //Lenovo_PlatformSetting end
            
             //guid{7BAE44F8-3853-4d2b-B98B-F840D7AC26B6}
            // -------- Method execution for Lenovo_ReadPreloadLanguage
            0xf8, 0x44, 0xae, 0x7b, 0x53, 0x38, 0x2b, 0x4d, 0xb9, 0x8b,
            0xf8, 0x40, 0xd7, 0xac, 0x26, 0xb6,
            67, 48,        // Object ID (C0)
            1,             // Instance Count
            0x01,          // Flags WMIACPI_REGFLAG_METHOD & STRING

            //guid{8BAE44F8-3853-4d2b-B98B-F840D7AC26B6}
            // -------- Method execution for Lenovo_SetPreloadLanguage
            0xf8, 0x44, 0xae, 0x8b, 0x53, 0x38, 0x2b, 0x4d, 0xb9, 0x8b,
            0xf8, 0x40, 0xd7, 0xac, 0x26, 0xb6,
            67, 49,        // Object ID (C1)
            1,             // Instance Count
            0x02,          // Flags WMIACPI_REGFLAG_METHOD & STRING   

            // -------- MOF data
            0x21, 0x12, 0x90, 0x05, 0x66, 0xd5, 0xd1, 0x11, 0xb2, 0xf0,
            0x00, 0xa0, 0xc9, 0x06, 0x29, 0x10,
            67, 65,        // Object ID (CA)
            1,             // Instance Count
            0x00,          // Flags

        })


        //
        // Return status
        //
        Name(RETN, Package() {
            "Success",              // 0
            "Not Supported",        // 1
            "Invalid Parameter",    // 2
            "Access Denied",        // 3
            "System Busy",          // 4
            "Item is show only, inaccessible.",    // 5
            "Allocate Pool Failed",    // 6
            "MFGDone Set but Password not input or error",    // 7
            "Invalid Parameter",    // 8
            "Boot Sequence Total Number Changed",    // 9
            "Invalid Parameter",    // 10
            "!!! Warning:Current tpm setting meets your request!",    //11
            "Admin Password not input or error",    // 12    // Linux_WMI +
            "Password Retry count exceeded",    // 13
            "The password is not strong enough,check the strong password policy requirement.",     // 14
        })

        //
        // Setup items
        //
        //    Selection type, Item name
        //
//EIP570233	[USI][Lenovo-AIO][M90a-2][Internal] WMI draft - ListALL function>>*	
        Name(ITEM, Package() {
//                      ;ThinkPad style
            //***Devices***//
//Serial Port Setup
            Package() {29,  "SerialPort1Address",          	0},
//            Package() {29,  "SerialPort2Address",       	},

//Parallel Port Setup
//            Package() {30,  "ParallelPortAddress",        },
//            Package() {31,  "ParallelPortMode",           },
//            Package() {32,  "EPPVersion",                 },
//            Package() {33,  "ECPModeDMAChannel",          },
//            Package() {34,  "ParallelPortIRQ",            }, 

//USB Setup
//            Package() {0,   "USB3.0extendedCard",         },
            Package() {0,   "USBPortAccess",                1},
            Package() {0,   "USBEnumerationDelay",          2},
//            Package() {1,   "USBLegacySupport",           },
//            Package() {4,   "USB3.0Support",              },
//            Package() {0,   "FrontUSBPorts",              },
            Package() {0,   "SideUSBPorts",                 3},
            Package() {0,   "USBPort1",                     4},
            Package() {0,   "USBPort2",                     5},
            Package() {0,   "USBPort3",                		6}, //EIP577804[USI][Lenovo-AIO][M90a2] Set MFGDONE, CfGWIN Tool can modify some BIOS items**
            Package() {0,   "RearUSBPorts",                	7}, //EIP577804[USI][Lenovo-AIO][M90a2] Set MFGDONE, CfGWIN Tool can modify some BIOS items**
            Package() {0,   "USBPort4",                    	8},
            Package() {0,   "USBPort5",                    	9},                                
            Package() {0,   "USBPort6",                    	10},
            Package() {0,   "USBPort7",                    	11},
//            Package() {0,   "USBPort8",                   }, //EIP570571 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Device Page 01 --
//            Package() {0,   "USBPort9",                   },
//            Package() {0,   "USBPort10",                  },
//            Package() {0,   "USBCable",                   },
//            Package() {0,   "Bluetooth",                  },
 
//ATA Drive Setup
            Package() {0,   "SATAController",               12},
            Package() {0,   "SATADrive1",                   13},
            Package() {0,   "SATADrive2",                   14}, //EIP590324 [USI][Lenovo-AIO][M90a-2] "cfgwin" message has error.++
            Package() {0,   "SATADrivexHotPlugSupport",     15},
//            Package() {0,   "SATADrive1",                 },
//            Package() {0,   "SATADrive2",                 },
//            Package() {0,   "SATADrive3:eSATA",           },
//            Package() {0,   "SATADrive4",                 },
//            Package() {0,   "SATADrive5",                 },
//            
            Package() {18,  "ConfigureSATAas",             	16},
//            Package() {2,   "NativeModeOperation",       	},
//            Package() {0,  "DustShieldAlert",             },
            Package() {11,  "HardDiskPre-delay",           	17},
//Video Setup
            Package() {20,  "SelectActiveVideo",           	18},
            Package() {21,  "Pre-AllocatedMemorySize",     	19},
            Package() {22,  "TotalGraphicsMemory",         	20},
//            Package() {0,   "Multi-MonitorSupport",       },
//            Package() {0,   "PAVP",                       },

//Audio Setup
            Package() {0,   "OnboardAudioController",       21},
            Package() {0,   "InternalSpeaker",              22},
            Package() {0,   "Microphone",                   23},

//Network Setup
            Package() {0,   "OnboardEthernetController",    24},
//            Package() {23,  "BootAgent",                  },
            Package() {0,   "WirelessLANAccess",            25}, //EIP577588++
            Package() {0,   "WirelessLANPXE",               26},
            Package() {0,   "WirelessAutoDisconnection",    27},
            Package() {0,   "PXEIPV4NetworkStack",          28},
            Package() {0,   "PXEIPV6NetworkStack",          29},

//Devices
            Package() {0,   "IntegratedCamera",             30},
            Package() {0,   "CardReader",                   31},
            Package() {0,   "Bluetooth",                    32},
            Package() {0,   "TouchScreen",                  33},
//EIP589340 [USI][Lenovo-AIO][M90a-2] BIOS Item "Express Card" need to be hidden >>--
//-            Package() {0,   "ExpressCard",               },
//-            Package() {0,   "FrontButtonsControl",       },
//-            Package() {0,   "SideButtonsControl",        },
//EIP589340 [USI][Lenovo-AIO][M90a-2] BIOS Item "Express Card" need to be hidden <<--

            //***Advanced***//
//Rapid Drive Support
//            Package() {0,    "RapidDriveSupport",         },

//Intel Anti-Theft Technology Configuration
//            Package() {0,   "IntelAnti-TheftTechnology",  },
//            Package() {0,   "EnterIntelATSuspendMode",   	},
//AOAC Configuration
//            Package() {0,   "AOACConfiguration",         	},
//            Package() {0,   "AOACNotificationControl",    },
//            Package() {0,   "AOACWLANPowerControl",       },
//            Package() {0,   "AOACWWANPowerControl",       },

//CPU Setup
//            Package() {0,   "EISTSupport",                }, //EIP590324 [USI][Lenovo-AIO][M90a-2] "cfgwin" message has error.--
            Package() {0,   "SpeedShiftTechnology",         34}, // EIP590282 [USI][Lenovo-AIO][M90a-2]Can't find "Intel(R) Speed Shift Technology" BIOS item+            
            Package() {0,   "HyperThreadingTechnology",     35},
            Package() {1,   "CoreMultiProcessing",          36},
//            Package() {0,   "Execute-DisableBit",         },
            Package() {0,   "VirtualizationTechnology",     37},
            Package() {0,   "VTdFeature",                   38},
            Package() {0,   "TXTFeature",                   39},        
            Package() {0,   "IOMMU",                        40},        
            Package() {0,   "C1ESupport",                   41},        
            Package() {24,  "CStateSupport",                42},
            Package() {0,   "TurboMode",                    43},

//EIP590324_2 [USI][Lenovo-AIO][M90a-2] "cfgwin" message has error.>>*
//EIP603746-#if defined ASL_Project_Type && ASL_Project_Type == 0 //M90a2 
//Intel(R) Manageability
            Package() {0,   "ManageabilityControl",         44},
//            Package() {0,   "Intel(R)ManageabilityReset", },
            Package() {0,   "CtrlPEnterMEBx",               45},
        //SOL Configuration
            Package() {25,  "SOLConfiguration",             46},
            Package() {0,  "USBProvisioning",               47},
//EIP603746-#endif 
//EIP590324_2 [USI][Lenovo-AIO][M90a-2] "cfgwin" message has error.<<*

//Intel(R) Software Guard Extensions
//            Package() {44,  "IntelSGXControl",           	},


//Intelr Fast Flash Standby
//            Package() {0,   "iFFSSupport",				},
//            Package() {0,   "EntryonS3RTCWake",       	},
//            Package() {0,   "EntryonS3CriticalBatteryWake",  	},
//            Package() {0,   "ActivePageThresholdSupport",    	},

//
            Package() {0,   "IntelSIPPSupport",          	48},
//            Package() {0,   "CPUCRID",                   	},
//            Package() {0,   "ChipsetCRID",                },

            //***Power***//
            Package() {26,  "AfterPowerLoss",               49},
            Package() {45,  "EnhancedPowerSavingMode",     	50},
            Package() {0,   "SmartPowerOn",                 51},

// Intelligent Cooling Engine (ICE)
            Package() {27,  "IntelligentCoolingPerformanceMode",	52},
//            Package() {0,   "ICEThermalAlert",    		},

//Automatic Power On
            Package() {16,  "WakeonLAN",                    53},
//            Package() {16,  "WakefromPCIModem",           },
//            Package() {43,  "WakefromSerialPortRing", 	},
//            Package() {16,  "WakefromPCIDevice", 			},

            Package() {12,  "WakeUponAlarm",              	54},
//            Package() {13,  "StartupSequence",            }, //EIP590324 [USI][Lenovo-AIO][M90a-2] "cfgwin" message has error.-
            Package() {101,	"AlarmTime",                   	55}, //EIP577588**
            Package() {102,	"AlarmDate",                   	56}, //EIP577588**
            Package() {14,	"AlarmDayofWeek",              	57},
	//User Defined Alarm
           Package() {0,   "UserDefinedAlarmSunday",        58},
           Package() {0,   "UserDefinedAlarmMonday",        59},
           Package() {0,   "UserDefinedAlarmTuesday",       60},
           Package() {0,   "UserDefinedAlarmWednesday",     61},
           Package() {0,   "UserDefinedAlarmThursday",      62},
           Package() {0,   "UserDefinedAlarmFriday",        63},
           Package() {0,   "UserDefinedAlarmSaturday",      64},  
           Package() {103, "UserDefinedAlarmTime",          65},


            
//            //***Security***//
//            Package() {0,   "HardwarePasswordManager",	},

            //WMI cannot change password algorithm : Setup Layout Spec 200428  //EIP536527
            //Package() {42,   "SetPasswordEncryptionAlgorithm",   	},

//            Package() {39,   "MaxPasswordAttempt",   		},
//            Package() {40,   "PasswordChangeTime",   		},
            
//"Keyboard Layout"
#if defined(ASL_KeyboardLayouts_SUPPORT) && (ASL_KeyboardLayouts_SUPPORT == 1)
//            Package() {41,   "KeyboardLayout",   73},
#endif

            Package() {0,   "AccessSecuritySettings",      	66},
            Package() {0,   "RemoteSetSMP",                 67},
            Package() {46,  "RequireHDPonSystemBoot",      	68},
            Package() {1,   "BlockSIDAuthentication",       69}, //EIP590324 [USI][Lenovo-AIO][M90a-2] "cfgwin" message has error.+
            Package() {47,  "SetMinimumLength",            	70},
            Package() {0,   "SetStrongPassword",            71},
#if defined(ASL_KeyboardLayouts_SUPPORT) && (ASL_KeyboardLayouts_SUPPORT == 1)
            Package() {41,   "KeyBoardLayout",   			72},
#endif
            Package() {6,   "BIOSPasswordAtSystemBoot", 	73},
            Package() {6,   "BIOSPasswordAtReboot",         74},
            Package() {6,   "BIOSPasswordAtBootDeviceList", 75},
            Package() {6,   "RequireSVPwhenFlashing",       76},
            Package() {6,   "POPChangeablebyUser",          77},
            Package() {6,   "AllowJumperClearSVP",          78},
            Package() {0,   "PasswordCountExceededError",   79},
            Package() {6,   "SecureRollBackPrevention",     80},
            Package() {0,   "WindowsUEFIFirmwareUpdate",    81},
            Package() {38,  "SmartUSBProtection",          	82},

//Hard Disk Password
//            Package() {6,   "RequireHDPonRestart",        },
//#if (ASL_FINGER_PRINT_SUPPORT == 1)
//Fingerprint Setup
//            Package() {0,   "PrebootAuthentication",      },
//            Package() {6,   "EraseFingerprintData",       },
//#endif
//            Package() {0,   "NetworkOfflineLocker",       },
//Computrace
//sample only, suggest add the FormSet 's description "Computrace" to be more readable
//            Package() {37,  "CurrentSetting",             },
//TCG Feature Setup
//EIP590324 [USI][Lenovo-AIO][M90a-2] "cfgwin" message has error.>>++
            Package() {0,   "securewipe",                 	83},
#if defined ASL_Project_Type && ASL_Project_Type == 0 //M90a2
            Package() {49,  "TCGSecurityDevice",			84},
            Package() {0,   "SecurityChip20",				85}, //For both dTPM & fTPM
#endif            
//EIP590324 [USI][Lenovo-AIO][M90a-2] "cfgwin" message has error.<<++
//            Package() {9,   "SecurityChip1.2",               		},
//            Package() {0,   "PhysicalPresenceforProvisioning",   	},
            Package() {0,   "PhysicalPresenceforClear",		86},
//            Package() {6,   "PhysicalPresenceRequest",    },

//Secure Boot
            Package() {0,   "SecureBoot",       			87},
            Package() {0,   "Allow3rdPartyUEFICA",                82},
//EIP590324 [USI][Lenovo-AIO][M90a-2] "cfgwin" message has error.>>*
#if defined(ASL_ExtendedComputrace_Support) && (ASL_ExtendedComputrace_Support == 1) //EIP604618 [Lenovo][USI][M90a-2] "AbsolutePersistenceModule" BIOS Item WMI function has error.--
//Computrace
            Package() {37,	"AbsolutePersistenceModule",	88},
#endif  //EIP604618 [Lenovo][USI][M90a-2] "AbsolutePersistenceModule" BIOS Item WMI function has error.--
//EIP590324 [USI][Lenovo-AIO][M90a-2] "cfgwin" message has error.<<*
            
            Package() {0,   "DeviceGuard",                	89},
//-            Package() {48,   "ElectronicLock",           }, //EIP590324 [USI][Lenovo-AIO][M90a-2] "cfgwin" message has error.--
            Package() {0,   "CoverTamperDetected",          90},
            Package() {0,   "ConfigurationChangeDetection", 91},
//            Package() {0,   "PasswordCountExceededError",	},
            Package() {50,  "FirstBootDevice",              92}, //EIP590324 [USI][Lenovo-AIO][M90a-2] "cfgwin" message has error.++
            //***Startup***//
#if defined(ASL_CSM_SUPPORT) && (ASL_CSM_SUPPORT == 1)
//            Package() {0, "CsmSupport",                   },
//            Package() {17,  "BootMode",                   },
#endif
//            Package() {36,  "BootPriority",               },
//            Package() {0,   "QuickBoot",                  },
            Package() {8,   "BootUpNumLockStatus",          93}, //EIP577588++
            Package() {0,   "FastBoot",                     94},
//            Package() {0,   "KeyboardlessOperation",      },
            Package() {0,   "OptionKeysDisplay",            95},
            Package() {10,  "OptionKeysDisplayStyle",       96},
            Package() {0,  "USBBootSupport",                97},//USBBootSupport
//            Package() {0,   "StartupDeviceMenuPrompt",    },

//
//            Package() {28,  "SerialNumberStyle",          },

            //***Exit***//
//            Package() {0,  "OSOptimizedDefaults",     	},
//EIP590324 [USI][Lenovo-AIO][M90a-2] "cfgwin" message has error. >>++
#if defined(ASL_ExBootSequence_SUPPORT) && (ASL_ExBootSequence_SUPPORT == 1)
            Package() {100, "BootOrder",           			},
#else
            Package() {100, "PrimaryBootSequence",     	 },
            Package() {100, "ErrorBootSequence",         },
            Package() {100, "AutomaticBootSequence",     },
            Package() {100, "ManufacturingBootSequence", },
#endif			
//EIP590324 [USI][Lenovo-AIO][M90a-2] "cfgwin" message has error. <<++
        })
//EIP570233	[USI][Lenovo-AIO][M90a-2][Internal] WMI draft - ListALL function<<*
        
        //When new item added ,need modify "Instance Count" in Lenovo_BatteryInformation
        Name(BTIF, Package() {
            Package() {0,   "BAT0 BatMaker",            0},
            Package() {0,   "BAT0 HwId",                1},
            Package() {0,   "BAT0 MfgDate",             2},
            Package() {0,   "BAT1 BatMaker",            3},
            Package() {0,   "BAT1 HwId",                4},
            Package() {0,   "BAT1 MfgDate",             5},
        })
        
        //
        //    Platform Setting
        //
        Name(PFST, Package() {
            Package() {0,  "CustomPasswordMode",                   0},
        })
        
        //
        // Setup value - Single selection (Type 0 - 99)
        //
//EIP570233	[USI][Lenovo-AIO][M90a-2][Internal] WMI draft - ListALL function>>*
        Name(VSEL, Package() {
            Package() {"Disabled","Enabled"},               // 0                                        
            Package() {"Enabled","Disabled"},               // 1
            Package() {"","Enabled","Disabled"},            // 2
            Package() {"Enabled","Disabled","Auto"},        // 3
            Package() {"Disabled","Enabled","","Auto"},     // 4
            Package() {"Disabled","Enabled","Registered"},  // 5
            Package() {"No","Yes"},                         // 6
            Package() {"No","","","","","Yes"},             // 7
            Package() {"Off","On"},                         // 8
            Package() {"Disabled","Active","Inactive"},        // TCG Security Feature 9
            Package() {"Normal","Legacy"},                    // Option Keys Display Style 10
            Package() {"Disabled","","","3 Seconds","","","6 Seconds","","","9 Seconds","","","12 Seconds","","","15 Seconds","","","","","","21 Seconds","","","","","","","","","30 Seconds"},      //11 HDD PRE-delay
            Package() {"Single Event","Daily Event","Weekly Event","Disabled","User Defined"},    // Wake Up on Alarm 12
            Package() {"Primary","Automatic"},                // Startup Sequence  13
            Package() {"Sunday","Monday","Tuesday","Wednesday","Thursday","Friday","Saturday"},// Alarm Day of Week  14
            Package() {"Legacy Style","MTM&SN-1","MTM&SN-2","1S-MTM-SN"},//15
            Package() {"Enabled","","Disabled"},   // 16 //EIP591400 [Lenovo][USI][M90a-2] Wake on LAN BIOS Item layout has error >>*
            Package() {"Auto","Legacy Only","UEFI Only"},// 17
//EIP590324 [USI][Lenovo-AIO][M90a-2] "cfgwin" message has error.>>++
#if defined ASL_Project_Type && ASL_Project_Type == 0 //M90a2           
            Package() {"AHCI","Intel(R) RST with Intel(R) Optane&RAID"},  // Configure SATA as 18
#else
            Package() {"AHCI","Intel(R) RST with Intel(R) Optane"},  // Configure SATA as 18 //EIP575449* //EIP577588*
#endif            
//EIP590324 [USI][Lenovo-AIO][M90a-2] "cfgwin" message has error.<<++            
            Package() {"","3F8/IRQ4","2F8/IRQ3","3E8/IRQ4","2E8/IRQ3","","Disabled"},   // Serial Port1 Address 19
            Package() {"IGD","PEG","","Auto"},            // Select Active Video 20
            Package() {"","32MB","64MB","128MB","256MB","512MB","","",""},    // Pre-Allocated Memory Size 21
            Package() {"","128MB","256MB","Maximum"},        // Total Graphics Memory 22
            Package() {"Disabled","PXE","SMC"},             // Boot Agent 23
            Package() {"C1","","C1C3","C1C3C6","","C1C3C6C7","C1C3C6C7C8","","C1C3C6C7C8C10"},               // C State Support 24
            Package() {"VT100-8bit","VT100","PC-ANSI-7bit","PC-ANSI","VT100+","VT-UTF8","ASCII"},     // Console Type 25 //EIP577588++
            Package() {"Power On","Power Off","Last State"},// After Power Loss 26
            Package() {"Best Performance","Best Experience","Full Speed"},     // Smart Performance Choice 27
            Package() {"Legacy Style","MTM&SN-1","MTM&SN-2","1S-MTM-SN"},    // Serial Number Style 28
            Package() {"","3F8/IRQ4","2F8/IRQ3","","3E8/IRQ4","2E8/IRQ3","Disabled"},   // Serial Port Address 29
            Package() {"378","278","3BC","","","","Disabled"},   // Parallel Port Address 30
            Package() {"","EPP","ECP","ECP+EPP"},           // LPT Mode 31
            //Package() {"","","ECP",""},                     // LPT Mode2 31
            Package() {"1.9","1.7"},                        // LPT EPP Ver 32
            Package() {"DMA1","DMA3"},                      // LPT ECP DMA 33
            Package() {"IRQ5","IRQ7"},                      // LPT IRQ 34
            Package() {"Immediately","1 minute","2 minutes","5 minutes","10 minutes","15 minutes","30 minutes","1 hour","2 hours"},// Enable RTC wake timer at S3 entry 35
            Package() {"UEFI First","Legacy First"},                    // Boot Priority 36
            Package() {"Disabled","Enabled","Permanently Disabled"},                    // Current Setting 37
            Package() {"Disabled","Read Only","No Access"},                    // Current Setting 38
            Package() {"100","1","UnLimited","3"},                    // Current Setting 39
            Package() {"After Reboot","Immediately"},                    // Current Setting 40
            Package() {
#if defined(ASL_ENGLISH_KEYBOARD_LAYOUT) && (ASL_ENGLISH_KEYBOARD_LAYOUT == 1)
            "English",  // 0
#endif  //#if defined(ASL_ENGLISH_KEYBOARD_LAYOUT) && (ASL_ENGLISH_KEYBOARD_LAYOUT == 1)
#if defined(ASL_SPANISH_KEYBOARD_LAYOUT) && (ASL_SPANISH_KEYBOARD_LAYOUT == 1)
            "Spanish",  // 1
#endif  //#if defined(ASL_SPANISH_KEYBOARD_LAYOUT) && (ASL_SPANISH_KEYBOARD_LAYOUT == 1)
#if defined(ASL_FRENCH_KEYBOARD_LAYOUT) && (ASL_FRENCH_KEYBOARD_LAYOUT == 1)
            "French",  // 2
#endif  //#if defined(ASL_FRENCH_KEYBOARD_LAYOUT) && (ASL_FRENCH_KEYBOARD_LAYOUT == 1)
#if defined(ASL_PORTUGUESE_KEYBOARD_LAYOUT) && (ASL_PORTUGUESE_KEYBOARD_LAYOUT == 1)
            "Brazilian",  // 3
#endif  //#if defined(ASL_PORTUGUESE_KEYBOARD_LAYOUT) && (ASL_PORTUGUESE_KEYBOARD_LAYOUT == 1)
#if defined(ASL_DUTCH_KEYBOARD_LAYOUT) && (ASL_DUTCH_KEYBOARD_LAYOUT == 1)
            "Dutch",  // 4
#endif  //#if defined(ASL_DUTCH_KEYBOARD_LAYOUT) && (ASL_DUTCH_KEYBOARD_LAYOUT == 1)
#if defined(ASL_GERMAN_KEYBOARD_LAYOUT) && (ASL_GERMAN_KEYBOARD_LAYOUT == 1)
            "German",  // 5
#endif  //#if defined(ASL_GERMAN_KEYBOARD_LAYOUT) && (ASL_GERMAN_KEYBOARD_LAYOUT == 1)
#if defined(ASL_ITALIAN_KEYBOARD_LAYOUT) && (ASL_ITALIAN_KEYBOARD_LAYOUT == 1)
            "Italian",  // 6
#endif  //#if defined(ASL_ITALIAN_KEYBOARD_LAYOUT) && (ASL_ITALIAN_KEYBOARD_LAYOUT == 1)
#if defined(ASL_SWEDISH_KEYBOARD_LAYOUT) && (ASL_SWEDISH_KEYBOARD_LAYOUT == 1)
            "Swedish",  // 7
#endif  //#if defined(ASL_SWEDISH_KEYBOARD_LAYOUT) && (ASL_SWEDISH_KEYBOARD_LAYOUT == 1)
#if defined(ASL_DANISH_KEYBOARD_LAYOUT) && (ASL_DANISH_KEYBOARD_LAYOUT == 1)
            "Danish",  // 8
#endif  //#if defined(ASL_DANISH_KEYBOARD_LAYOUT) && (ASL_DANISH_KEYBOARD_LAYOUT == 1)
#if defined(ASL_FINNISH_KEYBOARD_LAYOUT) && (ASL_FINNISH_KEYBOARD_LAYOUT == 1)
            "Finnish",  // 9
#endif  //#if defined(ASL_FINNISH_KEYBOARD_LAYOUT) && (ASL_FINNISH_KEYBOARD_LAYOUT == 1)
#if defined(ASL_NORWEGIAN_KEYBOARD_LAYOUT) && (ASL_NORWEGIAN_KEYBOARD_LAYOUT == 1)
            "Norwegian",  // 10
#endif  //#if defined(ASL_NORWEGIAN_KEYBOARD_LAYOUT) && (ASL_NORWEGIAN_KEYBOARD_LAYOUT == 1)
#if defined(ASL_RUSSIAN_KEYBOARD_LAYOUT) && (ASL_RUSSIAN_KEYBOARD_LAYOUT == 1)
            "Russian",  // 11
#endif  //#if defined(ASL_RUSSIAN_KEYBOARD_LAYOUT) && (ASL_RUSSIAN_KEYBOARD_LAYOUT == 1)
#if defined(ASL_JAPANESE_KEYBOARD_LAYOUT) && (ASL_JAPANESE_KEYBOARD_LAYOUT == 1)
            "Japanese",  // 12
#endif  //#if defined(ASL_JAPANESE_KEYBOARD_LAYOUT) && (ASL_JAPANESE_KEYBOARD_LAYOUT == 1)
#if defined(ASL_KOREAN_KEYBOARD_LAYOUT) && (ASL_KOREAN_KEYBOARD_LAYOUT == 1)
            "Korean",  // 13
#endif  //#if defined(ASL_KOREAN_KEYBOARD_LAYOUT) && (ASL_KOREAN_KEYBOARD_LAYOUT == 1)
#if defined(ASL_CHINESE_KEYBOARD_LAYOUT) && (ASL_CHINESE_KEYBOARD_LAYOUT == 1)
            "Chinese",  // 14
#endif  //#if defined(ASL_CHINESE_KEYBOARD_LAYOUT) && (ASL_CHINESE_KEYBOARD_LAYOUT == 1)
            "","","","",""},                    // Keyboard Layout 41
            //WMI cannot change password algorithm : Setup Layout Spec 200428  //EIP536527
            Package() {"SHA-256 Hash","SM3 Hash"},                    // Set Password Encryption Algorithm 42
            Package() {"Enabled","","Disabled"},                    // Wake from Serial Port Ring 43
            Package() {"Disabled","Enabled","Software Controlled"},                    // Intel SGX 44
            Package() {"Disabled","","","","Enabled"},                    // Enhanced Power Saving Mode 45
            Package() {"No","Auto"},                    // Require HDP on System Boot 46
            Package() {"Disabled","","","","4 Characters","5 Characters","6 Characters","7 Characters","8 Characters","9 Characters","10 Characters","11 Characters","12 Characters"},                    // Set Minimum Length 47
            Package() {"Unlock","Lock"},                    // eLock 48
//EIP590324 [USI][Lenovo-AIO][M90a-2] "cfgwin" message has error.>>++ 
            Package() {"Discrete TPM","Firmware TPM"},		// eLock 49
//new option_text->First Boot Device  50
            Package() {"Boot Order","Network","SATA Drive","M.2 Drive","PCIe Drive",
#if (defined (ASL_LEM_VMDRaid_SUPPORT) && (ASL_LEM_VMDRaid_SUPPORT == 1)) || (defined (ASL_VmdVrocWrapper_SUPPORT) && (ASL_VmdVrocWrapper_SUPPORT == 1))
            "VMDDrive",
#else
            "",
#endif
            "USB HDD","USB CDROM"}, 			// FirstBootDevice 50
//EIP590324 [USI][Lenovo-AIO][M90a-2] "cfgwin" message has error.<<++ 
        })
//EIP570233	[USI][Lenovo-AIO][M90a-2][Internal] WMI draft - ListALL function<<*

        Name(VSML, Package() {                              //Midtown_LI , Midtown_LC
            Package() {"Disabled","Enabled"},               // 0                                        
            Package() {"Enabled","Disabled"},               // 1
            Package() {"","Enabled","Disabled"},            // 2
            Package() {"Enabled","Disabled","Auto"},        // 3
            Package() {"Disabled","Enabled","","Auto"},     // 4
            Package() {"Disabled","Enabled","Registered"},  // 5
            Package() {"No","Yes"},                         // 6
            Package() {"No","","","","","Yes"},             // 7
            Package() {"Off","On"},                         // 8
            Package() {"Disabled","Active","Inactive"},        // TCG Security Feature 9
            Package() {"Normal","Legacy"},                    // Option Keys Display Style 10
            Package() {"Disabled","","","3 Seconds","","","6 Seconds","","","9 Seconds","","","12 Seconds","","","15 Seconds","","","","","","21 Seconds","","","","","","","","","30 Seconds"},      //11 HDD PRE-delay
            Package() {"Single Event","Daily Event","Weekly Event","Disabled","User Defined"},    // Wake Up on Alarm 12
            Package() {"Primary","Automatic"},                // Startup Sequence  13
            Package() {"Sunday","Monday","Tuesday","Wednesday","Thursday","Friday","Saturday"},// Alarm Day of Week  14
            Package() {"Legacy Style","MTM&SN-1","MTM&SN-2","1S-MTM-SN"},//15
            Package() {"Primary","Automatic","Disabled"},   // 16
            Package() {"Auto","Legacy Only","UEFI Only"},// 17
            Package() {"IDE","AHCI"},                 // Configure SATA as 18
            Package() {"","3F8/IRQ4","2F8/IRQ3","3E8/IRQ4","2E8/IRQ3","","Disabled"},   // Serial Port1 Address 19
            Package() {"IGD","PEG","PCI","Auto"},            // Select Active Video 20
            Package() {"","32MB","64MB","","128MB","","","",""},    // Pre-Allocated Memory Size 21
            Package() {"","128MB","256MB","Maximum"},        // Total Graphics Memory 22
            Package() {"Disabled","PXE","SMC"},             // Boot Agent 23
            Package() {"C1","C1C3","C1C3C6"},               // C State Support 24
            Package() {"VT100","VT100,8bit","PC-ANSI,7bit","PC-ANSI","VT100+","VT-UTF8","ASCII"},     // Console Type 25
            Package() {"Power Off","Power On","Last State"},// After Power Loss 26
            Package() {"Better Acoustic Performance","Better Thermal Performance"},     // Smart Performance Choice 27
            Package() {"Legacy Style","MTM&SN-1","MTM&SN-2","1S-MTM-SN"},    // Serial Number Style 28
            Package() {"","3F8/IRQ4","2F8/IRQ3","3E8/IRQ4","2E8/IRQ3","","Disabled"},   // Serial Port Address 29
            Package() {"378","278","3BC","","","","Disabled"},   // Parallel Port Address 30
            Package() {"","EPP","ECP","ECP+EPP"},           // LPT Mode 31
            //Package() {"","","ECP",""},                     // LPT Mode2 31
            Package() {"1.9","1.7"},                        // LPT EPP Ver 32
            Package() {"DMA1","DMA3"},                      // LPT ECP DMA 33
            Package() {"IRQ5","IRQ7"},                      // LPT IRQ 34
            Package() {"Immediately","1 minute","2 minutes","5 minutes","10 minutes","15 minutes","30 minutes","1 hour","2 hours"},// Enable RTC wake timer at S3 entry 35
            Package() {"UEFI First","Legacy First"},                    // Boot Priority 36
            Package() {"Disabled","Enabled","Permanently Disabled"},                    // Current Setting 37
            Package() {"Disabled","Read Only","No Access"},                    // Current Setting 38
            Package() {"100","1","UnLimited","3"},                    // Current Setting 39
            Package() {"After Reboot","Immediately"},                    // Current Setting 40
            Package() {
#if defined(ASL_ENGLISH_KEYBOARD_LAYOUT) && (ASL_ENGLISH_KEYBOARD_LAYOUT == 1)
            "English",  // 0
#endif  //#if defined(ASL_ENGLISH_KEYBOARD_LAYOUT) && (ASL_ENGLISH_KEYBOARD_LAYOUT == 1)
#if defined(ASL_SPANISH_KEYBOARD_LAYOUT) && (ASL_SPANISH_KEYBOARD_LAYOUT == 1)
            "Spanish",  // 1
#endif  //#if defined(ASL_SPANISH_KEYBOARD_LAYOUT) && (ASL_SPANISH_KEYBOARD_LAYOUT == 1)
#if defined(ASL_FRENCH_KEYBOARD_LAYOUT) && (ASL_FRENCH_KEYBOARD_LAYOUT == 1)
            "French",  // 2
#endif  //#if defined(ASL_FRENCH_KEYBOARD_LAYOUT) && (ASL_FRENCH_KEYBOARD_LAYOUT == 1)
#if defined(ASL_PORTUGUESE_KEYBOARD_LAYOUT) && (ASL_PORTUGUESE_KEYBOARD_LAYOUT == 1)
            "Brazilian",  // 3
#endif  //#if defined(ASL_PORTUGUESE_KEYBOARD_LAYOUT) && (ASL_PORTUGUESE_KEYBOARD_LAYOUT == 1)
#if defined(ASL_DUTCH_KEYBOARD_LAYOUT) && (ASL_DUTCH_KEYBOARD_LAYOUT == 1)
            "Dutch",  // 4
#endif  //#if defined(ASL_DUTCH_KEYBOARD_LAYOUT) && (ASL_DUTCH_KEYBOARD_LAYOUT == 1)
#if defined(ASL_GERMAN_KEYBOARD_LAYOUT) && (ASL_GERMAN_KEYBOARD_LAYOUT == 1)
            "German",  // 5
#endif  //#if defined(ASL_GERMAN_KEYBOARD_LAYOUT) && (ASL_GERMAN_KEYBOARD_LAYOUT == 1)
#if defined(ASL_ITALIAN_KEYBOARD_LAYOUT) && (ASL_ITALIAN_KEYBOARD_LAYOUT == 1)
            "Italian",  // 6
#endif  //#if defined(ASL_ITALIAN_KEYBOARD_LAYOUT) && (ASL_ITALIAN_KEYBOARD_LAYOUT == 1)
#if defined(ASL_SWEDISH_KEYBOARD_LAYOUT) && (ASL_SWEDISH_KEYBOARD_LAYOUT == 1)
            "Swedish",  // 7
#endif  //#if defined(ASL_SWEDISH_KEYBOARD_LAYOUT) && (ASL_SWEDISH_KEYBOARD_LAYOUT == 1)
#if defined(ASL_DANISH_KEYBOARD_LAYOUT) && (ASL_DANISH_KEYBOARD_LAYOUT == 1)
            "Danish",  // 8
#endif  //#if defined(ASL_DANISH_KEYBOARD_LAYOUT) && (ASL_DANISH_KEYBOARD_LAYOUT == 1)
#if defined(ASL_FINNISH_KEYBOARD_LAYOUT) && (ASL_FINNISH_KEYBOARD_LAYOUT == 1)
            "Finnish",  // 9
#endif  //#if defined(ASL_FINNISH_KEYBOARD_LAYOUT) && (ASL_FINNISH_KEYBOARD_LAYOUT == 1)
#if defined(ASL_NORWEGIAN_KEYBOARD_LAYOUT) && (ASL_NORWEGIAN_KEYBOARD_LAYOUT == 1)
            "Norwegian",  // 10
#endif  //#if defined(ASL_NORWEGIAN_KEYBOARD_LAYOUT) && (ASL_NORWEGIAN_KEYBOARD_LAYOUT == 1)
#if defined(ASL_RUSSIAN_KEYBOARD_LAYOUT) && (ASL_RUSSIAN_KEYBOARD_LAYOUT == 1)
            "Russian",  // 11
#endif  //#if defined(ASL_RUSSIAN_KEYBOARD_LAYOUT) && (ASL_RUSSIAN_KEYBOARD_LAYOUT == 1)
#if defined(ASL_JAPANESE_KEYBOARD_LAYOUT) && (ASL_JAPANESE_KEYBOARD_LAYOUT == 1)
            "Japanese",  // 12
#endif  //#if defined(ASL_JAPANESE_KEYBOARD_LAYOUT) && (ASL_JAPANESE_KEYBOARD_LAYOUT == 1)
#if defined(ASL_KOREAN_KEYBOARD_LAYOUT) && (ASL_KOREAN_KEYBOARD_LAYOUT == 1)
            "Korean",  // 13
#endif  //#if defined(ASL_KOREAN_KEYBOARD_LAYOUT) && (ASL_KOREAN_KEYBOARD_LAYOUT == 1)
#if defined(ASL_CHINESE_KEYBOARD_LAYOUT) && (ASL_CHINESE_KEYBOARD_LAYOUT == 1)
            "Chinese",  // 14
#endif  //#if defined(ASL_CHINESE_KEYBOARD_LAYOUT) && (ASL_CHINESE_KEYBOARD_LAYOUT == 1)
            "","","","",""},                    // Keyboard Layout 41
            //WMI cannot change password algorithm : Setup Layout Spec 200428  //EIP536527
            Package() {"SHA-256 Hash","SM3 Hash"},                    // Set Password Encryption Algorithm 42 
            Package() {"Enabled","","Disabled"},                    // Wake from Serial Port Ring 43
            Package() {"Disabled","Enabled","Software Controlled"},                    // Intel SGX 44
            Package() {"Disabled","","","","Enabled"},                    // Enhanced Power Saving Mode 45
            Package() {"No","Auto"},                    // Require HDP on System Boot 46
            Package() {"Disabled","","","","4 Characters","5 Characters","6 Characters","7 Characters","8 Characters","9 Characters","10 Characters","11 Characters","12 Characters"},                    // Set Minimum Length 47
            Package() {"Unlock","Lock"},                    // eLock 48
            Package() {"Boot Order","Network","SATA Drive","M.2 Drive","PCIe Drive",
#if (defined (ASL_LEM_VMDRaid_SUPPORT) && (ASL_LEM_VMDRaid_SUPPORT == 1)) || (defined (ASL_VmdVrocWrapper_SUPPORT) && (ASL_VmdVrocWrapper_SUPPORT == 1))
            "VMD Drive",
#else
            "",
#endif
            "USB HDD","USB CDROM"},                    // First Boot Device 42
        })
    //
        // Setup value - Single selection (Type 0 - 99) For Tiny 0x0f
        //

//EIP570233	[USI][Lenovo-AIO][M90a-2][Internal] WMI draft - ListALL function>>*
        Name(VSLF, Package() {
            Package() {"Disabled","Enabled"},               // 0                                        
            Package() {"Enabled","Disabled"},               // 1
            Package() {"","Enabled","Disabled"},            // 2
            Package() {"Enabled","Disabled","Auto"},        // 3
            Package() {"Disabled","Enabled","","Auto"},     // 4
            Package() {"Disabled","Enabled","Registered"},  // 5
            Package() {"No","Yes"},                         // 6
            Package() {"No","","","","","Yes"},             // 7
            Package() {"Off","On"},                         // 8
            Package() {"Disabled","Active","Inactive"},        // TCG Security Feature 9
            Package() {"Normal","Legacy"},                    // Option Keys Display Style 10
            Package() {"Disabled","","","3 Seconds","","","6 Seconds","","","9 Seconds","","","12 Seconds","","","15 Seconds","","","","","","21 Seconds","","","","","","","","","30 Seconds"},      //11 HDD PRE-delay
            Package() {"Single Event","Daily Event","Weekly Event","Disabled","User Defined"},    // Wake Up on Alarm 12
            Package() {"Primary","Automatic"},                // Startup Sequence  13
            Package() {"Sunday","Monday","Tuesday","Wednesday","Thursday","Friday","Saturday"},// Alarm Day of Week  14
            Package() {"Legacy Style","MTM&SN-1","MTM&SN-2","1S-MTM-SN"},//15
            Package() {"Primary","Automatic","Disabled"},   // 16
            Package() {"Auto","Legacy Only","UEFI Only"},// 17
            Package() {"IDE","AHCI"},                         // Configure SATA as 18
            Package() {"","3F8/IRQ4","2F8/IRQ3","3E8/IRQ4","2E8/IRQ3","","Disabled"},   // Serial Port1 Address 19
            Package() {"IGD","","","Auto"},                    // Select Active Video 20
            Package() {"","32MB","64MB","","128MB","","","",""},    // Pre-Allocated Memory Size 21
            Package() {"","128MB","256MB","Maximum"},        // Total Graphics Memory 22
            Package() {"Disabled","PXE","SMC"},             // Boot Agent 23
            Package() {"C1","C1C3","C1C3C6"},               // C State Support 24
            Package() {"VT100","VT100,8bit","PC-ANSI,7bit","PC-ANSI","VT100+","VT-UTF8","ASCII"},     // Console Type 25
            Package() {"Power Off","Power On","Last State"},// After Power Loss 26
            Package() {"Better Acoustic Performance","Better Thermal Performance"},     // Smart Performance Choice 27
            Package() {"Legacy Style","MTM&SN-1","MTM&SN-2","1S-MTM-SN"},    // Serial Number Style 28
            Package() {"","3F8/IRQ4","2F8/IRQ3","3E8/IRQ4","2E8/IRQ3","","Disabled"},   // Serial Port Address 29
            Package() {"378","278","3BC","","","","Disabled"},   // Parallel Port Address 30
            Package() {"","EPP","ECP","ECP+EPP"},           // LPT Mode 31
            //Package() {"","","ECP",""},                     // LPT Mode2 31
            Package() {"1.9","1.7"},                        // LPT EPP Ver 32
            Package() {"DMA1","DMA3"},                      // LPT ECP DMA 33
            Package() {"IRQ5","IRQ7"},                      // LPT IRQ 34
            Package() {"Immediately","1 minute","2 minutes","5 minutes","10 minutes","15 minutes","30 minutes","1 hour","2 hours"},// Enable RTC wake timer at S3 entry 35
            Package() {"UEFI First","Legacy First"},                    // Boot Priority 36
            Package() {"Disabled","Enabled","Permanently Disabled"},                    // Current Setting 37
            Package() {"Disabled","Read Only","No Access"},                    // Current Setting 38
            Package() {"100","1","UnLimited","3"},                    // Current Setting 39
            Package() {"After Reboot","Immediately"},                    // Current Setting 40
            Package() {
#if defined(ASL_ENGLISH_KEYBOARD_LAYOUT) && (ASL_ENGLISH_KEYBOARD_LAYOUT == 1)
            "English",  // 0
#endif  //#if defined(ASL_ENGLISH_KEYBOARD_LAYOUT) && (ASL_ENGLISH_KEYBOARD_LAYOUT == 1)
#if defined(ASL_SPANISH_KEYBOARD_LAYOUT) && (ASL_SPANISH_KEYBOARD_LAYOUT == 1)
            "Spanish",  // 1
#endif  //#if defined(ASL_SPANISH_KEYBOARD_LAYOUT) && (ASL_SPANISH_KEYBOARD_LAYOUT == 1)
#if defined(ASL_FRENCH_KEYBOARD_LAYOUT) && (ASL_FRENCH_KEYBOARD_LAYOUT == 1)
            "French",  // 2
#endif  //#if defined(ASL_FRENCH_KEYBOARD_LAYOUT) && (ASL_FRENCH_KEYBOARD_LAYOUT == 1)
#if defined(ASL_PORTUGUESE_KEYBOARD_LAYOUT) && (ASL_PORTUGUESE_KEYBOARD_LAYOUT == 1)
            "Brazilian",  // 3
#endif  //#if defined(ASL_PORTUGUESE_KEYBOARD_LAYOUT) && (ASL_PORTUGUESE_KEYBOARD_LAYOUT == 1)
#if defined(ASL_DUTCH_KEYBOARD_LAYOUT) && (ASL_DUTCH_KEYBOARD_LAYOUT == 1)
            "Dutch",  // 4
#endif  //#if defined(ASL_DUTCH_KEYBOARD_LAYOUT) && (ASL_DUTCH_KEYBOARD_LAYOUT == 1)
#if defined(ASL_GERMAN_KEYBOARD_LAYOUT) && (ASL_GERMAN_KEYBOARD_LAYOUT == 1)
            "German",  // 5
#endif  //#if defined(ASL_GERMAN_KEYBOARD_LAYOUT) && (ASL_GERMAN_KEYBOARD_LAYOUT == 1)
#if defined(ASL_ITALIAN_KEYBOARD_LAYOUT) && (ASL_ITALIAN_KEYBOARD_LAYOUT == 1)
            "Italian",  // 6
#endif  //#if defined(ASL_ITALIAN_KEYBOARD_LAYOUT) && (ASL_ITALIAN_KEYBOARD_LAYOUT == 1)
#if defined(ASL_SWEDISH_KEYBOARD_LAYOUT) && (ASL_SWEDISH_KEYBOARD_LAYOUT == 1)
            "Swedish",  // 7
#endif  //#if defined(ASL_SWEDISH_KEYBOARD_LAYOUT) && (ASL_SWEDISH_KEYBOARD_LAYOUT == 1)
#if defined(ASL_DANISH_KEYBOARD_LAYOUT) && (ASL_DANISH_KEYBOARD_LAYOUT == 1)
            "Danish",  // 8
#endif  //#if defined(ASL_DANISH_KEYBOARD_LAYOUT) && (ASL_DANISH_KEYBOARD_LAYOUT == 1)
#if defined(ASL_FINNISH_KEYBOARD_LAYOUT) && (ASL_FINNISH_KEYBOARD_LAYOUT == 1)
            "Finnish",  // 9
#endif  //#if defined(ASL_FINNISH_KEYBOARD_LAYOUT) && (ASL_FINNISH_KEYBOARD_LAYOUT == 1)
#if defined(ASL_NORWEGIAN_KEYBOARD_LAYOUT) && (ASL_NORWEGIAN_KEYBOARD_LAYOUT == 1)
            "Norwegian",  // 10
#endif  //#if defined(ASL_NORWEGIAN_KEYBOARD_LAYOUT) && (ASL_NORWEGIAN_KEYBOARD_LAYOUT == 1)
#if defined(ASL_RUSSIAN_KEYBOARD_LAYOUT) && (ASL_RUSSIAN_KEYBOARD_LAYOUT == 1)
            "Russian",  // 11
#endif  //#if defined(ASL_RUSSIAN_KEYBOARD_LAYOUT) && (ASL_RUSSIAN_KEYBOARD_LAYOUT == 1)
#if defined(ASL_JAPANESE_KEYBOARD_LAYOUT) && (ASL_JAPANESE_KEYBOARD_LAYOUT == 1)
            "Japanese",  // 12
#endif  //#if defined(ASL_JAPANESE_KEYBOARD_LAYOUT) && (ASL_JAPANESE_KEYBOARD_LAYOUT == 1)
#if defined(ASL_KOREAN_KEYBOARD_LAYOUT) && (ASL_KOREAN_KEYBOARD_LAYOUT == 1)
            "Korean",  // 13
#endif  //#if defined(ASL_KOREAN_KEYBOARD_LAYOUT) && (ASL_KOREAN_KEYBOARD_LAYOUT == 1)
#if defined(ASL_CHINESE_KEYBOARD_LAYOUT) && (ASL_CHINESE_KEYBOARD_LAYOUT == 1)
            "Chinese",  // 14
#endif  //#if defined(ASL_CHINESE_KEYBOARD_LAYOUT) && (ASL_CHINESE_KEYBOARD_LAYOUT == 1)
            "","","","",""},                    // Keyboard Layout 41
            //WMI cannot change password algorithm : Setup Layout Spec 200428  //EIP536527
            Package() {"SHA-256 Hash","SM3 Hash"},                    // Set Password Encryption Algorithm 42
            Package() {"Enabled","","Disabled"},                    // Wake from Serial Port Ring 43
            Package() {"Disabled","Enabled","Software Controlled"},                    // Intel SGX 44
            Package() {"Disabled","","","","Enabled"},                    // Enhanced Power Saving Mode 45
            Package() {"No","Auto"},                    // Require HDP on System Boot 46
            Package() {"Disabled","","","","4 Characters","5 Characters","6 Characters","7 Characters","8 Characters","9 Characters","10 Characters","11 Characters","12 Characters"},                    // Set Minimum Length 47
            Package() {"Unlock","Lock"},                    // eLock 48
            Package() {"Boot Order","Network","SATA Drive","M.2 Drive","PCIe Drive",
#if (defined (ASL_LEM_VMDRaid_SUPPORT) && (ASL_LEM_VMDRaid_SUPPORT == 1)) || (defined (ASL_VmdVrocWrapper_SUPPORT) && (ASL_VmdVrocWrapper_SUPPORT == 1))
            "VMD Drive",
#else
            "",
#endif
            "USB HDD","USB CDROM"},                    // First Boot Device 42
        })
//EIP570233	[USI][Lenovo-AIO][M90a-2][Internal] WMI draft - ListALL function<<*

        //
        // Setup value - List style selection (Type 100 - )
        //
        //Name(VLST, Package() {
        //     "Floppy Drive", "Hard Drive", "CD/DVD Drive", "Network Card", "USB Floppy", "USB Hard Disk",  
        //    "USB CD/DVD", "USB Key", "Unknown Device1", "Unknown Device2", "Unknown Device3", "Unknown Device4"   
        //})
        // !!! Highlight ,can't insert ':' ']' '[' in VLST
        Name(VLST, Package() {              //Type              \LenovoPkg\Include\OemExBootOrderCommon.h
            "Excluded from boot order",                         //0x00
            
            "DISKETTE",                     //#define DISKETTE    0x01
            "HDD",                          //#define HDD         0x02
            "CDROM",                        //#define CDROM       0x03
            "PCMCIA",                       //#define PCMCIA      0x04
            "USB",                          //#define USB         0x05
            "NETWORK",                      //#define NETWORK     0x06
            "HDD LOCKED",                   //#define HDD_LOCKED  0x07
            "USB FLOPPY",                   //#define USB_FLOPPY  0x08
            "Other Device",                 //#define UEFI_BOOT   0x09
            "LEGACY BOOT",                  //#define LEGACY_BOOT 0x0A
            "OTHERS",                       //#define OTHERS      0x0B
            
            "VLST Type 0C",                                     //0x0C
            "VLST Type 0D",                                     //0x0D
            "VLST Type 0E",                                     //0x0E
            "VLST Type 0F",                                     //0x0F
            
            "USB KEY",                      //#define OEM_USB_KEY     0x10
            "USB FDD",                      //#define OEM_USB_FLOPPY  0x11
            "USB HDD",                      //#define OEM_USB_HDD     0x12
            "USB CDROM",                    //#define OEM_USB_CDROM   0x13
            
            "VLST Type 14",                                     //0x14
            "VLST Type 15",                                     //0x15
            "VLST Type 16",                                     //0x16
            "VLST Type 17",                                     //0x17
            "VLST Type 18",                                     //0x18
            "VLST Type 19",                                     //0x19
            "VLST Type 1A",                                     //0x1A
            "VLST Type 1B",                                     //0x1B
            "VLST Type 1C",                                     //0x1C
            "VLST Type 1D",                                     //0x1D
            "VLST Type 1E",                                     //0x1E
            "VLST Type 1F",                                     //0x1F
            
            "Network 1",                    //#define NETWORK_01  0x20
            "Network 2",                    //#define NETWORK_02  0x21
            "Network 3",                    //#define NETWORK_03  0x22
            "Network 4",                    //#define NETWORK_04  0x23
            "Network 5",                    //#define NETWORK_05  0x24
            "Network 6",                    //#define NETWORK_06  0x25
            "Network 7",                    //#define NETWORK_07  0x26
            "Network 8",                    //#define NETWORK_08  0x27
            "Network 9",                    //#define NETWORK_09  0x28
            "Network 10",                   //#define NETWORK_10  0x29
            "Network 11",                   //#define NETWORK_11  0x2a
            "Network 12",                   //#define NETWORK_12  0x2b
            "Network 13",                   //#define NETWORK_13  0x2c
            "Network 14",                   //#define NETWORK_14  0x2d
            "Network 15",                   //#define NETWORK_15  0x2e
            "Network 16",                   //#define NETWORK_16  0x2f
            
            "SATA 0",                       //#define OEM_SATA_PORT0  0x30
            "SATA 1",                       //#define OEM_SATA_PORT1  0x31
            "SATA 2",                       //#define OEM_SATA_PORT2  0x32
            "SATA 3",                       //#define OEM_SATA_PORT3  0x33
            "SATA 4",                       //#define OEM_SATA_PORT4  0x34
            "SATA 5",                       //#define OEM_SATA_PORT5  0x35
            "SATA 6",                       //#define OEM_SATA_PORT6  0x36
            "SATA 7",                       //#define OEM_SATA_PORT7  0x37
            "SATA 8",                       //#define OEM_SATA_PORT8  0x38
            "SATA 9",                       //#define OEM_SATA_PORT9  0x39
            "SATA 10",                      //#define OEM_SATA_PORT10 0x3a
            "SATA 11",                      //#define OEM_SATA_PORT11 0x3b
            "SATA 12",                      //#define OEM_SATA_PORT12 0x3c
            "SATA 13",                      //#define OEM_SATA_PORT13 0x3d
            "SATA 14",                      //#define OEM_SATA_PORT14 0x3e
            "SATA 15",                      //#define OEM_SATA_PORT15 0x3f
            
            "PCIE SLOT 0",                  //#define PCIE_SLOT_00  0x40
            "PCIE SLOT 1",                  //#define PCIE_SLOT_01  0x41
            "PCIE SLOT 2",                  //#define PCIE_SLOT_02  0x42
            "PCIE SLOT 3",                  //#define PCIE_SLOT_03  0x43
            "PCIE SLOT 4",                  //#define PCIE_SLOT_04  0x44
            "PCIE SLOT 5",                  //#define PCIE_SLOT_05  0x45
            "PCIE SLOT 6",                  //#define PCIE_SLOT_06  0x46
            "PCIE SLOT 7",                  //#define PCIE_SLOT_07  0x47
            "PCIE SLOT 8",                  //#define PCIE_SLOT_08  0x48
            "PCIE SLOT 9",                  //#define PCIE_SLOT_09  0x49
            "PCIE SLOT 10",                 //#define PCIE_SLOT_10  0x4a
            "PCIE SLOT 11",                 //#define PCIE_SLOT_11  0x4b
            "PCIE SLOT 12",                 //#define PCIE_SLOT_12  0x4c
            "PCIE SLOT 13",                 //#define PCIE_SLOT_13  0x4d
            "PCIE SLOT 14",                 //#define PCIE_SLOT_14  0x4e
            "PCIE SLOT 15",                 //#define PCIE_SLOT_15  0x4f
        
            "PCIE SLOT 16",                 //#define PCIE_SLOT_00  0x50
            "PCIE SLOT 17",                 //#define PCIE_SLOT_01  0x51
            "PCIE SLOT 18",                 //#define PCIE_SLOT_02  0x52
            "PCIE SLOT 19",                 //#define PCIE_SLOT_03  0x53
            "PCIE SLOT 20",                 //#define PCIE_SLOT_04  0x54
            "PCIE SLOT 21",                 //#define PCIE_SLOT_05  0x55
            "PCIE SLOT 22",                 //#define PCIE_SLOT_06  0x56
            "PCIE SLOT 23",                 //#define PCIE_SLOT_07  0x57
            "PCIE SLOT 24",                 //#define PCIE_SLOT_08  0x58
            "PCIE SLOT 25",                 //#define PCIE_SLOT_09  0x59
            "PCIE SLOT 26",                 //#define PCIE_SLOT_10  0x5a
            "PCIE SLOT 27",                 //#define PCIE_SLOT_11  0x5b
            "PCIE SLOT 28",                 //#define PCIE_SLOT_12  0x5c
            "PCIE SLOT 29",                 //#define PCIE_SLOT_13  0x5d
            "PCIE SLOT 30",                 //#define PCIE_SLOT_14  0x5e
            "PCIE SLOT 31",                 //#define PCIE_SLOT_15  0x5f
            
            "VMD 1",                        //#define VMD_01  0x60
            "VMD 2",                        //#define VMD_02  0x61
            "VMD 3",                        //#define VMD_03  0x62
            "VMD 4",                        //#define VMD_04  0x63
            "VMD 5",                        //#define VMD_05  0x64
            "VMD 6",                        //#define VMD_06  0x65
            "VMD 7",                        //#define VMD_07  0x66
            "VMD 8",                        //#define VMD_08  0x67
            "VMD 9",                        //#define VMD_09  0x68
            "VMD 10",                       //#define VMD_10  0x69
            "VMD 11",                       //#define VMD_11  0x6A
            "VMD 12",                       //#define VMD_12  0x6B
            "VMD 13",                       //#define VMD_13  0x6C
            "VMD 14",                       //#define VMD_14  0x6D
            "VMD 15",                       //#define VMD_15  0x6E
            "VMD 16",                       //#define VMD_16  0x6F
            
            //"ENTER SETUP",                  //#define ENTER_SETUP 0xFE
            //"UNKNOWN",                      //#define UNKNOWN     0xFF
            })
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003>>++        
        //Ex Boot Sequence table 
        Name(EBST, Package() {              //Type              \LenovoPkg\Include\OemExBootOrderCommon.h
            "Excluded from boot order",                         //0x00
            
            "DISKETTE",                     //#define DISKETTE    0x01
            "HDD",                          //#define HDD         0x02
            "CDROM",                        //#define CDROM       0x03
            "PCMCIA",                       //#define PCMCIA      0x04
            "USB",                          //#define USB         0x05
            "NETWORK",                      //#define NETWORK     0x06
            "HDD LOCKED",                   //#define HDD_LOCKED  0x07
            "USB FLOPPY",                   //#define USB_FLOPPY  0x08
            "Other Device",                 //#define UEFI_BOOT   0x09
            "LEGACY BOOT",                  //#define LEGACY_BOOT 0x0A
            "OTHERS",                       //#define OTHERS      0x0B
            
            "VLST Type 0C",                                     //0x0C
            "VLST Type 0D",                                     //0x0D
            "VLST Type 0E",                                     //0x0E
            "VLST Type 0F",                                     //0x0F
            
            "USB HDD 0",                      //#define OEM_USB_KEY     0x10
            "USB HDD 1",                      //#define OEM_USB_FLOPPY  0x11
            "USB HDD 2",                      //#define OEM_USB_HDD     0x12
            "USB HDD 3",                    //#define OEM_USB_CDROM   0x13
            
            "USB HDD 4",                                     //0x14
            "USB HDD 5",                                     //0x15
            "USB HDD 6",                                     //0x16
            "USB HDD 7",                                     //0x17
            "USB HDD 8",                                     //0x18
            "USB HDD 9",                                     //0x19
            "USB CDROM 0",                                     //0x1A
            "USB CDROM 1",                                     //0x1B
            "USB CDROM 2",                                     //0x1C
            "USB CDROM 3",                                     //0x1D
            "USB CDROM 4",                                     //0x1E
            "USB CDROM 5",                                     //0x1F
            
            "Network 0",                    //#define NETWORK_01  0x20
            "Network 1",                    //#define NETWORK_02  0x21
            "Network 2",                    //#define NETWORK_03  0x22
            "Network 3",                    //#define NETWORK_04  0x23
            "Network 4",                    //#define NETWORK_05  0x24
            "Network 5",                    //#define NETWORK_06  0x25
            "Network 6",                    //#define NETWORK_07  0x26
            "Network 7",                    //#define NETWORK_08  0x27
            "Network 8",                    //#define NETWORK_09  0x28
            "Network 9",                   //#define NETWORK_10  0x29
            "Network 10",                   //#define NETWORK_11  0x2a
            "Network 11",                   //#define NETWORK_12  0x2b
            "Network 12",                   //#define NETWORK_13  0x2c
            "Network 13",                   //#define NETWORK_14  0x2d
            "Network 14",                   //#define NETWORK_15  0x2e
            "Network 15",                   //#define NETWORK_16  0x2f
            
            "SATA 0",                       //#define OEM_SATA_PORT0  0x30
            "SATA 1",                       //#define OEM_SATA_PORT1  0x31
            "SATA 2",                       //#define OEM_SATA_PORT2  0x32
            "SATA 3",                       //#define OEM_SATA_PORT3  0x33
            "SATA 4",                       //#define OEM_SATA_PORT4  0x34
            "SATA 5",                       //#define OEM_SATA_PORT5  0x35
            "SATA 6",                       //#define OEM_SATA_PORT6  0x36
            "SATA 7",                       //#define OEM_SATA_PORT7  0x37
            "SATA 8",                       //#define OEM_SATA_PORT8  0x38
            "SATA 9",                       //#define OEM_SATA_PORT9  0x39
            "SATA 10",                      //#define OEM_SATA_PORT10 0x3a
            "SATA 11",                      //#define OEM_SATA_PORT11 0x3b
            "SATA 12",                      //#define OEM_SATA_PORT12 0x3c
            "SATA 13",                      //#define OEM_SATA_PORT13 0x3d
            "SATA 14",                      //#define OEM_SATA_PORT14 0x3e
            "SATA 15",                      //#define OEM_SATA_PORT15 0x3f
            
            "PCIE SLOT 0",                  //#define PCIE_SLOT_00  0x40
            "PCIE SLOT 1",                  //#define PCIE_SLOT_01  0x41
            "PCIE SLOT 2",                  //#define PCIE_SLOT_02  0x42
            "PCIE SLOT 3",                  //#define PCIE_SLOT_03  0x43
            "PCIE SLOT 4",                  //#define PCIE_SLOT_04  0x44
            "PCIE SLOT 5",                  //#define PCIE_SLOT_05  0x45
            "PCIE SLOT 6",                  //#define PCIE_SLOT_06  0x46
            "PCIE SLOT 7",                  //#define PCIE_SLOT_07  0x47
            "PCIE SLOT 8",                  //#define PCIE_SLOT_08  0x48
            "PCIE SLOT 9",                  //#define PCIE_SLOT_09  0x49
            "PCIE SLOT 10",                 //#define PCIE_SLOT_10  0x4a
            "PCIE SLOT 11",                 //#define PCIE_SLOT_11  0x4b
            "PCIE SLOT 12",                 //#define PCIE_SLOT_12  0x4c
            "PCIE SLOT 13",                 //#define PCIE_SLOT_13  0x4d
            "PCIE SLOT 14",                 //#define PCIE_SLOT_14  0x4e
            "PCIE SLOT 15",                 //#define PCIE_SLOT_15  0x4f
        
            "PCIE SLOT 16",                 //#define PCIE_SLOT_00  0x50
            "PCIE SLOT 17",                 //#define PCIE_SLOT_01  0x51
            "PCIE SLOT 18",                 //#define PCIE_SLOT_02  0x52
            "PCIE SLOT 19",                 //#define PCIE_SLOT_03  0x53
            "PCIE SLOT 20",                 //#define PCIE_SLOT_04  0x54
            "PCIE SLOT 21",                 //#define PCIE_SLOT_05  0x55
            "PCIE SLOT 22",                 //#define PCIE_SLOT_06  0x56
            "PCIE SLOT 23",                 //#define PCIE_SLOT_07  0x57
            "PCIE SLOT 24",                 //#define PCIE_SLOT_08  0x58
            "PCIE SLOT 25",                 //#define PCIE_SLOT_09  0x59
            "PCIE SLOT 26",                 //#define PCIE_SLOT_10  0x5a
            "PCIE SLOT 27",                 //#define PCIE_SLOT_11  0x5b
            "PCIE SLOT 28",                 //#define PCIE_SLOT_12  0x5c
            "PCIE SLOT 29",                 //#define PCIE_SLOT_13  0x5d
            "PCIE SLOT 30",                 //#define PCIE_SLOT_14  0x5e
            "PCIE SLOT 31",                 //#define PCIE_SLOT_15  0x5f
            
            "VMD 0",                        //#define VMD_01  0x60
            "VMD 1",                        //#define VMD_02  0x61
            "VMD 2",                        //#define VMD_03  0x62
            "VMD 3",                        //#define VMD_04  0x63
            "VMD 4",                        //#define VMD_05  0x64
            "VMD 5",                        //#define VMD_06  0x65
            "VMD 6",                        //#define VMD_07  0x66
            "VMD 7",                        //#define VMD_08  0x67
            "VMD 8",                        //#define VMD_09  0x68
            "VMD 9",                       //#define VMD_10  0x69
            "VMD 10",                       //#define VMD_11  0x6A
            "VMD 11",                       //#define VMD_12  0x6B
            "VMD 12",                       //#define VMD_13  0x6C
            "VMD 13",                       //#define VMD_14  0x6D
            "VMD 14",                       //#define VMD_15  0x6E
            "VMD 15",                       //#define VMD_16  0x6F
            
            //"ENTER SETUP",                  //#define ENTER_SETUP 0xFE
            //"UNKNOWN",                      //#define UNKNOWN     0xFF
            })
//EIP611699 [USI][Lenovo-AIO][M90a-2] Use cfgwin to obtain the default value of the AlarmDate item in the BIOS does not match the BIOS and Layout_1.6 >>*            
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003<<++
//EIP590324 [USI][Lenovo-AIO][M90a-2] "cfgwin" message has error.>>++ //EIP578994>>**        
        //the first year start from DEFAULT_YEAR
        Name(VR01, Package() {			//Value
            "2020", "2021", "2022", "2023", "2024", "2025", "2026", "2027", "2028",
            "2029", "2030", "2031", "2032", "2033", "2034", "2035", "2036", "2037", "2038",
            "2039", "2040", "2041", "2042", "2043", "2044", "2045", "2046", "2047", "2048",
            "2049", "2050", "2051", "2052", "2053", "2054", "2055", "2056", "2057", "2058",
            "2059", "2060", "2061", "2062", "2063", "2064", "2065", "2066", "2067", "2068",
            "2069", "2070", "2071", "2072", "2073", "2074", "2075", "2076", "2077", "2078",
            "2079", "2080", "2081", "2082", "2083", "2084", "2085", "2086", "2087", "2088",
            "2089", "2090", "2091", "2092", "2093", "2094", "2095", "2096", "2097", "2098",
            "2099"
        })
//EIP590324 [USI][Lenovo-AIO][M90a-2] "cfgwin" message has error.<<++ //EIP578994<<**
//EIP611699 [USI][Lenovo-AIO][M90a-2] Use cfgwin to obtain the default value of the AlarmDate item in the BIOS does not match the BIOS and Layout_1.6 <<* 
        Name(VR02, Package() {			//Value
            "00","01", "02", "03", "04", "05", "06", "07", "08", "09", "10","11","12"
        })

        Name(VR03, Package() {			//Value //102
            "00","01","02","03","04","05","06","07","08","09",
            "10","11","12","13","14","15","16","17","18","19",
            "20","21","22","23","24","25","26","27","28","29",
            "30","31"
        })

        Name(VR04, Package() {			//Value 101
            "00","01","02","03","04","05","06","07","08","09",
            "10","11","12","13","14","15","16","17","18","19",
            "20","21","22","23"
        })

        Name(VR05, Package() {			//Value
            "00", "01", "02", "03", "04", "05", "06", "07", "08", "09",
            "10", "11", "12", "13", "14", "15", "16", "17", "18", "19",
            "20", "21", "22", "23", "24", "25", "26", "27", "28", "29",            
            "30", "31", "32", "33", "34", "35", "36", "37", "38", "39",
            "40", "41", "42", "43", "44", "45", "46", "47", "48", "49",
            "50", "51", "52", "53", "54", "55", "56", "57", "58", "59"
        })
        //
        // Password encoding
        //
        Name(PENC, Package() {
            "ascii"//, "scancode"
        })

        //
        // Keyboard language - used only for Scancode
        //
        Name(PKBD, Package() {
            "us", "fr", "gr"
        })

        //
        // Password type
        //
        Name(PTYP, Package() {
            "pap", "pop",           // 0, 1
            
            "uhdp0", "mhdp0",       // 2, 3   // User HDD password, Master HDD password
            "uhdp1", "mhdp1",       // 4, 5   // User HDD password, Master HDD password
            "uhdp2", "mhdp2",       // 6, 7   
            "uhdp3", "mhdp3",       // 8, 9   
            "uhdp4", "mhdp4",       //10,11   // User HDD password, Master HDD password
            "uhdp5", "mhdp5",       //12,13   
            "uhdp6", "mhdp6",       //14,15   
            "uhdp7", "mhdp7",       //16,17   
            "uhdp8", "mhdp8",       //18,19   
            "uhdp9", "mhdp9",       //20,21   
            "uhdp10", "mhdp10",     //22,23   // User HDD password, Master HDD password
            "uhdp11", "mhdp11",     //24,25   // User HDD password, Master HDD password
            "uhdp12", "mhdp12",     //26,27   
            "uhdp13", "mhdp13",     //28,29   
            "uhdp14", "mhdp14",     //30,31   // User HDD password, Master HDD password
            "uhdp15", "mhdp15",     //32,33   
            "uhdp16", "mhdp16",     //34,35   
            "uhdp17", "mhdp17",     //36,37   
            "uhdp18", "mhdp18",     //38,39   
            "uhdp19", "mhdp19",     //40,41   
            
            "unvp0", "mnvp0",       //42,43   // User NVMe password, Master NVMe password
            "unvp1", "mnvp1",       //44,45   
            "unvp2", "mnvp2",       //46,47   
            "unvp3", "mnvp3",       //48,49   
            "unvp4", "mnvp4",       //50,51   
            "unvp5", "mnvp5",       //52,53   
            "unvp6", "mnvp6",       //54,55   
            "unvp7", "mnvp7",       //56,57   
            "unvp8", "mnvp8",       //58,59   
            "unvp9", "mnvp9",       //60,61   
            "unvp10", "mnvp10",     //62,63   
            "unvp11", "mnvp11",     //64,65   
            "unvp12", "mnvp12",     //66,67   
            "unvp13", "mnvp13",     //68,69   
            "unvp14", "mnvp14",     //70,71   
            "unvp15", "mnvp15",     //72,73   
            "unvp16", "mnvp16",     //74,75   
            "smp",                  //76 is SMP
        })
        
        //
        // TPM Chip type
        //
        Name(TTYP, Package() {
            "","tpm12","ftpm", "tpm20"
        })
        //
        // Opcode
        //
        Name(OPCD, Package() {
            "WmiOpcodePasswordType",            //0
            "WmiOpcodePasswordCurrent01",       //1
            "WmiOpcodePasswordCurrent02",       //2
            "WmiOpcodePasswordCurrent03",       //3
            "WmiOpcodePasswordCurrent04",       //4
            "WmiOpcodePasswordNew01",           //5
            "WmiOpcodePasswordNew02",           //6
            "WmiOpcodePasswordNew03",           //7
            "WmiOpcodePasswordNew04",           //8
            "WmiOpcodePasswordEncode",          //9
            "WmiOpcodePasswordSetUpdate",       //10
            "WmiOpcodePasswordAdmin",           //11
            "WmiOpcodeTPM",                     //12
            "WmiOpcodePasswordFree",            //13
            //****** DO NOT MODIFY UPON THIS LINE *******/
        })
       
        Name(UMTP, Package() {
            "muhdp0", 
            "muhdp1", 
            "muhdp2", 
            "muhdp3", 
            "muhdp4", 
            "muhdp5", 
            "muhdp6", 
            "muhdp7", 
            "muhdp8", 
            "muhdp9", 
            "muhdp10", 
            "muhdp11", 
            "muhdp12", 
            "muhdp13", 
            "muhdp14", 
            "muhdp15", 
            "muhdp16", 
            "muhdp17", 
            "muhdp18", 
            "muhdp19", 
            "munvp0", //for NVMe
            "munvp1", 
            "munvp2", 
            "munvp3", 
            "munvp4", 
            "munvp5", 
            "munvp6", 
            "munvp7", 
            "munvp8", 
            "munvp9", 
        })
        //
        // Mutex to protect WMI related buffers
        //
        Mutex(MWMI, 7)                                                  //@WMI13

        //
        // Local buffers
        //
        Name(PCFG, Buffer(48) {})        // Password configuration  //@WMI16
        Name(IBUF, Buffer(512) {})      // Input buffer
        Name(ILEN, 0)                   // Input buffer length (without terminator) //@WMI15
        Name(PSTR, Buffer(129) {})      // Temporary buffer for Password

        // to check exclude items
 //       Method(CEXC, 2) {      
 //               If(LEqual(INCL, Arg1)){
 //                   Concatenate(Arg0, ";[Excluded from boot order:", Local1)
 //                   }
 //               Else {
 //                   Store( Arg0, Local1 )
 //                   If(LNotEqual(Arg1, 0)){
 //                       Concatenate(Arg0, ":", Local1)
 //                       }
 //                      }
 //               Return(Local1)
 //               }
                
        //
        // WQA0() - Data block query for Lenovo_BiosSetting
        //
        // This method returns the instance data for the specified
        // instance index.
        //
        //     Arg0: Instance index of data block
        //
        //     Return: Error string.
        //
        Method(WQA0, 1) {
            Acquire(MWMI, 0xffff)       // Serialize buffer access      //@WMi13
            Store( 0x1, DBGP )//ZDF DEBUG
            Name(STR2, Buffer(50) {})    // buffer for str2
            //
            // Invoke SMI to get the item ID and its current setting
            // from the instance index.
            //
            //Store(0, BSST)
            Store(0, BSTL)  //Clear Buffer
            
            Store(WMIS(0, Arg0), Local4)
            If (LNotEqual(Local4, 5)) {//exclude show only items
                If (LNotEqual(Local4, 0)) {
                    Release(MWMI)                                           //@WMI13
                    Return("")
                }
            }
            Store(DerefOf(Index(ITEM, WITM)), Local0)
            //thinkpad style
            Store(DerefOf(Index(Local0, 0)), Local1) // Local1: Selection type
            Store(DerefOf(Index(Local0, 1)), Local2) // Local2: Item name

            If (LLess(Local1, 100)) {
                //
                // Single selection
                //
                Concatenate(Local2, ",", Local6)   //'item name' + ','
                If(LEqual(BID, 0x0F)) { //Tiny
                    Store(DerefOf(Index(VSLF, Local1)), Local3)
                }
                Else {
                    If(LEqual(BID, 0x03)) { //Midtown_LI
                        Store(DerefOf(Index(VSML, Local1)), Local3)
                    }
                    ElseIf(LEqual(BID, 0x04)) { //Midtown_LC
                        Store(DerefOf(Index(VSML, Local1)), Local3)
                    }
                    Else {
                        Store(DerefOf(Index(VSEL, Local1)), Local3)
                    }
                }
                
                //Special judgment for the special item ,
                //For the condition that the setup value is extremely large , like 0xff
                //Judge the Index in Local1 separately , then see if the value in WSEL is that we want 
                // Splice its corresponding string manually if the Index and value both meet the request.
                //If(LEqual(Local1, 43)){
                //    If(LEqual(WSEL, 2)){
                //        Concatenate(Local6, DerefOf(Index(Local3, 1)), Local7)  
                //    }
                //    Else{
                //        Concatenate(Local6, DerefOf(Index(Local3, WSEL)), Local7)  
                //    }
                //}
                //Else{
                //    Concatenate(Local6, DerefOf(Index(Local3, WSEL)), Local7)  
                //}
                
                Concatenate(Local6, DerefOf(Index(Local3, WSEL)), Local7)  //'item name,' + 'value'
                // show item's selectable value
                Concatenate(Local7, ";[Optional:", Local6)     // 'item name,value' + ';[Optional:'
                Store(0, Local7)
                Store(0, Local0)
                Store(SizeOf(Local3), Local5)
                While(LLess(Local7, Local5)) {
                    Store(DerefOf(Index(Local3, Local7)), STR2)
                    Store(DerefOf(Index(STR2, 0)), Local2)
             
                    If(LNotEqual(Local2,0)){ //check if it is ""
                    
                        If(LNotEqual(Local0,0)){
                            Concatenate(Local6, ",", Local1)
                            Store(Local1, Local6)
                            }
            
                        Concatenate(Local6, DerefOf(Index(Local3, Local7)), Local1)
                        Store(Local1, Local6)
                        Increment(Local0)
                        }
                    Increment(Local7)
                }
           
                Concatenate(Local6, "]", Local7)
                // show item's status when item is show only
                
                If (LEqual(Local4, 5)) {//exclude show only
                
                    Concatenate(Local7, "[Status:ShowOnly]", Local6)
                    Store(Local6, Local7)
                    }
                
             } ElseIf (LEqual(Local1, 100)){
                
                Store(0, Local4)
                Name(STR1, Buffer(129) {0})    // buffer for str1
                //Name(STR1, Buffer() {0x10, 0x11, 0x12, 0x31, 0x32})    // buffer for str1
                Store(BSTL, STR1)
                Store(0, BSTL)  //Clear Buffer
                //
                // List style selection
                //
                While(LLess(Local4, 129)) {
                    Store(DerefOf(Index(STR1, Local4)), Local5)
                    
                    If(LEqual(Local5,0)){
                    }ElseIf(LEqual(Local5,0xfb)){
                        Concatenate(Local2, ":", Local7)
                        Store(Local7, Local2)
                    }ElseIf(LEqual(Local5,0xfc)){
                        Concatenate(Local2, ",", Local7)
                        Store(Local7, Local2)
                    }ElseIf(LEqual(Local5,0xfd)){
                        Concatenate(Local2, ";", Local7)
                        Store(Local7, Local2)
                    }ElseIf(LEqual(Local5,0xfe)){
                        Concatenate(Local2, "[Excluded from boot order:", Local7)
                        Store(Local7, Local2)
                    }ElseIf(LEqual(Local5,0xff)){
                        Concatenate(Local2, "]", Local7)
                        Store(Local7, Local2)
                    }ElseIf(LLess(Local5, SizeOf(VLST))) {
                        //Concatenate(Local2, Derefof(Index(VLST, Local5)), Local7) //EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003--
                        Concatenate(Local2, Derefof(Index(EBST, Local5)), Local7) //EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003++
                        //Concatenate(Local7, ":", Local2)
                        Store(Local7, Local2)
                    }
                    
                    Increment(Local4)
                }
                
	            Store(Local2, Local7)                                   //@WMI13
            } ElseIf (LEqual(Local1, 101)) {	    
                    Store( 0, Local2 )
                    Store(DerefOf(Index(Local0, 1)), Local2) // Local2: Item name
                    Concatenate(Local2, ",", Local6)
	            Concatenate(Local6, "[", Local7)
                    Concatenate(Local7, Derefof(Index(VR04, RTC3)), Local6)
                    Concatenate(Local6, ":", Local7)
                    Concatenate(Local7, Derefof(Index(VR05, RTC4)), Local6)
                    Concatenate(Local6, ":", Local7)
                    Concatenate(Local7, Derefof(Index(VR05, RTC5)), Local6)
                    Concatenate(Local6, "]", Local7)
	                
	                If (LEqual(Local4, 5)) {//exclude show only	                
	                	Concatenate(Local7, "[Status:ShowOnly]", Local6)
	                    Store(Local6, Local7)
	                    }
                   // Store(Local6, Local7)

                }ElseIf (LEqual(Local1, 102)) {
                    Store( 0, Local2 )
                    Store(DerefOf(Index(Local0, 1)), Local2) // Local2: Item name
	            Concatenate(Local2, ",", Local6)
	            Concatenate(Local6, "[", Local7)
                    Concatenate(Local7, Derefof(Index(VR02, RTC1)), Local6)
                    Concatenate(Local6, "/", Local7)
                    Concatenate(Local7, Derefof(Index(VR03, RTC2)), Local6)
                    Concatenate(Local6, "/", Local7)
                    Concatenate(Local7, Derefof(Index(VR01, RTC0)), Local6)
                    Concatenate(Local6, "]", Local7)
	                If (LEqual(Local4, 5)) {//exclude show only
	                	Concatenate(Local7, "[Status:ShowOnly]", Local6)
	                    Store(Local6, Local7)
	                    }
                   // Store(Local6, Local7)
                }ElseIf (LEqual(Local1, 103)) {
                    Store( 0, Local2 )
                    Store(DerefOf(Index(Local0, 1)), Local2) // Local2: Item name
	                Concatenate(Local2, ",", Local6)
	                Concatenate(Local6, "[", Local7)
                    Concatenate(Local7, Derefof(Index(VR04, RTC6)), Local6)
                    Concatenate(Local6, ":", Local7)
                    Concatenate(Local7, Derefof(Index(VR05, RTC7)), Local6)
                    Concatenate(Local6, ":", Local7)
                    Concatenate(Local7, Derefof(Index(VR05, RTC8)), Local6)
                    Concatenate(Local6, "]", Local7)
	                If (LEqual(Local4, 5)) {//exclude show only
	                
	                	Concatenate(Local7, "[Status:ShowOnly]", Local6)
	                    Store(Local6, Local7)
	                    }
                   // Store(Local6, Local7)
                }
            Release(MWMI)                                               //@WMI13
            Store( 0xE1, DBGP )//ZDF DEBUG
            Return(Local7)                                              //@WMI13
        }
        
        //
        // WQAD() - Data block query for Lenovo_BatteryInformation
        //
        // This method returns the instance data for the specified
        // instance index.
        //
        //     Arg0: Instance index of data block
        //
        //     Return: Error string.
        //
        Method(WQAD, 1) {
            Acquire(MWMI, 0xffff)       // Serialize buffer access      //@WMi13
            Store( 0x1, DBGP )//ZDF DEBUG
            //Name(STR3, Buffer(129) {})    // buffer for str2
            Store(0, BTST)
            //
            // Invoke SMI to get the item ID and its current setting
            // from the instance index.
            //
            Store(WMIS(7, Arg0), Local4)
            If (LNotEqual(Local4, 0)) {     //Not WmiSuccess, Return
                Release(MWMI)                                           //@WMI13
                Return(DerefOf(Index(RETN, Local4)))
            }
            
            Store(DerefOf(Index(BTIF, WITM)), Local0)
            //Store(DerefOf(Index(Local0, 0)), Local1) // Local1: Selection type
            Store(DerefOf(Index(Local0, 1)), Local2) // Local2: Item name
            Concatenate(Local2, ": ", Local6)
            Concatenate(Local6, ToString(BTST), Local7)
            
            Release(MWMI)                                               //@WMI13
            Store( 0xE1, DBGP )//ZDF DEBUG
            Return(Local7)                                              //@WMI13
        }

        //
        // WMA1() - Method execution for Lenovo_SetBiosSetting
        //
        //       Arg0 is instance being queried
        //       Arg1 is the method ID
        //       Arg2 is the method data passed
        //
        //       Format: item,setting[,password,encode,kbdlang];
        //
        //       Example:
        //           - "WakeOnLAN,Enable;"
        //           - "WakeOnLAN,Enable,pswd,ascii,us;"
        //           - "WakeOnLAN,Enable,191f1120,scancode;"
        //
        Method(WMA1, 3) {
            Acquire(MWMI, 0xffff)                                       //@WMi13
            Store( 0x02, DBGP )//ZDF DEBUG

            Store(WSET(Arg2), Local0)
            Release(MWMI)                                               //@WMI13
            Return(DerefOf(Index(RETN, Local0)))
        }


        //
        // Methods for Lenovo_SaveBiosSettings
        //
        //       Arg0 is instance being queried
        //       Arg1 is the method ID
        //       Arg2 is the method data passed
        //
        //       Format: [password,encode,kbdlang;]
        //
        //       Example:
        //           - ""
        //           - "pswd,ascii,us;"
        //           - "191f1120,scancode;"
        //
        Method(WMA2, 3) {
            Acquire(MWMI, 0xffff)                                       //@WMi13
            //CLRP()
            
            Store(CARG(Arg2), Local0)
            If (LEqual(Local0, 0x00)) {
                If (LNotEqual(ILEN, 0)) {
                    Store(CPAS(IBUF, 0), Local0) // Check password format
                }
                If (LEqual(Local0, 0x00)) {
                    Store(WMIS(2, 0), Local0)   // Invoke SMI
                }
            }
            
            //CLRP()
            Release(MWMI)                                               //@WMI13
            Return(DerefOf(Index(RETN, Local0)))
        }

        //

        //
        // Methods for Lenovo_DiscardBiosSettings
        //
        //       Arg0 is instance being queried
        //       Arg1 is the method ID
        //       Arg2 is the method data passed
        //
        Method(WMA3, 3) {
            Acquire(MWMI, 0xffff)                                       //@WMi13
            Store(2, Local0)  // Default errror
            If (LLessEqual(Sizeof(Arg2), 512)) {
                Store(Arg2, IBUF)  // String=>Buffer
                Store(CPAS(IBUF, 0), Local0)
            }

            Store(WMIS(3, 0), Local0)  // Invoke SMI

            Release(MWMI)                                               //@WMI13
            Return(DerefOf(Index(RETN, Local0)))
        }

        //
        // Method for Lenovo_LoadDefaultSettings
        //
        //       Arg0 is instance being queried
        //       Arg1 is the method ID
        //       Arg2 is the method data passed
        //
        Method(WMA4, 3) {
            Acquire(MWMI, 0xffff)                                       //@WMi13
            
            Store(CARG(Arg2), Local0)
            If (LEqual(Local0, 0x00)) {
                If (LNotEqual(ILEN, 0)) {
                    Store(CPAS(IBUF, 0), Local0) // Check password format
                }
                If (LEqual(Local0, 0x00)) {
                    Store(WMIS(4, 0), Local0)   // Invoke SMI
                }
            }
            
            Release(MWMI)                                               //@WMI13
            Return(DerefOf(Index(RETN, Local0)))
        }

        //
        // Method for Lenovo_BiosPasswordSettings
        //   To catch the settings about BIOS password under Ubuntu 
        //     use this function.
        //
        //     Arg0: Instance index of data block
        //
        Method(WQA5, 1) {                                               //@WMI16
            Acquire(MWMI, 0xffff)                                       //@WMi13
            Store(WMIS(5, 0), Local0)           // Invoke SMI
            
            Store(WSPM, Index(PCFG, 0))                                //PasswordMode
            Store(WSPS, Index(PCFG, 4))                                //PasswordState
            Store(WSMN, Index(PCFG, 8))                                //MinLength
            Store(WSMX, Index(PCFG, 12))                               //MaxLength
            Store(WSEN, Index(PCFG, 16))                               //SupportedEncodings
            Store(WSKB, Index(PCFG, 20))                               //SupportedKeyboard
            
            Store(HDUP, Index(PCFG, 24))                               //HardDiskUserPasswordState
            Store(HDMP, Index(PCFG, 28))                               //HardDiskMasterPasswordState
            Store(NUPS, Index(PCFG, 32))                               //NvmeUserPasswordState
            Store(NMPS, Index(PCFG, 36))                               //NvmeMasterPasswordState
            
            Release(MWMI)                                               //@WMI13
            Return(PCFG)
        }

        //
        // Method for Lenovo_SetBiosPassword
        // BIOS Password Change under Linux and CFGWin tool use this interface .
        //       Arg0 is instance being queried
        //       Arg1 is the method ID
        //       Arg2 is the method data passed
        //
        //       Format: type,current,new,encode,kbdlang;
        //
        //       Example:
        //           - "pap,foo,bar,ascii,us;"
        //           - "pop,foo,bar,ascii,us;"
        //           - "hdd0,foo,bar,ascii,us;"
        //
        Method(WMA6, 3) {
            CMSW(0xE0,0x01)
            Acquire(MWMI, 0xffff)                                       //@WMi13
            If (LEqual(SizeOf(Arg2), 0)) {
                Store(2, Local0)
            } Else {
                Store(CARG(Arg2), Local0)
                If (LEqual(Local0, 0)) {
                    If (LNotEqual(ILEN, 0)) {
                        Store(SPAS(IBUF), Local0)   // Set password parameter
                    }
                    If (LEqual(Local0, 0)) {
                        Store(WMIS(6, 0), Local0)  // Invoke SMI
                    }
                }
            }
            Release(MWMI)                                               //@WMI13
            Return(DerefOf(Index(RETN, Local0)))
        }
        
        //
        // Method for Lenovo_WmiOpcodeInterface
        //
        //       Arg0 is instance being queried
        //       Arg1 is the method ID
        //       Arg2 is the method data passed
        //
        //       Format: type
        //
        //       Example:
        //           - "Opcode"+"value"
        //           - "pop"
        //           - "uhdp0"
        //           - "muhdp0"
        //
        //
        //     Local0 is the RETN index.
        //     Local1 is the index in While, Buffer
        //     Local2 is the string offset to check.
        //     Local3 
        //     Local4 is the selection type.
        //     Local5 is the length of Arg2
        //     Local6 is the OPCD index.
        //
        Method(WMA7, 3) {
            Acquire(MWMI, 0xffff)                                       //@WMi13
            Store(0xff, OPTY)   //Init
            
            Store(2, Local0)    //Invalid Parameter
            Store(Sizeof(Arg2), Local5)  //size of method data passed
            Decrement(Local5)   //remove ended ';'
            Store(Ones,Local7)  //Init
            
            //DEBUG START
            //Store(Arg2, IBUF)  // String=>Buffer
            //Store(IBUF,BSST)
            //SHOW INPUT STRING
            //Store(WMIS(0xcd, 0), Local0)  // Invoke SMI
            //Store(2, Local0)
            //<< DEBUG END
            
            If (LNotEqual(SizeOf(Arg2), 0)) {
                Store(Arg2, IBUF)  // String=>Buffer
                
                Store(GSEL(OPCD, IBUF, 0), Local6)  //Local6 : (index) Get selection index for matched string
                If (LNotEqual(Local6, Ones)) { //Found
                    Store(DerefOf(Index(OPCD, Local6)), Local4) //Local4: string corresponding to the string index
                    Store(Sizeof(Local4), Local2)  //Local2 : size of string 
                    Store(DerefOf(Index(IBUF, Local2)), Local3)//Local3 : terminal of the string in IBUF
                    If (LOr(LEqual(Local3, 0x2c),LEqual(Local3, 0x3a))) {  //',' ':'
                        Increment(Local2)  // compare the string terminal with ',' ':' and decrease 
                    }
                    
                    If (LEqual(Local6, 0)) {    //"WmiOpcodePasswordType",
                        Store(GSEL(PTYP, IBUF, Local2), Local7)  //Local7 : index for password type
                        If (LNotEqual(Local7, Ones)) {  //Found
                            Store(Local7, WPTY)  //Store the password type in WPTY
                            Store(0, Local0)
                        }Else{
                            Store(GSEL(UMTP, IBUF, Local2), Local7)
                            If (LNotEqual(Local7, Ones)) {  //Found
                                Store(0xfe, WPTY)
                                Store(Local7, UMTY)
                                Store(0, Local0)
                            }
                        }
                    }
                    
                    ElseIf(LEqual(Local6, 1)){     //"WmiOpcodePasswordCurrent01",
                        Store(0, Local1)    //index in PSTR
                        Store(0, PSTR)
                        
                        While(LLess(Local2, Local5)) {
                            Store(DerefOf(Index(IBUF, Local2)), Index(PSTR, Local1))
                            Increment(Local2)
                            Increment(Local1)
                        }
                        
                        Store(PSTR, WPAS)                  //STORE PASSWORD IN WPAS 
                        Store(0, Local0)    //Success
                    }ElseIf(LEqual(Local6, 2)){     //"WmiOpcodePasswordCurrent02",
                        Store(0, Local1)    //index in PSTR
                        Store(0, PSTR)
                        
                        While(LLess(Local2, Local5)) {
                            Store(DerefOf(Index(IBUF, Local2)), Index(PSTR, Local1))
                            Increment(Local2)
                            Increment(Local1)
                        }
                        
                        Store(PSTR, UMOP)
                        Store(0, Local0)    //Success
                    }ElseIf(LEqual(Local6, 3)){     //"WmiOpcodePasswordCurrent03",
                    }ElseIf(LEqual(Local6, 4)){     //"WmiOpcodePasswordCurrent04",
                    }
                    
                    ElseIf(LEqual(Local6, 5)){     //"WmiOpcodePasswordNew01",
                        Store(0, Local1)    //index in PSTR
                        Store(0, PSTR)
                        
                        While(LLess(Local2, Local5)) {
                            Store(DerefOf(Index(IBUF, Local2)), Index(PSTR, Local1))
                            Increment(Local2)
                            Increment(Local1)
                        }
                        
                        Store(PSTR, WPNW)               //STORE NEW PASSWORD IN WPNW
                        Store(0, Local0)    //Success
                    }ElseIf(LEqual(Local6, 6)){     //"WmiOpcodePasswordNew02",
                        Store(0, Local1)    //index in PSTR
                        Store(0, PSTR)
                        
                        While(LLess(Local2, Local5)) {
                            Store(DerefOf(Index(IBUF, Local2)), Index(PSTR, Local1))
                            Increment(Local2)
                            Increment(Local1)
                        }
                        
                        Store(PSTR, UMNP)
                        Store(0, Local0)    //Success
                    }ElseIf(LEqual(Local6, 7)){     //"WmiOpcodePasswordNew03",
                    }ElseIf(LEqual(Local6, 8)){     //"WmiOpcodePasswordNew04",
                    }
                    
                    ElseIf(LEqual(Local6, 9)){     //"WmiOpcodePasswordEncode",
                        Store(GSEL(PENC, IBUF, Local2), Local7)
                        If (LNotEqual(Local7, Ones)) {  //Found
                            Store(Local7, WENC)
                            Store(DerefOf(Index(PENC, Local7)), Local4)
                            Add(Local2, Sizeof(Local4), Local2)
                            Store(DerefOf(Index(IBUF, Local2)), Local3)
                            If (LEqual(Local3, 0x2c)){  //','
                                Increment(Local2)
                            }
                            Store(GSEL(PKBD, IBUF, Local2), Local7)
                            If (LNotEqual(Local7, Ones)) {  //Found
                                Store(Local7, WKBD)
                                Store(0, Local0)    //Success
                            }
                        }
                    }
                    
                    ElseIf(LEqual(Local6, 10)){    //"WmiOpcodePasswordSetUpdate",
                        Store(0, Local0)    //Success
                    }
                    
                    ElseIf(LEqual(Local6, 11)){    //"WmiOpcodePasswordAdmin",
                        Store(0, Local1)    //index in PSTR
                        Store(0, PSTR)
                        
                        While(LLess(Local2, Local5)) {
                            Store(DerefOf(Index(IBUF, Local2)), Index(PSTR, Local1))
                            Increment(Local2)
                            Increment(Local1)
                        }
                        
                        Store(PSTR, WPAP)           //STORE PASSWORD IN WPAP
                        Store(0, Local0)    //Success
                    }
                    
                    ElseIf(LEqual(Local6, 12)){    //"WmiOpcodeTPM",
                        Store(GSEL(TTYP, IBUF, Local2), Local7)
                        If (LNotEqual(Local7, Ones)) {  //Found
                            Store(Local7, TPTY)
                            Store(0, Local0)
                        }
                    }
                    ElseIf(LEqual(Local6, 13)){    //"WmiOpcodePasswordFree",
                        Store(0, Local0)    //Success
                    }
                    Else{
                    }
                    
                    If (LEqual(Local0, 0)) {    //If Success
                        Store(Local6, OPTY)
                        Store(WMIS(0xcd, 0), Local0)  // Invoke SMI
                        
                        //If(LEqual(Local6, 10)){    //"WmiOpcodePasswordSetUpdate",
                        //    CLRP()  //Clear Buffer s
                        //}
                    }
                }
                
                Store(0, IBUF)
            }
            
            Release(MWMI)                                               //@WMI13
            Return(DerefOf(Index(RETN, Local0)))
        }
        
        Name(RE64, Buffer(64) {}) 
        //
        // Method for Lenovo_PreloadLanguage
        //
        // 
        Method(WQC0, 1) {
            Acquire(MWMI, 0xffff)                                       //@WMi13
            Store( 0xb0, CMD7)
            Store( 0, DATA)
            Store( 0, STUS)
            SMIK()    
            Store( DATA, RE64)
            Release(MWMI)      
            Return(RE64) 
        }
        //
        // Method for Lenovo_SetPreloadLanguage
        //
        Method(WMC1, 3) {
            Acquire(MWMI, 0xffff)   
            Store( 0xb1, CMD7 )
            Store( ARG2, DATA)
            Store( 0, STUS)
            SMIK()
            Release(MWMI)    
            Return(DATA)   
        }

        //
        // CARG() - Copy argument to input buffer (IBUF)  //@WMI15
        //
        //     Arg0: String argument
        //
        //     Return: Error code
        //
        // Note: IBUF/ILEN will be set on success.
        //       We assumes IBUF is locked by caller.
        //
        Method(CARG, 1) {
            Store(SizeOf(Arg0), Local0)
            If (LEqual(Local0, 0)) {
                Store(0, IBUF)
                Store(0, ILEN)
                Return(0x00)
            }
            If (LNotEqual(ObjectType(Arg0), 2)) {  // String object?
                Return(0x02)
            }
            If (LGreaterEqual(Local0, 512)) {      // Too long?
                Return(0x02)
            }
            Store(Arg0, IBUF)          // String=>Buffer

            //
            // Check if terminator (';' or '*') exist.
            //
            Decrement(Local0)
            Store(DerefOf(Index(IBUF, Local0)), Local1)
            If (LOr(LEqual(Local1, 0x3B), LEqual(Local1, 0x2a))) {
                //
                // Remove terminator
                //
                Store(0, Index(IBUF, Local0))
                Store(Local0, ILEN)
            } Else {
                Store(SizeOf(Arg0), ILEN)
            }
            Return(0x00)
        }

        //
        // SCMP() - Compare two strings
        //
        //     Arg0: Str1
        //     Arg1: Buffer to parameter
        //     Arg2: Start position in Str2 to compare
        //
        //     Return: 0 ... Not match
        //             1 ... Match
        //
        //     Local0 is the length of Str1.
        //     Local1 is the index to Str1.
        //     Local2 is the index to Str2.
        //     Local3 is the indexed byte of Str1.
        //     Local4 is the indexed byte of Str2.
        //
        // Note: This function compares the length of the str1.
        //       This means "foo" and "food" will match.
        //
        Method(SCMP, 3) {
            Store(SizeOf(Arg0), Local0)        // length of str1
            If (LEqual(Local0, 0)) {
                Return(0)                       // zero size.
            }
            Increment(Local0)
            Name(STR1, Buffer(Local0) {})    // buffer for str1
            Store(Arg0, STR1)            // copy str1
            Decrement(Local0)

            Store(0, Local1)
            Store(Arg2, Local2)
            While(LLess(Local1, Local0)) {
                Store(DerefOf(Index(STR1, Local1)), Local3)
                // to support case insensitive
                If(LGreaterEqual(Local3,0x41)){
                    If(LLessEqual(Local3,0x5a)){
                            Add(Local3,0x20,Local3)     //change to lower case
                        }
                    }
                Store(DerefOf(Index(Arg1, Local2)), Local4)
                // to support case insensitive
                If(LGreaterEqual(Local4,0x41)){
                    If(LLessEqual(Local4,0x5a)){
                            Add(Local4,0x20,Local4)     //change to lower case
                        }
                    }
                
                If(LNotEqual(Local3, Local4)) {
                    Return(0) // different
                }
                Increment(Local1)
                Increment(Local2)
            }
            Store(DerefOf(Index(Arg1, Local2)), Local4)
            If (LEqual(Local4, 0x0)) {
                Return(1) // match
            }
            If (LOr(LEqual(Local4, 0x2c),LOr(LEqual(Local4, 0x3a),LOr(LEqual(Local4, 0x2f),LEqual(Local4, 0x3b))))) {  // ',' or ':' or ';' or '/'
                Return(1) // match
            }
            
            If (LOr(LEqual(Local4, 0x5b),LOr(LEqual(Local4, 0x5d),LOr(LEqual(Local4, 0x2f),LEqual(Local4, 0x3b))))) {  // ']' or ':' or ';' or '/'
                Return(1) // match
            }
            
            Return(0)
        }

        //
        // GITM() - Get item index
        //
        //     Arg0: Buffer to parameter
        //
        //     Return: Item ID
        //             Ones ... not found
        //
        //     Local0 is the index to ITEM.
        //     Local1 is the element count of ITEM.
        //     Local2 is the package element in ITEM.
        //     Local3 is the string for setting.
        //
        Method(GITM, 1) {
            Store(0, Local0)
            Store(SizeOf(ITEM), Local1)
            While(LLess(Local0, Local1)) {
                Store(DerefOf(Index(DerefOf(Index(ITEM, Local0)), 1)), Local3) //Local3 now become the string for settings
                If (SCMP(Local3, Arg0, 0)) {
                    Return(Local0)  //If the compare process succeed , return the nth in "ITEM"
                }
                Increment(Local0) //Not match , add 1
            }
            Return(Ones)  // Not found
        }

        //
        // GSEL() - Get selection index for matched string in package
        //
        //     Arg0: Package for string array
        //     Arg1: Buffer to parameter
        //     Arg2: Start position in parameter to check
        //
        //     Return: Index
        //             Ones ... not found
        //
        //     Local0 is the index to ITEM.
        //     Local1 is the element count of ITEM.
        //     Local2 is the package element in ITEM.
        //     Local3 is the string for setting.
        //
        Method(GSEL, 3) {
            Store(0, Local0)
            Store(SizeOf(Arg0), Local1)
            While(LLess(Local0, Local1)) {
                Store(DerefOf(Index(Arg0, Local0)), Local2)//local2 : the strings for possible options 
                If (SCMP(Local2, Arg1, Arg2)) {//Now : Arg2 :size of options(actually the start position for secondparameter)
                    Return(Local0) // Arg1 :buffer input  Arg0:possibleoptions 
                }                    //the whole compare process ,using possible options to compare with IBUF ,from the Arg2(Startpossion) 
                Increment(Local0)   //if compare finished ,return the index in possible options package
            }
            Return(Ones)  // Not found
        }

        //
        // SLEN() - Get length of selection string
        //
        //     Arg0: Package for selections
        //     Arg1: Selection index
        //
        //     Return: length of selection string
        //
        Method(SLEN, 2) {
            Store(DerefOf(Index(Arg0, Arg1)), Local0)
            Return(SizeOf(Local0))
        }

        //
        // CLRP() - Clear password buffer.
        //
        Method(CLRP) {
            Store(0, WPAS)
            Store(0, WPNW)
            Store(0, WPAP)
            Store(0, UMOP)
            Store(0, UMNP)
            //Store(0, BSST)
        }

        //
        // GPAS() - Get password string.
        //
        //     Arg0: String bufffer Str1
        //     Arg1: Start position in Str1 to copy
        //
        //     Return: Password length
        //             Ones ... Error
        //
        Method(GPAS, 2) {
            Store(Arg1, Local0) //Local0 : The start position ,also recognized as length+1 . 
            Store(0, Local1)
            While(LLessEqual(Local1, 128)) {
                Store(DerefOf(Index(Arg0, Local0)), Local2)//Local2:each character in buffer 
                //If (LOr(LEqual(Local2, 0x2c), LEqual(Local2, 0))) {
                //The Method was called by set&save , and two conditions exists when 
                //execute this judgement . 
                //Now whether the keyboard language & encode style was input are supported ,
                //for these two conditions adjust , when KBD was input , kama need to be checked after the password
                // and terminal 00 need to be checked when KBD was not input .
                If (  LOr( LOr( LEqual(Local2, 0x2c), LEqual(Local2, 0x3b) ) , LEqual(Local2, 0) )  ){
                    Store(0, Index(PSTR, Local1))//if the character is null or kama ,store 0 in PSTR as terminal
                    Return(Local1) //return the password length - 1 
                }
                Store(Local2, Index(PSTR, Local1))
                Increment(Local0)
                Increment(Local1)
            }
            Store(0, Index(PSTR, Local1))
            Return(Ones)
        }

        //
        // CPAS() - Check password format
        //
        //     Arg0: Buffer to parameter
        //     Arg1: Start position in parameter to check
        //
        //     Return: Error status
        //
        Method(CPAS, 2) {
            //CLRP()
            Store(Arg1, Local0)
            Store(GPAS(Arg0, Local0), Local1)
            If (LEqual(Local1, Ones)) {
                Return(0x02)
            }
            If (Lequal(Local1, 0)) {  // no password
                Return(0x02)
            }
            Store(PSTR, WPAP)   //WPAS  //admin
          //  Store(PSTR, WPAP) //DEBUG 
            // Check encode
            Add(Local0, Local1, Local0)
            Increment(Local0) //cause the return value was the length-1 
            Store(GSEL(PENC, Arg0, Local0), Local6) //local6 : The encoding type string ,get it 
            If (LEqual(Local6, Ones)) {
                //Return(0x02)
            }
            Else
            {
                Store(Local6, WENC)
            }
            
            // Check keyboard language
            If (LEqual(Local6, 0)) {  // Ascii code?
                Add(Local0, SLEN(PENC, 0), Local0)
                If (LNotEqual(DerefOf(Index(Arg0, Local0)), 0x2c)) {  // ','
                    //Return(0x02)
                }
                Else
                {
                    Increment(Local0)
                    Store(GSEL(PKBD, Arg0, Local0), Local6)
                    If (LEqual(Local6, Ones)) {
                        Return(0x02)
                    }
                    Store(Local6, WKBD)
                }
            }
            Return(0x00)
        }

        //
        // SPAS() - Store passwords to SMI parameter buffer.
        //
        //     Arg0: Buffer to parameter
        //
        //     Return: Error status
        //
        Method(SPAS, 1) {
            CMSW(0xE1,0x02)
            //CLRP()
            Store(Ones,Local7) 
            Store(GSEL(PTYP, Arg0, 0), Local6)
            If (LEqual(Local6, Ones)) {
                Store(0xfe, WPTY)
                Store(GSEL(UMTP, Arg0, 0), Local7)
                Store(Local7, UMTY)
                If (LEqual(Local7, Ones)) {
                   Return(2)
                }
            }
              // password type
            If (LNotEqual(Local6, Ones)) {
                Store(Local6, WPTY)
                Store(SLEN(PTYP, Local6), Local0)
            }

            If (LNotEqual(Local7, Ones)) {             
                Store(SLEN(UMTP, Local7), Local0)
            }
            If (LNotEqual(DerefOf(Index(Arg0, Local0)), 0x2c)) {  // ','
                Return(2)
            }

            // Get current password
            Increment(Local0)
            Store(GPAS(Arg0, Local0), Local1)
            If (LEqual(Local1, Ones)) {
                Return(2)
            }
            If (LEqual(Local1, 0)) {                
                Store(0, PSTR)                        
            }  
            Store(PSTR, WPAS)
            Store(PSTR, WPAP)//Store it for privilege used in c file
            Add(Local0, Local1, Local0)
            If (LNotEqual(DerefOf(Index(Arg0, Local0)), 0x2c)) {  // ','
                Return(2)
            }
             // Get current password 2
            If (LNotEqual(Local7, Ones)) {
            	// Get current password
            	Increment(Local0)
            	Store(GPAS(Arg0, Local0), Local1)
            	If (LEqual(Local1, Ones)) {
                	Return(2)
            	}
            	If (LEqual(Local1, 0)) {                
                	Store(0, PSTR)                        
            	}  
            	Store(PSTR, UMOP)
            	Add(Local0, Local1, Local0)
            	If (LNotEqual(DerefOf(Index(Arg0, local0)), 0x2c)) {  // ','
                	Return(2)
            	}
            }
	
            // Get new password
            Increment(Local0)
            Store(GPAS(Arg0, Local0), Local1)
            If (LEqual(Local1, Ones)) {
                Return(2)
            }

            If (LEqual(Local1, 0)) {                
                Store(0, PSTR)                        
            }                                
            Store(PSTR, WPNW)                        
     
	    If (LNotEqual(local7, Ones)) {
	          Add(local0, local1, local0)
               If (LNotEqual(DerefOf(Index(Arg0, local0)), 0x2c)) {  // ','
                   Return(2)
                }
               // Get new password 2
            	Increment(Local0)
            	Store(GPAS(Arg0, Local0), Local1)
            	If (LEqual(Local1, Ones)) {
                	Return(2)
            	}

            	If (LEqual(Local1, 0)) {                
                	Store(0, PSTR)                        
            	}                                
            	Store(PSTR, UMNP)                        
	    }

            // Check encode
            Add(Local0, Local1, Local0)
            Increment(Local0)
            Store(GSEL(PENC, Arg0, Local0), Local6)
            If (LEqual(Local6, Ones)) {
                Return(2)
            }
            Store(Local6, WENC)

            // Check keyboard language
            If (LEqual(Local6, 0)) {  // Ascii code?
                Add(Local0, SLEN(PENC, 0), Local0)
                If (LNotEqual(DerefOf(Index(Arg0, Local0)), 0x2c)) {  // ','
                    Return(2)
                }
                Increment(Local0)
                Store(GSEL(PKBD, Arg0, Local0), Local6)
                If (LEqual(Local6, Ones)) {
                    Return(2)
                }
                Store(Local6, WKBD)
            }

            //get admin password
            Add(Local0, SLEN(PKBD, 0), Local0)
            If (LNotEqual(DerefOf(Index(Arg0, Local0)), 0x2c)) {  // ','
               //Store(0, PSTR)
               //Store(PSTR, WPAP)
               Store( 0x01, DBGP )
               Return(0)
            }
            Store( 0x02, DBGP )
            //Two ways were provided to handle the situation 
            //when caller call this function.
            //CFGWin excute the below phase to store the password 
            //for privilege in WPAP. 
            //Other situation store it in previous steps .
            Store(0, PSTR)
            Store(PSTR, WPAP)// prevent the previos password stored in 
                             // WPAS was longer than the current one.
            Increment(Local0)
            Store(GPAS(Arg0, Local0), Local1)
            If (LEqual(Local1, Ones)) {
                Return(2)
            }

            If (LEqual(Local1, 0)) {                
                Store(0, PSTR)                        
            }                                
            Store(PSTR, WPAP)

            Return(0)
        }

        //
        // WSET() - Set BIOS setting
        //       Arg0 is the method data passed
        //
        //     Return: Error string.
        //
        //     Local0 is the size of input string.
        //     Local1 is the Item index.
        //     Local2 is the string offset to check.
        //     Local4 is the selection type.
        //     Local7 is the Boot sequence Buffer Index
        
        //
        Method(WSET, 1) {

            // Check the size of input string
            Store(SizeOf(Arg0), Local0)//Local0: The length of the input string 
            If (LOr(LEqual(Local0, 0), LGreater(Local0, 512))) {
                Return(2) // Invalid parameter
            }
            Increment(Local0) //Maybe for terminal
            Store(Arg0, IBUF)  // String=>Buffer

            //CLRP()
            //Store(IBUF,BSST)
            
            // Find item ID
            Store(GITM(IBUF), Local1)  //Local1 : nth in "ITEM"  OR  index to ITEM
            If (LEqual(Local1, Ones)) {
                Return(2) // Invalid parameter
            }
            Store(Local1, WITM)

            // Proceed to next word
            Store(DerefOf(Index(ITEM, Local1)), Local3) //Local3 : store the selected pkg in ITEM corresponding to local1 "the index to 'ITEM'"
            Store(DerefOf(Index(Local3, 1)), Local4)  //Local4 : the second parameter in pkg ,actually the options like 'Disable'
            Store(Sizeof(Local4), Local2)      //Local2 : The size of the settings in local3 pkg "BIOSPASSWORDXXXXX"
            Increment(Local2)   //Add one for the terminal

            // Get value(s)
            Store(DerefOf(Index(Local3, 0)), Local4) //Local4 :the 1st parameter in pkg
            If (LLess(Local4, 100)) {
                //
                // Selection style setting
                //
                If(LEqual(BID, 0x0F)) { //Tiny
                    Store(DerefOf(Index(VSLF, Local4)), Local5) //local5 : the possible options package in VSLF according to the items
                }
                Else {
                    If(LEqual(BID, 0x03)) { //Midtown_LI
                        Store(DerefOf(Index(VSML, Local1)), Local3)//Local3 : the same ?? but why Local3?
                    }
                    ElseIf(LEqual(BID, 0x04)) { //Midtown_LC
                        Store(DerefOf(Index(VSML, Local1)), Local3)
                    }
                    Else{
                        Store(DerefOf(Index(VSEL, Local4)), Local5)
                    }
                }
                
                Store(GSEL(Local5, IBUF, Local2), Local6) //Local6 : now the index of the input options in possible options' package
                If (LEqual(Local6, Ones)) { //Disable or something like this values
                    Return(2) // Invalid parameter
                }
                Store(Local6, WSEL) //Local6 : the index of options in possible options' pkg corresponding to the options(like disable)

                // Point to password
                Add(Local2, SLEN(Local5, Local6), Local2) // The length add the option's length (like disable)
                //Increment(Local2)           //The length for the settings and options ,+1 means the start position for password
                Store(DerefOf(Index(IBUF, Local2)), Local4) //Local4 : get the password strings and store in local4
            } ElseIf(LEqual(Local4, 100)) {//Set boot sequence situation  //EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003**
                //
                // List style setting
                //
                
                Name(STR1, Buffer(129) {0})
                Store(0, Local7)
                Store(0, BSTL)
                
                While(LLess(Local2, Local0)) {
                    Store(DerefOf(Index(IBUF, Local2)), Local4)
                    If (LOr(LEqual(Local4, 0x5b),LOr(LEqual(Local4, 0x5d),LOr(LEqual(Local4, 0x3a),LEqual(Local4, 0x3b))))) {   //'[' ']' ':' ';'
                        Increment(Local2)
                    }ElseIf(LEqual(Local4, 0x2c)) { //','
                        //Store(DerefOf(Index(IBUF, Local2)), Local4)
                        Break
                    }Else{
                        //Store(GSEL(VLST, IBUF, Local2), Local6) //EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003--
                        Store(GSEL(EBST, IBUF, Local2), Local6) //EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003++
                        If (LEqual(Local6, Ones)) {
                            Store(DerefOf(Index(IBUF, Local2)), Index(STR1, Local7))
                            Break//Return(2) // Invalid parameter
                        }Else{
                            If(LEqual(Local6, 0)){
                                Store(0xfe, Index(STR1, Local7))
                            }Else{
                                Store(Local6, Index(STR1, Local7))
                            }
                            Increment(Local7)
                            //-Add(Local2, SLEN(VLST, Local6), Local2) //EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003--
                            Add(Local2, SLEN(EBST, Local6), Local2)  //EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003++
                        }
                    }
                }
                Store(STR1, BSTL)
            }ElseIf(LEqual(Local4, 101)) {

                Store(0, RTC3)
                Store(0, RTC4)
                Store(0, RTC5)
                Store(0, TMCG)
                
                While(LLess(Local2, Local0)) {
                    Store(DerefOf(Index(IBUF, Local2)), Local4)
                    If(LEqual(Local4, 0x5b)) { //'['
                        Increment(Local2)
                        Break
                    }Else{
                        Increment(Local2)
                    }
                }
                
                // List #1
                Store(GSEL(VR04, IBUF, Local2), Local6)
                If (LEqual(Local6, Ones)) {

                    Return(2) // Invalid parameter
                }

                If (LOr(LLess(Local6, 0), LGreaterEqual(Local6, 24))) {    
            
                    Return(2) // Invalid parameter
                }
                Store(Local6, RTC3)
                Add(Local2, SLEN(VR04, Local6), Local2)
                Store(DerefOf(Index(IBUF, Local2)), Local4)

                // List #2
                If (LAnd(LLess(Local2, Local0), LEqual(Local4, 0x3a))) {
                    Increment(Local2)
                    Store(GSEL(VR05, IBUF, Local2), Local6)
                    If (LEqual(Local6, Ones)) {

                        Return(2)
                    }
                    If (LOr(LLess(Local6, 0), LGreaterEqual(Local6, 60))) {                

                        Return(2) // Invalid parameter
                    }

                    Store(Local6, RTC4)
                    Add(Local2, SLEN(VR05, Local6), Local2)
                    Store(DerefOf(Index(IBUF, Local2)), Local4)

                }

                // List #17
                If (LAnd(LLess(Local2, Local0), LEqual(Local4, 0x3a))) {
                    Increment(Local2)
                    Store(GSEL(VR05, IBUF, Local2), Local6)
                    If (LEqual(Local6, Ones)) {

                        Return(2)
                    }
                    If (LOr(LLess(Local6, 0), LGreaterEqual(Local6, 60))) {                

                        Return(2) // Invalid parameter
                    }

                    Store(Local6, RTC5)
                    Add(Local2, SLEN(VR05, Local6), Local2)
                    Store(DerefOf(Index(IBUF, Local2)), Local4)
                }         
                Store(1, TMCG)
            }ElseIf(LEqual(Local4, 102)) {
                Store(0, RTC0)
                Store(0, RTC1)
                Store(0, RTC2)
                Store( 0x05, DBGP )//ZDF DEBUG
                Store(0, DTCG)
                
                While(LLess(Local2, Local0)) {
                    Store(DerefOf(Index(IBUF, Local2)), Local4)
                    If(LEqual(Local4, 0x5b)) { //'['
                        Increment(Local2)
                        Break
                    }Else{
                        Increment(Local2)
                    }
                }
                
                // Month
                Store(GSEL(VR02, IBUF, Local2), Local6)
                If (LEqual(Local6, Ones)) {
                    Store( 0x10, DBGP )//ZDF DEBUG

                    Return(2) // Invalid parameter
                }
                If (LOr(LLess(Local6, 1), LGreater(Local6, 12))) {   
                    Store( 0x11, DBGP )//ZDF DEBUG             

                    Return(2) // Invalid parameter
                }
                Store(Local6, RTC1)
                Add(Local2, SLEN(VR02, Local6), Local2)
                Store(DerefOf(Index(IBUF, Local2)), Local4)
                Store( 0x07, DBGP )//ZDF DEBUG


                // Day
                If (LAnd(LLess(Local2, Local0), LEqual(Local4, 0x2f))) {
                    Increment(Local2)
                    Store(GSEL(VR03, IBUF, Local2), Local6)
                    If (LEqual(Local6, Ones)) {
                        Store( 0x12, DBGP )//ZDF DEBUG
   
                        Return(2)
                    }

                    If (LLess(Local6, 1)) {                  // < 1
                        Store( 0x13, DBGP )//ZDF DEBUG   

                        Return(2) // Invalid parameter
                    }

                    If (LOr(LEqual(RTC1, 1), LOr(LEqual(RTC1, 3),LOr(LEqual(RTC1, 5),LOr(LEqual(RTC1, 7),LOr(LEqual(RTC1, 8),LOr(LEqual(RTC1, 10),LEqual(RTC1, 12)))))))) {                
                        If (LGreater(Local6, 31)) {                  // Month 1,3,5,7,8,10,12
                            Store( 0x14, DBGP )//ZDF DEBUG
  
                            Return(2) // Invalid parameter
                        }
                    }

                    If (LOr(LEqual(RTC1, 4), LOr(LEqual(RTC1, 6),LOr(LEqual(RTC1, 9),LEqual(RTC1, 11))))) {                
                        If (LGreater(Local6, 30)) {                  // Month 4,6,9,11
                            Store( 0x15, DBGP )//ZDF DEBUG   

                            Return(2) // Invalid parameter
                        }
                    }
                    Store(Local6, RTC2)
                    Add(Local2, SLEN(VR03, Local6), Local2)
                    Store(DerefOf(Index(IBUF, Local2)), Local4)
                }

                // Year
                If (LAnd(LLess(Local2, Local0), LEqual(Local4, 0x2f))) {
                    Increment(Local2)
                    Store(GSEL(VR01, IBUF, Local2), Local6)
                    If (LEqual(Local6, Ones)) {
                        Store( 0x16, DBGP )//ZDF DEBUG   

                        Return(2)
                    }
                    Store(Local6, RTC0)
                    If (LOr(LLess(Local6, 0), LGreaterEqual(Local6, 101))) {  
                        Store( 0x17, DBGP )//ZDF DEBUG                 

                        Return(2) // Invalid parameter
                    }
                    Add(Local2, SLEN(VR01, Local6), Local2)
                    Store(DerefOf(Index(IBUF, Local2)), Local4)
                }

                Store(0, Local6)
                Add(2018, RTC0, Local6)//value should same as DEFAULT_YEAR

                If (LEqual(RTC1, 2)) {                  // Month 2
                    If (LOr(LEqual(Mod(Local6,4),0),LOr(LEqual(Mod(Local6,100),0),LEqual(Mod(Local6,400),0)))){ //IF leap year
                        IF (LGreater(RTC2, 29)){

                            Return(2) // Invalid parameter
                        }
                    }Else {
                        IF (LGreater(RTC2, 28)){

                            Return(2) // Invalid parameter
                        }
                    }
                }  
                Store(1, DTCG)
            } ElseIf(LEqual(Local4, 103)) {
                Store(0, RTC6)
                Store(0, RTC7)
                Store(0, RTC8)
                Store(0, UMCG)
                
                While(LLess(Local2, Local0)) {
                    Store(DerefOf(Index(IBUF, Local2)), Local4)
                    If(LEqual(Local4, 0x5b)) { //'['
                        Increment(Local2)
                        Break
                    }Else{
                        Increment(Local2)
                    }
                }
                
                // Hour
                Store(GSEL(VR04, IBUF, Local2), Local6)
                If (LEqual(Local6, Ones)) {
                    Return(2) // Invalid parameter
                }

                If (LOr(LLess(Local6, 0), LGreaterEqual(Local6, 24))) {                
                    Return(2) // Invalid parameter
                }
                Store(Local6, RTC6)
                Add(Local2, SLEN(VR04, Local6), Local2)
                Store(DerefOf(Index(IBUF, Local2)), Local4)

                // Minute
                If (LAnd(LLess(Local2, Local0), LEqual(Local4, 0x3a))) {
                    Increment(Local2)
                    Store(GSEL(VR05, IBUF, Local2), Local6)
                    If (LEqual(Local6, Ones)) {
                        Return(2)
                    }
                    If (LOr(LLess(Local6, 0), LGreaterEqual(Local6, 60))) {                
                        Return(2) // Invalid parameter
                    }

                    Store(Local6, RTC7)
                    Add(Local2, SLEN(VR05, Local6), Local2)
                    Store(DerefOf(Index(IBUF, Local2)), Local4)
                }

                // Second
                If (LAnd(LLess(Local2, Local0), LEqual(Local4, 0x3a))) {
                    Increment(Local2)
                    Store(GSEL(VR05, IBUF, Local2), Local6)
                    If (LEqual(Local6, Ones)) {
                        Return(2)
                    }
                    If (LOr(LLess(Local6, 0), LGreaterEqual(Local6, 60))) {                
                        Return(2) // Invalid parameter
                    }
                    Store(Local6, RTC8)
                    Add(Local2, SLEN(VR05, Local6), Local2)
                    Store(DerefOf(Index(IBUF, Local2)), Local4)
                }         
                Store(1, UMCG)

            }

            //Store(CPAS(IBUF, Local2), Local0) // DEBUG
            // Store password
            If (LAnd(LEqual(Local4, 0x2c), LLess(Local2, Local0))) {
                Increment(Local2) //The start position for the password
                Store(CPAS(IBUF, Local2), Local0)
                If (LNotEquaL(Local0, 0)) {     //0:check password format successful
                    Return(Local0)
                }
            }
            
            Store(WMIS(1, 0), Local0)
            
            //CLRP()
            Return(Local0)  // Invoke SMI
        }
        
        //
        // GPSI() - Get PlatformSetting index
        //
        //     Arg0: Buffer to parameter
        //
        //     Return: Item ID
        //             Ones ... not found
        //
        //     Local0 is the index to ITEM.
        //     Local1 is the element count of ITEM.
        //     Local2 is the package element in ITEM.
        //     Local3 is the string for setting.
        //
        Method(GPSI, 1) {
            Store(0, Local0)
            Store(SizeOf(PFST), Local1)
            While(LLess(Local0, Local1)) {
                Store(DerefOf(Index(DerefOf(Index(PFST, Local0)), 1)), Local3)
                If (SCMP(Local3, Arg0, 0)) {
                    Return(Local0)
                }
                Increment(Local0)
            }
            Return(Ones)  // Not found
        }
        
        //
        // SPFS() - Set Platform setting
        //       Arg0 is the method data passed
        //
        //     Return: Error string.
        //
        //     Local0 is the size of input string.
        //     Local1 is the Item index.
        //     Local2 is the string offset to check.
        //     Local4 is the selection type.
        //     Local7 is the Boot sequence Buffer Index
        //
        Method(SPFS, 1) {
            // Check the size of input string
            Store(SizeOf(Arg0), Local0)
            If (LOr(LEqual(Local0, 0), LGreater(Local0, 512))) {
                Return(2) // Invalid parameter
            }
            Increment(Local0)
            Store(Arg0, IBUF)  // String=>Buffer
            
            // Find item ID
            Store(GPSI(IBUF), Local1)
            If (LEqual(Local1, Ones)) {
                Return(2) // Invalid parameter
            }
            
            Store(Local1, WITM)
            
            // Proceed to next word
            Store(DerefOf(Index(PFST, Local1)), Local3)
            Store(DerefOf(Index(Local3, 1)), Local4)
            Store(Sizeof(Local4), Local2)
            Increment(Local2)
            
            // Get value(s)
            Store(DerefOf(Index(Local3, 0)), Local4)
            //
            // Selection style setting
            //
            Store(DerefOf(Index(VSEL, Local4)), Local5)
            
            Store(GSEL(Local5, IBUF, Local2), Local6)
            If (LEqual(Local6, Ones)) {
                Return(2) // Invalid parameter
            }
            Store(Local6, WSEL)
            
            // Point to password
            Add(Local2, SLEN(Local5, Local6), Local2)
            //Increment(Local2)
            Store(DerefOf(Index(IBUF, Local2)), Local4)
            
            // Store password
            If (LAnd(LEqual(Local4, 0x2c), LLess(Local2, Local0))) {
                Increment(Local2)//Local2 : The length for the settings and options ,increment for the kama .
                Store(CPAS(IBUF, Local2), Local0)
                If (LNotEquaL(Local0, 0)) {
                    Return(Local0)
                }
            }
            
            Store(WMIS(0xA8, 0), Local0)
            
            Return(Local0)  // Invoke SMI
        }
        //
        // WMA8() - Method execution for Lenovo_SetPlatformSetting
        //
        //       Arg0 is instance being queried
        //       Arg1 is the method ID
        //       Arg2 is the method data passed
        //
        //       Format: item,setting[,password,encode,kbdlang];
        //
        //       Example:
        //           - "WakeOnLAN,Enable;"
        //           - "WakeOnLAN,Enable,pswd,ascii,us;"
        //           - "WakeOnLAN,Enable,191f1120,scancode;"
        //
        Method(WMA8, 3) {
            Acquire(MWMI, 0xffff)                                       //@WMi13
//            Store( 0x02, DBGP )//ZDF DEBUG
            
            Store(SPFS(Arg2), Local0)
            Release(MWMI)                                               //@WMI13
            Return(DerefOf(Index(RETN, Local0)))
        }
        
        //
        // WQAC() - Data block query for Lenovo_PlatformSetting
        //
        // This method returns the instance data for the specified
        // instance index.
        //
        //     Arg0: Instance index of data block
        //
        //     Return: Error string.
        //
        Method(WQAC, 1) {
            Acquire(MWMI, 0xffff)       // Serialize buffer access      //@WMi13
            Store( 0x1, DBGP )//ZDF DEBUG
            Name(STR2, Buffer(50) {})    // buffer for str2
            //
            // Invoke SMI to get the item ID and its current setting
            // from the instance index.
            //
            
            Store(WMIS(0xAC, Arg0), Local4)
            
            Store(DerefOf(Index(PFST, WITM)), Local0)
            Store(DerefOf(Index(Local0, 0)), Local1) // Local1: Selection type
            Store(DerefOf(Index(Local0, 1)), Local2) // Local2: Item name
            
            //
            // Single selection
            //
            Concatenate(Local2, ",", Local6)
            Store(DerefOf(Index(VSEL, Local1)), Local3)
            Concatenate(Local6, DerefOf(Index(Local3, WSEL)), Local7)
            // show item's selectable value
            Concatenate(Local7, ";[Optional:", Local6)
            Store(0, Local7)
            Store(0, Local0)
            Store(SizeOf(Local3), Local5)
            While(LLess(Local7, Local5)) {
                Store(DerefOf(Index(Local3, Local7)), STR2)
                Store(DerefOf(Index(STR2, 0)), Local2)
                
                If(LNotEqual(Local2,0)){ //check if it is ""
                
                    If(LNotEqual(Local0,0)){
                        Concatenate(Local6, ",", Local1)
                        Store(Local1, Local6)
                    }
                    
                    Concatenate(Local6, DerefOf(Index(Local3, Local7)), Local1)
                    Store(Local1, Local6)
                    Increment(Local0)
                }
                Increment(Local7)
            }
           
            Concatenate(Local6, "]", Local7)
            
            Release(MWMI)                                               //@WMI13
            Store( 0xE1, DBGP )//ZDF DEBUG
            Return(Local7)                                              //@WMI13
        }
        
        
        // -------- Compiled version of "Associated MOF File" below --------
        // Memo: generated by mofcomp.exe version 5.1.2600.2180

        Name(WQCA, Buffer()                                             //@WMI16
        {
0x46, 0x4f, 0x4d, 0x42, 0x01, 0x00, 0x00, 0x00, 0xaa, 0x0c, 0x00, 0x00, 0x8e, 0x55, 0x00, 0x00,
    0x44, 0x53, 0x00, 0x01, 0x1a, 0x7d, 0xda, 0x54, 0x98, 0x58, 0xa9, 0x00, 0x01, 0x06, 0x18, 0x42,
    0x10, 0x1d, 0x10, 0x0a, 0x0c, 0x21, 0x02, 0x0b, 0x83, 0x50, 0x44, 0x18, 0x14, 0xa0, 0x45, 0x41,
    0xc8, 0x05, 0x14, 0x95, 0x02, 0x21, 0xc3, 0x02, 0x14, 0x0b, 0x70, 0x2e, 0x40, 0xba, 0x00, 0xe5,
    0x28, 0x72, 0x0c, 0x22, 0x02, 0xf7, 0xef, 0x0f, 0x31, 0x0a, 0x88, 0x14, 0x40, 0x48, 0x26, 0x84,
    0x44, 0x00, 0x53, 0x21, 0x70, 0x84, 0xa0, 0x5f, 0x01, 0x08, 0x1d, 0xa2, 0xc9, 0xa0, 0x00, 0xa7,
    0x08, 0x82, 0xb4, 0x65, 0x01, 0xba, 0x05, 0xf8, 0x16, 0xa0, 0x1d, 0x42, 0x68, 0x15, 0x0a, 0x30,
    0x29, 0xc0, 0x27, 0x98, 0x2c, 0x0a, 0x90, 0x0d, 0x26, 0xdb, 0x70, 0x64, 0x18, 0x4c, 0xe0, 0x18,
    0x50, 0x62, 0xc6, 0x80, 0xd2, 0x39, 0x05, 0xd9, 0x04, 0x16, 0x74, 0xa1, 0x28, 0x9a, 0x46, 0x94,
    0x04, 0x07, 0x75, 0x0c, 0x11, 0x82, 0x97, 0x2b, 0xc0, 0xfb, 0x08, 0x64, 0x1a, 0x9a, 0xc0, 0xf3,
    0x18, 0x12, 0x40, 0xe8, 0x22, 0x25, 0x1c, 0x06, 0xe5, 0x01, 0x44, 0x72, 0x06, 0x8a, 0x02, 0xb6,
    0xd7, 0x69, 0x68, 0x50, 0x47, 0xc9, 0x24, 0xc1, 0xa1, 0xc6, 0x68, 0x89, 0x02, 0xcc, 0x8f, 0x4b,
    0xc3, 0x3d, 0x10, 0x8f, 0x37, 0x24, 0x93, 0x36, 0x14, 0xd4, 0xc0, 0x3d, 0xa9, 0x53, 0xf2, 0x34,
    0x23, 0x96, 0x3c, 0x45, 0xc1, 0x24, 0xf0, 0x28, 0x18, 0x1a, 0x27, 0x28, 0x0b, 0x42, 0x0e, 0x86,
    0x89, 0x02, 0x3c, 0x09, 0xcf, 0xb0, 0xf8, 0x79, 0x9d, 0x2f, 0x39, 0x08, 0xc4, 0x48, 0xe0, 0x03,
    0x81, 0x47, 0x73, 0xc4, 0x58, 0xa0, 0x70, 0x01, 0xcf, 0xe7, 0x18, 0x22, 0xc7, 0x3d, 0xd8, 0x18,
    0x47, 0x11, 0x39, 0xc1, 0x1b, 0x40, 0x14, 0xa3, 0x15, 0x34, 0x6b, 0x21, 0x06, 0x8b, 0x66, 0xb0,
    0x9e, 0xc1, 0xc9, 0x31, 0xe0, 0x08, 0x30, 0xff, 0x7f, 0x19, 0x10, 0xf2, 0x28, 0xc0, 0xea, 0xa0,
    0x34, 0x0d, 0x13, 0x74, 0x2f, 0xc0, 0x9a, 0x00, 0x63, 0x02, 0x34, 0x62, 0x48, 0x99, 0x00, 0x67,
    0xb7, 0x05, 0xcd, 0xa8, 0x2d, 0x01, 0xe6, 0x04, 0x68, 0x13, 0xe0, 0x0d, 0x41, 0x28, 0xe7, 0x19,
    0xe5, 0x58, 0x4e, 0x31, 0xca, 0xa3, 0x40, 0xcc, 0x57, 0x81, 0xa0, 0x51, 0x62, 0xc4, 0x3c, 0x97,
    0xb8, 0x86, 0x8d, 0x10, 0x23, 0xe4, 0x29, 0x04, 0x8a, 0xdb, 0xfe, 0x20, 0xc8, 0xa0, 0x71, 0xa3,
    0xf7, 0x59, 0xe1, 0xac, 0x4e, 0xe0, 0xe8, 0x9f, 0x13, 0x4c, 0xe0, 0x29, 0x1f, 0xd8, 0x93, 0xc1,
    0x09, 0x1c, 0x6b, 0xd4, 0x18, 0xa7, 0x92, 0xc0, 0x91, 0x9f, 0x0f, 0xd2, 0x00, 0xa2, 0x48, 0xf0,
    0xa8, 0xb3, 0x82, 0xcf, 0x05, 0x1e, 0xda, 0x41, 0x7b, 0x8e, 0x27, 0x10, 0xe4, 0x10, 0x8e, 0xe0,
    0x79, 0xe1, 0x81, 0xc0, 0x63, 0x60, 0x37, 0x07, 0x1f, 0x01, 0x7c, 0x42, 0xc0, 0xbb, 0x06, 0xd4,
    0xd5, 0xe0, 0xc1, 0x80, 0x0d, 0x3a, 0x1c, 0x66, 0xbc, 0x1e, 0x7e, 0xb8, 0x13, 0x38, 0xc9, 0xc7,
    0x0b, 0x7e, 0xd4, 0xf0, 0xe0, 0x70, 0xf3, 0x3c, 0x99, 0x23, 0x2b, 0x55, 0x80, 0xd9, 0xc3, 0x81,
    0x8e, 0x11, 0x3e, 0x6b, 0xb0, 0x33, 0x00, 0x46, 0xfe, 0x20, 0x50, 0x23, 0x33, 0xb4, 0xc7, 0xfd,
    0xca, 0x61, 0xc8, 0xe7, 0x84, 0xc3, 0x62, 0x62, 0xcf, 0x1c, 0x74, 0x3c, 0xe0, 0xbf, 0x8a, 0x3c,
    0x65, 0x78, 0xfa, 0x9e, 0xaf, 0x09, 0x86, 0x1d, 0x38, 0x7a, 0x20, 0x86, 0x6e, 0x7d, 0x18, 0x9a,
    0x86, 0x6f, 0x1f, 0x3e, 0x2f, 0xc0, 0x38, 0x05, 0x78, 0xe4, 0x3e, 0xa2, 0x18, 0xc4, 0xff, 0xff,
    0xa3, 0x05, 0x3f, 0x4d, 0xb0, 0xeb, 0xc1, 0x69, 0x3c, 0x07, 0x78, 0x38, 0x67, 0xe5, 0xc3, 0x04,
    0xd8, 0x6e, 0x27, 0x6c, 0x44, 0xef, 0x16, 0x1e, 0x0d, 0xf6, 0x14, 0x00, 0xbe, 0xd3, 0x0b, 0x38,
    0xef, 0x1a, 0x6c, 0xb0, 0x30, 0x4e, 0x2f, 0xe0, 0x3f, 0x1f, 0x78, 0x00, 0xfc, 0x18, 0xe1, 0x01,
    0x70, 0xf0, 0xa7, 0x8f, 0xf3, 0xf3, 0xf7, 0xe7, 0xac, 0x70, 0xc3, 0x82, 0x77, 0xc6, 0x81, 0x31,
    0x0a, 0x1e, 0xec, 0x40, 0x43, 0xc3, 0xbc, 0x05, 0x14, 0x05, 0x06, 0x75, 0xa6, 0x01, 0x9e, 0xff,
    0xff, 0x33, 0x0d, 0xb8, 0xb1, 0x9f, 0x1b, 0xc0, 0x73, 0x8b, 0x30, 0xc2, 0xd1, 0x78, 0x66, 0x2f,
    0x0e, 0x4f, 0x28, 0xd6, 0x0c, 0x27, 0x9c, 0xe3, 0x88, 0x66, 0x50, 0x7e, 0xac, 0x81, 0x7d, 0x14,
    0x78, 0x8e, 0x79, 0x14, 0x78, 0x86, 0x88, 0xf1, 0x4c, 0xe3, 0x23, 0xcd, 0xeb, 0xcc, 0xab, 0x8d,
    0xcf, 0x07, 0x3e, 0xd6, 0xf8, 0xfa, 0x12, 0x25, 0xc2, 0x63, 0x8d, 0x81, 0x43, 0x3e, 0xd6, 0x18,
    0xe2, 0xa9, 0x26, 0x44, 0xd4, 0x40, 0x61, 0xa3, 0xc4, 0x37, 0x4e, 0x88, 0x20, 0x8f, 0x35, 0x60,
    0x8e, 0x7f, 0xac, 0x01, 0x94, 0xfe, 0xff, 0x8f, 0x35, 0xc0, 0x29, 0xf2, 0xb1, 0x06, 0x94, 0xc1,
    0x8e, 0x35, 0xa0, 0x3b, 0x4f, 0x00, 0x9f, 0x83, 0x00, 0xf8, 0x8e, 0x2d, 0xb8, 0x93, 0x0d, 0x78,
    0xa6, 0x84, 0x1b, 0x12, 0xbc, 0xc3, 0x0d, 0xf0, 0xfd, 0xff, 0x1f, 0x6e, 0xc0, 0x17, 0xee, 0x64,
    0x43, 0xe3, 0xbc, 0x08, 0x14, 0x07, 0x06, 0x75, 0xb8, 0x01, 0x1c, 0xdd, 0x11, 0x9e, 0x1e, 0xc0,
    0x72, 0xb6, 0xf0, 0x61, 0xc1, 0x38, 0xc7, 0xf0, 0xf2, 0x70, 0x2c, 0x67, 0x16, 0x27, 0xc2, 0x93,
    0xc0, 0xbb, 0x81, 0xa7, 0x14, 0xe9, 0x84, 0xa2, 0x9c, 0x94, 0xcf, 0x80, 0x60, 0xb8, 0xcf, 0x1c,
    0xe5, 0x1b, 0xa0, 0x11, 0x5e, 0x6d, 0x5e, 0x6c, 0x7c, 0xab, 0x89, 0xf6, 0x7c, 0x60, 0x98, 0xa7,
    0x1b, 0x1f, 0x70, 0x42, 0x14, 0x87, 0xa2, 0xdb, 0x40, 0xb4, 0x10, 0x21, 0x5f, 0x05, 0x7d, 0xb2,
    0x89, 0x18, 0xf0, 0x65, 0xc6, 0xe0, 0x01, 0xc3, 0x46, 0x8b, 0x14, 0xe1, 0xe9, 0x06, 0xcc, 0xeb,
    0xf6, 0xe9, 0x06, 0xee, 0xff, 0xff, 0x74, 0x03, 0xf0, 0x20, 0xf6, 0xe9, 0x06, 0x0a, 0x6a, 0xc0,
    0xe7, 0x12, 0x1f, 0x4d, 0xf8, 0xed, 0x06, 0x1f, 0xee, 0x74, 0x03, 0xba, 0x73, 0x09, 0xee, 0x40,
    0x01, 0xd7, 0xe8, 0x81, 0x42, 0x87, 0x1b, 0x3e, 0x22, 0xfc, 0x21, 0x15, 0xce, 0x51, 0x00, 0x7c,
    0x47, 0x0e, 0xdc, 0xff, 0xff, 0x7c, 0x03, 0x96, 0x29, 0xc3, 0x3f, 0xde, 0x00, 0x86, 0x72, 0xbd,
    0x38, 0x4c, 0xa0, 0x20, 0x4f, 0x02, 0x85, 0x7a, 0x1b, 0x50, 0x18, 0x1f, 0x6f, 0x00, 0x47, 0x87,
    0x4e, 0xdc, 0xf1, 0x01, 0xee, 0xad, 0x80, 0x5d, 0x1c, 0x9e, 0x97, 0xe1, 0x8a, 0x3e, 0xdc, 0xa0,
    0xff, 0xff, 0x87, 0x1b, 0xdc, 0xdd, 0xe6, 0x59, 0xc6, 0x73, 0x0c, 0xf2, 0x72, 0xe3, 0x03, 0xcd,
    0x43, 0x4d, 0x88, 0x63, 0x78, 0xff, 0x7b, 0x11, 0x64, 0x53, 0x78, 0xa8, 0x09, 0xf1, 0x22, 0xe8,
    0x3b, 0x60, 0x84, 0x77, 0x66, 0x1f, 0x71, 0x0c, 0x12, 0xe2, 0x09, 0x27, 0x50, 0xc0, 0x60, 0x41,
    0x22, 0x9e, 0xc2, 0xab, 0xce, 0xb3, 0x0d, 0x78, 0xc5, 0x3c, 0x53, 0x64, 0xe1, 0x6c, 0x03, 0x50,
    0xe4, 0x3c, 0x07, 0xc6, 0x23, 0x03, 0xbb, 0xa1, 0xc0, 0xf9, 0xff, 0xdf, 0x1b, 0x70, 0x27, 0x14,
    0xc0, 0x4b, 0xf2, 0x17, 0x80, 0x8e, 0x1c, 0x4e, 0x0d, 0x22, 0x1b, 0x6f, 0x00, 0x9f, 0x86, 0xa8,
    0x22, 0x20, 0x4d, 0x13, 0x2c, 0x04, 0xd3, 0x2f, 0x40, 0x23, 0xf0, 0xa1, 0xc0, 0xb9, 0x49, 0x94,
    0x7c, 0x60, 0x14, 0xce, 0x59, 0x8f, 0x22, 0x14, 0xc4, 0x80, 0x0e, 0x72, 0xa0, 0x40, 0x9f, 0x52,
    0x7c, 0x14, 0x39, 0x90, 0xd3, 0x78, 0x9a, 0x60, 0x27, 0x44, 0x76, 0x06, 0x61, 0xc7, 0x09, 0x8f,
    0xdd, 0x07, 0x05, 0xfe, 0x93, 0xf1, 0x6c, 0x8c, 0x6e, 0x35, 0x27, 0x15, 0x14, 0x98, 0x8f, 0x22,
    0x9c, 0xa0, 0xae, 0xbb, 0x04, 0xc8, 0xf4, 0x1d, 0x16, 0x40, 0x01, 0xe4, 0x7b, 0x81, 0x4f, 0x02,
    0xcf, 0x06, 0x6c, 0x0c, 0x0f, 0x03, 0x46, 0x33, 0x3a, 0x0f, 0x3f, 0x59, 0x54, 0xdc, 0xc9, 0x52,
    0x90, 0xff, 0xff, 0xc9, 0xb2, 0x28, 0x93, 0x45, 0xcf, 0xc4, 0x37, 0x0b, 0xcf, 0xe8, 0xed, 0xd4,
    0x73, 0xf4, 0x84, 0x7d, 0x13, 0x81, 0x75, 0x19, 0x08, 0xf9, 0x68, 0xe0, 0x69, 0x18, 0xce, 0x93,
    0xe5, 0x70, 0x9e, 0x2c, 0x1f, 0x8b, 0x2f, 0x22, 0xe0, 0xbb, 0x53, 0xe0, 0x66, 0x0b, 0x46, 0x78,
    0x4c, 0xb4, 0x51, 0xd1, 0xcb, 0x90, 0x87, 0xc7, 0x2f, 0x07, 0x9e, 0xcf, 0x33, 0xc2, 0x51, 0x3e,
    0x4b, 0xe0, 0x30, 0x9e, 0x4a, 0x3c, 0x44, 0xdf, 0x8b, 0x60, 0x4d, 0xe4, 0xa4, 0x7d, 0x5b, 0x78,
    0x5f, 0xf4, 0x2d, 0x0d, 0x73, 0x8b, 0x04, 0xcf, 0xbd, 0x88, 0x5f, 0xd2, 0xc0, 0x91, 0xe5, 0x6e,
    0x85, 0x0a, 0x74, 0xb7, 0x02, 0x72, 0xff, 0xff, 0xbb, 0x15, 0x60, 0xee, 0x38, 0xe5, 0xb3, 0x95,
    0x8f, 0xa1, 0x3e, 0x59, 0x45, 0x79, 0xb7, 0xf2, 0x49, 0xdd, 0x27, 0xaa, 0x77, 0x2b, 0x86, 0xe3,
    0xbb, 0x95, 0xef, 0x58, 0xbe, 0x5b, 0x19, 0xf7, 0xe0, 0x1e, 0xad, 0x9e, 0xde, 0x0d, 0x72, 0x34,
    0x11, 0x1e, 0xe2, 0xd9, 0xdd, 0x0a, 0xcc, 0x42, 0xee, 0x56, 0x80, 0xc4, 0xff, 0xff, 0xdd, 0x0a,
    0x18, 0x5e, 0xcd, 0x71, 0x77, 0x2b, 0x70, 0x1d, 0x1b, 0xf8, 0xcd, 0x0a, 0xf0, 0x94, 0xf8, 0x66,
    0x45, 0xd3, 0xde, 0xac, 0x50, 0x1c, 0x56, 0x73, 0xb3, 0x42, 0x4c, 0x12, 0xde, 0xbd, 0x0a, 0xb8,
    0xff, 0xff, 0xef, 0x55, 0x00, 0xff, 0x62, 0xdd, 0xab, 0x80, 0xde, 0x9d, 0x08, 0xfe, 0xff, 0xff,
    0x4e, 0x04, 0x03, 0xbe, 0x4f, 0x1c, 0xa1, 0x3c, 0x25, 0xf9, 0x66, 0x81, 0xcd, 0x73, 0xab, 0x42,
    0x45, 0xba, 0x55, 0x01, 0x62, 0x87, 0xf5, 0xd2, 0xe3, 0x63, 0x15, 0xdc, 0x5b, 0x15, 0xdc, 0x2b,
    0xd5, 0xb3, 0xc2, 0x31, 0x86, 0x7f, 0x94, 0x8a, 0x71, 0x4a, 0xef, 0x54, 0x2f, 0x54, 0x86, 0x89,
    0x12, 0xef, 0xad, 0xca, 0x63, 0x7c, 0xab, 0x62, 0x17, 0xa8, 0x30, 0xb1, 0x5e, 0xad, 0x8c, 0xfa,
    0x3a, 0x11, 0x2e, 0x50, 0x90, 0x48, 0x2f, 0x56, 0x51, 0x1e, 0x88, 0x0d, 0x13, 0xf2, 0xad, 0x0a,
    0xbc, 0x52, 0x6e, 0x55, 0xa0, 0xfb, 0xff, 0xdf, 0xaa, 0x00, 0xef, 0x27, 0x7e, 0x30, 0x5e, 0x1b,
    0xf8, 0x0d, 0x09, 0x16, 0xd0, 0x6b, 0x15, 0x60, 0x26, 0xf3, 0xb5, 0x8a, 0xe6, 0xbd, 0x56, 0xa1,
    0x4e, 0x25, 0xd6, 0x03, 0xa4, 0xff, 0xff, 0x2c, 0xc1, 0x70, 0xaf, 0x02, 0xd8, 0xfd, 0xff, 0xbf,
    0x57, 0x01, 0x9e, 0x6e, 0x45, 0x98, 0x83, 0x15, 0xbc, 0x84, 0xf7, 0x2a, 0x1a, 0x67, 0x19, 0x0a,
    0xb7, 0x20, 0x0a, 0xe3, 0x7b, 0x15, 0xe0, 0xe8, 0xba, 0x82, 0x1b, 0x32, 0x5c, 0xb0, 0x28, 0xc1,
    0x7c, 0x08, 0xf1, 0x74, 0x8e, 0xf8, 0x21, 0xe1, 0x25, 0xe0, 0x21, 0xc7, 0x03, 0x7e, 0x20, 0xf0,
    0xd5, 0x0a, 0x6c, 0xa7, 0xde, 0xb3, 0x7c, 0x97, 0xfa, 0xff, 0xbf, 0xf3, 0xf2, 0xe3, 0xd5, 0x5b,
    0x95, 0x0f, 0xbe, 0xb1, 0xde, 0x19, 0x5e, 0xad, 0x3c, 0x92, 0x28, 0x27, 0x11, 0xca, 0x37, 0xab,
    0xb7, 0x2a, 0xa3, 0x44, 0x7c, 0x19, 0xf6, 0x09, 0xd8, 0xd0, 0x46, 0x79, 0xaa, 0x88, 0x6e, 0xbc,
    0x57, 0x2b, 0xf0, 0xca, 0xb9, 0x5a, 0x01, 0x34, 0x19, 0xfe, 0xab, 0x15, 0xf8, 0x6e, 0x0e, 0xd8,
    0x6b, 0x12, 0xdc, 0xa3, 0xcb, 0xff, 0xff, 0xe5, 0x0a, 0xb0, 0x92, 0xfd, 0x72, 0x45, 0x73, 0x5f,
    0xae, 0x50, 0xa2, 0x20, 0xa4, 0x08, 0x48, 0xf3, 0x04, 0xcf, 0xed, 0x0a, 0x60, 0xc9, 0xff, 0xff,
    0x76, 0x05, 0x38, 0x0d, 0x77, 0xbb, 0x02, 0x7a, 0x77, 0x23, 0xf0, 0xa2, 0xbc, 0x1b, 0x61, 0x2f,
    0x58, 0xf8, 0x7c, 0x17, 0x2c, 0x1a, 0x66, 0x25, 0x8a, 0xb6, 0x26, 0x0a, 0xe3, 0x0b, 0x16, 0x70,
    0xfb, 0xff, 0x5f, 0xb0, 0x80, 0xc7, 0x21, 0x14, 0x37, 0x6a, 0xb8, 0xd7, 0x26, 0xdf, 0x79, 0x3c,
    0xdf, 0x88, 0xd6, 0x0c, 0xa3, 0x33, 0xc4, 0x4b, 0xc1, 0xeb, 0xb4, 0x6f, 0xfd, 0x30, 0xee, 0x57,
    0xb0, 0x87, 0xf4, 0x20, 0xec, 0x93, 0xc4, 0x1b, 0x96, 0x0f, 0x56, 0x06, 0x79, 0xfb, 0x7d, 0xae,
    0x7a, 0xac, 0x8a, 0x62, 0x84, 0x80, 0xc7, 0xf3, 0x1e, 0xec, 0x83, 0xd5, 0x7b, 0x96, 0x51, 0x62,
    0xc7, 0xf2, 0x75, 0xea, 0x49, 0xcb, 0x97, 0x2c, 0x43, 0xc4, 0x7d, 0x18, 0xf6, 0xfd, 0x0a, 0xf0,
    0xff, 0xff, 0xbf, 0x5f, 0x01, 0x46, 0x2e, 0x0e, 0xfc, 0xe0, 0x80, 0xbd, 0x5f, 0x01, 0x1e, 0xe7,
    0x09, 0x9e, 0xfb, 0x15, 0xf0, 0xfc, 0xff, 0xdf, 0xaf, 0x00, 0xfe, 0xff, 0xff, 0xef, 0x57, 0x60,
    0xba, 0x5b, 0x61, 0xef, 0x58, 0xd8, 0x0b, 0x08, 0x59, 0x1b, 0x0d, 0xb5, 0x12, 0xc3, 0xa0, 0xee,
    0x57, 0x80, 0xa3, 0x71, 0x7b, 0xd4, 0xe0, 0x38, 0x1b, 0x3c, 0x49, 0x60, 0xce, 0xd4, 0xb8, 0xd9,
    0x1c, 0x5c, 0xe0, 0x08, 0xcf, 0x31, 0x41, 0xcf, 0x9d, 0x5d, 0x52, 0x60, 0xdc, 0xb1, 0xe0, 0x5e,
    0xa9, 0x1e, 0x1a, 0xa2, 0x1c, 0xc4, 0x6b, 0xf0, 0x63, 0xd5, 0x83, 0xd4, 0x91, 0x3d, 0x5c, 0x3d,
    0x09, 0xfb, 0x90, 0xe5, 0x3b, 0x96, 0xa1, 0x22, 0xbc, 0x63, 0xb1, 0x33, 0x44, 0xbc, 0x58, 0x51,
    0x42, 0xbc, 0x57, 0x84, 0xf6, 0x8d, 0xcb, 0xe0, 0x8f, 0xc5, 0x46, 0x0d, 0xfa, 0x62, 0xfc, 0x8e,
    0x05, 0xc6, 0xff, 0xff, 0x1d, 0x8b, 0x89, 0x35, 0x01, 0xd1, 0xc7, 0x1d, 0x0b, 0xa0, 0x48, 0x30,
    0x08, 0x39, 0x19, 0x38, 0xfa, 0xbc, 0x80, 0x1f, 0xc0, 0xc3, 0x88, 0x87, 0xc4, 0x02, 0x0c, 0x9c,
    0xde, 0x97, 0x7c, 0xa6, 0xe0, 0x07, 0x0c, 0x9f, 0x29, 0xd8, 0xf5, 0x20, 0xfa, 0x63, 0x80, 0xcf,
    0x25, 0x98, 0xc1, 0x81, 0xff, 0x5a, 0x71, 0xe8, 0x1e, 0xc5, 0xeb, 0x83, 0x09, 0x3c, 0x38, 0x30,
    0xfc, 0xff, 0xc7, 0xf1, 0xce, 0x70, 0x44, 0xbe, 0xc3, 0x78, 0x70, 0x60, 0x3b, 0x08, 0x00, 0x87,
    0xc1, 0xe1, 0x43, 0x0d, 0x0e, 0x3d, 0x1e, 0x03, 0x87, 0xf4, 0x79, 0x8c, 0x5d, 0x18, 0x1e, 0x72,
    0x3c, 0x34, 0xb0, 0x01, 0x7a, 0x68, 0xc0, 0x72, 0x12, 0x4f, 0x21, 0x87, 0x06, 0x66, 0x09, 0x43,
    0x03, 0x4a, 0xf1, 0x86, 0x86, 0x1e, 0x92, 0x0f, 0x0b, 0x31, 0x9f, 0x72, 0x22, 0xbc, 0x2f, 0x18,
    0xf5, 0xff, 0xff, 0x04, 0x65, 0xf4, 0xd7, 0x14, 0xdf, 0x2e, 0x7c, 0x0f, 0xc4, 0x8d, 0x0f, 0x5c,
    0x57, 0x4e, 0x8f, 0x0f, 0xf8, 0x1c, 0xb9, 0x3c, 0x3e, 0xdc, 0xd1, 0xc9, 0xe3, 0x83, 0xe1, 0xf2,
    0x2a, 0x43, 0x8e, 0x26, 0x3e, 0x5a, 0xb1, 0xe1, 0x81, 0xed, 0xa6, 0xe7, 0xe1, 0x01, 0x9f, 0x90,
    0xc3, 0x43, 0x1f, 0x8a, 0x2c, 0x72, 0x5e, 0xf4, 0x14, 0xc6, 0xee, 0x3d, 0xaf, 0x4b, 0xef, 0x53,
    0x46, 0x7a, 0x26, 0x01, 0x1e, 0x27, 0x31, 0x0f, 0x11, 0xac, 0xff, 0xff, 0x21, 0xc2, 0x8c, 0x39,
    0x44, 0xf4, 0x49, 0xea, 0x10, 0x61, 0x9c, 0x36, 0x7c, 0x30, 0xf2, 0x18, 0x81, 0xcb, 0xc8, 0x3c,
    0x46, 0xe0, 0x13, 0x70, 0x8c, 0xe8, 0x73, 0x9b, 0x8f, 0x58, 0xef, 0x4e, 0x8f, 0x58, 0x3e, 0x13,
    0x00, 0x9f, 0x2f, 0x98, 0x06, 0x08, 0x84, 0x22, 0x0e, 0x10, 0x3d, 0x00, 0x0f, 0x90, 0x9f, 0x08,
    0xc0, 0xfe, 0xff, 0x1f, 0x21, 0x2c, 0x15, 0x23, 0x04, 0x4a, 0x57, 0x66, 0x30, 0x5e, 0x84, 0xf9,
    0x2c, 0x61, 0x9c, 0x03, 0xf1, 0x57, 0x66, 0xc0, 0xcb, 0x28, 0xb8, 0xce, 0xa7, 0x8c, 0xaf, 0xc6,
    0x7e, 0xa9, 0x29, 0xd2, 0x7b, 0x80, 0xc2, 0xf8, 0xdc, 0x09, 0x18, 0xf8, 0xff, 0x9f, 0x3b, 0xc1,
    0x30, 0xd6, 0xe7, 0x4e, 0xb0, 0xdc, 0x0a, 0xd8, 0xad, 0x13, 0xee, 0x89, 0x13, 0xf6, 0xcd, 0xe1,
    0x01, 0xf3, 0x51, 0xf3, 0x71, 0xf3, 0x21, 0xd3, 0x1a, 0x31, 0x74, 0xd3, 0x0c, 0x12, 0x27, 0xc2,
    0xeb, 0xc0, 0x13, 0xa7, 0x2f, 0x4a, 0xf1, 0x02, 0x3d, 0x71, 0x1a, 0x23, 0xce, 0x8b, 0xa7, 0x11,
    0x5f, 0x28, 0x42, 0x3c, 0x70, 0xfa, 0xf4, 0x69, 0xbc, 0x47, 0x89, 0x70, 0x61, 0x5e, 0x3a, 0x9f,
    0x38, 0xc1, 0x2b, 0xe5, 0x91, 0xa7, 0x23, 0x96, 0x4f, 0x9c, 0x80, 0xed, 0xff, 0xff, 0x89, 0x13,
    0x8c, 0x68, 0x8f, 0x28, 0xe0, 0xbb, 0x36, 0xb0, 0x3b, 0x0a, 0xbc, 0xf3, 0x37, 0xfe, 0x80, 0x02,
    0xb8, 0xc8, 0xf2, 0x00, 0xd0, 0x89, 0xc3, 0x39, 0x40, 0x64, 0xe3, 0x09, 0xe0, 0x43, 0x00, 0x55,
    0x03, 0xa4, 0x59, 0xc2, 0x4f, 0x4f, 0x2e, 0x78, 0x9f, 0x08, 0x9c, 0x9b, 0x44, 0xc9, 0x0f, 0xf9,
    0xa8, 0xac, 0xe7, 0x10, 0x0a, 0x62, 0x40, 0x07, 0x39, 0x4d, 0xa0, 0x8f, 0x28, 0xec, 0x2c, 0xe6,
    0xa3, 0x04, 0xbb, 0x27, 0xb1, 0x03, 0x08, 0x3b, 0x4b, 0x78, 0xe4, 0x3e, 0x25, 0xf0, 0x6f, 0x8c,
    0xaf, 0x0d, 0x46, 0xb7, 0x9a, 0x63, 0x0a, 0x0a, 0xcc, 0xe7, 0x10, 0x4e, 0x50, 0xd7, 0x4d, 0x01,
    0xda, 0xff, 0xff, 0x22, 0x01, 0x4b, 0xdf, 0x19, 0x1f, 0xe4, 0xe8, 0x3c, 0xfc, 0x64, 0x51, 0x71,
    0x27, 0x4b, 0x41, 0x3c, 0x59, 0x47, 0x99, 0x2c, 0x7a, 0x26, 0xbe, 0x87, 0xe3, 0x08, 0x7c, 0x8f,
    0x79, 0x0d, 0x81, 0x75, 0x11, 0x08, 0xf9, 0x60, 0xe0, 0x69, 0x18, 0xce, 0x93, 0xe5, 0x70, 0x9e,
    0x2c, 0x1f, 0x8b, 0x6f, 0x21, 0xe0, 0xbb, 0x51, 0xe0, 0x66, 0x0b, 0x46, 0x78, 0x8c, 0xe0, 0x91,
    0xd2, 0x9b, 0x10, 0x2c, 0xec, 0x33, 0xf5, 0x15, 0xe1, 0x61, 0xd4, 0xd7, 0x65, 0x0c, 0xac, 0x47,
    0xca, 0x61, 0x0d, 0x1a, 0xf6, 0x80, 0x1f, 0x2a, 0x70, 0x77, 0x4d, 0x8f, 0x96, 0x29, 0xbe, 0x43,
    0xd1, 0x30, 0xe4, 0x0a, 0xb6, 0x10, 0x0a, 0xe3, 0x3b, 0x14, 0x38, 0xff, 0xff, 0x77, 0x28, 0xe0,
    0x7b, 0x7f, 0xc1, 0xdd, 0xa1, 0xe0, 0x8e, 0x80, 0x9d, 0x45, 0x5e, 0xa1, 0x62, 0x3d, 0xd7, 0x32,
    0xd0, 0x38, 0x8f, 0x44, 0x3e, 0x73, 0x30, 0xcd, 0xc3, 0xd3, 0x95, 0xc8, 0x04, 0xbe, 0x45, 0xc1,
    0xc5, 0x78, 0x86, 0xf2, 0xd1, 0xc9, 0x20, 0x2f, 0x52, 0xcf, 0x50, 0xbe, 0x3b, 0x3d, 0x39, 0x05,
    0x3a, 0xd4, 0xb7, 0x28, 0x9f, 0x32, 0x8f, 0xc0, 0xb7, 0x28, 0x1f, 0xa5, 0x9e, 0xa0, 0x8c, 0xf2,
    0xf4, 0x10, 0x34, 0x4e, 0xc4, 0x68, 0x31, 0x0d, 0x15, 0x28, 0xca, 0x6b, 0x54, 0xb4, 0xb7, 0x28,
    0xf0, 0x8a, 0xb9, 0x45, 0x01, 0x7a, 0xfe, 0xff, 0xb7, 0x28, 0xc0, 0xc3, 0x05, 0x09, 0x77, 0x8b,
    0x02, 0xcb, 0xc5, 0x81, 0x1d, 0x1c, 0x70, 0xf7, 0x06, 0x38, 0xd7, 0x28, 0xc0, 0x4b, 0x9e, 0x6b,
    0x14, 0xbd, 0x48, 0xf9, 0x1a, 0xc5, 0xaf, 0xa5, 0x56, 0x04, 0xa4, 0x69, 0x82, 0xe5, 0x22, 0x05,
    0x2c, 0xfe, 0xff, 0x17, 0x29, 0x80, 0xff, 0xff, 0xff, 0x8b, 0x14, 0xac, 0x78, 0x12, 0x40, 0x59,
    0x20, 0x72, 0x05, 0x82, 0x41, 0x5d, 0xa4, 0x00, 0x47, 0x37, 0x23, 0x70, 0xde, 0x54, 0x70, 0xb7,
    0x2a, 0xb8, 0xf7, 0x14, 0xdc, 0x41, 0xd7, 0xb7, 0x1d, 0x0f, 0x23, 0xcc, 0xeb, 0x8e, 0x81, 0xe2,
    0x3d, 0xe3, 0xf8, 0xaa, 0xf0, 0xfc, 0x10, 0x24, 0xc6, 0xb9, 0x18, 0xee, 0xb5, 0x0a, 0x0b, 0xe7,
    0xa1, 0x9a, 0xc0, 0xee, 0x2f, 0x52, 0x3a, 0xb8, 0x3c, 0x29, 0x9c, 0xe1, 0x21, 0x45, 0x78, 0x9b,
    0x7a, 0x94, 0x7a, 0x9f, 0x7a, 0x95, 0x8a, 0xf1, 0x60, 0x15, 0xe3, 0xb9, 0xca, 0x98, 0x0f, 0x57,
    0x6f, 0x3e, 0x2f, 0xbb, 0x0c, 0x2b, 0x46, 0x94, 0x90, 0x1e, 0x9d, 0x6f, 0xba, 0x3e, 0xdd, 0xf8,
    0xf2, 0x6b, 0xb0, 0x10, 0xed, 0x2f, 0x84, 0x2d, 0x5c, 0x97, 0x12, 0x5f, 0xa5, 0xc0, 0xf6, 0xff,
    0xbf, 0x4a, 0x01, 0x86, 0x27, 0xfe, 0x2a, 0x85, 0x8d, 0x0d, 0x21, 0x2b, 0xe3, 0x41, 0x0d, 0xc4,
    0xd0, 0x4f, 0x2d, 0x9e, 0x86, 0x8f, 0x1c, 0x3e, 0xc8, 0x63, 0x09, 0x1c, 0xee, 0xfc, 0x0f, 0xaa,
    0x13, 0x85, 0x0f, 0x11, 0xe0, 0x39, 0xd4, 0xe0, 0x0e, 0x10, 0x30, 0xee, 0x4f, 0xc6, 0x7b, 0x5b,
    0x38, 0xbe, 0x40, 0x26, 0xf0, 0x58, 0xe1, 0xdf, 0x23, 0x3c, 0x41, 0x9f, 0x1a, 0xde, 0x38, 0x7c,
    0x36, 0x06, 0xc7, 0xff, 0xff, 0x72, 0x85, 0x3f, 0x65, 0x60, 0x2f, 0x19, 0x30, 0x2e, 0x61, 0x80,
    0x99, 0xa1, 0x22, 0xee, 0x9d, 0xf4, 0x70, 0xe3, 0x70, 0x6f, 0x03, 0x7a, 0xbe, 0x01, 0x98, 0xf1,
    0xff, 0x3f, 0xdf, 0x80, 0xf7, 0x52, 0xe3, 0xf3, 0x0d, 0x30, 0xb9, 0x79, 0x02, 0xbc, 0x38, 0xdf,
    0xe0, 0x6f, 0x9e, 0x60, 0x3c, 0xe3, 0xb0, 0x5b, 0x0a, 0xcc, 0xff, 0xff, 0x59, 0x81, 0x9d, 0x52,
    0x00, 0x2f, 0x12, 0x6f, 0x9e, 0x54, 0xde, 0xcd, 0x13, 0x75, 0xf2, 0xb0, 0x38, 0x2a, 0x0d, 0x15,
    0x9c, 0x12, 0x2e, 0x9f, 0x14, 0xc2, 0xe7, 0x47, 0x47, 0x3f, 0x40, 0xa2, 0xc2, 0x82, 0x51, 0x10,
    0x5f, 0x3e, 0xf9, 0xd1, 0x09, 0x77, 0x40, 0xf0, 0x58, 0x9e, 0x49, 0x3c, 0x88, 0x63, 0xf0, 0xf9,
    0x11, 0xde, 0xd5, 0x93, 0x9d, 0x1f, 0x61, 0x9f, 0x91, 0xc0, 0x79, 0x7e, 0x04, 0x1e, 0xc1, 0x21,
    0x74, 0x16, 0xf1, 0xb1, 0x86, 0xfd, 0xff, 0xcf, 0x8f, 0x60, 0x45, 0x7b, 0x7e, 0x84, 0x79, 0xda,
    0x80, 0x0f, 0x88, 0xbf, 0x41, 0xbc, 0x87, 0x78, 0x02, 0x06, 0x64, 0x03, 0x7c, 0xc8, 0x01, 0xcb,
    0x65, 0x81, 0xdd, 0xbe, 0xc0, 0xa0, 0xd0, 0xa6, 0x4f, 0x8d, 0x46, 0xad, 0x1a, 0x94, 0xa9, 0x51,
    0xa6, 0x41, 0xad, 0x3e, 0x95, 0x1a, 0x33, 0x36, 0x67, 0xcb, 0x3a, 0x32, 0x50, 0x21, 0x0b, 0xd6,
    0x88, 0x1d, 0x03, 0x84, 0x4a, 0x3e, 0x6b, 0x0a, 0xc4, 0xe1, 0x16, 0x2e, 0x40, 0x87, 0x7a, 0x3d,
    0x09, 0xc8, 0x92, 0x16, 0x25, 0x10, 0x8b, 0x30, 0x01, 0xc2, 0x44, 0xab, 0x00, 0x64, 0x72, 0x17,
    0x28, 0x20, 0x87, 0x05, 0xa1, 0x11, 0x6d, 0x80, 0x30, 0x41, 0x3e, 0x00, 0x99, 0x08, 0x23, 0x40,
    0x2c, 0x02, 0x08, 0x95, 0xeb, 0x04, 0x22, 0x8b, 0x8e, 0x10, 0x41, 0x04, 0x64, 0x9d, 0x2f, 0x28,
    0x01, 0x59, 0x35, 0x88, 0x80, 0x9c, 0xf3, 0x31, 0x21, 0x70, 0x67, 0xf3, 0x02, 0xc4, 0x94, 0x2d,
    0x58, 0x20, 0x4e, 0x6f, 0x06, 0x94, 0x49, 0xf9, 0x0f, 0x0b, 0xc8, 0xb1, 0x41, 0x04, 0x64, 0x11,
    0x6e, 0x86, 0x47, 0x9f, 0x12, 0x02, 0xb7, 0x4c, 0x3d, 0x40, 0x2c, 0x24, 0x08, 0x0d, 0xf3, 0x16,
    0x10, 0xa8, 0x93, 0x81, 0x08, 0xc8, 0x29, 0x0c, 0x01, 0xb1, 0x4c, 0x20, 0x02, 0xb2, 0x02, 0x47,
    0xff, 0x7f, 0x70, 0x96, 0xfd, 0xbd, 0x25, 0x20, 0x2b, 0xb7, 0x34, 0x2c, 0xea, 0x09, 0x94, 0x89,
    0x06, 0x11, 0x90, 0x05, 0x3e, 0xf7, 0x04, 0x64, 0xb9, 0x20, 0x1a, 0x2a, 0x31, 0x05, 0xce, 0xa2,
    0xb9, 0x02, 0x62, 0xc2, 0x1e, 0x0e, 0x02, 0xb1, 0x8c, 0x17, 0xb3, 0x40, 0xad, 0x09, 0x44, 0x40,
    0xce, 0x0f, 0x44, 0xd5, 0xf8, 0x02, 0x62, 0x09, 0x5e, 0x1b, 0x02, 0x77, 0x82, 0xff, 0x52, 0x40,
    0x06, 0x42, 0x73, 0xfd, 0x9e, 0x82, 0x10, 0xbd, 0x5f, 0x0d, 0x81, 0x58, 0xc3, 0x13, 0x2a, 0x18,
    0x03, 0xa1, 0xaa, 0x5f, 0x1c, 0x41, 0x88, 0xa2, 0xf7, 0x53, 0x10, 0x92, 0x1a, 0x84, 0x66, 0x7b,
    0x45, 0x05, 0x21, 0xda, 0xbf, 0x5c, 0x02, 0xb1, 0x3a, 0x75, 0x20, 0x2c, 0x8f, 0xbb, 0xa1, 0xb0,
    0x0c, 0xf6, 0x86, 0x4a, 0xff, 0xd2, 0x3a, 0x08, 0x10, 0x7f, 0x83, 0x62, 0xa1, 0x41, 0x04, 0xe4,
    0x80, 0xaf, 0x10, 0x01, 0x39, 0x2e, 0x88, 0x8e, 0x01, 0xe4, 0xf7, 0xf1, 0x04, 0xcd, 0x5e, 0x21,
    0x81, 0x88, 0xd8, 0xbf, 0x89, 0x06, 0x4a, 0xfe, 0x10, 0x41, 0x89, 0x4a, 0x10, 0x0d, 0x89, 0x78,
    0x04, 0x62, 0xfa, 0x40, 0x34, 0x78, 0x22, 0x12, 0x9c, 0x69, 0x54, 0x09, 0xc4, 0x12, 0x82, 0xd0,
    0x5c, 0x2e, 0x41, 0x98, 0x8a, 0x5f, 0xc8, 0xab, 0x39, 0x7b, 0xa5, 0x07, 0x22, 0xfa, 0x41, 0xa8,
    0x5e, 0xa3, 0x43, 0x60, 0xea, 0x41, 0x04, 0xe4, 0xff, 0x3f
        })
    }

//*************************************************************************
//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009 Lenovo Group                   **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                            **
//*************************************************************************
//*************************************************************************

