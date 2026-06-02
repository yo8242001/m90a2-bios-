//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file MemFile.c
    File-like buffer management

**/

//---------------------------------------------------------------------------
#include "types.h"
#include "MemFile.h"
#include "Library/BaseMemoryLib.h"
#include "Library/BaseLib.h"
#include <Library/MemoryAllocationLib.h>
#include <Uefi.h>
#include <Library/UefiBootServicesTableLib.h>

#ifdef TESTME   // not used 
UINT32
MemRead(MEMFILE *Buff, void *ReadBuffer, UINT32 ReadSize)
{
    if (Buff->CurrentOffset <= Buff->FileSize)
    {
        UINT32 Size;
        if (Buff->CurrentOffset + ReadSize <= Buff->FileSize)
            Size = ReadSize;    // all requested data available
        else
            Size = Buff->FileSize - Buff->CurrentOffset;
        CopyMem(ReadBuffer, Buff->Buffer + Buff->CurrentOffset, Size);
        Buff->CurrentOffset += Size;
        return Size;
    }
    // set error flag here
    return 0;
}
#endif
/**
    Write to memory buffer
	If realloc fails the error will be latched in errno
     
	@param IN MEMFILE *Buff     Buffer Control structure 
	@param IN void *WriteData   Pointer to data to write to buffer
	@param IN UINT32 WriteSize  Number of bytes to write
   	
	@retval UINT32              Number of bytes written to buffer. 
     
**/

UINT32
MemWrite(MEMFILE *Buff, void *WriteData, UINT32 WriteSize)
{
    if (Buff->Buffer == 0)
        return 0;
    if (Buff->CurrentOffset + WriteSize > Buff->BuffSize)
    {   // need more buffer capacity
        int Need;
        Need = Buff->CurrentOffset + WriteSize;
        Need = (Need * 3) / 2;
        Buff->Buffer = (UINT8 *)ReallocatePool((Buff->CurrentOffset + WriteSize),Need,Buff->Buffer);
        if (Buff->Buffer == 0)
        {
            Buff->errno = 2;
            return 0;
        }
        Buff->BuffSize = Need;
    }
    CopyMem(Buff->Buffer + Buff->CurrentOffset, WriteData, WriteSize);
    Buff->CurrentOffset += WriteSize;
    if (Buff->CurrentOffset > Buff->FileSize)
        Buff->FileSize = Buff->CurrentOffset;
    return WriteSize;
}

/**
    Initialize buffer for writing
     
	@param IN MEMFILE *Buff   Buffer Control structure to initialize  
   	
	@retval int               0 on success, -1 if malloc fails
     
**/

int
MemCreat(MEMFILE *Buff)
{
    // start off with 20 bytes to reduce number of reallocs
    Buff->Buffer = (UINT8 *)AllocateZeroPool(20);
    Buff->BuffSize = 20;
    Buff->CurrentOffset = 0;
    Buff->FileSize = 0;
    Buff->errno = 0;
    if (Buff->Buffer)
        return 0;
    Buff->errno = 1;
    return -1;
}

/**
    Open memory buffer
     
	@param IN MEMFILE *Buff
	@param IN void *Data 
	@param IN UINT8 DataSize
   	
	@retval int             
     
**/
#ifdef TESTME
int
MemOpen(MEMFILE *Buff, void *Data, UINT8 DataSize)
{
    Buff->Buffer = (UINT8 *)Data;
    Buff->BuffSize = DataSize;
    Buff->CurrentOffset = 0;
    Buff->FileSize = DataSize;
    Buff->errno = 0;
    if (0 == Buff->Buffer)
        return -1;
    return 0;
} 
#endif

/**
    Close memory buffer
     
	@param IN MEMFILE *Buff Buffer Control structure to initialize  
   	
	@retval int  returns errno element. If write failed at some point this will be non-zero.
     
**/
int
MemClose(MEMFILE *Buff)
{
    gBS->FreePool(Buff->Buffer);
    return Buff->errno; // will return non-zero on error (memory allocation)
}

#ifdef TESTME
main()
{
    MEMBUFF rbuff;
    MEMBUFF wbuff;

    UINT8 Data[] = "1234567890abcdef";
    UINT8 rData[50];
    int nread;
    MemCreat(&wbuff);
    MemWrite(&wbuff, Data, sizeof(Data) - 1);
    MemWrite(&wbuff, Data, sizeof(Data) - 2);
    MemWrite(&wbuff, Data, sizeof(Data) - 3);
    MemOpen(&rbuff, wbuff.Buffer, wbuff.CurrentOffset);
    for (nread = 0; ; )
    {
        SetMem(rData, sizeof(rData), 0);
        nread = MemRead(&rbuff, rData, 10); 
        if (nread)
            printf("%d read %s\n", nread, rData);
        else
        {
            printf("Endof Data\n");
            break;
        }
    }
}
#endif

