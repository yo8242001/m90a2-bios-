//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file
  Fv Rebase Library file.
**/
//----------------------------------------------------------------------------
// Includes
// Statements that include other files
#include <AmiDxeLib.h>
#include <Library/AmiCspFlashLib.h>
#include <Pi/PiFirmwareVolume.h>
#include <Library/PeCoffLib.h>
#include <Guid/FirmwareFileSystem2.h>
#include <EfiImageFormat.h>
#include <Protocol/FlashProtocol.h>
#include <Token.h>
#include <Library/HobLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/DebugLib.h>
#include <Guid/FspHeaderFile.h>
#include <Library/PrintLib.h>
#include <AmiRomLayout.h>

extern AMI_ROM_AREA *gAmiRomLayout;
extern UINT32 gAmiRomLayoutSize;

//----------------------------------------------------------------------------
// Function Externs
EFI_STATUS
GetNextFile (
  IN EFI_FFS_FILE_HEADER          *CurrentFile,
  OUT EFI_FFS_FILE_HEADER         **NextFile
  );
EFI_STATUS
InitializeFvLib (
  IN VOID                         *Fv,
  IN UINT32                       FvLength
  );
EFI_STATUS
VerifyFfsFile (
  IN EFI_FFS_FILE_HEADER  *FfsHeader
  );
EFI_STATUS
GetSectionByType (
  IN EFI_FFS_FILE_HEADER          *File,
  IN EFI_SECTION_TYPE             SectionType,
  IN UINTN                        Instance,
  OUT EFI_FILE_SECTION_POINTER    *Section
  );
UINT32
GetLength (
  UINT8     *ThreeByteLength
  );
VOID *
EFIAPI
PeCoffLoaderGetPdbPointer (
  IN VOID  *Pe32Data
  );

VOID
EFIAPI
PeCoffLoaderRelocateImageExtraAction (
  IN OUT PE_COFF_LOADER_IMAGE_CONTEXT  *ImageContext
  );

VOID *
PeCoffLoaderImageAddress (
  IN OUT PE_COFF_LOADER_IMAGE_CONTEXT          *ImageContext,
  IN     UINTN                                 Address, 
  IN     UINTN                                 TeStrippedOffset
  );

RETURN_STATUS
PeCoffLoaderRelocateImageEx (
  IN UINT16      *Reloc,
  IN OUT CHAR8   *Fixup,
  IN OUT CHAR8   **FixupData,
  IN UINT64      Adjust
  );
  
//----------------------------------------------------------------------------
// Local prototypes
#define AMI_PORTING
#define PRINTED_GUID_BUFFER_SIZE  37  // including null-termination

typedef enum {
    FvTypeMain,
    FvTypeBootBlock,
    FvTypeNvRam,
    FvTypeBootBlockBackup,
    FvTypeCustom,
    FvTypeMax
} FLASH_FV_TYPE;

typedef struct _FLASH_AREA_EX FLASH_AREA_EX;

typedef EFI_STATUS (REFLASH_FUNCTION_EX)(
    IN FLASH_AREA_EX *Block,
    IN UINTN BlockNumber
);

struct _FLASH_AREA_EX
{
    UINT8 *BlockAddress;
    UINT8 *BackUpAddress;
    UINT32 RomFileOffset;
    UINTN Size;
    UINT32 BlockSize;
    FLASH_FV_TYPE Type;
    BOOLEAN Update;
    BOOLEAN TopSwapTrigger;
    REFLASH_FUNCTION_EX *BackUp;
    REFLASH_FUNCTION_EX *Program;
    EFI_STRING_ID BackUpStringId;
    EFI_STRING_ID ProgramStringId;
};

extern FLASH_AREA_EX *BlocksToUpdate;
extern VOID SetBackUpArea(VOID);
extern FLASH_PROTOCOL *Flash;
extern UINT8 *RecoveryBuffer;
//----------------------------------------------------------------------------
// Local Variables
VOID *Tmp;
UINT32* FlashEraser;
//----------------------------------------------------------------------------
// Function Definitions
/**
 * This function prints a GUID to a buffer
 *
 * @param Guid Pointer to a GUID to print.
 * @param Buffer Pointer to a user-provided buffer to print to
 * @param BufferLen Size of the Buffer
 * @param Uppercase If use upper case.
 *                      
 * @retval EFI_SUCCESS The GUID was printed.
 * @retval EFI_INVALID_PARAMETER The input was NULL.
 * @retval EFI_BUFFER_TOO_SMALL The input buffer was not big enough
 */
VOID
PrintGuid (
  IN EFI_GUID     *Guid
  )
{
  if (Guid != NULL) {
    DEBUG (( DEBUG_ERROR, "Guid: %08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X ", \
              Guid->Data1, Guid->Data2, Guid->Data3, \
              Guid->Data4[0], Guid->Data4[1], Guid->Data4[2], Guid->Data4[3], \
              Guid->Data4[4], Guid->Data4[5], Guid->Data4[6], Guid->Data4[7]));
  }
}

/**
 * This function return the Section Header Length.
 *
 * @param SectionHdr Pointer to Section Header.
 *                      
 * @retval UINT32 Section Header Length
 */
UINT32
GetSectionHeaderLength (
  IN EFI_COMMON_SECTION_HEADER *SectionHdr
  )
{
    if (GetLength(SectionHdr->Size) == 0xFFFFFF) return (sizeof(EFI_PE32_SECTION2));
    return sizeof(EFI_PE32_SECTION);
}

/**
 * This function update the FFS File Checksum.
 *
 * @param FfsHeader Pointer to FFS File Header.
 * @param FileSize Size of the File.
 *                      
 */
VOID 
UpdateFfsFileChecksum(
  IN    EFI_FFS_FILE_HEADER *FfsHeader, 
  IN    UINTN               FileSize
  )
{
	EFI_FFS_FILE_STATE State = FfsHeader->State;
	FfsHeader->IntegrityCheck.Checksum.Header = 0;
	FfsHeader->IntegrityCheck.Checksum.File = 0;
	FfsHeader->State = 0;
	FfsHeader->IntegrityCheck.Checksum.Header = CalculateCheckSum8 ((UINT8 *) FfsHeader, sizeof (EFI_FFS_FILE_HEADER));
	if (FfsHeader->Attributes & FFS_ATTRIB_CHECKSUM) {		
		FfsHeader->IntegrityCheck.Checksum.File = CalculateCheckSum8 ((UINT8 *) FfsHeader, FileSize);
	}else {           
		FfsHeader->IntegrityCheck.Checksum.File = FFS_FIXED_CHECKSUM;           
	}    
	FfsHeader->State = State ;
}

/**
 * This function Support routine for the PE/COFF Loader that reads a 
 *  buffer from a PE/COFF file
 *
 * @param FileHandle The handle to the PE/COFF file
 * @param FileOffset The offset, in bytes, into the file to read
 * @param ReadSize The number of bytes to read from the file starting at FileOffset
 * @param Buffer A pointer to the buffer to read the data into.
 *
 * @retval EFI_SUCCESS ReadSize bytes of data were read into Buffer from 
 *                      the PE/COFF file starting at FileOffset
 */
EFI_STATUS
FfsRebaseImageRead (
  IN     VOID    *FileHandle,
  IN     UINTN   FileOffset,
  IN OUT UINT32  *ReadSize,
  OUT    VOID    *Buffer
  )
{
  CHAR8   *Destination8;
  CHAR8   *Source8;
  UINT32  Length;

  Destination8  = Buffer;
  Source8       = (CHAR8 *) ((UINTN) FileHandle + FileOffset);
  Length        = *ReadSize;
  while (Length--) {
    *(Destination8++) = *(Source8++);
  }

  return EFI_SUCCESS;
}

