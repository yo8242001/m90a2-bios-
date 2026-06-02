//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

// Includes
#include <Hob.h>
#include <AmiHobs.h>
#include <Token.h>
#include <BiosGuardNvs.h>
#include <AmiBiosGuardHeader.h>
#include <Library/AmiBiosGuardMiscLib.h>
#include <Library/DebugLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/BaseLib.h>
#include <Library/IoLib.h>
#include <Library/HobLib.h>
#include <Library/UefiLib.h>
#include <Protocol/SmmCommunication.h>
#include <AmiBiosGuard.h>
#include <Pi/PiHob.h>
#include "BiosGuardSfam.h"

// #define FLASH_DEVICE_BASE        (0xFFFFFFFF - (BIOSGUARD_RECOVERY_IMAGE_SIZE & 0xFFF00000) + 1)
#define FLASH_DEVICE_BASE        (0xFFFFFFFF - (FULL_BIOS_IMAGE_SIZE) + 1)

#define FLASH_BIOS_BASE        (0xFFFFFFFF - (FLASH_SIZE) + 1)

EFI_GUID                     gAmiBiosGuardCommunicationGuid = AMI_BIOSGUARD_COMMUNICATION_GUID;

//Global Buffers used for SMM Communication 
UINT8                        *gBGCommunicateBuffer = NULL;
UINTN                        gBGCommunicateBufferSize;

#define BGRECOVERY_FORM_SET_GUID \
    { 0x80e1202e, 0x2697, 0x4264, { 0x9c, 0xc9, 0x80, 0x76, 0x2c, 0x3e, 0x58, 0x63 }}


#pragma pack(push, 1)
typedef struct {
        UINT8 UserOverride;                 //!< User override flag
        UINT8 VerificationStatus;           //!< Recovery capsule verification status
        UINT8 VerificationError;            //!< Recovery capsule verification error flag
        UINT8 UpdateNv;                     //!< Update NVRAM flag
        UINT8 UpdateBb;                     //!< Update boot block flag
        UINT8 UpdateMain;                   //!< Update main block flag
        UINT8 PartialUpdateAllowed;         //!< Enable/Disable partial update
} BGAUTOFLASH;

#pragma pack(pop)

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

extern FLASH_AREA_EX *BlocksToUpdate;

typedef struct {
    UINT64    BiosGuardMemAddress;
    UINT32    BiosGuardMemSize;
    UINT16    BiosGuardIoTrapAddress;
    UINT64    BgupCertificate;
} BIOS_GUARD_INFO;

//----------------------------------------------------------------------------
// Local Variables
EFI_GUID                           gAmiBiosGuardNvsAreaProtocolGuid = AMI_BIOS_GUARD_NVS_AREA_PROTOCOL_GUID;
EFI_PHYSICAL_ADDRESS               gBiosGuardRecoveryImage = 0;
AMI_BIOS_GUARD_NVS_AREA_PROTOCOL   *AmiBiosGuardNvsProtocol;
BIOS_GUARD_INFO                    BiosGuardInfo = {0,0,0,0};

BIOS_GUARD_DESC_INFO gBiosGuardRecoveryMap[AmiBiosGuardMapSize] = {0};
UINT8                gBlockTypeData[AmiBiosGuardBlockTypeSize]={0};

UINT32  	FlashAddressBase = FLASH_DEVICE_BASE;
//----------------------------------------------------------------------------
// Function Definitions

