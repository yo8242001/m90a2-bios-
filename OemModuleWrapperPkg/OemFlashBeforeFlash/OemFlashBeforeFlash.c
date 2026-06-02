//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**         5555 Oakbrook Pkwy, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
// Revision History
// ----------------
// 
// Create Flash Utility Intreface module.
// 
//**********************************************************************
//<AMI_FHDR_START>
//
// Name: FlashInterface.c
//
// Description: 
//
//<AMI_FHDR_END>
//**********************************************************************

#include <Efi.h>
#include <Setup.h>
#include "Build/token.h"
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Protocol\SmmSwDispatch2.h>
#include <Protocol\SmiFlash.h>
#include <IoLib.h>
#include <OemProtocol.h>
//#include "AmiModulePkg\Recovery\ReFlash\ReFlash.h"

#define DmiVarNumCount 26   //Recorded DmiVar Count
#define DmiVarNumLength 30  //Recorded DmiVar Length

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
    UINT8 *BlockAddress;                //!< Address of the area in flash
    UINT8 *BackUpAddress;               //!< Backup address of the area in flash
    UINT32 RomFileOffset;               //!< Offset of the area in ROM file
    UINTN Size;                         //!< Size of the area
    UINT32 BlockSize;                   //!< Size of the area block
    FLASH_FV_TYPE Type;                 //!< Type of the area
    BOOLEAN Update;                     //!< Update area flag
    BOOLEAN TopSwapTrigger;             //!< TOP_SWAP trigger flag
    REFLASH_FUNCTION_EX *BackUp;        //!< Area backup function
    REFLASH_FUNCTION_EX *Program;       //!< Area flash programm function
    EFI_STRING_ID BackUpStringId;       //!< Area backup message ID
    EFI_STRING_ID ProgramStringId;      //!< Area flash message ID
};

extern FLASH_AREA_EX *BlocksToUpdate;





//Prevent capsule update to modify OEM data region
VOID
OemDataRegionBeforeFlash (
    VIOD
){    
    UINTN i;
    
    
    for(i = 0; BlocksToUpdate[i].Type != FvTypeMax; i++) {
        if((UINTN)BlocksToUpdate[i].BlockAddress >= OEM_DATA_REGION_BASE && 
                (UINTN)BlocksToUpdate[i].BlockAddress < OEM_DATA_REGION_BASE+OEM_DATA_REGION_SIZE){
            BlocksToUpdate[i].Update = 0;   // disable update
            break;
        }
    }
}

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**         5555 Oakbrook Pkwy, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