/**
  Applies relocation fixups to a PE/COFF image that was loaded with PeCoffLoaderLoadImage().

  If the DestinationAddress field of ImageContext is 0, then use the ImageAddress field of
  ImageContext as the relocation base address.  Otherwise, use the DestinationAddress field
  of ImageContext as the relocation base address.  The caller must allocate the relocation
  fixup log buffer and fill in the FixupData field of ImageContext prior to calling this function.
  
  The ImageRead, Handle, PeCoffHeaderOffset,  IsTeImage, Machine, ImageType, ImageAddress, 
  ImageSize, DestinationAddress, RelocationsStripped, SectionAlignment, SizeOfHeaders, 
  DebugDirectoryEntryRva, EntryPoint, FixupDataSize, CodeView, PdbPointer, and FixupData of 
  the ImageContext structure must be valid prior to invoking this service.
    
  If ImageContext is NULL, then ASSERT().

  Note that if the platform does not maintain coherency between the instruction cache(s) and the data
  cache(s) in hardware, then the caller is responsible for performing cache maintenance operations
  prior to transferring control to a PE/COFF image that is loaded using this library.

  @param  ImageContext        The pointer to the image context structure that describes the PE/COFF
                              image that is being relocated.

  @retval RETURN_SUCCESS      The PE/COFF image was relocated.
                              Extended status information is in the ImageError field of ImageContext.
  @retval RETURN_LOAD_ERROR   The image in not a valid PE/COFF image.
                              Extended status information is in the ImageError field of ImageContext.
  @retval RETURN_UNSUPPORTED  A relocation record type is not supported.
                              Extended status information is in the ImageError field of ImageContext.

**/
RETURN_STATUS
EFIAPI
SimplePeCoffLoaderRelocateImage (
  IN OUT PE_COFF_LOADER_IMAGE_CONTEXT  *ImageContext, 
  IN     UINT64                        FixedOffset
  )
{
  RETURN_STATUS                         Status;
  EFI_IMAGE_OPTIONAL_HEADER_PTR_UNION   Hdr;
  EFI_IMAGE_DATA_DIRECTORY              *RelocDir;
  UINT64                                Adjust;
  EFI_IMAGE_BASE_RELOCATION             *RelocBase;
  EFI_IMAGE_BASE_RELOCATION             *RelocBaseEnd;
  UINT16                                *Reloc;
  // UINT16                                *RelocEnd;
  // CHAR8                                 *Fixup;
  CHAR8                                 *FixupBase;
  // UINT16                                *Fixup16;
  // UINT32                                *Fixup32;
  // UINT64                                *Fixup64;
  CHAR8                                 *FixupData;
  PHYSICAL_ADDRESS                      BaseAddress;
  // UINT32                                NumberOfRvaAndSizes;
  UINT32                                TeStrippedOffset;

  ASSERT (ImageContext != NULL);

  //
  // Assume success
  //
  ImageContext->ImageError = IMAGE_ERROR_SUCCESS;

  //
  // If there are no relocation entries, then we are done
  //
  if (ImageContext->RelocationsStripped) {
    // Applies additional environment specific actions to relocate fixups 
    // to a PE/COFF image if needed
    PeCoffLoaderRelocateImageExtraAction (ImageContext);  
    return RETURN_SUCCESS;
  }

  //
  // If the destination address is not 0, use that rather than the
  // image address as the relocation target.
  //
  if (ImageContext->DestinationAddress != 0) {
    BaseAddress = ImageContext->DestinationAddress;
  } else {
    BaseAddress = ImageContext->ImageAddress;
  }

  if (!(ImageContext->IsTeImage)) {
    UINT32                  NumberOfRvaAndSizes;
    Hdr.Pe32 = (EFI_IMAGE_NT_HEADERS32 *)((UINTN)ImageContext->ImageAddress + ImageContext->PeCoffHeaderOffset);
    TeStrippedOffset = 0;

    if (Hdr.Pe32->OptionalHeader.Magic == EFI_IMAGE_NT_OPTIONAL_HDR32_MAGIC) {
      //
      // Use PE32 offset
      //
      Adjust = (UINT64)BaseAddress - Hdr.Pe32->OptionalHeader.ImageBase;
      if (Adjust != 0) {
        Hdr.Pe32->OptionalHeader.ImageBase = (UINT32)BaseAddress;
      }

      NumberOfRvaAndSizes = Hdr.Pe32->OptionalHeader.NumberOfRvaAndSizes;
      RelocDir  = &Hdr.Pe32->OptionalHeader.DataDirectory[EFI_IMAGE_DIRECTORY_ENTRY_BASERELOC];
    } else {
      //
      // Use PE32+ offset
      //
      Adjust = (UINT64) BaseAddress - Hdr.Pe32Plus->OptionalHeader.ImageBase;
      if (Adjust != 0) {
        Hdr.Pe32Plus->OptionalHeader.ImageBase = (UINT64)BaseAddress;
      }

      NumberOfRvaAndSizes = Hdr.Pe32Plus->OptionalHeader.NumberOfRvaAndSizes;
      RelocDir  = &Hdr.Pe32Plus->OptionalHeader.DataDirectory[EFI_IMAGE_DIRECTORY_ENTRY_BASERELOC];
    }

    //
    // Find the relocation block
    // Per the PE/COFF spec, you can't assume that a given data directory
    // is present in the image. You have to check the NumberOfRvaAndSizes in
    // the optional header to verify a desired directory entry is there.
    //
    if ((NumberOfRvaAndSizes < EFI_IMAGE_DIRECTORY_ENTRY_BASERELOC)) {
      RelocDir = NULL;
    }
  } else {
    Hdr.Te             = (EFI_TE_IMAGE_HEADER *)(UINTN)(ImageContext->ImageAddress);
    TeStrippedOffset   = (UINT32)Hdr.Te->StrippedSize - sizeof (EFI_TE_IMAGE_HEADER);
    Adjust             = (UINT64) (BaseAddress - (Hdr.Te->ImageBase + TeStrippedOffset));
    /* AMIPORTING BEGIN */
    if (FixedOffset)  Adjust = (UINT64)FixedOffset;
    /* AMIPORTING END */
    if (Adjust != 0) {
      Hdr.Te->ImageBase  = (UINT64) (BaseAddress - TeStrippedOffset);
    }
    //
    // Find the relocation block
    //
    RelocDir = &Hdr.Te->DataDirectory[0];
  }

  if ((RelocDir != NULL) && (RelocDir->Size > 0)) {
    RelocBase = (EFI_IMAGE_BASE_RELOCATION *) PeCoffLoaderImageAddress (ImageContext, RelocDir->VirtualAddress, TeStrippedOffset);
    RelocBaseEnd = (EFI_IMAGE_BASE_RELOCATION *) PeCoffLoaderImageAddress (ImageContext,
                                                                            RelocDir->VirtualAddress + RelocDir->Size - 1,
                                                                            TeStrippedOffset
                                                                            );
    if (RelocBase == NULL || RelocBaseEnd == NULL) {
      return RETURN_LOAD_ERROR;
    }
  } else {
    //
    // Set base and end to bypass processing below.
    //
    RelocBase = RelocBaseEnd = NULL;    
  }

  //
  // If Adjust is not zero, then apply fix ups to the image
  //
  if (Adjust != 0) {
    //
    // Run the relocation information and apply the fixups
    //
    FixupData = ImageContext->FixupData;
    while (RelocBase < RelocBaseEnd) {
      UINT16            *RelocEnd, *Fixup16;
      CHAR8             *Fixup;
      UINT32            *Fixup32;
      UINT64            *Fixup64;

      Reloc     = (UINT16 *) ((CHAR8 *) RelocBase + sizeof (EFI_IMAGE_BASE_RELOCATION));
      //
      // Add check for RelocBase->SizeOfBlock field.
      //
      if ((RelocBase->SizeOfBlock == 0) || (RelocBase->SizeOfBlock > RelocDir->Size)) {
        ImageContext->ImageError = IMAGE_ERROR_FAILED_RELOCATION;
        return RETURN_LOAD_ERROR;
      }

      RelocEnd  = (UINT16 *) ((CHAR8 *) RelocBase + RelocBase->SizeOfBlock);
      FixupBase = PeCoffLoaderImageAddress (ImageContext, RelocBase->VirtualAddress, TeStrippedOffset);
      if (FixupBase == NULL) {
        return RETURN_LOAD_ERROR;
      }  

      //
      // Run this relocation record
      //
      while (Reloc < RelocEnd) {

        Fixup = FixupBase + (*Reloc & 0xFFF);
        switch ((*Reloc) >> 12) {
        case EFI_IMAGE_REL_BASED_ABSOLUTE:
          break;

        case EFI_IMAGE_REL_BASED_HIGH:
          Fixup16   = (UINT16 *) Fixup;
          *Fixup16 = (UINT16) (*Fixup16 + ((UINT16) ((UINT32) Adjust >> 16)));
          if (FixupData != NULL) {
            *(UINT16 *) FixupData = *Fixup16;
            FixupData             = FixupData + sizeof (UINT16);
          }
          break;

        case EFI_IMAGE_REL_BASED_LOW:
          Fixup16   = (UINT16 *) Fixup;
          *Fixup16  = (UINT16) (*Fixup16 + (UINT16) Adjust);
          if (FixupData != NULL) {
            *(UINT16 *) FixupData = *Fixup16;
            FixupData             = FixupData + sizeof (UINT16);
          }
          break;

        case EFI_IMAGE_REL_BASED_HIGHLOW:
          Fixup32   = (UINT32 *) Fixup;
          *Fixup32  = *Fixup32 + (UINT32) Adjust;
          if (FixupData != NULL) {
            FixupData             = ALIGN_POINTER (FixupData, sizeof (UINT32));
            *(UINT32 *)FixupData  = *Fixup32;
            FixupData             = FixupData + sizeof (UINT32);
          }
          break;

        case EFI_IMAGE_REL_BASED_DIR64:
          Fixup64 = (UINT64 *) Fixup;
          *Fixup64 = *Fixup64 + (UINT64) Adjust;
          if (FixupData != NULL) {
            FixupData = ALIGN_POINTER (FixupData, sizeof(UINT64));
            *(UINT64 *)(FixupData) = *Fixup64;
            FixupData = FixupData + sizeof(UINT64);
          }
          break;

        default:
          //
          // The common code does not handle some of the stranger IPF relocations
          // PeCoffLoaderRelocateImageEx () adds support for these complex fixups
          // on IPF and is a No-Op on other architectures.
          //
          Status = PeCoffLoaderRelocateImageEx (Reloc, Fixup, &FixupData, Adjust);
          if (RETURN_ERROR (Status)) {
            ImageContext->ImageError = IMAGE_ERROR_FAILED_RELOCATION;
            return Status;
          }
        }

        //
        // Next relocation record
        //
        Reloc += 1;
      }

      //
      // Next reloc block
      //
      RelocBase = (EFI_IMAGE_BASE_RELOCATION *) RelocEnd;
    }

    //
    // Adjust the EntryPoint to match the linked-to address
    //
    if (ImageContext->DestinationAddress != 0) {
       ImageContext->EntryPoint -= (UINT64) ImageContext->ImageAddress;
       ImageContext->EntryPoint += (UINT64) ImageContext->DestinationAddress;
    }
  }
  
  // Applies additional environment specific actions to relocate fixups 
  // to a PE/COFF image if needed
  PeCoffLoaderRelocateImageExtraAction (ImageContext);
  
  return RETURN_SUCCESS;
}

/**
 * This function rebase ImageBase of FspInfoHeader.
 *
 * @param FfsFile A pointer to Ffs file image.
 * @param BaseAddress Base address of the volume
 *                      
 * @retval EFI_SUCCESS Rebase ImageBase in FSP_INFO_HEADER successfully.
 * @retval EFI_INVALID_PARAMETER An input parameter is invalid.
 * @retval EFI_NOT_FOUND No FSP_INFO_HEADER could be found.
 */
