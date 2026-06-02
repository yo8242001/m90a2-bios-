//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************

//**********************************************************************
// $Header: 
//
// $Revision: 0 $
//
// $Date: $
//**********************************************************************
#include <EFI.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Token.h>
#include <AmiSmm.h>
#include <Protocol\SmmBase.h>
#include <Protocol\SmmSwDispatch.h>
#include <Protocol\OemSwSmiDispatchProtocol.h>
/*
#ifdef L_Intel_Platform
#if L_Intel_Platform

#include <Flash.h>
#include <Protocol/FlashProtocol.h>

extern FLASH_PROTOCOL *gFlashSmm;


#define CARRY_FLAG 1

#define UC_LOADER_VERSION   1

#define UC_HEADER_VERSION   1
#define UC_LOADER_REVISION  1

#define UC_INT15_ENABLE         0x01

#define UC_PRESCENCE_TEST       0
#define UC_WRITE_UPDATE_DATA    1
#define UC_UPDATE_CONTROL       2
#define UC_READ_UPDATE_DATA     3

#define UC_SUCCESS              0x0000
#define UC_NOT_IMPLEMENTED      0x8600
#define UC_ERASE_FAILURE        0x9000
#define UC_WRITE_FAILURE        0x9100
#define UC_READ_FAILURE         0x9200
#define UC_STORAGE_FULL         0x9300
#define UC_CPU_NOT_PRESENT      0x9400
#define UC_INVALID_HEADER       0x9500
#define UC_INVALID_HEADER_CS    0x9600
#define UC_SECURITY_FAILURE     0x9700
#define UC_INVALID_REVISION     0x9800
#define UC_UPDATE_NUM_INVALID   0x9900
#define UC_NOT_EMPTY            0x9a00

#pragma pack(1)

typedef struct {
    UINT32 HeaderVersion;
    UINT32 UpdateRevision;
    UINT32 Date;
    UINT32 CpuSignature;
    UINT32 Checksum;
    UINT32 LoaderRevison;
    UINT32 Flags:8;
    UINT32 RV3:24;
    UINT32 DataSize;
    UINT32 TotalSize;
    UINT32 RV4[3];
} MICROCODE_HEADER;

typedef struct {
    UINT32  EAX;
    UINT32  EBX;
    UINT32  ECX;
    UINT32  EDX;
    UINT32  ESI;
    UINT32  EDI;
    UINT32  EFLAGS;
    UINT16  ES;
    UINT16  CS;
    UINT16  SS;
    UINT16  DS;
    UINT16  FS;
    UINT16  GS;
    UINT32  EBP;
} SMI_UC_DWORD_REGS;
#pragma pack()

VOID PresenceTest(SMI_UC_DWORD_REGS *Regs);
VOID WriteUpdateData(SMI_UC_DWORD_REGS *Regs);
VOID UpdateControl(SMI_UC_DWORD_REGS *Regs);
VOID ReadUpdateData(SMI_UC_DWORD_REGS *Regs);

// Chris 20090714 ++>>
#pragma pack(1)
typedef struct _EXTENDED_SIGNATURE_TABLE_HEADER
{
	UINT32	extendedSignatureCount;
	UINT32	checksum;
	UINT32	reserved[3];
} EXTENDED_SIGNATURE_TABLE_HEADER, *PEXTENDED_SIGNATURE_TABLE_HEADER;

typedef struct _EXTENDED_SIGNATURE_STRUC
{
	UINT32	processorSignature;
	UINT32	processorFlags;
	UINT32	checksum;
} EXTENDED_SIGNATURE_STRUC, *PEXTENDED_SIGNATURE_STRUC;
#pragma pack()
// Chris 20090714 <<--

#ifndef FV_MICROCODE_BASE
#define FV_MICROCODE_BASE FV_MAIN_BASE
#endif

EFI_GUID gMicrocodeFfsguid =
    {0x17088572, 0x377F, 0x44ef, 0x8F,0x4E,0xB0,0x9F,0xFF,0x46,0xA0,0x70};

UINT8 *gStartOfMicrocode = 0;
UINT32 gMicrocodeFlashSize = 0;
UINT16 gNumMicrocodeBlocks = 0;
UINT16 gFirstEmptyBlock = 0xffff;
UINT8 *gMicrocodeBlkMap;


UINT32 gCpuSignature;
UINT8  gCpuFlag;
// Chris 20090714 ++>>
//UINT32 gUcRevision;
INT32  gUcRevision;
// Chris 20090714 <<--

#define MAX_MICROCODE_UPDATE_FUNCTIONS 4
VOID(*MicrocodeUpdate[4])(SMI_UC_DWORD_REGS *) = {
    PresenceTest, WriteUpdateData, UpdateControl, ReadUpdateData
};
*/
/**
    Procedure: GetNumBlocks
    Description:Get number of microcode blocks.

    @param  MICROCODE_HEADER *uHeader -- Address of Microcode Header.

    @retval  UINT16 - Number of microcode blocks. 
    
**/
/*
UINT16 GetNumBlocks(MICROCODE_HEADER *ucHeader)
{
// Chris 20090714 ++>>
//	UINT32 ucSize = ucHeader->TotalSize ? ucHeader->TotalSize : 2048;  //If Total size is 0, then size is 2048 bytes.
	UINT32 ucSize = ucHeader->DataSize ? ucHeader->TotalSize : 2048;  //If Data size is 0, then total size is 2048 bytes.
// Chris 20090714 <<--
	return ((ucSize + MICROCODE_BLOCK_SIZE - 1) & ~(MICROCODE_BLOCK_SIZE - 1))/MICROCODE_BLOCK_SIZE;
}
*/

