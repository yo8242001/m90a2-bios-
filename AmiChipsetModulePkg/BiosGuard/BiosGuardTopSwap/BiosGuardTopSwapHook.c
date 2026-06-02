//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

// Includes
#include <Uefi.h>
#include <Token.h>
#include <BiosGuardNvs.h>
#include <AmiBiosGuardHeader.h>
#include <Library/AmiBiosGuardMiscLib.h>
#include <Library/DebugLib.h>
#include <Library/HobLib.h>
#include <Library/UefiLib.h>
#include <Library/BaseLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/IoLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/AmiCspFlashLib.h>
#include <Pi/PiMultiPhase.h>
#include <AmiBiosGuard.h>

//----------------------------------------------------------------------------
// Function Externs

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

typedef struct {
    UINT64    BiosGuardMemAddress;
    UINT32    BiosGuardMemSize;
    UINT16    BiosGuardIoTrapAddress;
    UINT64    BgupCertificate;
} BIOS_GUARD_INFO;

extern BIOS_GUARD_INFO                    BiosGuardInfo;
extern FLASH_AREA_EX                      *BlocksToUpdate;
extern BIOS_GUARD_DESC_INFO               gBiosGuardRecoveryMap[];
extern UINT8                              gBlockTypeData[];
extern EFI_PHYSICAL_ADDRESS               gBiosGuardRecoveryImage;
extern UINT32  	                          FlashAddressBase;

extern EFI_STATUS
GetBiosGuardBlockAddress (
    IN  EFI_PHYSICAL_ADDRESS BiosGuardRecoveryImage,
    IN  UINT32               BgAddressBase,
    IN  UINT8   BlockIndex,
    IN  UINT8   *BlockTypeData,
    OUT UINT32  *BlockAddress,
    OUT UINT32  *Source
);

extern EFI_STATUS GetBGDataFromSmm ();

//----------------------------------------------------------------------------
// Local Variables

//----------------------------------------------------------------------------
// Function Definitions


/** 
    This is BackUpdateFVProg.

    @param Fvname

    @retval EFI_STATUS
**/
EFI_STATUS
BackUpdateFVProg(
    IN UINT8 *FvName
)
{
    UINT32              i, BlockAddress, Source, BiosGuardDataLength;
    BGUP_HEADER         *BgupHdr;
    UINT64              RetStatus = EFI_SUCCESS;
    EFI_BOOT_MODE       BootMode;
    UINTN               BlockNumber;
    UINTN               FvnameLen;
    
    DEBUG((DEBUG_INFO, "    BackUpdateFVProg: %a\n", FvName));
    BootMode = GetBootModeHob ();

    for (i = 0; gBiosGuardRecoveryMap[i].Name != NULL; i++) {

        // if (gBiosGuardRecoveryMap[i].Type != AmiBiosGuardType9) continue;
        // DEBUG((DEBUG_INFO, "   Start prograimeg FV :%a\n",gBiosGuardRecoveryMap[i].Name));
        // DEBUG((DEBUG_INFO, "   NumOfBlocks:%x\n",gBiosGuardRecoveryMap[i].NumOfBlocks));
        FvnameLen = AsciiStrLen(gBiosGuardRecoveryMap[i].Name);
        if (FvnameLen < AsciiStrLen(FvName))
            FvnameLen = AsciiStrLen(FvName);
        if (!CompareMem (gBiosGuardRecoveryMap[i].Name, FvName, FvnameLen) \
            && (AsciiStrLen(gBiosGuardRecoveryMap[i].Name) == AsciiStrLen(FvName))) {
            DEBUG ((DEBUG_INFO, "    start update Name = %a \n", gBiosGuardRecoveryMap[i].Name ));
            DEBUG ((DEBUG_INFO, "    NumOfBlocks = %x \n", gBiosGuardRecoveryMap[i].NumOfBlocks ));
            for(BlockNumber = 0; BlockNumber<gBiosGuardRecoveryMap[i].NumOfBlocks;BlockNumber++) {
                DEBUG ((DEBUG_INFO, "    BlockNumber= %x \n", BlockNumber ));
                GetBiosGuardBlockAddress (gBiosGuardRecoveryImage, FlashAddressBase, gBiosGuardRecoveryMap[i].BlockIndex + (UINT8)BlockNumber, gBlockTypeData ,(UINT32*)&BlockAddress, (UINT32*)&Source);
                BgupHdr = (BGUP_HEADER*)Source;
                DEBUG ((DEBUG_INFO, "    BgupHdr= %x \n", BgupHdr ));
                BiosGuardDataLength = BgupHdr->ScriptSectionSize + BgupHdr->DataSectionSize + sizeof(BGUP_HEADER);
                DEBUG ((DEBUG_INFO, "    BiosGuardDataLength= %x \n", BiosGuardDataLength ));
                //
                // Moved ScriptSection and DataSection to BiosGuard memory.
                //
                gBS->CopyMem((VOID*)BiosGuardInfo.BiosGuardMemAddress, (VOID*)Source, BiosGuardDataLength);

                //
                // Moved Certificate Section to BiosGuard Certificate memory.
                //
                gBS->CopyMem((VOID*)BiosGuardInfo.BgupCertificate, (VOID*)(Source + BiosGuardDataLength), BIOSGUARD_PACKAGE_CERT);

                //
                // Trigger BiosGuard update.
                //
                IoWrite8 (BiosGuardInfo.BiosGuardIoTrapAddress, 0);

                //
                // Check BiosGuard status.
                //
                if ( BootMode == BOOT_IN_RECOVERY_MODE ) {
                    if (*(UINT32*)BiosGuardInfo.BiosGuardMemAddress != 0) {
                        ASSERT_EFI_ERROR (EFI_ACCESS_DENIED);               
                        return EFI_DEVICE_ERROR;
                    }
                } else if ( BootMode == BOOT_ON_FLASH_UPDATE ) {
                    if (*(UINT32*)BiosGuardInfo.BgupCertificate != 0) {
                        ASSERT_EFI_ERROR (EFI_ACCESS_DENIED);               
                        return EFI_DEVICE_ERROR;
                    }
                }

            }
        }
    }
    RetStatus = GetBGDataFromSmm ();

    return RetStatus;
}