VOID
FspInfoRebase ( 
  IN OUT EFI_FFS_FILE_HEADER    *FfsFile,
  IN UINT32                     BaseAddress
  )
{
  EFI_STATUS                    Status;
  EFI_FILE_SECTION_POINTER      CurrentPe32Section;
  UINT32                        CurSecHdrSize;
  FSP_INFO_HEADER               *FspInfoHeader;

  //
  // Verify input parameters
  //
  if (FfsFile != NULL) {
    //
    // Do some cursory checks on the FFS file contents
    //
    Status = VerifyFfsFile (FfsFile);
    if (!EFI_ERROR (Status)) {
      if (FfsFile->Type == EFI_FV_FILETYPE_RAW) {
        //
        // Find Raw Image
        //
        Status = GetSectionByType (FfsFile, EFI_SECTION_RAW, 1, &CurrentPe32Section);
        if (EFI_ERROR (Status)) {
          DEBUG (( DEBUG_ERROR, "Failed to find Raw Image.\n"));
        } else {
          CurSecHdrSize = GetSectionHeaderLength(CurrentPe32Section.CommonHeader);
          // Update ImageBase in FSP_INFO_HEADER with BaseAddress
          FspInfoHeader = (FSP_INFO_HEADER *)((UINTN) CurrentPe32Section.CommonHeader + CurSecHdrSize);
          if (FspInfoHeader->Signature == FSP_INFO_HEADER_SIGNATURE) {
            FspInfoHeader->ImageBase = BaseAddress;
            DEBUG (( DEBUG_ERROR, "Update FspInfoHeader->ImageBase to 0x%x.\n", FspInfoHeader->ImageBase));
          }     
        }
      }
    }
  }
}

/**
 * This function determines if a file is XIP and should be rebased.  It will
 * rebase any PE32 sections found in the file using the base address.
 *
 * @param FfsFile A pointer to Ffs file image.
 * @param XipOffset The offset address to use for rebasing the XIP file image.
 * @param FvMapFile FvMapFile to record the function address in one Fvimage
 *                      
 * @retval EFI_SUCCESS The image was properly rebased.
 * @retval EFI_INVALID_PARAMETER An input parameter is invalid.
 * @retval EFI_ABORTED An error occurred while rebasing the input file image.
 * @retval EFI_OUT_OF_RESOURCES Could not allocate a required resource.
 * @retval EFI_NOT_FOUND No compressed sections could be found.
 */
