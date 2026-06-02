//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
/** @file AmiBiosGuardFMPUpdateLib.c


*/

#include <Token.h>
#include <Base.h>
#include <Uefi.h>
#include <Library/BaseLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/UefiLib.h>
#include <Library/IoLib.h>
#include <Library/DebugLib.h>
#include <Library/UefiDriverEntryPoint.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Protocol/SmmSxDispatch2.h>
#include <Protocol/FirmwareManagement.h>
#include <Guid/CapsuleVendor.h>
#include <AmiBiosGuardHeader.h>
#include <Library/HobLib.h>
#include <AmiBiosGuard.h>
#include <BiosGuardNvs.h>
#include <Library/AmiBiosGuardMiscLib.h>
#include <Guid/AmiGlobalVariable.h>
#include <Fid.h>

#define FLASH_DEVICE_BASE        (0xFFFFFFFF - (FULL_BIOS_IMAGE_SIZE) + 1)

#define FLASH_BIOS_BASE        (0xFFFFFFFF - (FLASH_SIZE) + 1)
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

BIOS_GUARD_DESC_INFO gBiosGuardRecoveryMap[AmiBiosGuardMapSize] = {0};
UINT8                gBlockTypeData[AmiBiosGuardBlockTypeSize]={0};
BIOS_GUARD_INFO                    BiosGuardInfo = {0,0,0,0};

UINT32  	FlashAddressBase = FLASH_DEVICE_BASE;