/**
 * 
    Transfer the BiosGuard status to runtime phase.

    @param  

    @retval None

**/
EFI_STATUS
GetBGDataFromSmm ()
{

    EFI_STATUS                      SmmStatus = EFI_SUCCESS;
    EFI_SMM_COMMUNICATION_PROTOCOL  *SmmCommunication;
    EFI_SMM_COMMUNICATE_HEADER      *CommHeader;
    UINT64                          RetStatus = EFI_SUCCESS; 
    
    gBGCommunicateBufferSize = sizeof(EFI_GUID) + sizeof(UINTN) + sizeof(UINT64);
    gBS->SetMem( gBGCommunicateBuffer, gBGCommunicateBufferSize, 0 );
    
    // Get needed resource
    SmmStatus = gBS->LocateProtocol (
                    &gEfiSmmCommunicationProtocolGuid,
                    NULL,
                    (VOID **)&SmmCommunication
                    );
    if (EFI_ERROR (SmmStatus)) {
        return EFI_SUCCESS;
    }

    CommHeader = (EFI_SMM_COMMUNICATE_HEADER *)gBGCommunicateBuffer;
    gBS->CopyMem (&CommHeader->HeaderGuid, &gAmiBiosGuardCommunicationGuid, sizeof(gAmiBiosGuardCommunicationGuid));
    CommHeader->MessageLength = sizeof(UINT64);
    
    SmmStatus = SmmCommunication->Communicate (
                                 SmmCommunication,
                                 gBGCommunicateBuffer,
                                 &gBGCommunicateBufferSize
                                 );
    if (!EFI_ERROR(SmmStatus)) {
        RetStatus = *(UINT64*)CommHeader->Data;
        if ((UINT32)RetStatus == 0)
            return EFI_SUCCESS;
        else
            return EFI_DEVICE_ERROR;
    }

    return EFI_SUCCESS;
}

/** 
    This is BiosGuardFlashProgram will trigger the SMI to let BiosGuard to update flash part.

    @param Block
    @param BlockNumber

    @retval EFI_STATUS
**/
EFI_STATUS
BiosGuardFlashProgram(
    IN FLASH_AREA_EX *Block,
    IN UINTN BlockNumber
)
{
    UINT32           i, BlockAddress, Source, BiosGuardDataLength;
    BGUP_HEADER      *BgupHdr;
    UINT64           RetStatus = EFI_SUCCESS;
    EFI_BOOT_MODE    BootMode;

    DEBUG((DEBUG_INFO, "BiosGuardFlashProgram(%x)\n", Block->BlockAddress));

    for (i = 0; gBiosGuardRecoveryMap[i].Name != NULL; i++) {

        // if (gBiosGuardRecoveryMap[i].Type != AmiBiosGuardType1) continue;
        if ((UINT32)(UINTN)Block->RomFileOffset != gBiosGuardRecoveryMap[i].BlockAddress) continue;
        DEBUG((DEBUG_INFO, " Start prograimeg FV :%a\n",gBiosGuardRecoveryMap[i].Name));

        GetBiosGuardBlockAddress (gBiosGuardRecoveryImage, FlashAddressBase, gBiosGuardRecoveryMap[i].BlockIndex + (UINT8)BlockNumber, gBlockTypeData, (UINT32*)&BlockAddress, (UINT32*)&Source);
        BgupHdr = (BGUP_HEADER*)(UINTN)Source;
        BiosGuardDataLength = BgupHdr->ScriptSectionSize + BgupHdr->DataSectionSize + sizeof(BGUP_HEADER);

        //
        // Moved ScriptSection and DataSection to BiosGuard memory.
        //
        gBS->CopyMem((VOID*)BiosGuardInfo.BiosGuardMemAddress, (VOID*)(UINTN)Source, BiosGuardDataLength);

        //
        // Moved Certificate Section to BiosGuard Certificate memory.
        //
        gBS->CopyMem((VOID*)BiosGuardInfo.BgupCertificate, (VOID*)(UINTN)(Source + BiosGuardDataLength), BIOSGUARD_PACKAGE_CERT);

        //
        // Trigger BiosGuard update.
        //
        IoWrite8 (BiosGuardInfo.BiosGuardIoTrapAddress, 0);

        //
        // Check BiosGuard status.
        //
        BootMode = GetBootModeHob ();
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
        RetStatus = GetBGDataFromSmm ();
    }
    return RetStatus;

}

