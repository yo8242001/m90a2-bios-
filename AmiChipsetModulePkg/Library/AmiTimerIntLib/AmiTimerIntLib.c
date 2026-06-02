//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmiTimerIntLib.c
    Timer Interrupt Library functions implementation

*/

#include <Token.h>
#include <Sb.h>
#include <Library/AmiTimerIntLib.h>
#include <Library/BaseLib.h>
#include <Library/IoLib.h>
#include <Pi/PiMultiPhase.h>
#include <Library/DebugLib.h>
#include <SbDxeInitElink.h>

typedef struct {
    UINT32      Count;
    UINT32      StoreCF8;
    UINT8       StoreCMOS;
    UINT8       StoreExtCMOS;
} TIMER_INT_DATA;

extern SAVE_RESTORE_CALLBACK SAVE_RESTORE_CALLBACK_LIST EndOfList;
SAVE_RESTORE_CALLBACK* SaveRestoreCallbackList[] = { SAVE_RESTORE_CALLBACK_LIST NULL };


/**
    This function calls registered callbacks to save/restore registers
    value in timer interrupt routine

    @param BOOLEAN Save - if TRUE - save registers, FALSE - restore back

    @retval VOID

**/
VOID
SaveRestoreRegisters(
    IN BOOLEAN Save
)
{
    UINTN i;
    static volatile TIMER_INT_DATA  TimerIntData[VARIABLE_BUFFER_SIZE] = {0};
    static volatile UINT32          Index = 0;
    static volatile UINT8           RtcRegA;

    if (Save) {
        if (Index >= VARIABLE_BUFFER_SIZE) {
            //
            // Assert while VARIABLE_BUFFER_SIZE is too small.
            // Comment out the assert to avoid the issue while use AMIDebugger to 
            // trace the code.
            // ASSERT(FALSE);
            //
            // Stop saving while buffer is not enough
            //
            Index++;
            return;
        }
      
        if ((Index != 0) && \
            (IoRead32(0xcf8) == TimerIntData[Index - 1].StoreCF8) && \
            (IoRead8(CMOS_ADDR_PORT) == TimerIntData[Index - 1].StoreCMOS) && \
            (IoRead8(0x76) == TimerIntData[Index - 1].StoreExtCMOS) && \
            (TimerIntData[Index - 1].Count < 0xFFFFFFFF)) {
            TimerIntData[Index - 1].Count ++;
        } else {
            //
            // Store CF8 (PCI index)
            //
            TimerIntData[Index].StoreCF8 = IoRead32(0xcf8);
            //
            // Save 0x74 (alias to 0x70)
            //
            TimerIntData[Index].StoreCMOS = IoRead8(CMOS_IO_INDEX_BACKDOOR);
            //
            // Save 0x76
            TimerIntData[Index].StoreExtCMOS = IoRead8(0x76);
            Index++;
        }
    }

    for(i = 0; SaveRestoreCallbackList[i] != NULL; i++) {
        SaveRestoreCallbackList[i](Save);
    }

    if (!Save) {
        Index--;
        if (Index >= VARIABLE_BUFFER_SIZE) {
            //
            // Stop restoring while buffer is not enough
            //
            return;
        }
        if (TimerIntData[Index].StoreCMOS <= 9) {
            do {
                IoWrite8(CMOS_ADDR_PORT, 0x8a);
                RtcRegA = IoRead8(CMOS_DATA_PORT);
            } while (RtcRegA & 0x80);
        }
        //
        // Restore 0x70
        //
        IoWrite8(CMOS_ADDR_PORT, TimerIntData[Index].StoreCMOS | (CSP_CMOS_NMI_BIT_VALUE & 0x80));
        //
        // Restore 0x76
        //
        IoWrite8(0x76, TimerIntData[Index].StoreExtCMOS);
        //
        // Restore 0xCF8 (PCI index)
        //
        IoWrite32(0xcf8, TimerIntData[Index].StoreCF8);
      
        if (TimerIntData[Index].Count != 0) {
            TimerIntData[Index].Count--;
            Index ++;
        }
    }
}

