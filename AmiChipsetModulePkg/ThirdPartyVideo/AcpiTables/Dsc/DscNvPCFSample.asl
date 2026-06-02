//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
/*
    == Readme ==
    For NVPCF support, SBIOS has to adjust below code to meet platform:
    - Please refer to NVIDIA SW design guide (DG-08778-001) to generate the NVPCF buffer in sub-func#1
    - Remember to update the checksum byte if NVPCF buffer changed
    - NVPCF is a virture device under \_SB, do not change the device path
*/

    Scope (\_SB)                            // DO NOT MODIFY THE PATH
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
                                         0x2D,0x00,0x2D,0x00,
                                         0x00,0xFF,0xFF,0xFF,
                                         0xFF,0xFF,0xFF,0xFF,
                                         0x66,0x0E,0x00,0x10,
                                         0x00,0x00,0x00,0x00,
                                         // Single byte checksum value
                                         0x44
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
                                         0x00,0x00,0x00,0x00
                                         })
                    }
                }
                Return (0x80000002)
            }
        }
    }