/** 
    This is BiosGuardFlashBackup.

    @param Block
    @param BlockNumber

    @retval EFI_STATUS
**/
EFI_STATUS
BiosGuardFlashBackup(
    IN FLASH_AREA_EX *Block,
    IN UINTN BlockNumber
)
{
    // UINT32              i, BlockAddress, Source, BiosGuardDataLength;
    // BGUP_HEADER         *BgupHdr;
    UINT64              RetStatus = EFI_SUCCESS;
    // EFI_BOOT_MODE       BootMode;
    
    // BootMode = GetBootModeHob ();
    DEBUG((DEBUG_INFO, " @@@@@@@@@@@@@@@@@@@@@@@@@ Update BackFvs @@@@@@@@@@@@@@@@@@@@@@@@@@\n"));
    DEBUG((DEBUG_INFO, "BlockNumber(%x)\n", BlockNumber));
    // TopSwapIsOff
    // BlocksToUpdate[0] = FV_BB_BACKUP              (X) // 9 BB_BU.bin /BBU 0x1110000 0x180000 0x620000
    // BlocksToUpdate[1] = FV_BB1_BACKUP             (X) // 1 BIOS_FV_BB1_BACKUP.bin /BB1BACKUP 0xd80000 0x40000 0xd80000 0x70000
    // BlocksToUpdate[2] = FV_FSP_T_BACKUP           (X) // 9 FSPT_BU.bin /FSPTU 0x1105000 0xB000 0x615000
    // BlocksToUpdate[3] = FV_FSP_M_BACKUP           (X) // 9 FSPM_BU.bin /FSPMU 0xfe6000 0x11F000 0x4f6000  
    // BlocksToUpdate[4] = FV_FSP_S_BACKUP           (X) // 9 FSPS_BU.bin /FSPSU 0xf10000 0xd6000 0x420000
    // BlocksToUpdate[5] = FV_BB_AFTER_MEMORY_BACKUP (X) // 9 AB_BU.bin /ABU 0xE00000 0x110000 0x310000
    // BlocksToUpdate[6] = FV_DATA_BACKUP            (X) // 1 BIOS_FV_DATA_BACKUP.bin /DATABACKUP 0xc30000 0x90000
    // BlocksToUpdate[7] = FV_BB1                        // 1 BIOS_FV_BB1.bin /BB1 0xdc0000 0x40000 0xdc0000 0xdc0000 setts
    // BlocksToUpdate[8] = FV_BB
    // BlocksToUpdate[9] = FV_FSP_T       
    // BlocksToUpdate[10] = FV_FSP_M 
    // BlocksToUpdate[11] = FV_FSP_S        
    // BlocksToUpdate[12] = FV_BB_AFTER_MEMORY       
    // BlocksToUpdate[13] = FV_DATA                      // 1 BIOS_FV_DATA.bin /DATA 0xcc0000 0xc0000 0xcc0000 0xcc0000 clearts
    // BlocksToUpdate[14] = FV_NETWORK
    // BlocksToUpdate[15] = FV_MAIN
    switch (BlockNumber)
    {
        case 0:
            RetStatus = BackUpdateFVProg("/BBU");
            break;
        case 1:
            RetStatus = BackUpdateFVProg("/BB1BACKUP");
            break;
        case 2:
            RetStatus = BackUpdateFVProg("/FSPTU");
            break;
        case 3:
            RetStatus = BackUpdateFVProg("/FSPMU");
            break;
        case 4:
            RetStatus = BackUpdateFVProg("/FSPSU");
            break;
        case 5:
            RetStatus = BackUpdateFVProg("/ABU");
            break;
        case 6:
            RetStatus = BackUpdateFVProg("/DATABACKUP");
            break;
        case 7:
            RetStatus = BackUpdateFVProg("/BB1");
            break;
    }

    return RetStatus;
}

