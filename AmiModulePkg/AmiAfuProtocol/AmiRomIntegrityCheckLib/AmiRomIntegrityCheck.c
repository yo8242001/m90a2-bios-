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
//**********************************************************************
/** @file 
AmiRomIntegrityCheck.c

A ROM image integrity check library based on EFI and AMI spec.

*/
#include <Token.h>
#include <Uefi.h>
#include <AmiRomIntegrityCheck.h>
#include <Pi/PiFirmwareFile.h>
#include <Efi.h>
#include <Protocol/AmiAfuProtocol.h>
#include <Guid/AmiRomLayout.h>

#include "../flash/RuntimeNvramHook/FakeNvramVar.h"
#include "../flash/flashvar.h"
#include "FvLib.h"

#define EFI_FV_SIGNATURE    0x4856465f      // '_FVH'

static EFI_GUID     FvGuid = { 0x8c8ce578, 0x8a3d, 0x4f1c, { 0x99, 0x35, 0x89, 0x61, 0x85, 0xc3, 0x2d, 0xd3 }};

static STATUS_ROMLAYOUT_CHANGED	StatusRomLayoutChanged = STATUS_UNCHECKED;	// Initialize the status
static OVERRIDE_OPTION			OverrideOption = OverrideNone;
static AMI_ROM_LAYOUT_HEADER	*TableRomLayoutFile = 0;
static AMI_ROM_LAYOUT_HEADER    *TableRomLayoutBios = 0;
static EFI_GUID					GuidRomLayout = AMI_ROM_LAYOUT_FFS_FILE_GUID;

/**
    BlindlySearchFirmwareVolume()

    This function searches FVs.
    
    @param Buffer - The buffer to search FV
    @param Length - The size of buffer
    
    @retval The pointer to EFI_FIRMWARE_VOLUME_HEADER.
*/
static EFI_FIRMWARE_VOLUME_HEADER *BlindlySearchFirmwareVolume(UINT8 *Buffer, UINT32 Length)
{
    UINT32              i = 0, sigFv = EFI_FV_SIGNATURE;
    EFI_FIRMWARE_VOLUME_HEADER  *ptrFv = 0;
    
    for (i = 0; i < Length - sizeof(EFI_FIRMWARE_VOLUME_HEADER); i++) {
        ptrFv = (EFI_FIRMWARE_VOLUME_HEADER *)(Buffer + i);
        if (sigFv == ptrFv->Signature &&                                                    // 1. Check signature
        //  MemCmp((VOID *)&(ptrFv->ZeroVector[0]), (VOID *)&NullGuid, sizeof(EFI_GUID)) && // 2. Check ZeroVector
            MemCmp((VOID *)&(ptrFv->FileSystemGuid), (VOID *)&FvGuid, sizeof(EFI_GUID))) {  // 3. Check GUID of FV
            return ptrFv;
        }
    }
    return 0;   // No more FVs...
}

/**
    GetRomLayoutFfs()

    This function searches ffs file header in Fv.
    
    @param Fv -  The Fv buffer
    @param Length - The size of Fv buffer
    
    @retval The pointer to EFI_FFS_FILE_HEADER.
*/
static EFI_FFS_FILE_HEADER *GetRomLayoutFfs(UINT8 *Fv, UINT32 Length)
{
	EFI_FFS_FILE_HEADER		*ffsRomLayout = 0;

	InitializeFvLib(Fv, Length);
	if (EFI_SUCCESS == GetFileByName(&GuidRomLayout, &ffsRomLayout))
		return ffsRomLayout;

	return 0;
}

/**
    GetRomLayoutTable()

    This function searches the header of ROM layout.
    
    @param Ffs -  The pointer to EFI_FFS_FILE_HEADER.
    
    @retval The pointer of AMI_ROM_LAYOUT_HEADER.
*/
static AMI_ROM_LAYOUT_HEADER *GetRomLayoutTable(EFI_FFS_FILE_HEADER *Ffs)
{
	UINT8   *ptrRomLayout = (UINT8 *)Ffs;
	UINT32  i;
	
	// Search for AMI_ROM_LAYOUT_HEADER
	for (i = 0; i < GetFfsFileLength(Ffs) - sizeof(UINT32); i++)
		if (AMI_ROM_LAYOUT_SIGNATURE == ((AMI_ROM_LAYOUT_HEADER *)(ptrRomLayout + i))->Signature)
			return (AMI_ROM_LAYOUT_HEADER *)(ptrRomLayout + i);

	return 0;
}