EFI_STATUS
FfsRebase ( 
  IN OUT EFI_FFS_FILE_HEADER    *FfsFile,
  IN EFI_PHYSICAL_ADDRESS       BaseAddress,
  IN UINT64                     FixedOffset
  )
{
  EFI_STATUS                            Status;
  PE_COFF_LOADER_IMAGE_CONTEXT          ImageContext;
  PE_COFF_LOADER_IMAGE_CONTEXT          OrigImageContext;  
  EFI_PHYSICAL_ADDRESS                  XipBase;
  EFI_PHYSICAL_ADDRESS                  NewPe32BaseAddress;
  UINTN                                 Index;
  EFI_FILE_SECTION_POINTER              CurrentPe32Section;
  EFI_FFS_FILE_STATE                    SavedState;
  EFI_IMAGE_OPTIONAL_HEADER_UNION       *ImgHdr;
  EFI_TE_IMAGE_HEADER                   *TEImageHeader;
  UINT8                                 *MemoryImagePointer;
  EFI_IMAGE_SECTION_HEADER              *SectionHeader;
  UINT8                                 *PeFileBuffer;
  UINT32                                PeFileSize;
  // CHAR8                                 *PdbPointer;
  UINT32                                FfsHeaderSize;
  UINT32                                CurSecHdrSize;
  BOOLEAN                               RelocationsAreStripped = FALSE;
  UINTN                                 SectionFileSize;

  Index              = 0;  
  MemoryImagePointer = NULL;
  TEImageHeader      = NULL;
  ImgHdr             = NULL;
  SectionHeader      = NULL;
  PeFileBuffer       = NULL;

  //
  // Verify input parameters
  //
  if (FfsFile == NULL) {
    return EFI_INVALID_PARAMETER;
  }
  //
  // Do some cursory checks on the FFS file contents
  //
  DEBUG (( DEBUG_ERROR, "Ffs File "));
  PrintGuid (&FfsFile->Name);
  DEBUG (( DEBUG_ERROR, "\n"));
  Status = VerifyFfsFile (FfsFile);
  if (EFI_ERROR (Status)) {
    DEBUG (( DEBUG_ERROR, "The input file is not a valid FFS file and cannot be rebased.\n"));
    return EFI_INVALID_PARAMETER;
  }

  XipBase = BaseAddress;

  //
  // We only process files potentially containing PE32 sections.
  //
  switch (FfsFile->Type) {
    case EFI_FV_FILETYPE_SECURITY_CORE:
    case EFI_FV_FILETYPE_PEI_CORE:
    case EFI_FV_FILETYPE_PEIM:
    case EFI_FV_FILETYPE_COMBINED_PEIM_DRIVER:
    case EFI_FV_FILETYPE_DRIVER:
    case EFI_FV_FILETYPE_DXE_CORE:
      break;
    case EFI_FV_FILETYPE_FIRMWARE_VOLUME_IMAGE:
      //
      // Rebase the inside FvImage.
      //
      //GetChildFvFromFfs (FvInfo, FfsFile, XipOffset);

      //
      // Search PE/TE section in FV sectin.
      //
      break;
    default:
      return EFI_SUCCESS;
  }

  FfsHeaderSize = GetLength(FfsFile->Size);
  //
  // Rebase each PE32 section
  //
  Status      = EFI_SUCCESS;
  for (Index = 1;; Index++) {
#ifdef AMI_PORTING 
	// Add fixed attribute if file with the stripped relocations has been rebased.
    RelocationsAreStripped = FALSE;
#endif  
    //
    // Init Value
    //
    NewPe32BaseAddress = 0;
    
    //
    // Find Pe Image
    //
    Status = GetSectionByType (FfsFile, EFI_SECTION_PE32, Index, &CurrentPe32Section);
    if (EFI_ERROR (Status)) {
      break;
    }
    CurSecHdrSize = GetSectionHeaderLength(CurrentPe32Section.CommonHeader);

    //
    // Initialize context
    //
    MemSet (&ImageContext, sizeof (ImageContext), 0);
    ImageContext.Handle     = (VOID *) ((UINTN) CurrentPe32Section.Pe32Section + CurSecHdrSize);
    ImageContext.ImageRead  = (PE_COFF_LOADER_READ_FILE) FfsRebaseImageRead;
    Status                  = PeCoffLoaderGetImageInfo (&ImageContext);
    if (EFI_ERROR (Status)) {
      DEBUG (( DEBUG_ERROR, "Invalid PeImage - the return status is %r\n", Status));
      return Status;
    }

    // if ( (ImageContext.Machine == EFI_IMAGE_MACHINE_ARMT) ||
    //      (ImageContext.Machine == EFI_IMAGE_MACHINE_AARCH64) ) {
    //   mArm = TRUE;
    // }

    //
    // Keep Image Context for PE image in FV
    //
    MemCpy (&OrigImageContext, &ImageContext, sizeof (ImageContext));
    
    //
    // Get File PdbPointer
    //
    // PdbPointer = PeCoffLoaderGetPdbPointer (ImageContext.Handle);

    //
    // Get PeHeader pointer
    //
    ImgHdr = (EFI_IMAGE_OPTIONAL_HEADER_UNION *)((UINTN) CurrentPe32Section.Pe32Section + CurSecHdrSize + ImageContext.PeCoffHeaderOffset);

    //
    // Calculate the PE32 base address, based on file type
    //
    switch (FfsFile->Type) {
      case EFI_FV_FILETYPE_SECURITY_CORE:
      case EFI_FV_FILETYPE_PEI_CORE:
      case EFI_FV_FILETYPE_PEIM:
      case EFI_FV_FILETYPE_COMBINED_PEIM_DRIVER:
        //
        // Check if section-alignment and file-alignment match or not
        //
        if ((ImgHdr->Pe32.OptionalHeader.SectionAlignment != ImgHdr->Pe32.OptionalHeader.FileAlignment)) {
          //
          // Xip module has the same section alignment and file alignment.
          //
          DEBUG (( DEBUG_ERROR, "Invalid - Section-Alignment and File-Alignment do not match.\n"));
          return EFI_ABORTED;
        }
        //
        // PeImage has no reloc section. It will try to get reloc data from the original EFI image. 
        //
        if (ImageContext.RelocationsStripped) {
#ifdef AMI_PORTING 
	// Add fixed attribute if file with the stripped relocations has been rebased.
          RelocationsAreStripped = TRUE;
#endif
          /* AMIPORTING BEGIN */
          PeFileSize = GetLength(FfsFile->Size);
          PeFileBuffer = (UINT8 *) Malloc (PeFileSize);
          MemCpy (PeFileBuffer, (UINT8*)FfsFile, PeFileSize);
          /* AMIPORTING END */
          //
          // Handle pointer to the original efi image.
          //
          ImageContext.Handle = PeFileBuffer;
          Status              = PeCoffLoaderGetImageInfo (&ImageContext);
          if (EFI_ERROR (Status)) {
            DEBUG (( DEBUG_ERROR, "Invalid PeImage - the return status is %r\n", Status));
            return Status;
          }
          ImageContext.RelocationsStripped = FALSE;
        }

        NewPe32BaseAddress = XipBase + (UINTN) CurrentPe32Section.Pe32Section + CurSecHdrSize - (UINTN)FfsFile;
        break;

      case EFI_FV_FILETYPE_DRIVER:
      case EFI_FV_FILETYPE_DXE_CORE:
        //
        // Check if section-alignment and file-alignment match or not
        //
        if ((ImgHdr->Pe32.OptionalHeader.SectionAlignment != ImgHdr->Pe32.OptionalHeader.FileAlignment)) {
          //
          // Xip module has the same section alignment and file alignment.
          //
          DEBUG (( DEBUG_ERROR, "Invalid - Section-Alignment and File-Alignment do not match.\n"));
          return EFI_ABORTED;
        }
        NewPe32BaseAddress = XipBase + (UINTN) CurrentPe32Section.Pe32Section + CurSecHdrSize - (UINTN)FfsFile;
        break;

      default:
        //
        // Not supported file type
        //
        return EFI_SUCCESS;
    }
    
    //
    // Relocation doesn't exist
    //
    if (ImageContext.RelocationsStripped) {
      DEBUG(( DEBUG_ERROR, "Warning - The file has no .reloc section.\n"));
      continue;
    }

    //
    // Relocation exist and rebase
    //
    //
    // Load and Relocate Image Data
    //
    MemoryImagePointer = (UINT8 *) Malloc ((UINTN) ImageContext.ImageSize + ImageContext.SectionAlignment);
    if (MemoryImagePointer == NULL) {
      DEBUG (( DEBUG_ERROR, "Resource - memory cannot be allocated on rebase.\n"));
      return EFI_OUT_OF_RESOURCES;
    }
    DEBUG (( DEBUG_ERROR, "ImageContext.ImageSize = 0x%x, ImageContext.SectionAlignment = 0x%x.\n", ImageContext.ImageSize, ImageContext.SectionAlignment));
    MemSet ((VOID *) MemoryImagePointer, (UINTN) ImageContext.ImageSize + ImageContext.SectionAlignment, 0);
    ImageContext.ImageAddress = ((UINTN) MemoryImagePointer + ImageContext.SectionAlignment - 1) & (~((UINTN) ImageContext.SectionAlignment - 1));
    
    Status =  PeCoffLoaderLoadImage (&ImageContext);
    if (EFI_ERROR (Status)) {
      DEBUG (( DEBUG_ERROR, "Invalid - LocateImage() call failed on rebase of PE image.\n"));
      pBS->FreePool ((VOID *) MemoryImagePointer);
      return Status;
    }

    ImageContext.DestinationAddress = NewPe32BaseAddress;
    Status                          = PeCoffLoaderRelocateImage (&ImageContext);
    if (EFI_ERROR (Status)) {
      DEBUG (( DEBUG_ERROR, "Invalid - RelocateImage() call failed on rebase of PE image.\n"));
      pBS->FreePool ((VOID *) MemoryImagePointer);
      return Status;
    }

    //
    // Copy Relocated data to raw image file.
    //
    SectionHeader = (EFI_IMAGE_SECTION_HEADER *) (
                       (UINTN) ImgHdr +
                       sizeof (UINT32) + 
                       sizeof (EFI_IMAGE_FILE_HEADER) +  
                       ImgHdr->Pe32.FileHeader.SizeOfOptionalHeader
                       );
    
    for (Index = 0; Index < ImgHdr->Pe32.FileHeader.NumberOfSections; Index ++, SectionHeader ++) {
      MemCpy (
        (UINT8 *) CurrentPe32Section.Pe32Section + CurSecHdrSize + SectionHeader->PointerToRawData, 
        (VOID*) (UINTN) (ImageContext.ImageAddress + SectionHeader->VirtualAddress), 
        SectionHeader->SizeOfRawData
        );
    }

    pBS->FreePool ((VOID *) MemoryImagePointer);
    MemoryImagePointer = NULL;
    if (PeFileBuffer != NULL) {
      pBS->FreePool (PeFileBuffer);
      PeFileBuffer = NULL;
    }
    
    //
    // Update Image Base Address
    //
    if (ImgHdr->Pe32.OptionalHeader.Magic == EFI_IMAGE_NT_OPTIONAL_HDR32_MAGIC) {
      ImgHdr->Pe32.OptionalHeader.ImageBase = (UINT32) NewPe32BaseAddress;
    } else if (ImgHdr->Pe32Plus.OptionalHeader.Magic == EFI_IMAGE_NT_OPTIONAL_HDR64_MAGIC) {
      ImgHdr->Pe32Plus.OptionalHeader.ImageBase = NewPe32BaseAddress;
    } else {
      DEBUG (( DEBUG_ERROR, "Invalid - unknown PE magic signature %X in PE32 image.\n", ImgHdr->Pe32.OptionalHeader.Magic));
      return EFI_ABORTED;
    }

    //
    // Now update file checksum
    //
#ifdef AMI_PORTING
	  // Add fixed attribute if file with the stripped relocations has been rebased.
	if (RelocationsAreStripped){
	  FfsFile->Attributes |= FFS_ATTRIB_FIXED;
	  UpdateFfsFileChecksum(FfsFile, GetLength (FfsFile->Size));
    }else
#endif
    if (FfsFile->Attributes & FFS_ATTRIB_CHECKSUM) {
      SavedState  = FfsFile->State;
      FfsFile->IntegrityCheck.Checksum.File = 0;
      FfsFile->State                        = 0;
      FfsFile->IntegrityCheck.Checksum.File = CalculateCheckSum8 (
                                                (UINT8 *) ((UINT8 *)FfsFile + FfsHeaderSize),
                                                GetLength (FfsFile->Size) - FfsHeaderSize
                                                );
      FfsFile->State = SavedState;
    }
  }

  if (FfsFile->Type != EFI_FV_FILETYPE_SECURITY_CORE &&
      FfsFile->Type != EFI_FV_FILETYPE_PEI_CORE &&
      FfsFile->Type != EFI_FV_FILETYPE_PEIM &&
      FfsFile->Type != EFI_FV_FILETYPE_COMBINED_PEIM_DRIVER &&
      FfsFile->Type != EFI_FV_FILETYPE_FIRMWARE_VOLUME_IMAGE
      ) {
    //
    // Only Peim code may have a TE section
    //
    return EFI_SUCCESS;
  }
//********************************************************************************************  
  //
  // Now process TE sections
  //
  for (Index = 1;; Index++) {
#ifdef AMI_PORTING 
	// Add fixed attribute if file with the stripped relocations has been rebased.
    RelocationsAreStripped = FALSE;
#endif  
    NewPe32BaseAddress = 0;
    
    //
    // Find Te Image
    //
    Status = GetSectionByType (FfsFile, EFI_SECTION_TE, Index, &CurrentPe32Section);
    if (EFI_ERROR (Status)) {
      break;
    }
    CurSecHdrSize = GetSectionHeaderLength(CurrentPe32Section.CommonHeader);
    //
    // Calculate the TE base address, the FFS file base plus the offset of the TE section less the size stripped off
    // by GenTEImage
    //
    TEImageHeader = (EFI_TE_IMAGE_HEADER *) ((UINT8 *) CurrentPe32Section.Pe32Section + CurSecHdrSize);

    //
    // Initialize context, load image info.
    //
    MemSet (&ImageContext, sizeof (ImageContext), 0);
    ImageContext.Handle     = (VOID *) TEImageHeader;
    ImageContext.ImageRead  = (PE_COFF_LOADER_READ_FILE) FfsRebaseImageRead;
    Status                  = PeCoffLoaderGetImageInfo (&ImageContext);
    if (EFI_ERROR (Status)) {
        DEBUG (( DEBUG_ERROR, "Invalid TeImage - The return status is %r.\n", Status));
      return Status;
    }

    // if ( (ImageContext.Machine == EFI_IMAGE_MACHINE_ARMT) ||
    //      (ImageContext.Machine == EFI_IMAGE_MACHINE_AARCH64) ) {
    //   mArm = TRUE;
    // }

    //
    // Keep Image Context for TE image in FV
    //
    MemCpy (&OrigImageContext, &ImageContext, sizeof (ImageContext));

    //
    // Get File PdbPointer
    //
    // PdbPointer = PeCoffLoaderGetPdbPointer (ImageContext.Handle);

    //
    // Set new rebased address.
    //
    /* AMIPORTING BEGIN */
    NewPe32BaseAddress = XipBase + (UINTN) TEImageHeader + sizeof (EFI_TE_IMAGE_HEADER) \
                         - TEImageHeader->StrippedSize - (UINTN) FfsFile;
    /* AMIPORTING END */
    //
    // if reloc is stripped, try to get the original efi image to get reloc info.
    //
    if (ImageContext.RelocationsStripped) {
#ifdef AMI_PORTING 
	// Add fixed attribute if file with the stripped relocations has been rebased.
          RelocationsAreStripped = TRUE;
#endif
        /* AMIPORTING BEGIN */
        PeFileSize = GetLength(FfsFile->Size);
        PeFileBuffer = (UINT8 *) Malloc (PeFileSize);
        MemCpy (PeFileBuffer, (UINT8*)FfsFile, PeFileSize);
        /* AMIPORTING END */
        //
        // Append reloc section into TeImage
        //
        ImageContext.Handle = PeFileBuffer;
        Status              = PeCoffLoaderGetImageInfo (&ImageContext);
        if (EFI_ERROR (Status)) {
          DEBUG (( DEBUG_ERROR, "Invalid TeImage - The return status is %r.\n", Status));
          return Status;
        }
        ImageContext.RelocationsStripped = FALSE;
    }
    //
    // Relocation doesn't exist
    //
    if (ImageContext.RelocationsStripped) {
      DEBUG(( DEBUG_ERROR, "Warning - The file has no .reloc section.\n"));
      continue;
    }

    //
    // Relocation exist and rebase
    //
    //
    // Get Malloc size
    //
    SectionHeader = (EFI_IMAGE_SECTION_HEADER *) (TEImageHeader + 1);
    for (Index = 0, SectionFileSize = 0; Index < TEImageHeader->NumberOfSections; Index ++, SectionHeader ++) {
      if (Index == (TEImageHeader->NumberOfSections - 1)) {
        SectionFileSize = SectionHeader->PointerToRawData - TEImageHeader->StrippedSize + sizeof (EFI_TE_IMAGE_HEADER);
        SectionFileSize += SectionHeader->SizeOfRawData;
        DEBUG (( DEBUG_ERROR, "SectionFileSize = 0x%x.\n", SectionFileSize)); 
      }
    } 
    if (((UINTN)ImageContext.ImageSize + (UINTN)ImageContext.SectionAlignment) > SectionFileSize) {
      SectionFileSize = ((UINTN)ImageContext.ImageSize + (UINTN)ImageContext.SectionAlignment);
    }
    //
    // Load and Relocate Image Data
    //
    MemoryImagePointer = (UINT8 *) Malloc (SectionFileSize);
    if (MemoryImagePointer == NULL) {
      DEBUG (( DEBUG_ERROR, "Resource - memory cannot be allocated on rebase of TE image.\n"));
      return EFI_OUT_OF_RESOURCES;
    }
    DEBUG (( DEBUG_ERROR, "ImageContext.ImageSize = 0x%x, ImageContext.SectionAlignment = 0x%x.\n", ImageContext.ImageSize, ImageContext.SectionAlignment));
    MemSet ((VOID *) MemoryImagePointer, SectionFileSize, 0);
    // ImageContext.ImageAddress = ((UINTN) MemoryImagePointer + ImageContext.SectionAlignment - 1) & (~((UINTN) ImageContext.SectionAlignment - 1));
    ImageContext.ImageAddress = (PHYSICAL_ADDRESS)MemoryImagePointer;
    Status =  PeCoffLoaderLoadImage (&ImageContext);
    if (EFI_ERROR (Status)) {
      DEBUG (( DEBUG_ERROR, "Invalid - LocateImage() call failed on rebase of TE image.\n"));
      pBS->FreePool ((VOID *) MemoryImagePointer);
      return Status;
    }

    //
    // Reloacate TeImage
    // 
    ImageContext.DestinationAddress = NewPe32BaseAddress;
    Status                          = SimplePeCoffLoaderRelocateImage (&ImageContext, FixedOffset);
    if (EFI_ERROR (Status)) {
      DEBUG (( DEBUG_ERROR, "Invalid - RelocateImage() call failed on rebase of TE image.\n"));
      pBS->FreePool ((VOID *) MemoryImagePointer);
      return Status;
    }

    //
    // Copy the relocated image into raw image file.
    //
    SectionHeader = (EFI_IMAGE_SECTION_HEADER *) (TEImageHeader + 1);
    DEBUG (( DEBUG_ERROR, "TEImageHeader->NumberOfSections = 0x%x.\n", TEImageHeader->NumberOfSections));
    for (Index = 0; Index < TEImageHeader->NumberOfSections; Index ++, SectionHeader ++) {
      if (!ImageContext.IsTeImage) {
        DEBUG (( DEBUG_ERROR, "1:TEImageHeader->StrippedSize = 0x%x, SectionHeader->PointerToRawData = 0x%x, ", \
            TEImageHeader->StrippedSize, SectionHeader->PointerToRawData));
        DEBUG (( DEBUG_ERROR, "SectionHeader->SizeOfRawData = 0x%x.\n", SectionHeader->SizeOfRawData));
        MemCpy (
          (UINT8 *) TEImageHeader + sizeof (EFI_TE_IMAGE_HEADER) - TEImageHeader->StrippedSize + SectionHeader->PointerToRawData, 
          (VOID*) (UINTN) (ImageContext.ImageAddress + SectionHeader->VirtualAddress), 
          SectionHeader->SizeOfRawData
          );
      } else {
        DEBUG (( DEBUG_ERROR, "2:TEImageHeader->StrippedSize = 0x%x, SectionHeader->PointerToRawData = 0x%x, ", \
            TEImageHeader->StrippedSize, SectionHeader->PointerToRawData));
        DEBUG (( DEBUG_ERROR, "SectionHeader->SizeOfRawData = 0x%x.\n", SectionHeader->SizeOfRawData));
        MemCpy (
          (UINT8 *) TEImageHeader + sizeof (EFI_TE_IMAGE_HEADER) - TEImageHeader->StrippedSize + SectionHeader->PointerToRawData, 
          (VOID*) (UINTN) (ImageContext.ImageAddress + sizeof (EFI_TE_IMAGE_HEADER) - TEImageHeader->StrippedSize + SectionHeader->VirtualAddress), 
          SectionHeader->SizeOfRawData
          );
      }
    }
    
    //
    // Free the allocated memory resource
    //
    pBS->FreePool ((VOID *) MemoryImagePointer);
    MemoryImagePointer = NULL;
    if (PeFileBuffer != NULL) {
      pBS->FreePool (PeFileBuffer);
      PeFileBuffer = NULL;
    }
    
    //
    // Update Image Base Address
    //
    TEImageHeader->ImageBase = NewPe32BaseAddress;
//********************************************************************************************  
    //
    // Now update file checksum
    //
#ifdef AMI_PORTING
	  // Add fixed attribute if file with the stripped relocations has been rebased.
	if (RelocationsAreStripped){
	  FfsFile->Attributes |= FFS_ATTRIB_FIXED;
	  UpdateFfsFileChecksum(FfsFile, GetLength (FfsFile->Size));
    }else
#endif
    if (FfsFile->Attributes & FFS_ATTRIB_CHECKSUM) {
      SavedState  = FfsFile->State;
      FfsFile->IntegrityCheck.Checksum.File = 0;
      FfsFile->State                        = 0;
      FfsFile->IntegrityCheck.Checksum.File = CalculateCheckSum8 (
                                                (UINT8 *)((UINT8 *)FfsFile + FfsHeaderSize),
                                                GetLength (FfsFile->Size) - FfsHeaderSize
                                                );
      FfsFile->State = SavedState;
    }
  }
 
  return EFI_SUCCESS;
}