/**    
    This function is use to process Update FMP with BiosGuard bin
    
    @param Image - pointer to BiosGuard bin.
    @param ImageSize - size of the BiosGuard bin.
    @param Progress - option for show progress bar percentage.

    @retval  EFI_SUCCESS - Image is verify pass.
**/
EFI_STATUS
BiosGuardFMPUpdateProcess (
  IN  CONST VOID                                     *Image,
  IN  UINTN                                          ImageSize,
  IN  EFI_FIRMWARE_MANAGEMENT_UPDATE_IMAGE_PROGRESS  Progress
)
{
    UINT8                             i, j;
    EFI_STATUS                        Status;
    EFI_GUID                          AmiBiosGuardRecoveryImageHobGuid = AMI_BIOSGUARD_RECOVERY_IMAGE_HOB_GUID;
    UINT32                            AmiBiosStartRomAddress = 0;
    UINT32                            BlockAddress;
    UINT32                            Source;
    UINT32                            BiosGuardDataLength;
    BGUP_HEADER                       *BgupHdr;
    EFI_HOB_HANDOFF_INFO_TABLE        *HobList = NULL;
    UINT32                            FullBlock = 0;
    UINT32                            percentage = 80;

    if (!AmiGetBiosGuard()){
        //
        // BIOS Guard is disabled or not supported
        //
        DEBUG ((DEBUG_INFO, "AmiBiosGuardFMPUpdateLib.c : BIOS Guard is disabled or not supported\n"));
        return EFI_UNSUPPORTED;
    }
    gBiosGuardRecoveryImage = (EFI_PHYSICAL_ADDRESS)(VOID*)Image;

    switch (*(UINT8*)(gBiosGuardRecoveryImage + 0x10)) {
        case BiosGuardUpdateImageFull:
            DEBUG ((DEBUG_INFO, "AmiBiosGuardFMPUpdateLib.c : Use the Full IFWI recovery image found!.\n"));
            // AmiBiosStartRomAddress = AmiGetBiosGuardStartAddress();
            return EFI_NOT_READY;
        case BiosGuardUpdateImageBios:
            DEBUG ((DEBUG_INFO, "AmiBiosGuardFMPUpdateLib.c : Bios only recovery image found!.\n"));
            FlashAddressBase = FLASH_BIOS_BASE;
            return EFI_NOT_READY;
        case BiosGuardUpdateImageBiosMe:
            DEBUG ((DEBUG_INFO, "AmiBiosGuardFMPUpdateLib.c : Bios + ME recovery image found!.\n"));
            FlashAddressBase = FLASH_BIOS_BASE;
            return EFI_NOT_READY;
        case BiosGuardUpdateImageBiosMeEc:
            DEBUG ((DEBUG_INFO, "AmiBiosGuardFMPUpdateLib.c : Bios + ME + EC recovery image found!.\n"));
            FlashAddressBase = FLASH_BIOS_BASE;
            return EFI_NOT_READY;
        case BiosGuardUpdateImageBiosEc:
            DEBUG ((DEBUG_INFO, "AmiBiosGuardFMPUpdateLib.c : Bios + EC recovery image found!.\n"));
            FlashAddressBase = FLASH_BIOS_BASE;
            return EFI_NOT_READY;
        case BiosGuardUpdateBiosGuardBin:
            DEBUG ((DEBUG_INFO, "AmiBiosGuardFMPUpdateLib.c : BiosGuard Bin image found!.\n"));
            break;
        default:
            DEBUG ((DEBUG_INFO, "AmiBiosGuardFMPUpdateLib.c : not find BiosGuard Type.\n"));
            return EFI_NOT_READY;
    }
    //
    // Initialize BiosGuard Variables
    //
    Status = CreatetheBiosGuardMap(gBiosGuardRecoveryImage, FlashAddressBase, gBiosGuardRecoveryMap, gBlockTypeData, AmiBiosStartRomAddress);
    if( EFI_ERROR(Status) ) {
        ASSERT_EFI_ERROR (Status);
        return Status;
    }

    //
    // Get AMI BiosGuard Global NVA Area from BiosGuard protocol.
    //
    Status = gBS->LocateProtocol (&gAmiBiosGuardNvsAreaProtocolGuid, NULL, (VOID **)&AmiBiosGuardNvsProtocol);
    if( EFI_ERROR(Status) ) {
        ASSERT_EFI_ERROR (Status);
        return Status;
    }
    //
    // Init BiosGuard relating variables.
    //
    BiosGuardInfo.BiosGuardMemAddress = AmiBiosGuardNvsProtocol->Area->AmiBiosGuardMemAddress;
    BiosGuardInfo.BiosGuardMemSize = AmiBiosGuardNvsProtocol->Area->AmiBiosGuardMemSize << 20;
    BiosGuardInfo.BiosGuardIoTrapAddress = AmiBiosGuardNvsProtocol->Area->AmiBiosGuardIoTrapAddress;
    BiosGuardInfo.BgupCertificate = BiosGuardInfo.BiosGuardMemAddress + BiosGuardInfo.BiosGuardMemSize - BGUPC_MEMORY_OFFSET;

    for (i = 0; gBiosGuardRecoveryMap[i].Name != NULL; i++) {
        FullBlock = gBiosGuardRecoveryMap[i].NumOfBlocks + FullBlock;
    }
    percentage= percentage/FullBlock;
    FullBlock = 1;
    DEBUG((DEBUG_INFO,"\n###############################################\n"));
    for (i = 0; gBiosGuardRecoveryMap[i].Name != NULL; i++) {

        DEBUG((DEBUG_INFO, " Start prograimeg FV :%a NumberofBlocks:%x BlockIndex:%x\n",gBiosGuardRecoveryMap[i].Name,gBiosGuardRecoveryMap[i].NumOfBlocks,gBiosGuardRecoveryMap[i].BlockIndex));
        for (j = 0; j < gBiosGuardRecoveryMap[i].NumOfBlocks; j++) {
            DEBUG((DEBUG_INFO,"Block:%x\n",j));

            GetBiosGuardBlockAddress (gBiosGuardRecoveryImage, FlashAddressBase, gBiosGuardRecoveryMap[i].BlockIndex + (UINT8)j, \
                                        gBlockTypeData, (UINT32*)&BlockAddress, (UINT32*)&Source);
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
            // Show the Progress bar percentage 
            // 
            if (Progress != NULL){
                DEBUG((DEBUG_INFO,"Show Progress(%d)\n",(percentage*FullBlock + 10)));
                Progress(percentage*FullBlock + 10);
                FullBlock=FullBlock+1;
            }
            //
            // Check BiosGuard status.
            //
            DEBUG((DEBUG_INFO,"*(UINT32*)BiosGuardInfo.BiosGuardMemAddress:%x\n",*(UINT32*)BiosGuardInfo.BiosGuardMemAddress));
            if (*(UINT32*)BiosGuardInfo.BiosGuardMemAddress != 0) {
                ASSERT_EFI_ERROR (EFI_ACCESS_DENIED);
                Status = EFI_ACCESS_DENIED;
            }else
            {
                Status = EFI_SUCCESS;
            }
        }
    }
    return Status;

}

