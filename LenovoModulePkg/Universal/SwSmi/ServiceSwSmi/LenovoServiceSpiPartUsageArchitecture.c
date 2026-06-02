//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2012, American Megatrends, Inc.            **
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
// Revision History
// ----------------
//
// 1. Create component, Duly Du
//
//**********************************************************************
#include "Efi.h"
#include "token.h"
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Ffs.h>
#include <Protocol/OemSmiDispatchProtocol.h>
#include "LenovoServiceSwSmi.h"

#define Align4(Value) (((Value)+3) & ~3)
#define Align8(Value) (((Value)+7) & ~7)

#ifndef SECTION_SIZE
#define SECTION_SIZE(SectionHeaderPtr) \
  ( (UINT32) ( *((UINT32 *) ((EFI_COMMON_SECTION_HEADER *)SectionHeaderPtr)->Size) & 0x00ffffff) )
#endif


EFI_GUID ZeroGuid = {0,0,0,0,0,0,0,0,0,0,0};
EFI_GUID FFGuid = {0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff};

extern FVB_ADDRESS_TABLE *FvbTable;
ROM_SPACE_DATA_HEADER   *mRomSpaceDataHeader;

extern FLASH_PROTOCOL *gFlashSmm;

/**
    Procedure:   FindRawSection
    Description: Find the RAW section
    
    @param void *Section
    @param void *End

    @retval None
    
**/
void *FindRawSection(void *Section, void *End)
{
    ROM_SPACE_DATA_HEADER   *pSpiDataHeader;
	EFI_COMMON_SECTION_HEADER	*p = Section;

	while((INT32)p < (INT32)End) {
		if (p->Type == EFI_SECTION_RAW) { 
            pSpiDataHeader = (ROM_SPACE_DATA_HEADER*)(p+1);
            //check rom space name and size
            if( !MemCmp((VOID*)pSpiDataHeader, (VOID*)mRomSpaceDataHeader, 16) && 
                mRomSpaceDataHeader->Size == Align4(SECTION_SIZE(p)) - sizeof(EFI_COMMON_SECTION_HEADER) )
                return p; //return what section we need
        }

		p = (EFI_COMMON_SECTION_HEADER*)((UINT8*)p+Align4(SECTION_SIZE(p)));
	}

	return 0;
}


/**
    Procedure:   FindFile
    Description: Find file in the FV with the input GUID
    
    @param void *File,
    @param void *EndOfFiles

    @retval None
    
**/
void *FindFile(
    void *File,
    void *EndOfFiles
)
{
	EFI_FFS_FILE_HEADER     *p = File;
    void                    *Section;

	while((INT32)p < (INT32)EndOfFiles)	{
		//Check for last of File in firmware volume.
		if (0==guidcmp(&p->Name,&FFGuid) || 0==guidcmp(&p->Name,&ZeroGuid))
			return 0;

        //check all sections of this ffs
        Section = FindRawSection(
				        p+1,
				        (UINT8*)p + (*(UINT32*)p->Size & 0xffffff) - sizeof(*p)
				        );

        if(Section) return (EFI_COMMON_SECTION_HEADER*)Section + 1;

		p = (EFI_FFS_FILE_HEADER*)((UINT8*)p + Align8((*(UINT32*)p->Size & 0xffffff)));
	}

	return 0;
}


/**
    Procedure:   FindValidRomSpace
    Description: 
    
    @param void

    @retval void
    
**/
void *FindValidRomSpace()
{
    EFI_PHYSICAL_ADDRESS    Address;
    void                    *FirstFile;
    void                    *EndOfFiles;
    void                    *File;
    UINTN                   i;

    if(!FvbTable->NumberOfFv) return 0;

    for (i = 0; i < FvbTable->NumberOfFv; ++i) {
        Address = FvbTable->FvAddress[i];
        FirstFile = (UINT8*)Address + ((EFI_FIRMWARE_VOLUME_HEADER*)Address)->HeaderLength;
        EndOfFiles = (UINT8*)Address + ((EFI_FIRMWARE_VOLUME_HEADER*)Address)->FvLength;

        File = FindFile(FirstFile, EndOfFiles);
        if(File) return File;
    }

    return 0;
}