/**
    Procedure: IsValidHeader
    Description:Check if the header is valid.

    @param  MICROCODE_HEADER *uHeader -- Address of Microcode Header.

    @retval  BOOLEAN -- TRUE if microcode header is valid.
    
**/
/*
BOOLEAN IsValidHeader(MICROCODE_HEADER *uHeader)
{
    if (uHeader->HeaderVersion != UC_HEADER_VERSION) return FALSE;
    if (uHeader->LoaderRevison != UC_LOADER_REVISION) return FALSE;
    return TRUE;
}
*/

/**
    Procedure: IsValidChecksum
    Description:Validate the checksum.

    @param  VOID *Microcode - Address of Microcode Header
    @param  UINT32 Size     - Microcode Size.

    @retval  BOOLEAN -- TRUE if checksum is valid.
    
**/
BOOLEAN IsValidChecksum(VOID *Microcode, UINT32 Size)
{
    UINT32  NumDwords = Size >> 2;
    UINT32 *p32 = (UINT32*)Microcode;
    UINT32 Checksum = 0;   
    UINT32 i;

    for(i = 0; i < NumDwords; ++i) Checksum += p32[i];      //Checksum is the summation dwords.

    return Checksum == 0 ? TRUE : FALSE;
}
 
/**
    Procedure: GetInstalledMicrocodeRevision
    Description:Get the installed microcode revision on the cpu.

    @param  

    @retval UINT32 - Revision of microcode currently installed on CPU.
    
**/
/*
UINT32 GetInstalledMicrocodeRevision()
{
    UINT32 RegEax, RegEbx, RegEcx, RegEdx;

    //Set to MSR upper bits to 0.
    ReadWriteMsr(0x8b, 0, 0xffffffff); //IA32_BIOS_SIGN_ID

    //Reading CPU ID 1, updates the MSR to the microcode revision.
    CPULib_CpuID(1, &RegEax, &RegEbx, &RegEcx, &RegEdx);
    return (UINT32) Shr64(ReadMsr(0x8b), 32);
}
*/
 
