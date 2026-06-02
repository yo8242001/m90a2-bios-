//include("GpioDefine.asl")
include("GpioAcpiDefinesVer2.h")
// SkyLake GPIO methods Sample
//External(\_SB.SPMV, MethodObj)
//External(\_SB.SGRA, MethodObj)
//External(\_SB.SGWP, MethodObj)
//External(\_SB.GGIV, MethodObj)
//External(\_SB.GGOV, MethodObj)
//External(\_SB.SGOV, MethodObj)
//External(\_SB.SGII, MethodObj)
//External(\_SB.CAGS, MethodObj)
//\_SB.GGIV(GPIO_CNL_H_GPP_E1), 0x00)
//\_SB.SGOV(GPIO_CNL_H_GPP_G1, 0)
External(\_SB.PC00.LPCB.H_EC, DeviceObj)

Scope (\_SB)
{
	Device(LBAI)
	{
    	    //---------------------------------------------------------------------
            //  Set of Field names to be used to access SIO configuration space.
            //---------------------------------------------------------------------
            OperationRegion(HWMP,   // Name of Operation Region for SuperIO device
                SystemIO,           // Type of address space
                IO3B,               // Offset to start of region
                7)                  // Size of region in bytes
                                    // End of Operation Region
            Field(HWMP, ByteAcc, NoLock,Preserve){
                Offset(0x05),
                HWMI, 8,            // Field named INDX is 8 bit wide
                HWMD, 8             // Field DATA is 8 bit wide
            }
    
            IndexField(HWMI, HWMD, ByteAcc, NoLock, Preserve){
                Offset(0x0A),
                OP0A, 8,
                Offset(0x0D),
                OP0D, 8,
                OP0E, 8,
                OP0F, 8,
                Offset(0x13),
                OP13, 8,
                OP14, 8,
                Offset(0x18),
                OP18, 8,
                OP19, 8,
                OP1A, 8,
                Offset(0x20),
                VIN0, 8,
                VIN1, 8,
                VIN2, 8,
                VIN3, 8,
                VIN4, 8,
                VIN5, 8,
                VIN6, 8,
                Offset(0x29),
                VRDT, 8,
                PCHT, 8,
                SYST, 8,        
            }        //End of indexed field
            
            //Define The Lenovo Acpi Driver support ASL Interface
            //
            OperationRegion( SKYR, SystemMemory, SKWB, 0x400 )
        
            // Set field units by spec.
            // Exchange data between ASL and skyway Driver
            Field(SKYR, ByteAcc, Lock, Preserve)
            {
                //PMDB header define
                SKSG, 32,   //(000)Signature-"PMDB"
                SKLG, 16,   //(004)Length
                SKVR, 16,   //(006)Version
                SKCR, 16,   //(008)CRC
                SKCM, 16,   //(010)Command Type
                SKRV, 32,   //(012)Reserved
                 
                //Command define
                SCMD, 16,   //(016)Operation Sub command type
                REVD, 16,   //(018)Reserved
                ST00, 1,
                ST01, 1,
                INTP, 14,
                DECP, 15,
                CT31, 1,
                RT00, 16,   //Return Value 0
                RT01, 16,   //Return Value 1
                RT02, 16,   //Return Value 2
                RT03, 16,   //Return Value 3
                RT04, 16,   //Return Value 4
                RT05, 16,   //Return Value 5
                RT06, 16,   //Return Value 6
                RT07, 16,   //Return Value 7
                RT08, 16,   //Return Value 8
                BUFF, 0x1E60,
            }
        
            Field(SKYR, ByteAcc, Lock, Preserve)
            {
                Offset(0x14),
                ,     1,
                ,     1,
                ST02, 1,    //CPU Fan supported(=0)
                ST03, 1,    //SYS Fan supported(=0)
                ST04, 1,    //PWR Fan supported(=0)
                ST05, 1,    //GFX Fan supported(=0)
                Offset(0x16),
                ,     4,
                TMEC, 11,   //Bit20-30: Thermal Error code
            }
            
            Field(SKYR, ByteAcc, Lock, Preserve)
            {
                Offset(20),
                ,   1,
                ,   1,
                ALSV, 29,
                ,   1,
            }
        
            OperationRegion( BRAM, SystemIO, IO5C, 0x02 )
            Field( BRAM, ByteAcc, NoLock, Preserve ) {
                    BRM1, 8,
                    BRM2, 8,
            }
            IndexField(BRM1, BRM2, ByteAcc, NoLock, Preserve){
                    Offset(0x17),
                    ID17,   8,
                    Offset(0x20),
                    ID20,   8,
                    ID21,   8,        
                    ID22,   8,
                    ID23,   8,
                    ID24,   8,
                    ID25,   8,
                            ,   8,
                        ,   8,
                        ,   8,
                    ID29,   8,
            }        //End of indexed field 
        
            OperationRegion(IOEC, SystemIO, 0x62, 5)
            Field(IOEC, ByteAcc, NoLock, Preserve) {
                    IO62, 8,
                    ,     8,
                    ,     8,
                    ,     8,
                    IO66, 8,  
            }   
       
            OperationRegion(TMMA, SystemMemory, THEM, 1)
            Field(TMMA, ByteAcc, Lock, Preserve) {
                    TITM, 8,
            }   
            
            OperationRegion(TPMP, SystemIO, SMIP, 1)
            Field(TPMP, ByteAcc, NoLock, Preserve) {
                    SMIL, 8,
            }
        
            OperationRegion( ECBM, SystemIO, 0xa60, 0x02 )
            Field( ECBM, ByteAcc, NoLock, Preserve ) {
                ECMX, 8,
                ECMD, 8,
            }
	   
	   
            //PNPID
            Name(_HID, EISAID("LEN4001"))

                    //Status
            Method(_STA, 0, NotSerialized)
            {
                if(CondRefOf(\_OSI,Local0))
                {
                    If(\_OSI("Linux")){
                        Return(0x0)
                    }
                }
                Return(0xF)
            }
        
                
            Method(WOBF, 0){
                Store(3000,Local0)
                While(Local0)
                { //Wait OBF full
                    Decrement(Local0)
                    If(LEqual( And(IO66,0x01), 1))
                    {
                            Break
                    }
                    Stall(1)
                }
            }
        
            Method(WIBF, 0){
                Store(3000,Local0)
                While(Local0)
                { //Wait IBF free
                    Decrement(Local0)
                    If(LEqual( And(IO66,0x02), 0))
                    {
                            Break
                    }
                    Stall(1)
                }
            }
            //SMI interface,
            //Input = physical address
            //Return the physical address of NVS
            Method(LADR, 0)
            {
                 Return(SKWB)
            }
            
            //Write EC OP
            Method (ECRD,1)
            {
                 WIBF()
                 Store(0x80,IO66)
                 WIBF()
                 Store(Arg0,IO62)
                 WOBF()
                 Store(IO62,Local0)
                 Return(Local0)
            }
            
            Method (IOWT,2)
            {
                 WIBF()
                 Store(Arg0,IO66)
                 WIBF()
                 Store(Arg1,IO62)
            }
            
            //NVS Interface
            //Input : None
            //Output: T.B.D
            Method(LNVS,0)
            {
                If( LNOTEqual (SKSG,0x42444D50))
                {
                    Store (0x1,Local0)              //Return 0x1, Signature wrong
                    Return (Local0)
                }
                 
                Switch(SKCM)
                {
                    Case(0x0001)                //WifiOP = 0x0001
                    {
                        WFCL(SCMD)
                    }
                    Case(0x0002)                //bluetooth operation = 0x002
                    {
                        BTCL(SCMD)
                    }
                    Case(0x0004)                //004 Microphone
                    {
                        MMCL(SCMD)
                    }
                    Case(0x0005)                //005 Get Volume status
                    {
                        VMCL(SCMD)
                    }
                    Case(0x0006)                //006 Get Power Meter status and value
                    {
                        PMCL(SCMD)
                    }
                    Case(0x0007)                //007 Get Thermal parameters
                    {
                        TMCL(SCMD)
                    }
                    Case(0x0009)                //009 Battery Kit
                    {
                        BKIT(SCMD)
                    }
                    Case(0x0010)                //0x0000    Get FSC Status
                    {                           //0x0001    Set FSC Status
                        FSCM(SCMD)
                    }
                    Case(0x0011)                //0x0000    Get PC Health
                    {
                        PCHS(SCMD)
                    }
                    Case(0x0012)                //012 Get USB charger status
                    {                           //    Set USB charger mode
                        USBC(SCMD)
                    }
                    Case(0x0013)                //013 Get E-Privacy Brightness status
                    {                           //    Set E-Privacy Brightness status
                        EPBC(SCMD)
                    }
                    Default
                    {
                        Store(0x2,Local0)       //Return 0x02, Command not support
                    }
                }
                Return (Local0)
            }
            
            Mutex(MLHK, 0x07)
            Name(EVID, 0x00)
            Name(EFLG,0)             //Error Buffer For store Thermal Error Flag
            Name(EBUF,0)             //Error Buffer For store Thermal Error
            Name(LSDS, 0x00)         //light sensor supported.
            Name(UCLM, 0x00)         //if light sensor changed manully. 
            Name(WFDT, 0x00)         //Wifi Detect flag 
            
            Method(LHKP, 0)
            {
                Acquire(MLHK, 0xFFFF)
                Store(EVID,Local0)
                Release(MLHK)
                Return(Local0)
            }

            // When event occurs, call this method with evend ID.
            Method(LHKQ, 1)
            {
                Acquire(MLHK, 0xFFFF)
                Store(Arg0,EVID)
                Release(MLHK)
                Notify(LBAI, 0x80)
            }   
            
            //Wifi OP
            Method (WFCL,1)
            {
                    Switch (Arg0)
                    {
                        Case(0x0000)    //SCMD = 0x0000 Get Wifi Status
                        {
//                                Store(\_SB.GGOV(GPIO_CNL_H_GPP_A17), Local0)
//                                If(Local0)  
//                                {
//                                    Store(WFDT, ST00)       //Bit 0: wifi present,  
//                                    Store(1, ST01)          //Bit 1: Wifi ratio enable
//                                    Store(0, CT31)          //Bit 31: op success
//                                }
//                                Else
//                                {
//                                    Store(WFDT, ST00)  
//                                    Store(0, ST01)
//                                    Store(1, CT31)
//                                }
                        }
                        Case(0x0001)    //SCMD = 0x0001 Enable Wifi
                        {
//                                \_SB.SGOV(GPIO_CNL_H_GPP_A17, 1)    //Set GPIO A17 High Enable
//                                Store(0, ST00)
//                                Store(0, ST01)
//                                Store(1, CT31)
                        }
                        Case(0x0002)    //SCMD = 0x0002 Disable Wifi
                        {
//                                \_SB.SGOV(GPIO_CNL_H_GPP_A17, 0)    //Set GPIO A17 Low Disable
//                                Store(0, ST00)
//                                Store(0, ST01)
//                                Store(1, CT31)
                        }
                    }
            }       
            
            //BlueTooth OP
            Method (BTCL,1)
            {
            
                    Switch (Arg0)
                    {
                        Case(0x0000)    //SCMD = 0x0000 Get Bluetooth Status
                        {
//                                Store(\_SB.GGOV(GPIO_CNL_H_GPP_A21), Local0)
//                                If(Local0)  
//                                {
//                                    Store(WFDT, ST00)       //Bit 0: Bluetooth present,  
//                                    Store(1, ST01)          //Bit 1: Bluetooth ratio enable
//                                    Store(0, CT31)          //Bit 31: op success
//                                }
//                                Else
//                                {
//                                    Store(WFDT, ST00)  
//                                    Store(0, ST01)
//                                    Store(1, CT31)
//                                }
                        }
                        Case(0x0001)    //SCMD = 0x0001 Enable Bluetooth
                        {
//                                \_SB.SGOV(GPIO_CNL_H_GPP_A21, 1)    //Set GPIO A17 High Enable
//                                Store(0, ST00)
//                                Store(0, ST01)
//                                Store(1, CT31)
                        }
                        Case(0x0002)    //SCMD = 0x0002 Disable Wifi
                        {
//                                \_SB.SGOV(GPIO_CNL_H_GPP_A21, 0)    //Set GPIO A17 Low Disable
//                                Store(0, ST00)
//                                Store(0, ST01)
//                                Store(1, CT31)
                        }
                    }
            }
           
            //Get Ambient Light Value
            Method (GALV,0)
            {
                Acquire(MLHK, 0xFFFF)
                WIBF()
                Store(0x80,IO66)
                WIBF()
                Store(0x50,IO62)
                WOBF()
                Store(IO62,Local0)
            
                WIBF()
                Store(0x80,IO66)
                WIBF()
                Store(0x51,IO62)
                WOBF()          
                Store(IO62,Local1)
                ShiftLeft(Local0,8,Local0)
                Add(Local0,Local1,Local0)
                Return(Local0)
                Release(MLHK)
            }
            
            //Get Ambient Light Status/value
            Method (ALCL,0)
            {
                    Acquire(MLHK, 0xFFFF)
                    Store(LSDS, ST00)  //0= Ambient light not supported 
                                       //1= Ambient light supported 
                    Store(UCLM, ST01)  //0=Brightness Button has not been modified by customer
                                       //1=Brightness Button has been modified by customer.
                    Store(GALV(), ALSV)
                    Store(0, CT31)     //0=Success 1=Fail
                    Release(MLHK)
            }
            
            //004 =Microphone  OP
            Method (MMCL,1)
            {           
                    Switch (Arg0)
                    {
                        Case(0x0000)  //SCMD = 0x0000 
                        {
                                Store(1, ST00)  //0=Speaker mute is not supported 1=supported
                                Store(ECRD(0x32),Local0)
                                if(LEqual(And(Local0,0x01),0x01)){ 
                                    Store(0, ST01)           //1=Muted and LED is on
                                } else {
                                    Store(1, ST01)           //0=Un-muted and LED is off
                                }
                                Store(0, INTP)  //Reserved (0)
                                Store(0, DECP)  //Reserved (0)
                                Store(0, CT31)  //0=Success 1=Fail
                        } 
                        case(0x0001)  //SCMD = 0x0001 MIC Mute LED on
                        {
                            Store(0, ST00)
                            Store(0, ST01)
                            IOWT(0x99,0x01)
                            Store(0, CT31)  //0=Success 1=Fail
                        }
                        case(0x0002)  //SCMD = 0x0002 MIC Mute LED Off
                        {
                            Store(0, ST00)
                            Store(0, ST01)
                            IOWT(0x99,0x00)
                            Store(0, CT31)  //0=Success 1=Fail
                        }
                    }
            }   
            
            //005=Get Volume status  OP
            Method (VMCL,1)
            {
            }
            
            Name (PMTR, Package(235){
                8129    , 18979   , 29872   , 40808   , 51784   , 62799   , 73852   , 84942   , 96067   , 107226  , 118418  , 
                129643  , 140899  , 152185  , 163500  , 174845  , 186218  , 197618  , 209045  , 220497  , 231976  , 243479  , 
                255007  , 266559  , 278134  , 289731  , 301352  , 312994  , 324658  , 336344  , 348050  , 359776  , 371523  , 
                383289  , 395075  , 406880  , 418703  , 430545  , 442406  , 454284  , 466180  , 478093  , 490023  , 501970  , 
                513934  , 525914  , 537911  , 549923  , 561951  , 573995  , 586054  , 598128  , 610217  , 622320  , 634439  , 
                646571  , 658718  , 670879  , 683054  , 695242  , 707444  , 719660  , 731889  , 744131  , 756385  , 768653  , 
                780934  , 793227  , 805532  , 817850  , 830180  , 842522  , 854875  , 867241  , 879619  , 892008  , 904408  ,
                916820  , 929244  , 941678  , 954123  , 966580  , 979047  , 991525  , 1004014 , 1016513 , 1029023 , 1041544 ,
                1054074 , 1066615 , 1079166 , 1091727 , 1104298 , 1116879 , 1129470 , 1142070 , 1154680 , 1167300 , 1179930 , 
                1192568 , 1205216 , 1217874 , 1230541 , 1243216 , 1255901 , 1268595 , 1281298 , 1294010 , 1306731 , 1319460 , 
                1332199 , 1344945 , 1357701 , 1370465 , 1383237 , 1396018 , 1408807 , 1421605 , 1434411 , 1447225 , 1460047 , 
                1472877 , 1485716 , 1498562 , 1511416 , 1524278 , 1537148 , 1550026 , 1562912 , 1575805 , 1588706 , 1601614 , 
                1614530 , 1627454 , 1640385 , 1653323 , 1666269 , 1679222 , 1692183 , 1705151 , 1718126 , 1731108 , 1744097 , 
                1757093 , 1770097 , 1783107 , 1796125 , 1809149 , 1822180 , 1835218 , 1848263 , 1861315 , 1874373 , 1887439 , 
                1900511 , 1913589 , 1926674 , 1939766 , 1952864 , 1965969 , 1979080 , 1992198 , 2005322 , 2018453 , 2031590 , 
                2044733 , 2057882 , 2071038 , 2084200 , 2097368 , 2110543 , 2123723 , 2136910 , 2150102 , 2163301 , 2176506 , 
                2189717 , 2202933 , 2216156 , 2229385 , 2242619 , 2255859 , 2269106 , 2282358 , 2295615 , 2308879 , 2322148 , 
                2335423 , 2348704 , 2361990 , 2375282 , 2388580 , 2401883 , 2415191 , 2428506 , 2441825 , 2455150 , 2468481 , 
                2481817 , 2495159 , 2508506 , 2521858 , 2535216 , 2548579 , 2561947 , 2575321 , 2588700 , 2602084 , 2615473 , 
                2628868 , 2642267 , 2655672 , 2669082 , 2682498 , 2695918 , 2709343 , 2722774 , 2736209 , 2749650 , 2763095 , 
                2776546 , 2790001 , 2803461 , 2816927 , 2830397 , 2843872 , 2857352 , 2870837 , 2884327 , 2897821 , 2911321 , 
                2924825 , 2938334 , 2951847 , 2965366
            })  
            
            //006=Get Power Meter status and value  OP
            Method (PMCL,1)
            {
                Store(0, ST00)  //0=AIO 1=Desktop
                Store(0, ST01)  //0=Power meter supported
                                //1=Power meter not supported

                Store(\_SB.LBAI.VIN1, Local0)
                Subtract(Local0, 21, Local0)
                Store(DeRefOf(Index(PMTR, Local0)), Local1)
                Divide (Local1, 10000, Local1, Local0)
                Store(Local0, INTP)
                Store(Local1, DECP)
                Store(0, CT31)  //0=Success 1=Fail
            }    
            
            Method (GTMP, 1)
            {
                    If(LAnd(LGreaterEqual(Arg0, 0), LLessEqual(Arg0, 127)))
                    {
                        Store(Arg0, Local0)
                    }
                    Else{
                        If(LAnd(LGreaterEqual(Arg0, 128), LLessEqual(Arg0, 255)))
                        {
                                Subtract(Arg0, 256, Local0)
                                Store(Arg0, Local0)
                        }
                        Else
                        {
                                Store(0, Local0)
                        }
                    }
                    Return(Local0)
            }   
            
            //007=Get Thermal parameters
            Method (TMCL,1)
            {
                    Acquire(MLHK, 0xFFFF)
                    Stall(255)
                    Store(0, Local1)

                    Store(0, ST00)  //0=AIO 1=Desktop
                    Store(0, ST01)  //0=Thermal meter supported
                                    //1=Thermal meter not supported

                    Store(0, ST02)  //0=CPU Fan supported
                                    //1=CPU Fan not supported

                    Store(0, ST03)  //0=SYS Fan supported
                                    //1=SYS Fan not supported

                    Store(0, ST04)  //0=PWR Fan supported
                                    //1=PWR Fan not supported

                    Store(0, ST05)  //0=GFX Fan supported
                                    //1=GFX Fan not supported

                    Store(ECRD(0x02),Local0)
                    Store(GTMP(Local0), RT00)
                    Stall(255)
                    //-If(LEqual(RT00, 0))
                    //-{
                    //-    Or(Local1, 1)
                    //-}

                    Store(ECRD(0x03),Local0)
                    Store(GTMP(Local0), RT02)
                    Stall(255)
                    //-If(LEqual(RT02, 0))
                    //-{
                    //-    Or(Local1, 2)
                    //-}

                    Store(ECRD(0x04),Local0)
                    Store(GTMP(Local0), RT03)
                    Stall(255)
                    //-If(LEqual(RT03, 0))
                    //-{
                    //-    Or(Local1, 4)
                    //-}

                    Store(\_SB.LBAI.OP0D, Local0) //Get CPU FAN Low Byte
                    Store(\_SB.LBAI.OP18, Local1) //Get CPU FAN High Byte
                    Or(Local0, ShiftLeft(Local1, 8), Local0)
                    Multiply(Local0, 2, Local0)
                    Divide(1350000, Local0, Local1, Local0)
                    //-If(LEqual(Local0, 10))
                    //-{
                    //-    Store(0, RT07)  
                    //-}
                    //-Else{
                    //-    Store(Local0, RT07)              //Assign to SYS FAN Data from RT06 to RT07.
                    //-}
                    
                    Store(\_SB.LBAI.OP0E, Local0) //Get SYS FAN Low Byte
                    Store(\_SB.LBAI.OP19, Local1) //Get SYS FAN High Byte
                    Or(Local0, ShiftLeft(Local1, 8), Local0)
                    Multiply(Local0, 2, Local0)
                    Divide(1350000, Local0, Local1, Local0)
                    //-If(LEqual(Local0, 10))
                    //-{
                    //-    Store(0, RT06)  
                    //-}
                    //-Else{
                    //-    Store(Local0, RT06)     
                    //-}
                    
                    Store(\_SB.LBAI.OP0F, Local0) //Get PWR FAN Low Byte
                    Store(\_SB.LBAI.OP1A, Local1) //Get PWR FAN High Byte
                    Or(Local0, ShiftLeft(Local1, 8), Local0)
                    Multiply(Local0, 2, Local0)
                    Divide(1350000, Local0, Local1, Local0)
                    Store(Local0, RT08)
                    //Get CPU temp
                    Store(ECRD(0x01),Local0)
                    //-If(LEqual(Local0, 0))
                    //-{
                    //-    Store(1, CT31)           //0=Success 1=Fail
                    //-}
                    //-Else{
                    //-    Store(0, CT31)           //0=Success 1=Fail
                    //-}

                    Store(GTMP(Local0), RT01)

                    Store(0, CT31)                  //0=Success 1=Fail
                    Stall(255)
                    //-If(LEqual(EFLG,0x1005))      //_L10 must be triggered prior here
                    //-{
                    //-    Store(Zero, EFLG)
                    //-    Store(EBUF, TMEC) 
                    //-} 
                    //-Else
                    //-{
                    //-    If(LEqual(EFLG,0xE00E))  //Error occured in _L10
                    //-    {  
                    //-            Store(Zero, EFLG)
                    //-            Store(One, CT31)    
                    //-    }
                    //-}

                    Release(MLHK)
            }  
            
            
            Method (GFSC, 1)
            {
                    Store(1, ST00)      //Bit0:       0= FSC not supported
                                        //            1= FSC supported
                                        //Bit1:2:    00= BA mode
                                        //           01= BT mode
                                        //           10= Full speed mode
                                        //           11= reserved 
                                        //Bit31:      0= Success
                                        //            1= Fail
                    Store(0x8E,SMIL)
                    Switch (TITM)
                    {
                        Case(0x0000)  
                        {
                                Store(0, ST01)
                                Store(0, ST02)
                        }
                        Case(0x0001)  
                        {
                                Store(1, ST01)
                                Store(0, ST02)
                        }
                        Case(0x0002)  
                        {
                                Store(0, ST01)
                                Store(1, ST02)
                        }
                    }
                    Store(0, CT31)
            }

            Method (SFSC, 1)
            {
                    Switch (ST01)
                    {
                            Case(0)    
                            {
                                If( LEqual(ST00, 0) )
                                {                       //Bit1:2  :  00= Green mode
                                        Store(0,TITM)
                                }ElseIf( LEqual(ST00, 1) )
                                {                       //           11= reserved 
                                        Store(1,TITM)
                                }
                            }
                            Case(1)    
                            {
                                If( LEqual(ST00, 0) )
                                {                       //Bit1:2  :  00= Green mode
                                        Store(2,TITM)
                                }ElseIf( LEqual(ST00, 1) )
                                {                       //           11= reserved 
                                        Store(0,TITM)
                                }
                            }
                    }                
                    Store(0x8F,SMIL)
                    Store(0, CT31)                      //Bit 31 Always 0, Success
                                                        //Bit31: 0= Success
                                                        //       1= Fail
            }
            
            Method (BKIT, 1)
            {
                    Store(0, ST00)                      //1: Desktop 0: AIO
                    Store(0, ST01)                      //1: Supported 0: Un-supported
                    Store(0, CT31)                      //1: Fail 0: Success
            }
            
            Method (FSCM, 1)
            {
                    Switch (Arg0)
                    {
                        Case(0x0000)  
                        {   
                                GFSC(SCMD)
                        }
                        Case(0x0001)  
                        {
                                SFSC(SCMD)
                        }
                    }
            } 
            
            Method (PCHS, 1)
            {
                    Store(1, ST00)                  //Always 1, Get PC health status
                                                    //Bit0:      0= PC health not supported
                                                    //           1= PC health supported
                    And(ID29, 0x07, Local0)  
                    If( LEqual(Local0, 1) )
                    {                               //Bit1:2  :  00= Green mode
                            Store(0, ST01)          //           01= Yellow mode
                            Store(0, ST02)          //           10= Red mode
                    }ElseIf( LEqual(Local0, 2) )
                    {                               //           11= reserved 
                            Store(1, ST01)  
                            Store(0, ST02)  
                    }ElseIf( LEqual(Local0, 4) )
                    {                      
                            Store(0, ST01)  
                            Store(1, ST02)                           
                    }Else
                    {                            
                            Store(1, ST01)  
                            Store(1, ST02)                                                  
                    }                               
                    Store(0, CT31)                  //Bit 31      Always 0, Success
                                                    //Bit31:      0= Success
                                                    //            1= Fail
            }
            
            Method (GUSB, 1)
            {
                Store(1, ST00)      //Always 1, USB charge supported 
                And(ID17, 0x80, Local0)  
                If( LEqual(Local0, 0) )
                {
                    Store(0, ST01)  //1: Supported 0: Un-supported
                }Else
                {
                    Store(1, ST01)  //1: Supported 0: Un-supported
                }
          
                Store(1, ST02)      //Bit 2 Always 0, DCP not supported during S0.
          
                And(ID17, 0x40, Local0)  
                If( LEqual(Local0, 0) )
                {
                    Store(1, ST03)  //1: CDP  0: DCP
                }Else
                {
                    Store(0, ST03)  //1: CDP  0: DCP
                }
                Store(0, CT31)      //Bit 31 Always 0, Success
            }

            Method (SUSB, 1)
            {
                Switch (ST00)
                {
                    Case(0x0000)    //
                    {
                        And(ID17, 0x7f, Local0) 
                        Store(Local0,ID17)
                        And(ID17, 0x80, Local0)  
                        If( LEqual(Local0, 0) )
                        {
                            Store(0, CT31)  //Bit 31 Result of Bit 0 set successfully or not
                        }Else
                        {
                            Store(1, CT31)  //Bit 31 Result of Bit 0 set successfully or not
                        }
                    }
                    Case(0x0001)    //
                    {
                        Or(ID17, 0x80, Local0)
                        Store(Local0,ID17)
                        And(ID17, 0x80, Local0)  
                        If( LEqual(Local0, 0) )
                        {
                            Store(1, CT31)  //Bit 31 Result of Bit 0 set successfully or not
                        }Else
                        {
                            Store(0, CT31)  //Bit 31 Result of Bit 0 set successfully or not
                        }
                    }
                }       
                Switch (ST01)
                {
                    Case(0x0000)    //
                    {
                        Or(ID17, 0x40, Local0) 
                        Store(Local0,ID17)
                        And(ID17, 0x40, Local0)  
                        If(LEqual(Local0, 0))
                        {
                            Store(0, CT31) //Bit 31 Result of Bit 0 set successfully or not 0= Success
                        }Else
                        {
                            Store(1, CT31) //Bit 31 Result of Bit 0 set successfully or not
                        }
                    }
                    Case(0x0001)    //
                    {
                        And(ID17, 0xBf, Local0) 
                        Store(Local0,ID17)
                        And(ID17, 0x40, Local0)  
                        If(LEqual(Local0, 0))
                        {
                            Store(1, CT31) //Bit 31 Result of Bit 0 set successfully or not
                        }Else
                        {
                            Store(0, CT31) //Bit 31 Result of Bit 0 set successfully or not 0= Success
                        }
                    }
                }
            }
            
            Method (USBC, 1)        //USB charger control
            {
                Switch(Arg0)
                {
                    Case(0x0000)    //Get USB charger status
                    {
                        GUSB(SCMD)
                    }
                    Case(0x0001)    //Set USB charger
                    {
                        SUSB(SCMD)
                    }
                }
            } // End Method (USBC)
            
            Method (GEPB, 1)
            {
                If(LGreater (Arg0, 0x64)) {
                  Store(1, CT31) 
                }
                Store(0x15, ECMX)         
                Store(ECMD, Local0) 
                If(LEqual(Local0, 1)) { //Read EC BRAM bank0 0x15 == 1, enter privacy mode
                  Store(0x16, ECMX)     
                  Store(Arg0, ECMD)
                  Store(0, CT31) 
                  Return(Arg0) 
                      
                } Else {                //Read EC BRAM bank0 0x15 == 0, enter sharing mode
                  Store(0x17, ECMX)
                  Store(Arg0, ECMD)
                  Store(0, CT31)
                  Return(Arg0) 
                }  
            }
            
            Method (SEPB, 1)
            {   
                Store(0x15, ECMX)         
                Store(ECMD, Local0)        
                If(LEqual(Local0, 1)) {   
                  Store(0x17, ECMX)       //
                  Store(ECMD, Local1)     //Read EC BRAM bank0 0x15 == 1, enter privacy mode
                  //Store(Local0, RT09)     //
                  If(LGreater (Local1, 0x64)) {
                    Store(1, CT31) 
                  } Else {
                    Store(0, CT31) 
                  }
                  Return(Local1)        
                } Else {                 
                  Store(0x16, ECMX)       //
                  Store(ECMD, Local1)     //Read EC BRAM bank0 0x15 == 0, enter sharing mode 
                  //Store(Local0, RT09)     //
                  If(LGreater (Local1, 0x64)) {
                    Store(1, CT31) 
                  } Else {
                    Store(0, CT31)
                  }
                  Return(Local1)
                }  
            }
            

            
            Method (EPBC, 1)        //E-Privacy Brightness control
            {
                Switch(Arg0)
                {
                    Case(0x0000)    //Get E-Privacy Brightness status
                    {
                        GEPB(SCMD)
                    }
                    Case(0x0001)    //Set E-Privacy Brightness status
                    {
                        SEPB(SCMD)
                    }
                    
                }
            } // End Method (EPBC)   
    } // End Device (LBAI)
}
