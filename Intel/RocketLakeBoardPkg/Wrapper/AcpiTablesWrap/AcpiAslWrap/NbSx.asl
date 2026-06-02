//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2019, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

//*************************************************************************
//<AMI_FHDR_START>
//
// Name:        NB.asl
//
// Description: The ASL file is for North Bridge specific function.
//
//<AMI_FHDR_END>
//*************************************************************************

External(\_SB.PC00.GMHB, MethodObj)

Scope(\_SB.PC00)
{
    // Save/Restore NB Shadow Register(s) Buffer
    Name (PALK, 0)
    Name (PA0H, 0)  
    Name (PA1H, 0)
    Name (PA1L, 0)
    Name (PA2H, 0)
    Name (PA2L, 0)
    Name (PA3H, 0)
    Name (PA3L, 0)
    Name (PA4H, 0)
    Name (PA4L, 0)
    Name (PA5H, 0)
    Name (PA5L, 0)
    Name (PA6H, 0)
    Name (PA6L, 0)
    Name (PACP, 0)
    Name (PAAC, 0)
    
    OperationRegion (MCHR, SystemMemory, Add(\_SB.PC00.GMHB(),0x6100), 0x100)
    Field (MCHR, ByteAcc, NoLock, Preserve)
    {
        Offset (0x28), // MCHBAR+0x6128
        PGCP,  1,      // SA_MCHBAR_PAM_W_PG_CP
        Offset (0x30), // MCHBAR+0x6130
        PWAC,  1,      // SA_MCHBAR_PAM_W_PG_WAC
    }
/*
;<AMI_PHDR_START>
;------------------------------------------------------------------------
;
; Procedure:    NPTS
; Description:  METHOD IS CALLED BY OS PRIOR TO ENTER ANY SLEEP STATE
; Input: Arg0 = Arg0 = Sleep state System about to enter
; Output: Nothing
;
;-------------------------------------------------------------------------
;<AMI_PHDR_END>
*/
    Method (NPTS, 1) {
         Store(\_SB.PC00.MC.PM0H,PA0H) // 0x80
         Store(\_SB.PC00.MC.PM1H,PA1H) // 0x81
         Store(\_SB.PC00.MC.PM1L,PA1L)
         Store(\_SB.PC00.MC.PM2H,PA2H) // 0x82
         Store(\_SB.PC00.MC.PM2L,PA2L)
         Store(\_SB.PC00.MC.PM3H,PA3H) // 0x83
         Store(\_SB.PC00.MC.PM3L,PA3L)
         Store(\_SB.PC00.MC.PM4H,PA4H) // 0x84
         Store(\_SB.PC00.MC.PM4L,PA4L)
         Store(\_SB.PC00.MC.PM5H,PA5H) // 0x85
         Store(\_SB.PC00.MC.PM5L,PA5L)
         Store(\_SB.PC00.MC.PM6H,PA6H) // 0x86
         Store(\_SB.PC00.MC.PM6L,PA6L)
         Store(PMLK,PALK) // 0x80 PAM lock.
         Store(PGCP,PACP) // MCHBAR+0x6128 SA_MCHBAR_PAM_W_PG_CP
         Store(PWAC,PAAC) // MCHBAR+0x6130 SA_MCHBAR_PAM_W_PG_WAC
    }

/*
;<AMI_PHDR_START>
;------------------------------------------------------------------------
;
; Procedure:    NWAK
; Description:  METHOD CALLED ON WAKE UP FROM ANY SLEEP STATE
; Input: Arg0 = Sleep state System is resuming from
; Output: Nothing
;
;-------------------------------------------------------------------------
;<AMI_PHDR_END>
*/
    Method (NWAK, 1) {
         Store(PA0H,\_SB.PC00.MC.PM0H) // 0x80
         Store(PA1H,\_SB.PC00.MC.PM1H) // 0x81
         Store(PA1L,\_SB.PC00.MC.PM1L)
         Store(PA2H,\_SB.PC00.MC.PM2H) // 0x82
         Store(PA2L,\_SB.PC00.MC.PM2L)
         Store(PA3H,\_SB.PC00.MC.PM3H) // 0x83
         Store(PA3L,\_SB.PC00.MC.PM3L)
         Store(PA4H,\_SB.PC00.MC.PM4H) // 0x84
         Store(PA4L,\_SB.PC00.MC.PM4L)
         Store(PA5H,\_SB.PC00.MC.PM5H) // 0x85
         Store(PA5L,\_SB.PC00.MC.PM5L)
         Store(PA6H,\_SB.PC00.MC.PM6H) // 0x86
         Store(PA6L,\_SB.PC00.MC.PM6L)
         Store(PALK,PMLK) // 0x80 PAM lock bit.
         Store(PACP,PGCP) // MCHBAR+0x6128 SA_MCHBAR_PAM_W_PG_CP
         Store(PAAC,PWAC) // MCHBAR+0x6130 SA_MCHBAR_PAM_W_PG_WAC
    }

}//Scope(\_SB.PC00)
//-----------------------------------------------------------------------

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2019, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