/**
    Procedure: InitMicrocodeVariables
    Description:Initialize global variables used by the driver.

    @param  

    @retval  
    
**/
/*
BOOLEAN InitMicrocodeVariables()
{
    EFI_FIRMWARE_VOLUME_HEADER *FvHdr = (EFI_FIRMWARE_VOLUME_HEADER*)FV_MICROCODE_BASE;
    UINT8 *FvPtr = (UINT8*)FvHdr + FvHdr->HeaderLength;
    UINT8 *EndOfFv = (UINT8*)FvHdr + FvHdr->FvLength;

    //Search the FV_MAIN firmware volume for the microcode file.
    while (FvPtr < EndOfFv && *FvPtr != -1) {
        if (guidcmp(&gMicrocodeFfsguid, &((EFI_FFS_FILE_HEADER*)FvPtr)->Name)==0)
            goto FOUND_MICROCODE_FILE;

        FvPtr += *(UINT32*)&((EFI_FFS_FILE_HEADER*)FvPtr)->Size & 0xffffff;
        FvPtr = (UINT8*)(((UINTN)FvPtr + 7) & ~7);   //8 byte alignment
    }
    return FALSE;

FOUND_MICROCODE_FILE:
    {
        UINT32 MicrocodeFfsSize;
        UINT8 *EndOfMicrocode;
        UINT8 *p;

        UINT16 BlkIndex = 0;
        UINT64 MsrValue;
        UINT32 RegEbx, RegEcx, RegEdx;
        EFI_STATUS Status;

        gStartOfMicrocode = FvPtr + sizeof(EFI_FFS_FILE_HEADER);
        MicrocodeFfsSize = ((*(UINT32*)((EFI_FFS_FILE_HEADER*)FvPtr)->Size) & 0xffffff);

        gMicrocodeFlashSize = MicrocodeFfsSize - sizeof(EFI_FFS_FILE_HEADER);
        EndOfMicrocode = gStartOfMicrocode + gMicrocodeFlashSize - 1;
        gNumMicrocodeBlocks = gMicrocodeFlashSize / MICROCODE_BLOCK_SIZE;
    
        Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, gNumMicrocodeBlocks, &gMicrocodeBlkMap);
        if (EFI_ERROR(Status)) return FALSE;
    
        p = gStartOfMicrocode;  
        while(p <= EndOfMicrocode) {
            if (*(UINT32*)p != 0xffffffff && *(UINT32*)p != 0) {            
                UINT16 NumBlks = GetNumBlocks((MICROCODE_HEADER *)p);
                UINT16 Blks = NumBlks;

                gMicrocodeBlkMap[BlkIndex++] = 1;
                while(--Blks) gMicrocodeBlkMap[BlkIndex++] = 2;
                p += NumBlks * MICROCODE_BLOCK_SIZE;
                if(p < gStartOfMicrocode) return FALSE;
            } else {
                gFirstEmptyBlock = BlkIndex;
                while(BlkIndex < gNumMicrocodeBlocks) gMicrocodeBlkMap[BlkIndex++] = 0; 
                break;
            }
        }
    
        //Clear revision value. CPUID of 1 will update this revision value.
        ReadWriteMsr(0x8b, 0, 0xffffffff); //IA32_BIOS_SIGN_ID
    
        CPULib_CpuID(1, &gCpuSignature, &RegEbx, &RegEcx, &RegEdx);
// Chris 20090714 ++>>
//      gCpuSignature &= 0x00ffffff;
// Chris 20090714 <<--
        MsrValue = ReadMsr(0x17); 
        gCpuFlag = (UINT8)(Shr64(MsrValue, 50) & 7);            //Get the CPU flags.
// Chris 20090714 ++>>
//		gUcRevision = (UINT32) Shr64(ReadMsr(0x8b), 32);        //Get the current microcode revision loaded.
		gUcRevision = (INT32) Shr64(ReadMsr(0x8b), 32);        //Get the current microcode revision loaded.
// Chris 20090714 <<--

        return TRUE;
    }
}
*/

