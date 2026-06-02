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