/**
 * This function Rebase the given ROM image
 *
 * @param InputBuff Pointer to Buffer containing the volume to be rebased
 * @param OutputBuff Pointer to Rebased Volume
 * @param BaseAddress Base address of the volume
 * @param FixedOffset Fixed Offset from the Base address
 *                      
 * @retval EFI_SUCCESS on Success 
 * @retval EFI_ABORTED on Faulure
 */
EFI_STATUS 
Rebase  (
    UINT8       *InputBuff,
    UINT8       **OutputBuff,
    UINT32      BaseAddress,
    UINT64      FixedOffset
)
{
    UINT32                      FvSize =0;
    EFI_FIRMWARE_VOLUME_HEADER  VolumeHeader;
    EFI_FV_BLOCK_MAP_ENTRY      BlockMap;
    UINTN                       BytesRead;
    UINT8                       *FvImage;
    EFI_FFS_FILE_HEADER         *CurrentFile;
    EFI_STATUS                  Status;
    EFI_PHYSICAL_ADDRESS        CurrentFileBaseAddress;
    EFI_GUID                    EfiFfsVolumeTopFileGuid = EFI_FFS_VOLUME_TOP_FILE_GUID;
    UINT8                       gMsgBuffer[80];
    UINT32                      FvOffset;

    FvImage = NULL;
    // ReadHeader function is modified and reused, as it accepts the File pointer as i/p parameter

    MemCpy(&VolumeHeader,InputBuff, sizeof (EFI_FIRMWARE_VOLUME_HEADER) - sizeof (EFI_FV_BLOCK_MAP_ENTRY));
    BytesRead     = sizeof (EFI_FIRMWARE_VOLUME_HEADER) - sizeof (EFI_FV_BLOCK_MAP_ENTRY);

    // Signature[0]  = VolumeHeader.Signature;
    // Signature[1]  = 0;
    MemCpy(&BlockMap,InputBuff+BytesRead,sizeof (EFI_FV_BLOCK_MAP_ENTRY));

    if (BlockMap.NumBlocks != 0) {
      FvSize += BlockMap.NumBlocks * BlockMap.Length;
    }

    if (VolumeHeader.FvLength != FvSize) {
      DEBUG ((DEBUG_ERROR, " volume size not consistant with block maps.\n"));
      return EFI_ABORTED;
    }
    
    FvImage = Malloc (FvSize);
    if (FvImage == NULL) {
      DEBUG ((DEBUG_ERROR, "application error - memory allocation failed.\n"));
      return EFI_ABORTED;
    }
    
    MemCpy(FvImage, InputBuff, FvSize);
    
    if (BaseAddress == FV_FSP_S_BACKUP_BASE) {
      FvOffset = 0x70;
    } else {
      FvOffset = 0;
    }
    InitializeFvLib (FvImage+FvOffset, FvSize);
    
    // Get the first file
    Status = GetNextFile (NULL, &CurrentFile);
    if (EFI_ERROR (Status)) {
      DEBUG ((DEBUG_ERROR, "cannot find the first file in the FV image.\n"));
      return EFI_ABORTED;
    }
    
    
    // Check if each file should be rebased
    //
    while (CurrentFile != NULL) {
      //
      // Rebase this file
      //
      CurrentFileBaseAddress  = BaseAddress + ((UINTN) CurrentFile - (UINTN) FvImage);
      FspInfoRebase (CurrentFile, BaseAddress+FvOffset);
      Status                  = FfsRebase (CurrentFile, CurrentFileBaseAddress, FixedOffset);

      if (EFI_ERROR (Status)) {
        switch (Status) {
    
          case EFI_INVALID_PARAMETER:
            DEBUG ((DEBUG_ERROR, "invalid parameter passed to FfsRebase.\n"));
            break;
      
          case EFI_ABORTED:
            DEBUG ((DEBUG_ERROR, "error detected while rebasing -- aborted.\n"));
            break;
      
          case EFI_OUT_OF_RESOURCES:
            DEBUG ((DEBUG_ERROR, "FfsRebase could not allocate required resources.\n"));
            break;
      
          case EFI_NOT_FOUND:
            DEBUG ((DEBUG_ERROR, "FfsRebase could not locate a PE32 section.\n"));
            break;
      
          default:
            AsciiSPrint(gMsgBuffer, sizeof(gMsgBuffer), "FfsRebase returned unknown status = 0x%08X\n", Status);
            DEBUG ((DEBUG_ERROR, "%s", gMsgBuffer));
            break;
        }
    
        return EFI_ABORTED;
      }
      //
      // Get the next file
      //
      Status = GetNextFile (CurrentFile, &CurrentFile);
      if (EFI_ERROR (Status)) {
        DEBUG ((DEBUG_ERROR, "cannot find the next file in the FV image.\n"));
        return EFI_ABORTED;
      }
      //
      // Rebase Completed if Next file is the Volume Top File.
      //
      if (!guidcmp((UINT8*)&CurrentFile->Name, &EfiFfsVolumeTopFileGuid)) break;
    }
    
    *OutputBuff = (UINT8 *)Malloc(FvSize);
    MemCpy (*OutputBuff, FvImage, FvSize);
    pBS->FreePool(FvImage);	
    return EFI_SUCCESS;
}

/**
  This function prepares FV_MAIN region to be backup region
  
**/
VOID CrbSetBackUpArea(VOID)
{
    static BOOLEAN FirstRun = TRUE;
    EFI_FIRMWARE_VOLUME_HEADER *Fv;

    if(!FirstRun)
        return;
    FirstRun = FALSE;
    Fv = (EFI_FIRMWARE_VOLUME_HEADER *)(UINTN)AMI_ROM_LAYOUT_FV_MAIN_ADDRESS;
    Flash->Write(&(Fv->Signature), sizeof(UINT32), FlashEraser);

    // Clear TopSwap
    SetTopSwap(FALSE);
}