/**
    Procedure: FindMicrocodeOfStepping
    Description:Search the microcode in the firmware for the cpu signature or earlier steping.

    @param  UINT8 *Microcode, UINT8 *End, UINT32 CpuSignature

    @retval  
    
**/
/*
VOID *FindMicrocodeOfStepping(UINT8 *Microcode, UINT8 *End, UINT32 CpuSignature)
{
    UINT8 *ptr;
     for(ptr = Microcode; ptr < End; ptr += MICROCODE_BLOCK_SIZE * GetNumBlocks((MICROCODE_HEADER*)ptr)) {
        if (*(UINT32*)ptr == 0xffffffff || *(UINT32*)ptr == 0) return 0;
        if (((MICROCODE_HEADER*)ptr)->CpuSignature == CpuSignature) return ptr;
// Chris 20090714 ++>>
		if (((MICROCODE_HEADER*)ptr)->DataSize != 0)
		{
			if (((MICROCODE_HEADER*)ptr)->TotalSize > (((MICROCODE_HEADER*)ptr)->DataSize + sizeof(MICROCODE_HEADER)))
			{
				PEXTENDED_SIGNATURE_TABLE_HEADER pExtSigTabHdr;
				PEXTENDED_SIGNATURE_STRUC pExtSigTabStruc;
				UINT32 extSigTabStrucCount;

				pExtSigTabHdr = (PEXTENDED_SIGNATURE_TABLE_HEADER) (ptr + ((MICROCODE_HEADER*)ptr)->DataSize + sizeof(MICROCODE_HEADER));
				extSigTabStrucCount = pExtSigTabHdr->extendedSignatureCount;
				pExtSigTabStruc = (PEXTENDED_SIGNATURE_STRUC) ((UINT8 *) pExtSigTabHdr + sizeof(EXTENDED_SIGNATURE_TABLE_HEADER));

				while (extSigTabStrucCount--)
				{
					//If find the matched signature and flags, go to the next check
					if (pExtSigTabStruc->processorSignature == CpuSignature)
						return ptr;

					pExtSigTabStruc = (PEXTENDED_SIGNATURE_STRUC) ((UINT8 *) pExtSigTabStruc + sizeof(EXTENDED_SIGNATURE_STRUC));
				}
			}
		}
// Chris 20090714 <<--
    }
    return 0;
}

*/
 
/**
    Procedure: LoadMicrocode
    Description:Load the microcode onto the CPU.

    @param   VOID *Microcode - Address of Microcode Header.

    @retval  
    
**/
/*
VOID LoadMicrocode(IN VOID *Microcode)
{
    WriteMsr(0x79, (UINT64)(UINTN)Microcode + 48); //IA32_BIOS_UPDT_TRIG
}
*/

/**
    Procedure: LoadMicrocodeEachCpu
    Description:Load the microcode on each CPU.

    @param  EFI_SMI_CPU_SAVE_STATE *CpuSaveState

    @retval  
    
**/
/*
VOID LoadMicrocodeEachCpu(IN VOID *Microcode)
{
    UINT8 i;
    //In for loop, BSP CPU will return error and continue for all APs.
    for (i = 0; i < pSmst->NumberOfCpus; ++i) {
        pSmst->SmmStartupThisAp(LoadMicrocode, i, Microcode);
    }
    LoadMicrocode(Microcode);
}
*/

/**
    Procedure: PresenceTest
    Description:Execute the presence test function for int 15h.

    @param   SMI_UC_DWORD_REGS *Regs

    @retval  
    Notes:
        Input:
           AX - D042h
           BL - 00h i.e., PRESCENCE_TEST
 
       Output:
           CF  NC - All return values are valid
           CY - Failure, AH contains status.
 
           AH  Return code
           AL  Additional OEM information
           EBX Part one of the signature 'INTE'.
           ECX Part two of the signature 'LPEP'.
           EDX Version number of the BIOS update loader
           SI  Number of update blocks system can record in NVRAM (1 based).
**/
/*
VOID PresenceTest(SMI_UC_DWORD_REGS *Regs)
{
    Regs->EBX = 'INTE';     //Part 1 of the Signature
    Regs->ECX = 'LPEP';     //Part 2 of the Signature.
    Regs->EDX = UC_LOADER_VERSION;
    
    *(UINT16*)&Regs->ESI = gNumMicrocodeBlocks;    //Number of blocks.
    Regs->EDI = (UINT32)gStartOfMicrocode;
}
*/

/**
    Procedure: UpdateControl
    Description:Execute the update control for int 15h.

    @param   SMI_UC_DWORD_REGS *Regs

    @retval  
    Notes:
        Input:
           AX - D042h
           BL - 00h i.e., PRESCENCE_TEST
 
       Output:
           CF  NC - All return values are valid
           CY - Failure, AH contains status.
 
           AH  Return code
           AL  Additional OEM information
           EBX Part one of the signature 'INTE'.
           ECX Part two of the signature 'LPEP'.
           EDX Version number of the BIOS update loader
           SI  Number of update blocks system can record in NVRAM (1 based).
**/

/*
VOID UpdateControl(SMI_UC_DWORD_REGS *Regs)
{

    //This is checking for a task of 0 or > 2. This is not in the specification, but in Intel code.
    if ((Regs->EBX & 0xff00) == 0 || (Regs->EBX & 0x0ff00) > 0x200) {   //Check BH
        // Indicate we cannot determinate the Enable/Disable status via CMOS
        Regs->EFLAGS |= CARRY_FLAG;
        *(UINT16*)&Regs->EAX = UC_READ_FAILURE;  
    }

    Regs->EBX = (Regs->EBX & 0xffffff00) | UC_INT15_ENABLE;    // Always enabled.
}
*/

