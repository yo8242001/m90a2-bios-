//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
/** @file 
AfuDriver.c

This is the driver file for X64.

*/
#include  "AfuDriver.h"
#include "../basictypes.h"

extern UINT32 gSmiMailBoxAddress;
extern UC2SmiMailbox gSmiMailBox;

#ifndef __GNUC__
VOID PortWriteByte(UINT16  Port, UINT8 Value, pUC2RegBuffer RegBuffer);
#endif

VOID OutPortByte(UINT16  Port, UINT8 Value, pUC2RegBuffer RegBuffer)
{
    UC2SmiMailbox * pMailBox = (UC2SmiMailbox *)NULL; 

    if(gSmiMailBoxAddress)
    {
        if(Value >= 0x20 && Value <= 0x26)
        {
            pMailBox = (UC2SmiMailbox *)((PBYTE)gSmiMailBoxAddress);
            pMailBox->Token = gSmiMailBox.Token;    
        }
    }

#ifdef __GNUC__
    __asm__ __volatile__ (
        "outb %%al, %%dx\n"
        : "=a"(eax), "=b"(ebx), "=c"(ecx), "=d"(edx), "=S"(esi), "=D"(edi)
        : "a"(Value), "b"(ebx), "c"(ecx), "d"(Port), "S"(esi), "D"(edi)
    );
    
    RegBuffer->Eax = eax;
    RegBuffer->Ebx = ebx;
    RegBuffer->Ecx = ecx;
    RegBuffer->Edx = edx;
    RegBuffer->Esi = esi;
    RegBuffer->Edi = edi;
#else    
    PortWriteByte(Port, Value, RegBuffer);
#endif
    
}
//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