/** 
    This is BiosGuardRecoveryBeforeFlash.

    @param VOID

    @retval VOID
**/
VOID
BiosGuardRecoveryBeforeFlash (
    VOID
)
{
    UINT8                             i, j;
    EFI_STATUS                        Status;
    EFI_GUID                          AmiBiosGuardRecoveryImageHobGuid = AMI_BIOSGUARD_RECOVERY_IMAGE_HOB_GUID;
    UINT32                            AmiBiosStartRomAddress = 0;
    RECOVERY_IMAGE_HOB                *RecoveryHob = NULL;
    EFI_HOB_HANDOFF_INFO_TABLE        *HobList = NULL;
    UINT32                            Index;
    UINT8                             InProtect;
    SFAM_DATA                         AmiSfamOemData[] = { 
                                                        BIOS_GUARD_SFAM_MAP
                                                        AMI_BIOS_GUARD_SFAM_OEM_1, 
                                                        AMI_BIOS_GUARD_SFAM_OEM_2, 
                                                        AMI_BIOS_GUARD_SFAM_OEM_3, 
                                                        AMI_BIOS_GUARD_SFAM_OEM_4,
                                                        {0xffffffff, 0xffffffff} };
    BGAUTOFLASH                         FlashUpdateControl;
    UINTN                               Size = sizeof(FlashUpdateControl);
    EFI_GUID                            gAmiRecoveryFormsetGuid = BGRECOVERY_FORM_SET_GUID;

    if (!AmiGetBiosGuard()){
        //
        // BIOS Guard is disabled or not supported
        //
        DEBUG ((DEBUG_INFO, "BiosGuardRecoveryWorker.c : BIOS Guard is disabled or not supported\n"));
        return;
    }

    FlashUpdateControl.PartialUpdateAllowed = 0; // Provide the default vale to False.
    Status = gRT->GetVariable(L"Setup", &gAmiRecoveryFormsetGuid, NULL, &Size, &FlashUpdateControl);
    DEBUG((DEBUG_INFO,"Get Var FlashUpdateControl:%r\n",Status));
    if (Status == EFI_SUCCESS)
        DEBUG((DEBUG_INFO,"FlashUpdateControl.PartialUpdateAllowed:%x\n",FlashUpdateControl.PartialUpdateAllowed));

    // HobList = GetEfiConfigurationTable(pST, &gEfiHobListGuid);
    HobList = NULL;
    ///
    /// Get the start of the HOBs.
    ///
    Status = EfiGetSystemConfigurationTable (&gEfiHobListGuid, (VOID **)&HobList);
    ASSERT_EFI_ERROR (Status);
    if (EFI_ERROR (Status)) {
        return ;
    }

//     //
//     // Get BiosGuard Image from BiosGuard HOB
//     //
//     Status = FindNextHobByGuid(&AmiBiosGuardRecoveryImageHobGuid, (VOID **)&HobList);
//     if( EFI_ERROR(Status) ) {
// //        ASSERT_EFI_ERROR (Status);
//         return;
//     }
    RecoveryHob = GetNextGuidHob (&AmiBiosGuardRecoveryImageHobGuid, HobList);
    if (RecoveryHob == NULL) {
        return ;
    }

    gBiosGuardRecoveryImage = RecoveryHob->Address;
    switch (*(UINT8*)(gBiosGuardRecoveryImage + 0x10)) {
        case BiosGuardUpdateImageFull:
            DEBUG ((DEBUG_INFO, "BiosGuardRecoveryWorker.c : Use the Full IFWI recovery image found!.\n"));
            AmiBiosStartRomAddress = AmiGetBiosGuardStartAddress();
            break;
        case BiosGuardUpdateImageBios:
            DEBUG ((DEBUG_INFO, "BiosGuardRecoveryWorker.c : Bios only recovery image found!.\n"));
            FlashAddressBase = FLASH_BIOS_BASE;
            break;
        case BiosGuardUpdateImageBiosMe:
            DEBUG ((DEBUG_INFO, "BiosGuardRecoveryWorker.c : Bios + ME recovery image found!.\n"));
            FlashAddressBase = FLASH_BIOS_BASE;
            break;
        case BiosGuardUpdateImageBiosMeEc:
            DEBUG ((DEBUG_INFO, "BiosGuardRecoveryWorker.c : Bios + ME + EC recovery image found!.\n"));
            FlashAddressBase = FLASH_BIOS_BASE;
            break;
        case BiosGuardUpdateImageBiosEc:
            DEBUG ((DEBUG_INFO, "BiosGuardRecoveryWorker.c : Bios + EC recovery image found!.\n"));
            FlashAddressBase = FLASH_BIOS_BASE;
            break;
        default:
            //
            // For backward compatible will remove in future
            //
            DEBUG ((DEBUG_ERROR, "Capsuletype not match, Change use the detece the HobImage size.\n"));
            //EIP429536 >>
            if (RecoveryHob->ImageSize == BIOSGUARD_MEUD_BIOS_SIZE){
                FlashAddressBase = FLASH_BIOS_BASE;
            }
            //EIP429536 <<
            if (RecoveryHob->ImageSize == BIOSGUARD_RECOVERY_IMAGE_SIZE){
                AmiBiosStartRomAddress = AmiGetBiosGuardStartAddress();
            }
            #if defined (BIOS_GUARD_MEUD_SUPPORT) && (BIOS_GUARD_MEUD_SUPPORT == 1)
            if (RecoveryHob->ImageSize == (BIOSGUARD_MEUD_BIOS_SIZE + FV_MEFW_CAPSULE_SIZE)) {
                FlashAddressBase = FLASH_BIOS_BASE;
            }
            #if defined (BIOS_GUARD_ECFW_UPDATE_SUPPORT) && (BIOS_GUARD_ECFW_UPDATE_SUPPORT == 1)
            if (RecoveryHob->ImageSize == (BIOSGUARD_MEUD_BIOS_SIZE + FV_MEFW_CAPSULE_SIZE + EC_FIRMWARE_BIN_SIZE)) {
                FlashAddressBase = FLASH_BIOS_BASE;
            }
            #endif
            #endif
            #if defined (BIOS_GUARD_ECFW_UPDATE_SUPPORT) && (BIOS_GUARD_ECFW_UPDATE_SUPPORT == 1)
            if (RecoveryHob->ImageSize == (BIOSGUARD_MEUD_BIOS_SIZE + EC_FIRMWARE_BIN_SIZE)) {
                FlashAddressBase = FLASH_BIOS_BASE;
            }    
            #endif
            break;
    }
    //
    // Initialize BiosGuard Variables
    //
    Status = CreatetheBiosGuardMap(gBiosGuardRecoveryImage, FlashAddressBase, gBiosGuardRecoveryMap, gBlockTypeData, AmiBiosStartRomAddress);
    if( EFI_ERROR(Status) ) {
        ASSERT_EFI_ERROR (Status);
        return;
    }

    //
    // Get AMI BiosGuard Global NVA Area from BiosGuard protocol.
    //
    Status = gBS->LocateProtocol (&gAmiBiosGuardNvsAreaProtocolGuid, NULL, (VOID **)&AmiBiosGuardNvsProtocol);
    if( EFI_ERROR(Status) ) {
        ASSERT_EFI_ERROR (Status);
        return ;
    }

    //
    // Init BiosGuard relating variables.
    //
    BiosGuardInfo.BiosGuardMemAddress = AmiBiosGuardNvsProtocol->Area->AmiBiosGuardMemAddress;
    BiosGuardInfo.BiosGuardMemSize = AmiBiosGuardNvsProtocol->Area->AmiBiosGuardMemSize << 20;
    BiosGuardInfo.BiosGuardIoTrapAddress = AmiBiosGuardNvsProtocol->Area->AmiBiosGuardIoTrapAddress;
    BiosGuardInfo.BgupCertificate = BiosGuardInfo.BiosGuardMemAddress + BiosGuardInfo.BiosGuardMemSize - BGUPC_MEMORY_OFFSET;

    //
    // Update BiosGuard Block to BlockToUpdate structure.
    //
    DEBUG ((DEBUG_INFO, "\n########### Update the BiosGuard Block to BlockToUpdate ###########\n"));
    for(i = 0; BlocksToUpdate[i].Type != FvTypeMax; i++) {
        DEBUG ((DEBUG_INFO, "\nBlocksToUpdate[%d].BlockAddress = %X \n",i,  BlocksToUpdate[i].BlockAddress));
        DEBUG ((DEBUG_INFO, "BlocksToUpdate[%d].RomFileOffset = %X \n",i,  BlocksToUpdate[i].RomFileOffset));
        DEBUG ((DEBUG_INFO, "BlocksToUpdate[%d].Type = %X \n", i, BlocksToUpdate[i].Type));
        DEBUG ((DEBUG_INFO, "BlocksToUpdate[%d].Update = %X \n", i, BlocksToUpdate[i].Update));
        if (BlocksToUpdate[i].Update == FALSE)
            continue;
        InProtect = 0;
        // Check the RomFileOffset if not in Protect range.
        // If PartialUpdateAllowed == False that all Block need use BiosGuard Block update.
        if (FlashUpdateControl.PartialUpdateAllowed == TRUE){
            for (Index = 0; AmiSfamOemData[Index].FirstByte != 0xffffffff; Index++) {
                if ( AmiSfamOemData[Index].LastByte != 0 ) {
                    DEBUG((DEBUG_INFO,"FirstByte:%x\n",AmiSfamOemData[Index].FirstByte));
                    DEBUG((DEBUG_INFO,"LastByte:%x\n",AmiSfamOemData[Index].FirstByte + AmiSfamOemData[Index].LastByte -1));
                    if (BlocksToUpdate[i].RomFileOffset >= AmiSfamOemData[Index].FirstByte){
                        if (BlocksToUpdate[i].RomFileOffset < \
                            AmiSfamOemData[Index].FirstByte + AmiSfamOemData[Index].LastByte -1){
                                DEBUG((DEBUG_INFO,"This in protect range.\n"));
                                InProtect = 1;
                        }
                    }
                }
            }
            if (InProtect == 0){
                DEBUG((DEBUG_INFO,"Skip this RomFileOffset :%x not in protect range\n",BlocksToUpdate[i].RomFileOffset));
                continue;
            }
        }

        for (j = 0; gBiosGuardRecoveryMap[j].Name != NULL; j++) {
            // Find BlocksToUpdate by BlockAddress & Type
            //if (gBiosGuardRecoveryMap[j].Type != AmiBiosGuardType1)
            //    continue;
            if ((gBiosGuardRecoveryMap[j].BlockAddress == (UINT32)(UINTN)BlocksToUpdate[i].RomFileOffset)) {
                DEBUG ((DEBUG_INFO, "gBiosGuardRecoveryMap[%d].BlockAddress = %X \n", j,gBiosGuardRecoveryMap[j].BlockAddress));
                DEBUG ((DEBUG_INFO, "gBiosGuardRecoveryMap[%d].Type = %X \n", j , gBiosGuardRecoveryMap[j].Type));
                
                DEBUG ((DEBUG_INFO, "Found.BlockAddress = %X \n", gBiosGuardRecoveryMap[j].BlockAddress));
                DEBUG((DEBUG_INFO, " Found FV name :%a\n",gBiosGuardRecoveryMap[j].Name));
                DEBUG ((DEBUG_INFO, "Update the NumOfBlocks = %X \n", gBiosGuardRecoveryMap[j].NumOfBlocks));
        	
                // Number of BiosGuard Section to be updated.
                BlocksToUpdate[i].Size = gBiosGuardRecoveryMap[j].NumOfBlocks;
                // BiosGuard Section unit is 1
                BlocksToUpdate[i].BlockSize = 1;
                // Redirect AmiFlashProgram to BiosGuardFlashProgram.
                BlocksToUpdate[i].Program = (REFLASH_FUNCTION_EX*)BiosGuardFlashProgram;
            }
        }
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
BiosGuardWorkerLibConstructor (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  )
{
    EFI_STATUS                        Status;

    // InitAmiLib(ImageHandle, SystemTable);
    
    // Buffers Allocated for SMM Communication As new core doesn't allow Buffers which are allocated after EndofDXE.
    // Maximum Size of Buffer allocated for reuse
    gBGCommunicateBufferSize  = sizeof(EFI_GUID) + sizeof(UINTN) + sizeof(UINT64);
    //
    // Allocate Memory for Communication buffer.   
    //
    Status = gBS->AllocatePool( EfiRuntimeServicesData,
                                gBGCommunicateBufferSize,
                                (VOID**)&gBGCommunicateBuffer );
    if (EFI_ERROR(Status)) {
        ASSERT_EFI_ERROR(Status);
    }

    return EFI_SUCCESS;
}