/**
    Procedure: ReadUpdateData
    Description:Read microcode using int15h.

    @param   SMI_UC_DWORD_REGS *Regs

    @retval  
    Notes:
 
    Input:
       AX  - D042h
       BL  - 03h i.e., READ_UPDATE_DATA
       ES:DI - Real Mode Pointer to the Intel Update structure.
       SS:SP - Stack pointer (32K minimum)
       SI    - Update number, the index number of the update block to be read.
               This number is zero based and must be less than the update
               count returned from the prescence test function.
 
    Output:
        AH  Return code
        AL  Additional OEM information
        BL  Update status Disable or Enable.
**/
/*
VOID ReadUpdateData(SMI_UC_DWORD_REGS *Regs)
{
    UINT16 Index = (UINT16)Regs->ESI;
    UINT8   *UpdateBuffer;
    UINT8   *Microcode;
    MICROCODE_HEADER *Header;
    UINT32  Size;

    if (Index >= gNumMicrocodeBlocks) {
      Regs->EFLAGS |= CARRY_FLAG;
      *(UINT16*)&Regs->EAX = UC_UPDATE_NUM_INVALID;
      return;
    }

    if (gMicrocodeBlkMap[Index] == 2) {
        Regs->EFLAGS |= CARRY_FLAG;
        *(UINT16*)&Regs->EAX = UC_NOT_EMPTY;
        return;
    }        

// Chris 20090714 ++>>
//	UpdateBuffer = (UINT8*)(((UINT16)Regs->ES << 4) + (UINT16)Regs->EDI);
	UpdateBuffer = (UINT8 *) Regs->EDI;
// Chris 20090714 <<--

    if (gMicrocodeBlkMap[Index] == 0) {
        MemSet(UpdateBuffer, MICROCODE_BLOCK_SIZE, 0xff);
        return;
    }

    Microcode = gStartOfMicrocode + Index * MICROCODE_BLOCK_SIZE;
    Header = (MICROCODE_HEADER*)Microcode;
    Size = GetNumBlocks(Header) * MICROCODE_BLOCK_SIZE;

    MemCpy(UpdateBuffer, Microcode, Size);

    //This is in the Intel code, but not in the spec.
    *(UINT8*)Regs->EBX = UC_INT15_ENABLE;         // Always enabled.
}
*/