/** 
    This is BiosGuardBeforeFlashUpdateBlocksToUpdate.

    @param VOID

    @retval VOID
**/
VOID
BiosGuardBeforeFlashUpdateBlocksToUpdate (
    VOID
)
{
    UINT8 Index;
    UINT8 i;
    UINT8 FvCommand[] = "/BB1";
    DEBUG((DEBUG_INFO," &&&&&&&&   BiosGuardBeforeFlashUpdateBlocksToUpdate ############ \n"));
    for(Index = 0; BlocksToUpdate[Index].Type != FvTypeMax; Index++) {  
        for (i = 0; gBiosGuardRecoveryMap[i].Name != NULL; i++) {
            if ((UINT32)(UINTN)BlocksToUpdate[Index].RomFileOffset != gBiosGuardRecoveryMap[i].BlockAddress) continue;
            if (!CompareMem (gBiosGuardRecoveryMap[i].Name, FvCommand, AsciiStrLen(gBiosGuardRecoveryMap[i].Name))){
                if (AsciiStrLen((UINT8*)(UINTN)FvCommand) == AsciiStrLen(gBiosGuardRecoveryMap[i].Name)){
                    if (!IsTopSwapOn()) {
                        DEBUG ((DEBUG_INFO, "Find Name = %a \n", gBiosGuardRecoveryMap[i].Name ));
                        BlocksToUpdate[Index].Program = (REFLASH_FUNCTION_EX*)BiosGuardFlashBackup;
                        // TopSwapIsOff
                        //1 BlocksToUpdate[0] = FV_BB_BACKUP              (X) // 9 BB_BU.bin /BBU 0x1110000 0x180000 0x620000
                        //2 BlocksToUpdate[1] = FV_BB1_BACKUP             (X) // 1 BIOS_FV_BB1_BACKUP.bin /BB1BACKUP 0xd80000 0x40000 0xd80000 0x70000
                        //3 BlocksToUpdate[2] = FV_FSP_T_BACKUP           (X) // 9 FSPT_BU.bin /FSPTU 0x1105000 0xB000 0x615000
                        //4 BlocksToUpdate[3] = FV_FSP_M_BACKUP           (X) // 9 FSPM_BU.bin /FSPMU 0xfe6000 0x11F000 0x4f6000  
                        //5 BlocksToUpdate[4] = FV_FSP_S_BACKUP           (X) // 9 FSPS_BU.bin /FSPSU 0xf10000 0xd6000 0x420000
                        //6 BlocksToUpdate[5] = FV_BB_AFTER_MEMORY_BACKUP (X) // 9 AB_BU.bin /ABU 0xE00000 0x110000 0x310000
                        //7 BlocksToUpdate[6] = FV_DATA_BACKUP            (X) // 1 BIOS_FV_DATA_BACKUP.bin /DATABACKUP 0xc30000 0x90000
                        //8 BlocksToUpdate[7] = FV_BB1                        // 1 BIOS_FV_BB1.bin /BB1 0xdc0000 0x40000 0xdc0000 0xdc0000 setts
                        // BlocksToUpdate[8] = FV_BB
                        // BlocksToUpdate[9] = FV_FSP_T       
                        BlocksToUpdate[Index].Size = 8;
                    }

                }
            }
            // else
            // {
            //     DEBUG ((DEBUG_INFO, "NO Find Name = %a \n", gBiosGuardRecoveryMap[i].Name ));
            // }
        }
    }
    DEBUG((DEBUG_INFO," &&&&&&&&   BiosGuardBeforeFlashUpdateBlocksToUpdate END ############ \n"));
}

