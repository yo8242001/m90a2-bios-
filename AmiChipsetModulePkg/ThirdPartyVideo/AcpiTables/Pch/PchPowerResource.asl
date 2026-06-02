//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

External(ASL_SG_ULT_RP_NUM._ADR, MethodObj)
External(GPRW, MethodObj)
External(ASL_SG_ULT_RP_ADR)
External(\OSYS)
External(\EBAS)
External(\XBAS)
External(\HYSS)

Scope(ASL_SG_ULT_RP_NUM)
{
    OperationRegion (MSID, SystemMemory, EBAS, 0x500)
    Field(MSID, DWordAcc, Lock, Preserve)
    {
        VEID, 16,
        Offset(0x40),
        NVID, 32,
        offset(0x4c),
        ATID, 32,
        Offset(0x48B),
        , 1,
        NHDA, 1,
    }
    OperationRegion(RPCX,SystemMemory,Add(Add(\XBAS,ShiftLeft(ShiftRight(And(ASL_SG_ULT_RP_NUM._ADR(),0xFF0000),0x10),0xF)), ShiftLeft(And(ASL_SG_ULT_RP_ADR,0xF),12)),0x1000)
    Field(RPCX,DWordAcc,NoLock,Preserve)
    {
        Offset(0x4),
        CMDR,   8,
        Offset(0xA4),
        D0ST,   2,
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
    //-----------------------------------------
    // Runtime Device Power Management - Begin
    //-----------------------------------------
    //
    // Name: PC05
    // Description: Declare a PowerResource object for RP01 slot device
    //
    PowerResource(PC05, 0, 0) {
      Name(_STA, One)
      Method(_ON, 0, Serialized) {
#if NV_OP_SUPPORT == 1      
#if defined(ASL_NV_GC6v2_SUPPORT) && (ASL_NV_GC6v2_SUPPORT == 1)
        If(LEqual(ASL_SG_ULT_RP_NUM.TDGC, One))
        {
          If(LEqual(ASL_SG_ULT_RP_NUM.DGCX, 0x03))
          {
            Store(One, _STA)
            ASL_DGPUPCH_SCOPE.GC6O()
          }
          Else
          {
            If(LEqual(ASL_SG_ULT_RP_NUM.DGCX, 0x04))
            {
              Store(One, _STA)
              ASL_DGPUPCH_SCOPE.GC6O()
            }
          } 
          Store(Zero, ASL_SG_ULT_RP_NUM.TDGC)
          Store(Zero, ASL_SG_ULT_RP_NUM.DGCX)
        }
        Else
        {
#endif
#endif
        If(LNotEqual(OSYS,2009)) {
          ASL_PCI_SCOPE.HGON()
         Or(CMDR, 0x07, CMDR) // Fixed Hi bytes be write to zero.
         Store(0, D0ST)	
         If(LEqual(VEID,0x10DE))
         {
           Store(HYSS, NVID)
#if defined(ASL_NV_GC6v2_SUPPORT) && (ASL_NV_GC6v2_SUPPORT == 1)
           Store(0, NHDA)
#endif           
         }
         If(LEqual(VEID,0x1002))
         {
           Store(HYSS, ATID)
         }
          Store(One, _STA)
        }
#if NV_OP_SUPPORT == 1        
#if defined(ASL_NV_GC6v2_SUPPORT) && (ASL_NV_GC6v2_SUPPORT == 1)
        }//Else
#endif 
#endif
      }

      Method(_OFF, 0, Serialized) {
#if NV_OP_SUPPORT == 1      
#if defined(ASL_NV_GC6v2_SUPPORT) && (ASL_NV_GC6v2_SUPPORT == 1)
        If(LEqual(ASL_SG_ULT_RP_NUM.TDGC, One))
        {
          CreateField(ASL_SG_ULT_RP_NUM.TGPC,Zero,0x03,GUPC)
          If(LEqual(ToInteger(GUPC), One))
          {
            ASL_DGPUPCH_SCOPE.GC6I()
            Store(Zero, _STA)
          }
          Else
          {
            If(LEqual(ToInteger(GUPC), 0x02))
            {
              ASL_DGPUPCH_SCOPE.GC6I()
              Store(Zero, _STA)
            }
          }
        }
        Else
        {
#endif
#endif
        If(LNotEqual(OSYS,2009)) {
          ASL_PCI_SCOPE.HGOF()
          Store(Zero, _STA)
        }
#if NV_OP_SUPPORT == 1
#if defined(ASL_NV_GC6v2_SUPPORT) && (ASL_NV_GC6v2_SUPPORT == 1)
        }
#endif
#endif
      }
    } //End of PowerResource(PC05, 0, 0)

    Name(_PR0,Package(){PC05})
    Name(_PR2,Package(){PC05})
    Name(_PR3,Package(){PC05})

    Method(_S0W, 0) { Return(4) } //D3cold is supported

    //-----------------------------------------
    // Runtime Device Power Management - End
    //-----------------------------------------

    Device(PEGA) {
      Name(_ADR, 0x00000001)
      Method(_PRW, 0) { Return(GPRW(0x69, 4)) } // can wakeup from S4 state
    }
    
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
    } //Device(NXHC)
#endif
    
}  