/**
    Procedure: SMI_UC_DWORD_REGS
    Description:Write microcode to flash and load microcode into each CPU.

    @param   SMI_UC_DWORD_REGS *Regs

    @retval  
    Notes:
    Input:
       AX    - D042h
       BL    - 01h i.e., WRITE_UPDATE_DATA
       (deleted) ES:DI - Real Mode Pointer to the Intel Update structure.
       (deleted) CX    - Scratch Pad1 (Real Mode Scratch segment 64K in length)
       (deleted) DX    - Scratch Pad2 (Real Mode Scratch segment 64K in length)
       (deleted) SI    - Scratch Pad3 (Real Mode Scratch segment 64K in length)
       (deleted) SS:SP - Stack pointer (32K minimum)
    Chris 20090714 ++>>
       EDI   - Physical address of the Intel Update structure.
        ECX   - Scratch Pad1 physical address
       EDX   - Scratch Pad2 physical address
       ESI   - Scratch Pad3 physical address
    Chris 20090714 <<--
 
    Output:
       CF  NC - All return values are valid
           CY - Failure, AH contains status.
 
       AH  Return code
       AL  Additional OEM information
**/
/*
VOID WriteUpdateData(SMI_UC_DWORD_REGS *Regs)
{
// Chris 20090714 ++>>
//  UINT8 *Microcode = (UINT8*)((Regs->ES << 4) + (Regs->EDI & 0xFFFF));
    UINT8 *Microcode = (UINT8 *) Regs->EDI;
// Chris 20090714 <<--
    MICROCODE_HEADER *Header = (MICROCODE_HEADER*) Microcode;
    UINT16 SizeBlocks = GetNumBlocks(Header);
    UINT32 Size = SizeBlocks * MICROCODE_BLOCK_SIZE;
    BOOLEAN Compact = FALSE;

// Chris 20090714 ++>>
	UINT32  McuDataSize;
	UINT32  McuTotalSize;
// start >>
    EFI_STATUS  Status;
// end <<

	if (Header->DataSize == 0)
	{
		McuTotalSize = 2048;
		McuDataSize = McuTotalSize - sizeof(MICROCODE_HEADER);
	}
	else
	{
		McuTotalSize = Header->TotalSize;
		McuDataSize = Header->DataSize;
	}

	//Only update if microcode is for the installed CPU.
	if ((Header->CpuSignature != gCpuSignature) 
		|| ((Header->Flags & (1<<gCpuFlag)) == 0))
	{
		//See if the microcode update has extended signature table
		if (McuTotalSize > (McuDataSize + sizeof(MICROCODE_HEADER)))
		{
			PEXTENDED_SIGNATURE_TABLE_HEADER pExtSigTabHdr;
			PEXTENDED_SIGNATURE_STRUC pExtSigTabStruc;
			UINT32 extSigTabStrucCount;

			pExtSigTabHdr = (PEXTENDED_SIGNATURE_TABLE_HEADER) (Microcode + McuDataSize + sizeof(MICROCODE_HEADER));
			extSigTabStrucCount = pExtSigTabHdr->extendedSignatureCount;
			pExtSigTabStruc = (PEXTENDED_SIGNATURE_STRUC) ((UINT8 *) pExtSigTabHdr + sizeof(EXTENDED_SIGNATURE_TABLE_HEADER));

			while (extSigTabStrucCount--)
			{
				//If find the matched signature and flags, go to the next check
				if ((pExtSigTabStruc->processorSignature == gCpuSignature)
					&& ((pExtSigTabStruc->processorFlags & (1<<gCpuFlag)) != 0))
					goto NEXT_CHECK;

				pExtSigTabStruc = (PEXTENDED_SIGNATURE_STRUC) ((UINT8 *) pExtSigTabStruc + sizeof(EXTENDED_SIGNATURE_STRUC));
			}

			// if can't find the matched signature, return
			if (extSigTabStrucCount == 0)
			{
				Regs->EFLAGS |= CARRY_FLAG;
				*(UINT16*)&Regs->EAX = UC_CPU_NOT_PRESENT;
				return;
			}
		}
		else
		{
			Regs->EFLAGS |= CARRY_FLAG;
			*(UINT16*)&Regs->EAX = UC_CPU_NOT_PRESENT;
			return;
		}
	}

NEXT_CHECK:
// Chris 20090714 <<--

    if (!IsValidHeader(Header)) {
        Regs->EFLAGS |= CARRY_FLAG;
        *(UINT16*)&Regs->EAX = UC_INVALID_HEADER;
        return;
    }

// Chris 20090714 ++>>
//  if (!IsValidChecksum(Microcode, Size)) {
    if (!IsValidChecksum(Microcode, McuTotalSize)) {
// Chris 20090714 <<--
		Regs->EFLAGS |= CARRY_FLAG;
		*(UINT16*)&Regs->EAX = UC_INVALID_HEADER_CS;
		return;
    }

// Chris 20090714 ++>>
    //Only update a different revision.
	if (((INT32) Header->UpdateRevision == gUcRevision) 
		|| (((INT32) Header->UpdateRevision >= 0) && ((INT32) Header->UpdateRevision <= gUcRevision))) {
// Chris 20090714 <<--
        Regs->EFLAGS |= CARRY_FLAG;
        *(UINT16*)&Regs->EAX = UC_INVALID_REVISION;
        return;
    }

// Chris 20090714 ++>>
	// important note: there is serious problem when the storage is full and there is no
	// matched cpu microcode in the storage for current cpu. At that time, if we update
	// microcode by this interface, this would be destroy the system memory. So I return
	// storage full temporary.
	if (gFirstEmptyBlock == 0xffff) {
		Regs->EFLAGS |= CARRY_FLAG;
        *(UINT16*)&Regs->EAX = UC_STORAGE_FULL;
        return;
    }
// Chris 20090714 <<--

    //If no microcode installed, then the revision is 0.
    if (gUcRevision != 0) Compact = TRUE;     //Remove old version.
    if (gFirstEmptyBlock == 0xffff || SizeBlocks > (gNumMicrocodeBlocks - gFirstEmptyBlock))
        Compact = TRUE; //Volume is full.

    if (!Compact) {
        //Append blocks.
        UINT8  *pEmptyBlock = gStartOfMicrocode + gFirstEmptyBlock * MICROCODE_BLOCK_SIZE;
        LoadMicrocodeEachCpu(Microcode);                //Install new microcode.

        //Check to see if new microcode is installed.
        if (Header->UpdateRevision != GetInstalledMicrocodeRevision()) {
            Regs->EFLAGS |= CARRY_FLAG;
            *(UINT16*)&Regs->EAX = UC_SECURITY_FAILURE;
            return;
        }

		//Currently ignoring status
        gFlashSmm->DeviceWriteEnable();
        gFlashSmm->Write(pEmptyBlock, McuTotalSize, Microcode);
        gFlashSmm->DeviceWriteDisable();

		if (Size > McuTotalSize)
		{
			MemSet((UINT8 *) Regs->ECX, MICROCODE_BLOCK_SIZE, 0);
            gFlashSmm->DeviceWriteEnable();
            gFlashSmm->Write((pEmptyBlock + McuTotalSize), (Size - McuTotalSize), (UINT8 *) Regs->ECX);
            gFlashSmm->DeviceWriteDisable();
		}

        gMicrocodeBlkMap[gFirstEmptyBlock++]=1;
        while(--SizeBlocks) gMicrocodeBlkMap[gFirstEmptyBlock++]=2;
        return;
    }

//Compact before writing.
    {
        //Replace existing microcode for this CPU.
        //Compact Flash part.

        UINT8 *Buffer = NULL, *BufferMicrocode, *BufferMicrocodeEnd;
        UINT8 *StartOfBlock = (UINT8*)((UINTN)gStartOfMicrocode & (0xFFFFFFFF - FLASH_BLOCK_SIZE + 1));
        UINT8 *EndOfBlock = (UINT8*)((UINTN)(gStartOfMicrocode + gMicrocodeFlashSize - 1) & (0xFFFFFFFF - FLASH_BLOCK_SIZE + 1));
        UINT8 *ptr;
        UINT16 tempFirstEmptyblock = gFirstEmptyBlock;
        UINT16 Index;

        //Currently restrict compressing to 64k
        if (FLASH_BLOCK_SIZE > 64 * 1024) {
            Regs->EFLAGS |= CARRY_FLAG;
            *(UINT16*)&Regs->EAX = UC_NOT_IMPLEMENTED;
			return;
        }

// start >>
        Buffer = NULL;
        Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, (EndOfBlock - StartOfBlock) + FLASH_BLOCK_SIZE, (VOID**)&Buffer);
        if(EFI_ERROR(Status)) {
            Regs->EFLAGS |= CARRY_FLAG;
            *(UINT16*)&Regs->EAX = UC_NOT_IMPLEMENTED;
			return;
        }

        MemCpy(Buffer,StartOfBlock,(EndOfBlock - StartOfBlock) + FLASH_BLOCK_SIZE);
        BufferMicrocode = Buffer + (gStartOfMicrocode - StartOfBlock);
        BufferMicrocodeEnd = BufferMicrocode + gFirstEmptyBlock * MICROCODE_BLOCK_SIZE;

        //Compact the Buffer by removing of different revisions.
        ptr = BufferMicrocode;
        while (ptr = FindMicrocodeOfStepping(ptr, BufferMicrocodeEnd, gCpuSignature)) {
            UINT16 Blks = GetNumBlocks((MICROCODE_HEADER*)ptr);
            UINT32 tmpSize = Blks * MICROCODE_BLOCK_SIZE;

            MemCpy(ptr, ptr + tmpSize, BufferMicrocodeEnd - ptr - tmpSize);
            tempFirstEmptyblock -= Blks;
            MemSet(BufferMicrocode + tempFirstEmptyblock * MICROCODE_BLOCK_SIZE, tmpSize, 0xff);
		}

        //Find end of microcode.
// end <<

        //Flash part compacted in buffer. Is there enough room to add new microcode?
        if (gNumMicrocodeBlocks < (tempFirstEmptyblock + SizeBlocks)) {
// start >>
            pSmst->SmmFreePool(Buffer);
// end <<
            Regs->EFLAGS |= CARRY_FLAG;
            *(UINT16*)&Regs->EAX = UC_STORAGE_FULL;
            return;
        }

        LoadMicrocodeEachCpu(Microcode);    //Install new microcode.
        if (Header->UpdateRevision != GetInstalledMicrocodeRevision()) {
// start >>
            pSmst->SmmFreePool(Buffer);
// end <<
            Regs->EFLAGS |= CARRY_FLAG;
            *(UINT16*)&Regs->EAX = UC_SECURITY_FAILURE;
            return;
        }

        ptr = BufferMicrocode + tempFirstEmptyblock * MICROCODE_BLOCK_SIZE;
		MemCpy(ptr, Microcode, McuTotalSize);
		ptr += McuTotalSize;

		if (Size > McuTotalSize)
		{
			MemSet(ptr, (Size - McuTotalSize), 0);
			ptr += (Size - McuTotalSize);

		}

        if ((BufferMicrocodeEnd - ptr) > 0)
            MemSet(ptr, BufferMicrocodeEnd - ptr, 0xff);

        //Write flash.
        gFlashSmm->DeviceWriteEnable();
        gFlashSmm->Erase(StartOfBlock, (EndOfBlock - StartOfBlock) + FLASH_BLOCK_SIZE);
        gFlashSmm->Write(StartOfBlock, (EndOfBlock - StartOfBlock) + FLASH_BLOCK_SIZE, Buffer);
        gFlashSmm->DeviceWriteDisable();

        if(Buffer != NULL) {
            pSmst->SmmFreePool(Buffer);
            Buffer = NULL;
        }

        gFirstEmptyBlock = tempFirstEmptyblock;
        gMicrocodeBlkMap[gFirstEmptyBlock++] = 1;
        while(--SizeBlocks) gMicrocodeBlkMap[gFirstEmptyBlock++] = 2;
        Index = gFirstEmptyBlock;
        while(Index < gNumMicrocodeBlocks) gMicrocodeBlkMap[Index++] = 0;
    }
}

#endif
#endif*/
 
