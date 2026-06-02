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

Scope (ASL_DGPUPCH_SCOPE)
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


} // end ASL_DGPUPCH_SCOPE scope