/**
 * This function performs backup of certain flash area
 * 
 * @param Block          Pointer to the flash area 
 * @param BlockNumber    Block number within flash area
 * 
 * @retval EFI_SUCCESS   Execution went successfully
 * @retval other         error occured during execution
 * 
 **/
EFI_STATUS AmiFlashBackUpEx(
    IN FLASH_AREA_EX  *Block,
    IN UINTN          BlockNumber
)
{
    UINT8                       *ImageStart;
    UINT32                      BackupRomFileOffset;
    UINT8                       *Destination;
    EFI_STATUS                  Status;
    EFI_TPL                     OldTpl;
    static UINT8                *Buffer;

    BackupRomFileOffset = (UINT32)(Block->BackUpAddress - (Block->BlockAddress - Block->RomFileOffset));
    if (BlockNumber == 0) {
        DEBUG((DEBUG_INFO, "AmiFlashBackUpEx: Block->RomFileOffset = 0x%x\n", Block->RomFileOffset));
        DEBUG((DEBUG_INFO, "AmiFlashBackUpEx: BackupRomFileOffset = 0x%x\n", BackupRomFileOffset));
    }
    ImageStart = RecoveryBuffer + BackupRomFileOffset;
    Destination = Block->BlockAddress + BlockNumber * Block->BlockSize;    

    if (Block == &BlocksToUpdate[0]) {		
        CrbSetBackUpArea();
    }

    if (BlockNumber == 0) {
        // Rebase FV to be with FV BACKUP Address 
        // Rebase (*InputBuff, **OutputBuff, BaseAddress, FixedOffset)
        Status = Rebase((UINT8*)ImageStart, (UINT8**)&Buffer, \
                        (UINT32)Block->BlockAddress, \
                        (UINT64)(Block->BlockAddress - Block->BackUpAddress));
        if(EFI_ERROR(Status)) {
            DEBUG((DEBUG_INFO, "AmiFlashBackUpEx: Rebase is failed.\n"));
            Buffer = NULL;
        }
    }

    if (Buffer != NULL) {
        MemCpy (Tmp, Buffer + BlockNumber * Block->BlockSize, Block->BlockSize);
        //save to backup address
        OldTpl = pBS->RaiseTPL(TPL_HIGH_LEVEL);
        Status = Flash->Update(Destination, Block->BlockSize, Tmp);
        pBS->RestoreTPL(OldTpl);
    }

    return Status;
}

/**
 * This function performs backup of certain flash area
 * 
 * @param Block          Pointer to the flash area 
 * @param BlockNumber    Block number within flash area
 * 
 * @retval EFI_SUCCESS   Execution went successfully
 * @retval other         error occured during execution
 * 
 **/
EFI_STATUS AmiFlashBackUpEx2(
    IN FLASH_AREA_EX  *Block,
    IN UINTN          BlockNumber
)
{
    UINT8                       *ImageStart;
    UINT32                      BackupRomFileOffset;
    UINT8                       *Source;
    UINT8                       *Destination;
    EFI_STATUS                  Status;
    EFI_TPL                     OldTpl;
    static UINT8                *Buffer; 
  
    BackupRomFileOffset = (UINT32)(Block->BackUpAddress - (Block->BlockAddress - Block->RomFileOffset));
    if (BlockNumber == 0) {
        DEBUG((DEBUG_INFO, "AmiFlashBackUpEx2: Block->RomFileOffset = 0x%x\n", Block->RomFileOffset));
        DEBUG((DEBUG_INFO, "AmiFlashBackUpEx2: BackupRomFileOffset = 0x%x\n", BackupRomFileOffset));
    }
    ImageStart = RecoveryBuffer + BackupRomFileOffset;
    Source = ImageStart + BlockNumber * Block->BlockSize;
    Destination = Block->BlockAddress + BlockNumber * Block->BlockSize;    
  
    OldTpl = pBS->RaiseTPL(TPL_HIGH_LEVEL);
    Status = Flash->Update(Destination, Block->BlockSize, Source);
    pBS->RestoreTPL(OldTpl);
  
    return Status;
}

/**
  This function performs update of certain flash area
  
  @param Block          Pointer to the flash area 
  @param BlockNumber    Block number within flash area

  @retval EFI_SUCCESS   Execution went successfully
  @retval other         error occured during execution

**/
EFI_STATUS AmiFlashBackUpEx3(
    IN FLASH_AREA_EX  *Block,
    IN UINTN          BlockNumber
)
{
    UINT8             *ImageStart;
    UINT8             *Source;
    UINT8             *Destination;
    EFI_STATUS        Status;
    EFI_TPL           OldTpl;

    if (BlockNumber == 0) {
        DEBUG((DEBUG_INFO, "AmiFlashBackUpEx3: Block->RomFileOffset = 0x%x\n", Block->RomFileOffset));
    }
    ImageStart = RecoveryBuffer + Block->RomFileOffset;
    Source = ImageStart + BlockNumber * Block->BlockSize;
    Destination = Block->BlockAddress + BlockNumber * Block->BlockSize;

    OldTpl = pBS->RaiseTPL(TPL_HIGH_LEVEL);
    Status = Flash->Update(Destination, Block->BlockSize, Source);
    pBS->RestoreTPL(OldTpl);

    if(!EFI_ERROR(Status)){
        if (BlockNumber == (Block->Size/Block->BlockSize)-1) {
            if (Block->RomFileOffset == FV_DATA_BACKUP_OFFSET) {
                SetTopSwap(TRUE);
            }
            if (Block->RomFileOffset == FV_DATA_OFFSET) {
                SetTopSwap(FALSE);
            }    
        }      
    }

    return Status;
}

EFI_STATUS AmiCrbFlashDoNothing(
    IN FLASH_AREA_EX *Block,
    IN UINTN BlockNumber
)
{
    return EFI_SUCCESS;
}

/**
 * This function Modify the "BlocksToUpdate" List for meeting the Fault 
 *  Tolerant Flash Update Flow before FlashUpdate Starting.
 *
 */