/**
    Procedure: MicrocodeUpdateSwSmiHandler
    Description: 

    @param  
    @retval  
     
**/
/*
VOID MicrocodeUpdateSwSmiHandler (
	IN	EFI_HANDLE					DispatchHandle,
	IN	EFI_SMM_SW_DISPATCH_CONTEXT	*DispatchContext
)
*/

EFI_STATUS 
MicrocodeUpdateSwSmiHandler (
	IN OUT EFI_OEM_SWSMI_CPU_STATE	*pOemSwSmiCpuState
	)
{
	/*
#ifdef L_Intel_Platform
#if L_Intel_Platform

    SMI_UC_DWORD_REGS   *Regs;
    UINT8               Function;

    Regs = (SMI_UC_DWORD_REGS*)(OemSwSmiCpuState->RegESI);

    if ((UINT16)Regs->EAX != 0xD042) return EFI_SUCCESS;

    Function = (UINT8)Regs->EBX; //BL

    //Initialize return as successful.
    Regs->EFLAGS &= ~CARRY_FLAG;
    Regs->EAX &= 0xffff0000;

    //reset the parameter. 
    gStartOfMicrocode = 0;
    gMicrocodeFlashSize = 0;
    gNumMicrocodeBlocks = 0;
    gFirstEmptyBlock = 0xffff;
    gMicrocodeBlkMap = NULL;

    //Init the parameter.
    if(!InitMicrocodeVariables()) {
        Regs->EFLAGS |= CARRY_FLAG;
        *(UINT16*)&Regs->EAX = UC_NOT_IMPLEMENTED;
        return EFI_SUCCESS;
    }

    if (Function >= MAX_MICROCODE_UPDATE_FUNCTIONS) {
        Regs->EFLAGS |= CARRY_FLAG;
        *(UINT16*)&Regs->EAX = UC_NOT_IMPLEMENTED;
        return EFI_SUCCESS;
    }

    MicrocodeUpdate[Function](Regs);

    if(gMicrocodeBlkMap != NULL) {
        pSmst->SmmFreePool(gMicrocodeBlkMap);
        gMicrocodeBlkMap = NULL;        
    }

#endif
#endif47
4
*/
    return EFI_SUCCESS;
}

//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