/**
    Procedure:   LenovoServiceSpiPartUsageArchitectureHandler
    Description: 
    
    @param      DS:ESI: Point to the data buffer shall be Written/Read
                BL: function(0:Read / 1:Write)
                AX: 0670
    @retval     EAX: 0, Succeed; 1, Failed 
    
**/
EFI_STATUS
LenovoServiceSpiPartUsageArchitectureHandler(
	IN OUT EFI_OEM_SWSMI_CPU_STATE	*pOemSwSmiCpuState
)
{
    EFI_STATUS  Status = EFI_UNSUPPORTED;
    UINT32      CpuEsi;
    UINT8       CpuBL;
    UINT8       *DataBuffer, *SpiBuffer, *SmmBuffer, *StartOfBlock, *Ptr;
    UINT32      ii, BufferSize;
    UINTN       NumberOfBytes;
    
    CpuBL = (UINT8)((pOemSwSmiCpuState->RegEBX)&0x000000FF);
    CpuEsi = pOemSwSmiCpuState->RegESI;

    //point to corresponding buffer
    DataBuffer = (UINT8*)(CpuEsi);
    mRomSpaceDataHeader = (ROM_SPACE_DATA_HEADER*)DataBuffer;

    //Find valid rom space pointer in spi where would be written/read
    SpiBuffer = FindValidRomSpace();
    if(!SpiBuffer || SpiBuffer < (UINT8*)(0xFFFFFFFF - FLASH_SIZE + 1)) return EFI_NOT_FOUND;
    BufferSize = ((ROM_SPACE_DATA_HEADER*)SpiBuffer)->Size - sizeof(ROM_SPACE_DATA_HEADER);

    //skip ROM SPACE header
    SpiBuffer += sizeof(ROM_SPACE_DATA_HEADER);
    DataBuffer += sizeof(ROM_SPACE_DATA_HEADER);

    //check read or write
    if(CpuBL == 0) { //read
	    for(ii=0; ii<BufferSize; ii++, DataBuffer++, SpiBuffer++) *DataBuffer = *SpiBuffer;
        Status = EFI_SUCCESS;
    } else if(CpuBL == 1) { //write
        //calculate how many blocks the spi data occupied
        StartOfBlock = (UINT8*)((UINTN)(SpiBuffer) & (0xFFFFFFFF - FLASH_BLOCK_SIZE + 1));
        NumberOfBytes = ((UINTN)(SpiBuffer + BufferSize) & (0xFFFFFFFF - FLASH_BLOCK_SIZE + 1)) - ((UINTN)(SpiBuffer) & (0xFFFFFFFF - FLASH_BLOCK_SIZE + 1)) + FLASH_BLOCK_SIZE;

        //allocate smm buffer to backup these entire blocks data
        SmmBuffer = NULL;
        Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, NumberOfBytes, &SmmBuffer);
        if(EFI_ERROR(Status)) return Status;
        MemCpy(SmmBuffer, StartOfBlock, NumberOfBytes);

        //update SMM buffer data
        Ptr = SmmBuffer + (SpiBuffer - StartOfBlock);
        MemCpy(Ptr, DataBuffer, BufferSize);
        
        //update spi data
        if(gFlashSmm != NULL)
        {
        	gFlashSmm->DeviceWriteEnable();
        	gFlashSmm->Erase(StartOfBlock, NumberOfBytes);
        	gFlashSmm->Write(StartOfBlock, NumberOfBytes, SmmBuffer);
        	gFlashSmm->DeviceWriteDisable();
        }
        
        //free smm buffer
        Status = pSmst->SmmFreePool(SmmBuffer);
        if(EFI_ERROR(Status)) return Status;
    }

    return Status;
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
//**        (C)Copyright 1985-2012, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