VOID CrbFtRecoveryBeforeFlashUpdate(VOID)
{
    UINTN           i, j;
    UINTN           BlocksLength;
    FLASH_AREA_EX   TempBlocksToUpdate;
    
    DEBUG((DEBUG_INFO, "CrbFtRecoveryBeforeFlashUpdate\n"));
    
    for(i = 0; BlocksToUpdate[i].Type != FvTypeMax; i++) {
        BlocksToUpdate[i].TopSwapTrigger = FALSE;
        for(j = i + 1; BlocksToUpdate[j].Type != FvTypeMax; j++) {
            if ((BlocksToUpdate[i].BlockAddress == BlocksToUpdate[j].BlockAddress) && \
                (BlocksToUpdate[i].RomFileOffset == BlocksToUpdate[j].RomFileOffset) && \
                (BlocksToUpdate[i].Size == BlocksToUpdate[j].Size)){
                BlocksToUpdate[j].RomFileOffset = 0;
                BlocksToUpdate[j].Update = FALSE;
            }
        }
        DEBUG((DEBUG_INFO, "BlocksToUpdate[%d].BlockAddress = %x\n", i, BlocksToUpdate[i].BlockAddress));
        DEBUG((DEBUG_INFO, "BlocksToUpdate[%d].BackUpAddress = %x\n", i, BlocksToUpdate[i].BackUpAddress));
        DEBUG((DEBUG_INFO, "BlocksToUpdate[%d].RomFileOffset = %x\n", i, BlocksToUpdate[i].RomFileOffset));
        DEBUG((DEBUG_INFO, "BlocksToUpdate[%d].Size = %x\n", i, BlocksToUpdate[i].Size));
        DEBUG((DEBUG_INFO, "BlocksToUpdate[%d].BlockSize = %x\n", i, BlocksToUpdate[i].BlockSize));
        DEBUG((DEBUG_INFO, "BlocksToUpdate[%d].Type = %x\n", i, BlocksToUpdate[i].Type));
        DEBUG((DEBUG_INFO, "BlocksToUpdate[%d].Update = %x\n", i, BlocksToUpdate[i].Update));
        DEBUG((DEBUG_INFO, "BlocksToUpdate[%d].TopSwapTrigger = %x\n", i, BlocksToUpdate[i].TopSwapTrigger));
        DEBUG((DEBUG_INFO, "\n"));
    }
    
    DEBUG((DEBUG_INFO, "Total %d Blocks.\n", i));
    BlocksLength = i;
    for (i = (BlocksLength - 1); i > 0; i--) {
        for (j = 0; j < i; j++) {
            if (BlocksToUpdate[j].RomFileOffset < BlocksToUpdate[j + 1].RomFileOffset) {
                TempBlocksToUpdate = BlocksToUpdate[j];
                BlocksToUpdate[j] = BlocksToUpdate[j+1];
                BlocksToUpdate[j+1] = TempBlocksToUpdate;
            }
        }
    }

    #ifdef FV_NETWORK_OFFSET
    // While BlocksToUpdate[14].Size is equal to the size of FV_BB_AFTER_MEMORY (BlocksToUpdate[8]),
    // FV_BB_AFTER_MEMORY_BACKUP is at BlocksToUpdate[14] and FV_NETWORK is at BlocksToUpdate[13].
    if (BlocksToUpdate[8].Size == BlocksToUpdate[14].Size) {
        // Swap FV_BB_AFTER_MEMORY_BACKUP and FV_NETWORK
        // BlocksToUpdate[13] = FV_BB_AFTER_MEMORY_BACKUP
        // BlocksToUpdate[14] = FV_NETWORK
        TempBlocksToUpdate  = BlocksToUpdate[13];
        BlocksToUpdate[13]  = BlocksToUpdate[14];
        BlocksToUpdate[14]  = TempBlocksToUpdate;
    }
    #endif

    // BlocksToUpdate[11] = FV_FSP_M_BACKUP
    // BlocksToUpdate[12] = FV_FSP_S_BACKUP
    // BlocksToUpdate[13] = FV_BB_AFTER_MEMORY_BACKUP
    // BlocksToUpdate[14] = FV_NETWORK
    // BlocksToUpdate[15] = FV_MAIN
    if (PcdGetBool (PcdBiosGuardEnable) == TRUE) {
        BlocksToUpdate[13].RomFileOffset  = FLASH_SIZE;
        BlocksToUpdate[12].RomFileOffset  = BlocksToUpdate[13].RomFileOffset + (UINT32)BlocksToUpdate[13].Size;
        BlocksToUpdate[11].RomFileOffset  = BlocksToUpdate[12].RomFileOffset + (UINT32)BlocksToUpdate[12].Size;
        BlocksToUpdate[10].RomFileOffset  = BlocksToUpdate[11].RomFileOffset + (UINT32)BlocksToUpdate[11].Size;
        BlocksToUpdate[9].RomFileOffset   = BlocksToUpdate[10].RomFileOffset + (UINT32)BlocksToUpdate[10].Size;
    }
    // Update BlockAddress of FV_BB1_BACKUP (BlocksToUpdate[1]) to FV_BB1_BACKUP_BASE
    // Update Type of FV_BB1_BACKUP (BlocksToUpdate[1]) to FvTypeBootBlock
    BlocksToUpdate[1].BlockAddress = BlocksToUpdate[1].BlockAddress - BlocksToUpdate[1].Size;
    BlocksToUpdate[1].Type = FvTypeBootBlock;
    // Update Program of FV_DATA (BlocksToUpdate[2]) to AmiFlashBackUpEx3
    // Update Type of FV_DATA (BlocksToUpdate[2]) to FvTypeBootBlock
    BlocksToUpdate[2].Program = AmiFlashBackUpEx3;
    BlocksToUpdate[2].Type = FvTypeBootBlock;
    // Update Program of FV_DATA_BACKUP (BlocksToUpdate[3]) to AmiFlashBackUpEx3
    // Update Type of FV_DATA_BACKUP (BlocksToUpdate[3]) to FvTypeBootBlock
    BlocksToUpdate[3].Program = AmiFlashBackUpEx3;
    BlocksToUpdate[3].Type = FvTypeBootBlock;
    // Update Type of FV_FSP_T (BlocksToUpdate[5]) to FvTypeBootBlock
    BlocksToUpdate[5].Type = FvTypeBootBlock;
    // Update Type of FV_FSP_M (BlocksToUpdate[6]) to FvTypeBootBlock
    BlocksToUpdate[6].Type = FvTypeBootBlock;
    // Update Type of FV_FSP_S (BlocksToUpdate[7]) to FvTypeBootBlock
    BlocksToUpdate[7].Type = FvTypeBootBlock;
    // Update Program of FV_BB_BACKUP (BlocksToUpdate[9]) to AmiFlashBackUpEx
    // Update BackUpAddress of FV_BB_BACKUP (BlocksToUpdate[9]) to FV_BB_BASE
    // Update Type of FV_BB_BACKUP (BlocksToUpdate[9]) to FvTypeBootBlock
    BlocksToUpdate[9].Program = AmiFlashBackUpEx;
    BlocksToUpdate[9].BackUpAddress = BlocksToUpdate[4].BlockAddress;
    BlocksToUpdate[9].Type = FvTypeBootBlock;
    // Update Program of FV_FSP_T_BACKUP (BlocksToUpdate[10]) to AmiFlashBackUpEx
    // Update BackUpAddress of FV_FSP_T_BACKUP (BlocksToUpdate[10]) to FV_FSP_T_BASE
    // Update Type of FV_FSP_T_BACKUP (BlocksToUpdate[10]) to FvTypeBootBlock
    BlocksToUpdate[10].Program = AmiFlashBackUpEx;
    BlocksToUpdate[10].BackUpAddress = BlocksToUpdate[5].BlockAddress;
    BlocksToUpdate[10].Type = FvTypeBootBlock;
    // Update Program of FV_FSP_M_BACKUP (BlocksToUpdate[11]) to AmiFlashBackUpEx
    // Update BackUpAddress of FV_FSP_M_BACKUP (BlocksToUpdate[11]) to FV_FSP_M_BASE
    // Update Type of FV_FSP_M_BACKUP (BlocksToUpdate[11]) to FvTypeBootBlock
    BlocksToUpdate[11].Program = AmiFlashBackUpEx;
    BlocksToUpdate[11].BackUpAddress = BlocksToUpdate[6].BlockAddress;
    BlocksToUpdate[11].Type = FvTypeBootBlock;
    // Update Program of FV_FSP_S_BACKUP (BlocksToUpdate[12]) to AmiFlashBackUpEx
    // Update BackUpAddress of FV_FSP_S_BACKUP (BlocksToUpdate[12]) to FV_FSP_S_BASE
    // Update Type of FV_FSP_S_BACKUP (BlocksToUpdate[12]) to FvTypeBootBlock
    BlocksToUpdate[12].Program = AmiFlashBackUpEx;
    BlocksToUpdate[12].BackUpAddress = BlocksToUpdate[7].BlockAddress;
    BlocksToUpdate[12].Type = FvTypeBootBlock;
    // Update Program of FV_BB_AFTER_MEMORY_BACKUP (BlocksToUpdate[13]) to AmiFlashBackUpEx2
    // Update BackUpAddress of FV_BB_AFTER_MEMORY_BACKUP (BlocksToUpdate[13]) to FV_BB_AFTER_MEMORY_BASE
    // Update Type of FV_BB_AFTER_MEMORY_BACKUP (BlocksToUpdate[13]) to FvTypeBootBlock
    BlocksToUpdate[13].Program = AmiFlashBackUpEx2;
    BlocksToUpdate[13].BackUpAddress = BlocksToUpdate[8].BlockAddress;
    BlocksToUpdate[13].Type = FvTypeBootBlock;
    // Update Type of FV_NETWORK (BlocksToUpdate[14]) to FvTypeMain
    #ifdef FV_NETWORK_OFFSET
    BlocksToUpdate[14].Type = FvTypeMain;
    #endif

    for(i = 0; BlocksToUpdate[i].Type != FvTypeMax; i++) {
        DEBUG((DEBUG_INFO, "BlocksToUpdate[%d].BlockAddress = %x\n", i, BlocksToUpdate[i].BlockAddress));
        DEBUG((DEBUG_INFO, "BlocksToUpdate[%d].BackUpAddress = %x\n", i, BlocksToUpdate[i].BackUpAddress));
        DEBUG((DEBUG_INFO, "BlocksToUpdate[%d].RomFileOffset = %x\n", i, BlocksToUpdate[i].RomFileOffset));
        DEBUG((DEBUG_INFO, "BlocksToUpdate[%d].Size = %x\n", i, BlocksToUpdate[i].Size));
        DEBUG((DEBUG_INFO, "BlocksToUpdate[%d].BlockSize = %x\n", i, BlocksToUpdate[i].BlockSize));
        DEBUG((DEBUG_INFO, "BlocksToUpdate[%d].Type = %x\n", i, BlocksToUpdate[i].Type));
        DEBUG((DEBUG_INFO, "BlocksToUpdate[%d].Update = %x\n", i, BlocksToUpdate[i].Update));
        DEBUG((DEBUG_INFO, "BlocksToUpdate[%d].TopSwapTrigger = %x\n", i, BlocksToUpdate[i].TopSwapTrigger));
        DEBUG((DEBUG_INFO, "BlocksToUpdate[%d].Program = %x\n", i, BlocksToUpdate[i].Program));
        DEBUG((DEBUG_INFO, "\n"));
        // BlocksToUpdate[5] = FV_FSP_T
        // BlocksToUpdate[6] = FV_FSP_M
        // BlocksToUpdate[7] = FV_FSP_S
        // BlocksToUpdate[8] = FV_BB_AFTER_MEMORY_WRAPPER
        // BlocksToUpdate[9] = FV_BB_BACKUP
        // BlocksToUpdate[10] = FV_FSP_T_BACKUP
        // BlocksToUpdate[11] = FV_FSP_M_BACKUP
        // BlocksToUpdate[12] = FV_FSP_S_BACKUP
        // BlocksToUpdate[13] = FV_BB_AFTER_MEMORY_BACKUP
        // BlocksToUpdate[14] = FV_NETWORK_WRAPPER
        // BlocksToUpdate[15] = FV_MAIN_WRAPPER
    }    

    if (!IsTopSwapOn()) {
        // BlocksToUpdate[0] = FV_BB1_BACKUP
        // BlocksToUpdate[1] = FV_BB1
        TempBlocksToUpdate  = BlocksToUpdate[0];
        BlocksToUpdate[0]   = BlocksToUpdate[1];
        BlocksToUpdate[1]   = TempBlocksToUpdate;
        // BlocksToUpdate[1] = FV_BB_BACKUP
        // BlocksToUpdate[9] = FV_BB1
        TempBlocksToUpdate  = BlocksToUpdate[1];
        BlocksToUpdate[1]   = BlocksToUpdate[9];
        BlocksToUpdate[9]   = TempBlocksToUpdate;
        // BlocksToUpdate[2] = FV_FSP_T_BACKUP
        // BlocksToUpdate[10] = FV_DATA
        TempBlocksToUpdate = BlocksToUpdate[2];
        BlocksToUpdate[2]   = BlocksToUpdate[10];
        BlocksToUpdate[10]   = TempBlocksToUpdate;
        // BlocksToUpdate[3] = FV_FSP_M_BACKUP
        // BlocksToUpdate[11] = FV_DATA_BACKUP
        TempBlocksToUpdate = BlocksToUpdate[3];
        BlocksToUpdate[3]   = BlocksToUpdate[11];
        BlocksToUpdate[11]  = TempBlocksToUpdate;
        // BlocksToUpdate[4] = FV_FSP_S_BACKUP
        // BlocksToUpdate[12] = FV_BB
        TempBlocksToUpdate = BlocksToUpdate[4];
        BlocksToUpdate[4] = BlocksToUpdate[12];
        BlocksToUpdate[12]  = TempBlocksToUpdate;
        // BlocksToUpdate[5] = FV_BB_AFTER_MEMORY_BACKUP
        // BlocksToUpdate[13] = FV_FSP_T
        TempBlocksToUpdate = BlocksToUpdate[5];
        BlocksToUpdate[5] = BlocksToUpdate[13];
        BlocksToUpdate[13]  = TempBlocksToUpdate;
        // BlocksToUpdate[6] = FV_DATA_BACKUP
        // BlocksToUpdate[11] = FV_FSP_M
        TempBlocksToUpdate  = BlocksToUpdate[6];
        BlocksToUpdate[6]   = BlocksToUpdate[11];
        BlocksToUpdate[11]  = TempBlocksToUpdate;
        // BlocksToUpdate[7] = FV_BB1
        // BlocksToUpdate[9] = FV_FSP_S
        TempBlocksToUpdate  = BlocksToUpdate[7];
        BlocksToUpdate[7]   = BlocksToUpdate[9];
        BlocksToUpdate[9]   = TempBlocksToUpdate;
        // BlocksToUpdate[8] = FV_BB
        // BlocksToUpdate[12] = FV_BB_AFTER_MEMORY
        TempBlocksToUpdate  = BlocksToUpdate[8];
        BlocksToUpdate[8]   = BlocksToUpdate[12];
        BlocksToUpdate[12]  = TempBlocksToUpdate;
        // BlocksToUpdate[9] = FV_FSP_T
        // BlocksToUpdate[13] = FV_FSP_S
        TempBlocksToUpdate  = BlocksToUpdate[9];
        BlocksToUpdate[9]   = BlocksToUpdate[13];
        BlocksToUpdate[13]  = TempBlocksToUpdate;
        // BlocksToUpdate[10] = FV_FSP_M
        // BlocksToUpdate[11] = FV_DATA
        TempBlocksToUpdate = BlocksToUpdate[10];
        BlocksToUpdate[10] = BlocksToUpdate[11];
        BlocksToUpdate[11] = TempBlocksToUpdate;
        // BlocksToUpdate[11] = FV_FSP_S
        // BlocksToUpdate[13] = FV_DATA
        TempBlocksToUpdate = BlocksToUpdate[11];
        BlocksToUpdate[11] = BlocksToUpdate[13];
        BlocksToUpdate[13] = TempBlocksToUpdate;
        // BlocksToUpdate[0] = FV_BB_BACKUP
        // BlocksToUpdate[1] = FV_BB1_BACKUP
        TempBlocksToUpdate  = BlocksToUpdate[0];
        BlocksToUpdate[0]   = BlocksToUpdate[1];
        BlocksToUpdate[1]   = TempBlocksToUpdate;
        // Disable Update for All FV BBs Backup since it would be
        // handled by BiosGuardBeforeFlashUpdateBlocksToUpdate
        if (PcdGetBool (PcdBiosGuardEnable) == TRUE) {
            BlocksToUpdate[0].Update=FALSE;
            BlocksToUpdate[1].Update=FALSE;
            BlocksToUpdate[2].Update=FALSE;
            BlocksToUpdate[3].Update=FALSE;
            BlocksToUpdate[4].Update=FALSE;
            BlocksToUpdate[5].Update=FALSE;
            BlocksToUpdate[6].Update=FALSE;
        }
        // TopSwapIsOff
        // BlocksToUpdate[0] = FV_BB_BACKUP
        // BlocksToUpdate[1] = FV_BB1_BACKUP
        // BlocksToUpdate[2] = FV_FSP_T_BACKUP
        // BlocksToUpdate[3] = FV_FSP_M_BACKUP
        // BlocksToUpdate[4] = FV_FSP_S_BACKUP
        // BlocksToUpdate[5] = FV_BB_AFTER_MEMORY_BACKUP
        // BlocksToUpdate[6] = FV_DATA_BACKUP
        // BlocksToUpdate[7] = FV_BB1
        // BlocksToUpdate[8] = FV_BB
        // BlocksToUpdate[9] = FV_FSP_T       
        // BlocksToUpdate[10] = FV_FSP_M 
        // BlocksToUpdate[11] = FV_FSP_S        
        // BlocksToUpdate[12] = FV_BB_AFTER_MEMORY       
        // BlocksToUpdate[13] = FV_DATA
        // BlocksToUpdate[14] = FV_NETWORK_WRAPPER
        // BlocksToUpdate[15] = FV_MAIN_WRAPPER
        DEBUG((DEBUG_INFO, "TopSwap is Off\n"));
    } else {
        // BlocksToUpdate[1] = FV_BB1_BACKUP
        // BlocksToUpdate[3] = FV_DATA_BACKUP   
        // BlocksToUpdate[9] = FV_BB_BACKUP
        // BlocksToUpdate[10] = FV_FSP_T_BACKUP
        // BlocksToUpdate[11] = FV_FSP_M_BACKUP
        // BlocksToUpdate[12] = FV_FSP_S_BACKUP
        // BlocksToUpdate[13] = FV_BB_AFTER_MEMORY_BACKUP
        BlocksToUpdate[1].Update  = FALSE;
        BlocksToUpdate[3].Update  = FALSE;
        BlocksToUpdate[9].Update  = FALSE;
        BlocksToUpdate[10].Update = FALSE;
        BlocksToUpdate[11].Update = FALSE;
        BlocksToUpdate[12].Update = FALSE;
        BlocksToUpdate[13].Update = FALSE;       
        // BlocksToUpdate[2] = FV_BB_AFTER_MEMORY_WRAPPER
        // BlocksToUpdate[8] = FV_DATA
        TempBlocksToUpdate  = BlocksToUpdate[2];
        BlocksToUpdate[2]   = BlocksToUpdate[8];
        BlocksToUpdate[8]   = TempBlocksToUpdate;
        
        // TopSwapIsOn
        // BlocksToUpdate[0] = FV_BB1
        // BlocksToUpdate[1] = FV_BB1_BACKUP (X)
        // BlocksToUpdate[2] = FV_BB_AFTER_MEMORY_WRAPPER
        // BlocksToUpdate[3] = FV_DATA_BACKUP (X)
        // BlocksToUpdate[4] = FV_BB
        // BlocksToUpdate[5] = FV_FSP_T
        // BlocksToUpdate[6] = FV_FSP_M
        // BlocksToUpdate[7] = FV_FSP_S
        // BlocksToUpdate[8] = FV_DATA
        // BlocksToUpdate[9] = FV_BB_BACKUP (X)
        // BlocksToUpdate[10] = FV_FSP_T_BACKUP (X)
        // BlocksToUpdate[11] = FV_FSP_M_BACKUP (X)
        // BlocksToUpdate[12] = FV_FSP_S_BACKUP (X)
        // BlocksToUpdate[13] = FV_BB_AFTER_MEMORY_BACKUP (X)
        // BlocksToUpdate[14] = FV_NETWORK_WRAPPER
        // BlocksToUpdate[15] = FV_MAIN_WRAPPER
        DEBUG((DEBUG_INFO, "TopSwap is On\n"));
    }

    for(i = 0; BlocksToUpdate[i].Type != FvTypeMax; i++) {
        DEBUG((DEBUG_INFO, "BlocksToUpdate[%d].BlockAddress = %x\n", i, BlocksToUpdate[i].BlockAddress));
        DEBUG((DEBUG_INFO, "BlocksToUpdate[%d].BackUpAddress = %x\n", i, BlocksToUpdate[i].BackUpAddress));
        DEBUG((DEBUG_INFO, "BlocksToUpdate[%d].RomFileOffset = %x\n", i, BlocksToUpdate[i].RomFileOffset));
        DEBUG((DEBUG_INFO, "BlocksToUpdate[%d].Size = %x\n", i, BlocksToUpdate[i].Size));
        DEBUG((DEBUG_INFO, "BlocksToUpdate[%d].BlockSize = %x\n", i, BlocksToUpdate[i].BlockSize));
        DEBUG((DEBUG_INFO, "BlocksToUpdate[%d].Type = %x\n", i, BlocksToUpdate[i].Type));
        DEBUG((DEBUG_INFO, "BlocksToUpdate[%d].Update = %x\n", i, BlocksToUpdate[i].Update));
        DEBUG((DEBUG_INFO, "BlocksToUpdate[%d].TopSwapTrigger = %x\n", i, BlocksToUpdate[i].TopSwapTrigger));
        DEBUG((DEBUG_INFO, "BlocksToUpdate[%d].Program = %x\n", i, BlocksToUpdate[i].Program));
        DEBUG((DEBUG_INFO, "\n"));
    }
}

