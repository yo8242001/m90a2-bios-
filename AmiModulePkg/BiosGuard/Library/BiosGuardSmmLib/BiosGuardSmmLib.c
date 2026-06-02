//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file BiosGuardSmmLib.c
    This file contains Chipset Reference Board related code that
    is needed for both SMM stage. 

**/

//---------------------------------------------------------------------------
// Include(s)
//---------------------------------------------------------------------------

#include <Token.h>
#include <PiSmm.h>

#include <Protocol/DevicePath.h>
#include <Protocol/LoadedImage.h>

#include <Protocol/AmiFlash.h>
#include <Protocol/AmiSmiFlash.h>
#if defined(NVRAM_MIGRATION) && (NVRAM_MIGRATION == 1)
#include <Protocol/AmiNvramUpdate.h>
#endif
#include <Library/BaseMemoryLib.h>
#include <Library/DebugLib.h>
#include <Library/HobLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/SmmServicesTableLib.h>

// Produced Protocols

// Consumed Protocols

//---------------------------------------------------------------------------
// Constant, Macro and Type Definition(s)
//---------------------------------------------------------------------------
// Constant Definition(s)
#define BGFLASH_EMPTY_BYTE (UINT8)(-FLASH_ERASE_POLARITY)
// Macro Definition(s)

// Type Definition(s)

// Function Prototype(s)

//---------------------------------------------------------------------------
// Variable and External Declaration(s)
//---------------------------------------------------------------------------
// Variable Declaration(s)
#if defined(NVRAM_MIGRATION) && (NVRAM_MIGRATION == 1)
typedef struct{
    EFI_HOB_GUID_TYPE       Header;
    EFI_PHYSICAL_ADDRESS    NvramAddress;
    EFI_PHYSICAL_ADDRESS    BackupAddress;
    UINT32                  NvramSize;
    UINT32                  HeaderLength;
    UINT32                  NvramMode;
}BGNVRAM_HOB;

UINT64                      BgCurNvramAddress;
UINT64                      BgCurNvramBackupAddress;
UINT32                      BgCurNvramSize;
#endif

// GUID Definition(s)
#define BGNVRAM_HOB_GUID \
    { 0xc0ec00fd, 0xc2f8, 0x4e47, 0x90, 0xef, 0x9c, 0x81, 0x55, 0x28, 0x5b, 0xec }

EFI_GUID BgAmiNvramHobGuid = BGNVRAM_HOB_GUID;
// Protocol Definition(s)

// External Declaration(s)

// Function Definition(s)

//---------------------------------------------------------------------------

EFI_STATUS
EFIAPI
AmiBiosGuardSmmConstructor (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  )
{
#if defined(NVRAM_MIGRATION) && (NVRAM_MIGRATION == 1)
    VOID                        *GuidHob;
    BGNVRAM_HOB                 *NvramHob;

    GuidHob = GetFirstGuidHob (&BgAmiNvramHobGuid);
    DEBUG((DEBUG_INFO,"GetFirstGuidHob:%x \n",GuidHob));
    if (GuidHob != NULL) {
        NvramHob = (BGNVRAM_HOB *)GuidHob;
        BgCurNvramAddress = NvramHob->NvramAddress;
        BgCurNvramBackupAddress = NvramHob->BackupAddress;
        BgCurNvramSize = NvramHob->NvramSize;
    }
#endif
    return EFI_SUCCESS;
}


/**
	the BiosGuard function link to SMIFlashEndUpdateList

**/
VOID BiosGuardSmiFlashEndUpdate (VOID)
{
#if defined(NVRAM_MIGRATION) && (NVRAM_MIGRATION == 1)
    EFI_STATUS                  Status;
    AMI_NVRAM_UPDATE_PROTOCOL   *AmiNvramUpdate;
    
    DEBUG((DEBUG_INFO,"BiosGuardSmiFlashEndUpdate:MigrateNvram\n"));
    Status = gSmst->SmmLocateProtocol(
                        &gAmiSmmNvramUpdateProtocolGuid,
                        NULL,
                        (VOID**)&AmiNvramUpdate );
    if( !EFI_ERROR(Status) )
    {
        Status = AmiNvramUpdate->MigrateNvram(
                                    AmiNvramUpdate,
                                    BgCurNvramAddress,
                                    BgCurNvramBackupAddress,
                                    BgCurNvramSize );
        DEBUG((DEBUG_INFO,"BiosGuardSmiFlashEndUpdate:MigrateNvram:%r\n",Status));
        if( EFI_ERROR(Status) && (Status == EFI_SECURITY_VIOLATION) )
        {
            UINT8   Index;

            //From Nvram_18, MigrateNvram() expects backup address is clear.
            //If it's not clear, it will return EFI_SECURITY_VIOLATION.
            //Here checks backup address is actually clear or not.
            for( Index = 0; Index < sizeof(EFI_FIRMWARE_VOLUME_HEADER); Index++ )
            {
                UINT8   *Temp;

                Temp = (UINT8*)(UINTN)(BgCurNvramBackupAddress + Index);
                if( *Temp != BGFLASH_EMPTY_BYTE )
                    break;
            }

            if( Index < sizeof(EFI_FIRMWARE_VOLUME_HEADER) )
            {
                //Since this function should be called after flash procedure.
                //If current backup address is not clear, it might be main nvram.
                Status = AmiNvramUpdate->MigrateNvram(
                                            AmiNvramUpdate,
                                            BgCurNvramBackupAddress,
                                            BgCurNvramAddress,
                                            BgCurNvramSize );
                DEBUG((DEBUG_INFO,"BiosGuardSmiFlashEndUpdate:Switch-MigrateNvram:%r\n",Status));
            }
        }
    }

#endif
}