/**
    AmiRomImageIntegrityCheck()

    This function checks the integrity of ROM file and system ROM.
    
    @param RomImage -  The pointer to ROM file buffer.
    @param RomSize -  The size of ROM file buffer
    
    @retval EFI_STATUS, based on the result.
*/
EFI_STATUS AmiRomImageIntegrityCheck(UINT8 *RomImage, UINT32 RomSize)
{
	EFI_FFS_FILE_HEADER		    *fileRomLayout = 0;
	EFI_FIRMWARE_VOLUME_HEADER  *fvToBlindlySearch = 0;
	UINT32                      offset = 0;
	UINT32                      sizeOfEntries;
	UINT16                      i;
	
	/*
	if (STATUS_UNCHANGED == StatusRomLayoutChanged) return EFI_SUCCESS;
	if (STATUS_CHANGED == StatusRomLayoutChanged) return ERROR_ROMLAYOUT_CHANGE;
	*/
	
	//if (!gpFlashInfo) return eEID_NO_BIOS_SUPPORT;
	//if (!RomImage) return eEID_READ_FILE;
	

	// Search RomLayout FFS in system BIOS
	//if (EFI_SUCCESS != DumpSystemBios() || !gpSystemBios) return ERROR_NO_BIOS_SUPPORT;
	for (i = 0; i < gpFlashInfo->TotalBlocks; i++) {
		if (AMI_FRI_FLASH_BLOCK_TYPE_PEI == gpFlashInfo->Blocks[i].Type) {
			fileRomLayout = GetRomLayoutFfs(gpSystemBios + gpFlashInfo->Blocks[i].OffsetFile, gpFlashInfo->Blocks[i].Size);
			if (fileRomLayout)
			    TableRomLayoutBios = GetRomLayoutTable(fileRomLayout);
		}
	}

	// Search RomLayout FFS in ROM file
    while (!TableRomLayoutFile) {
        fvToBlindlySearch = BlindlySearchFirmwareVolume(RomImage + offset, RomSize - offset);

        if (fvToBlindlySearch) {
            //__DBG(WriteOut("[DEBUG] Found FV at %08X, size %08X\n", (UINT8 *)fvToBlindlySearch - RomImage, (UINT32)(fvToBlindlySearch->FvLength));)
            fileRomLayout = GetRomLayoutFfs((UINT8 *)fvToBlindlySearch, (UINT32)(fvToBlindlySearch->FvLength));
        } else
            break;  // No more FVs

        if (fileRomLayout) {
            TableRomLayoutFile = GetRomLayoutTable(fileRomLayout);
            if (TableRomLayoutFile) break;  // Done!
        }

        offset = (UINT32)((UINT8 *)fvToBlindlySearch - RomImage) + (UINT32)(fvToBlindlySearch->FvLength);
    }
    
    /*
	// Search each FV_PEI for RomLayout FFS in ROM file
	for (i = 0; i < gpFlashInfo->TotalBlocks; i++) {
		if (AMI_FRI_FLASH_BLOCK_TYPE_PEI == gpFlashInfo->Blocks[i].Type) {
			fileRomLayout = GetRomLayoutFfs(RomImage + gpFlashInfo->Blocks[i].OffsetFile, gpFlashInfo->Blocks[i].Size);
			if (fileRomLayout)
				TableRomLayoutFile = GetRomLayoutTable(fileRomLayout);
		}
	}
     */
	if (gRomSize && RomSize != gRomSize) {
        StatusRomLayoutChanged = STATUS_CHANGED;
        //PromptUserForRomLayoutOverrideOption(&OverrideOption);
        OverrideOption = OverrideEntire;
        return ERROR_ROMLAYOUT_CHANGE;      // Anyway the RomLayout is changed...
    }
    
	// Now compare the content of the RomLayoutFfs from system BIOS and image file
	if (TableRomLayoutBios && TableRomLayoutFile)
	{
		if (TableRomLayoutBios->NumberOfDescriptors == TableRomLayoutFile->NumberOfDescriptors &&
		        TableRomLayoutBios->DescriptorSize == TableRomLayoutFile->DescriptorSize)
		{
		    sizeOfEntries = TableRomLayoutBios->NumberOfDescriptors * TableRomLayoutBios->DescriptorSize;
		    if (0 == MemCmp(TableRomLayoutBios + sizeof(AMI_ROM_LAYOUT_HEADER), TableRomLayoutFile + sizeof(AMI_ROM_LAYOUT_HEADER), sizeOfEntries))
                StatusRomLayoutChanged = STATUS_UNCHANGED;
            else
                StatusRomLayoutChanged = STATUS_CHANGED;
		}
		else
		    StatusRomLayoutChanged = STATUS_CHANGED;
	}
	else
	    return ERROR_NO_BIOS_SUPPORT;

	return StatusRomLayoutChanged == STATUS_UNCHANGED ? EFI_SUCCESS : ERROR_ROMLAYOUT_CHANGE;
}

/**
    UefiRomImageIntegrityCheck()

    This function checks the integrity of Fv.
    
    @param FvHeader -  The pointer to Fv buffer.
    @param FvLength -  The size of Fv
    
    @retval EFI_STATUS
            EFI_SUCCESS: The Fv is intact.
            ERROR_BIOS_CHECKSUM: The Fv is damaged
*/
EFI_STATUS UefiRomImageIntegrityCheck(VOID *FvHeader, UINT32 FvLength)
{
	EFI_FFS_FILE_HEADER		*currentFile = 0;
	EFI_STATUS				status = EFI_SUCCESS;

	// Initialize FvLib
	InitializeFvLib(FvHeader, FvLength);

	// Check FFS integrity
	while(EFI_SUCCESS == status) {
	    status = GetNextFile(currentFile, &currentFile);
		//status = GetUtilityStatus();
		if (EFI_SUCCESS != status) break;
		if (!currentFile) break;
	}

	return status == EFI_SUCCESS ? EFI_SUCCESS : ERROR_BIOS_CHECKSUM;
}

/**
    GetNewRomLayoutTable()

    This function gets the ROM layout of ROM file.
    
    @param RomLayout -  The pointer to the address of ROM layout of ROM file.
    
    @retval EFI_STATUS

*/
EFI_STATUS GetNewRomLayoutTable(AMI_ROM_LAYOUT_HEADER **RomLayout)
{
	if (!RomLayout || !TableRomLayoutFile) return ERROR_GET_NEW_ROMLAYOUT_TABLE;

	*RomLayout = TableRomLayoutFile;

	return EFI_SUCCESS;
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
//**********************************************************************