/**
  The constructor function

  @param[in]  ImageHandle  The firmware allocated handle for the EFI image.
  @param[in]  SystemTable  A pointer to the EFI System Table.

  @retval EFI_SUCCESS      The constructor always returns EFI_SUCCESS.

**/
EFI_STATUS
EFIAPI
CrbFvRebaseLibConstructor (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  )
{
    EFI_STATUS      Status;
    EFI_BOOT_MODE   BootMode;
    DEBUG((DEBUG_INFO, "CrbFvRebaseLibConstructor\n"));
    BootMode = GetBootModeHob ();

    if ((BootMode == BOOT_ON_FLASH_UPDATE) || (BootMode == BOOT_IN_RECOVERY_MODE)) {
        Status = gBS->AllocatePool(EfiRuntimeServicesData, FLASH_BLOCK_SIZE, &Tmp);
        if(EFI_ERROR(Status))
            return Status;
        
        Status = gBS->AllocatePool(EfiRuntimeServicesData, sizeof(UINT32), &FlashEraser);
        if(EFI_ERROR(Status))
            return Status;
        
        if (FLASH_ERASE_POLARITY) 
            *FlashEraser = 0;
        else
            *FlashEraser = 0xFFFFFFFF;
        
        {
            UINTN   Index;
          
            for (Index = 0; Index < gAmiRomLayoutSize/sizeof(AMI_ROM_AREA); Index ++) {
                switch (gAmiRomLayout[Index].Address) {
                    case (UINTN)FV_BB_BACKUP_BASE:
                    case (UINTN)FV_FSP_T_BACKUP_ADDRESS:
                    case (UINTN)FV_FSP_M_T_BACKUP_ADDRESS:
                    case (UINTN)FV_FSP_S_BACKUP_ADDRESS:
                    case (UINTN)FV_BB_AFTER_MEMORY_BACKUP_ADDRESS:
                        DEBUG((DEBUG_INFO, "Clear ROM_AREA_FV_NON_CRITICAL attribute while Area->Address is 0x%x\n", gAmiRomLayout[Index].Address));
                        gAmiRomLayout[Index].Attributes &= (UINT32)~(AMI_ROM_AREA_NON_CRITICAL);
                        break;
                    default:
                        break;
                }
            }
        }
    }
    
    return EFI_SUCCESS;
}
