//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

#include <Token.h>
#include <Uefi.h>
#include <Base.h>
#include <Library/DebugLib.h>
#include <Library/BaseLib.h>
#include <Library/IoLib.h>
#include <Library/PchInfoLib.h>
// #include <Sb.h>
// #include <MeHeciRegs.h>
#include <OfbdFuncInc.h>
#include <AmiBiosGuard.h>
#include <Library/BaseMemoryLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/PciLib.h>
#include <BiosGuard.h>
#include <Protocol/SmmVariable.h>
#include <Library/AmiBiosGuardMiscLib.h>

// // #define FLASH_DEVICE_BASE        (0xFFFFFFFF - (BIOSGUARD_RECOVERY_IMAGE_SIZE & 0xFFF00000) + 1)
#define FLASH_DEVICE_BASE        (0xFFFFFFFF - (FULL_BIOS_IMAGE_SIZE) + 1)
// #define FLASH_BIOS_BASE        (0xFFFFFFFF - (FLASH_SIZE) + 1)
// #define BIOSGUARD_PACKAGE_CERT   524

// #ifdef PCIEX_BASE_ADDRESS 
// #define ME_PCIE_CFG_ADDRESS(bus, dev, func, reg) \
//             ((UINTN)(PCIEX_BASE_ADDRESS + ((UINT8)(bus) << 20) + \
//             ((UINT8)(dev) << 15) + ((UINT8)(func) << 12) + (reg)))
// #endif

// // extern volatile UINT8   *gSpiBase;
EFI_PHYSICAL_ADDRESS gBiosGuardFwCapsuleBuffer;
UINT32  	FlashAddressBase = FLASH_DEVICE_BASE;

// extern EFI_SMM_VARIABLE_PROTOCOL   *mSmmVariable;
// BOOLEAN CheckRegionWriteAccess2(IN  UINT8   Region);
// extern UINT32 GetHfs(IN  VOID);
// extern VOID WaitForSpiCycleDone(IN  UINT8   HwCycle, IN  UINT8   SwCycle);

// /**
//     Mapping AMI defined region type to EDS defined

//     @param AmiRegDef

//     @retval UINT8

// **/
// UINT8
// RegionMapping(
//     IN  UINT8   AmiRegDef
// )
// {
//     UINT8 EdsRegion;

//     switch( AmiRegDef )
//     {
//         //Mapping old definition to region number
//         case PDR_BLK:
//             EdsRegion = 4;
//         break;

//         case GBE_BLK:
//             EdsRegion = 3;
//         break;

//         case ME_BLK:
//             EdsRegion = 2;
//         break;

//         case ME_OPR_BLK:
//             //This type is only defined for SPS
//             EdsRegion = 0xFF;
//         break;

//         case BIOS_BLK:
//             EdsRegion = 1;
//         break;

//         case DER_BLK:
//             EdsRegion = 5;
//         break;
            
//         case BIOS_2ND_BLK:
//             EdsRegion = 6;
//         break;

//         default:
//             EdsRegion = AmiRegDef;
//         break;
//     }

//     return EdsRegion;
// }

// VOID
// BgFlashRead(    
//     IN  UINT32              Address,
//     OUT UINT8               *Data,
//     IN  UINT32              Length)
// {
//     UINT16  wSpiCmd, i, wMaxRead = Length;
//     WaitForSpiCycleDone (TRUE, TRUE);
//     *(volatile UINT32*)( gSpiBase + 8 ) = Address;
//     // Flash SPI Cycle type 0 generated to "Read"
//     wSpiCmd = BIT0;
//     // BIT[8..13] - update the number of bytes to be read.
//     wSpiCmd += (wMaxRead - 1) << 8;
//     *(volatile UINT16*)( gSpiBase + 4 + 2 ) = wSpiCmd;
//     WaitForSpiCycleDone (TRUE, FALSE);
//     for (i = 0; i < wMaxRead; i++) 
//         *(UINT8*)(Data + i) = *(volatile UINT8*)(gSpiBase + 0x10 + i);

// }

/**
    Read the FLMSTR1 in descriptor for checking write access

    @param Region Region type

    @retval BOOLEAN TRUE region can be written, FALSE region can't be written
**/
// BOOLEAN
// CheckRegionWriteAccess2(
//     IN  UINT8   Region
// )
// {
//     static UINT32   Flmstr1 = 0;
//     UINT32          Value32;
//     UINT8           EdsRegion;
//     UINT8           Shift;
//     //If FDOPSS bit in SPI address is not set, the access is accepted
//     if( ((*(UINT32*)(gSpiBase + 0x04)) & BIT13) == 0 )
//          return TRUE;

//     if( Flmstr1 == 0 )
//     {
//         // UINT8   *Address;
//         //Read FLMAP1 for Fmba
//         // Address = (UINT8*)FLASH_BASE_ADDRESS(0x18);
//         // DEBUG((DEBUG_INFO,"Address:%x \n",Address));
//         BgFlashRead( 0x18, (UINT8*)&Value32, sizeof(UINT32) );

//         //Read FLMSTR1 for write access
//         // Address = (UINT8*)FLASH_BASE_ADDRESS(((Value32 & (0x000000FF)) << 0x04));
//         BgFlashRead( ((Value32 & 0x000000FF) << 0x04), (UINT8*)&Value32, sizeof(UINT32) );
//         Flmstr1 = Value32;
//     }
//     else
//     {
//         //Since the descriptor region may be changed in the update process,
//         //it should read onboard FLMSTR1 only once.
//         Value32 = Flmstr1;
//     }
// #if defined(SPS_MODULE_SUPPORT_ME) && (SPS_MODULE_SUPPORT_ME == 0)
//     //Me region register should be locked, but we will call HMRFPO to unlock
//     //just retur true here.
//     if( Region == ME_BLK )
//         return TRUE;
// #else
//     //If onboard is ME firmware, check the HFSTS
//     if( Region == ME_BLK )
//     {
//         //Get HFSTS
//         Value32 = GetHfs();
//         //bit [16:19]
//         Value32 &= (BIT16 | BIT17 | BIT18 | BIT19);
//         Value32 = Value32 >> 0x10; 
//         switch( Value32 )
//         {
//             case 0x03: //Soft Temporary Disable
//             case 0x04: //SECOVER_JMPR
//             case 0x05: //SECOVER_MEI_MSG
//                 return TRUE;
//             break;

//             default:
//                 return FALSE;
//             break;
//         }
//     }
// #endif

//     EdsRegion = RegionMapping( Region );

//     if( (EdsRegion == 0xFF) || (EdsRegion == MAX_BLK) )
//         return TRUE;
    
//     if( EdsRegion >= 0x0C )
//         Shift = EdsRegion - 0x08; //Region 12 to 15 is bit[4:7]
//     else
//         Shift = EdsRegion + 0x14; //Region 0 to 11 is bit[20:31]
//     return (((Value32 >> Shift) & 0x01) == 0x01) ? TRUE : FALSE;
// }

/**
    Update AmiBiosGuardFlashFlow data.

    @param BIOS_GUARD_DESC_INFO BiosGuardImageMap data.

    @retval VOID

**/
VOID
AmiBiosGuardFlashFlowSetting(
    IN  BIOS_GUARD_DESC_INFO *BiosGuardRecoveryMap,
    IN OUT AMI_BIOS_GUARD_AREA   *pFuncBlock
){
    UINT8           ImageType = 0;
    UINT32          TypeSize = 0;
    UINT32          i = 0;
    UINT32          j = 0;
    UINT8           *FlashFlowData;
    EFI_STATUS      Status = EFI_SUCCESS;
    CHAR16          *HostName;
    UINT32          DefaultStrDataSize2 = 0x20;

    // 
    // BiosGuard ver 22 supported runtime flash sequence order in BiosGuardImage.
    // So can skip this funcation. But for supported old BiosGuard Image.
    // Verify that pFuncBlock->FlashFlowSize, if not 0 that mean Commno BiosGuard
    // Module had get sequence order from Image.
    // If that pFuncBlock->FlashFlowSize is 0, this BiosGaurd image create by Old
    // Modules.
    // 
    if (pFuncBlock->FlashFlowSize != 0){
        // flash sequence order had been update skip this.
        return;
    }

    HostName = (CHAR16*)AllocateZeroPool (DefaultStrDataSize2);
    if (HostName == NULL) {
      DEBUG((DEBUG_ERROR, "Alloc HostName fail.\n"));
      return ;
    }

    for (i = 0; BiosGuardRecoveryMap[i].Name != NULL; i++) {
        DEBUG((DEBUG_INFO,"BiosGuardRecoveryMap[%d].Name:%a .Type = %x\n", i, BiosGuardRecoveryMap[i].Name, BiosGuardRecoveryMap[i].Type));
        AsciiStrToUnicodeStrS(BiosGuardRecoveryMap[i].Name, HostName, DefaultStrDataSize2/sizeof(CHAR16));
        if(!StrCmp(HostName, L"/DESC")){
          DEBUG((DEBUG_ERROR, "Find the /DEC this Full Image\n"));
          ImageType = 1;
        }
        if ((BiosGuardRecoveryMap[i].Type == AmiBiosGuardType0) || \
            (BiosGuardRecoveryMap[i].Type == AmiBiosGuardType2))
            j++;
    }

    TypeSize = i;
    FlashFlowData = (UINT8*)AllocateZeroPool (TypeSize);
    if (FlashFlowData == NULL) {
      DEBUG((DEBUG_ERROR, "Alloc DefaultStrDataSize fail.\n"));
      return ;
    }
    
    if (ImageType == 1){
        // This deal with the Full image update flow.
        for (i = 0; i<j; i++){
            // ME area
            FlashFlowData[i] = i;
        }
        FlashFlowData[17] = i; //1 BIOS_FV_BB1_BACKUP.bin /BB1BACKUP 0x1f80000 0x40000 0x1f80000
        i++;
        FlashFlowData[19] = i; //9 AB_BU.bin /ABU 0x2000000 0xc0000 0x1990000
        i++;
        FlashFlowData[20] = i; //9 FSPS_BU.bin /FSPSU 0x20c0000 0x73000 0x1a50000
        i++;
        FlashFlowData[21] = i; //9 FSPM_BU.bin /FSPMU 0x2133000 0x87000 0x1ac3000
        i++;
        FlashFlowData[22] = i; //9 FSPT_BU.bin /FSPTU 0x21ba000 0x6000 0x1b4a000
        i++;
        FlashFlowData[23] = i; //9 BB_BU.bin /BBU 0x21c0000 0xb0000 0x1b50000
        i++;
        FlashFlowData[15] = i; //1 BIOS_FV_DATA_BACKUP.bin /DATABACKUP 0x1e70000 0x70000 0x1e70000 0x1470000 setts
        i++;
        FlashFlowData[18] = i; //1 BIOS_FV_BB1.bin /BB1 0x1fc0000 0x40000 0x1fc0000
        i++;
        FlashFlowData[10] = i; //1 BIOS_FV_AfterBB.bin /AB 0x1c00000 0xc0000 0x1c00000
        i++;
        FlashFlowData[11] = i; //1 BIOS_FV_FSPS.bin /FSPS 0x1cc0000 0x73000 0x1cc0000
        i++;
        FlashFlowData[12] = i; //1 BIOS_FV_FSP_M.bin /FSPM 0x1d33000 0x87000 0x1d33000
        i++;
        FlashFlowData[13] = i; //1 BIOS_FV_FSP_T.bin /FSPT 0x1dba000 0x6000 0x1dba000
        i++;
        FlashFlowData[14] = i; //1 BIOS_FV_BB.bin /B 0x1dc0000 0xb0000 0x1dc0000
        i++;
        FlashFlowData[16] = i; //1 BIOS_FV_DATA.bin /DATA 0x1ee0000 0xa0000 0x1ee0000 0x14a0000 clearts
        i++;
        FlashFlowData[8] = i; //1 BIOS_FV_MAIN.bin /P 0x1470000 0x3d0000 0x1470000
        i++;
        FlashFlowData[9] = i; //1 BIOS_FV_NETWORK.bin /NETWORK 0x1840000 0x3c0000 0x1840000
        i++;
        FlashFlowData[5] = i; //1 BIOS_FV_NVRAM.bin /N 0x1400000 0x30000 0x1400000
        i++;
        FlashFlowData[6] = i; //1 BIOS_FV_NVRAM_BACKUP.bin /NB 0x1430000 0x30000 0x1430000
        i++;
        FlashFlowData[7] = i; //1 BIOS_FV_OA.bin /OA 0x1460000 0x10000 0x1460000
    }else{  // Only BIOS image
        // This deal with the Bios update flow.
        i = 0;
        FlashFlowData[12] = i; //1 BIOS_FV_BB1_BACKUP.bin /BB1BACKUP 0xb80000 0x40000
        i++;
        FlashFlowData[14] = i; //9 AB_BU.bin /ABU 0xC00000 0xc0000 0x590000
        i++;
        FlashFlowData[15] = i; //9 FSPS_BU.bin /FSPSU 0xcc0000 0x73000 0x650000
        i++;
        FlashFlowData[16] = i; //9 FSPM_BU.bin /FSPMU 0xd33000 0x87000 0x6c3000
        i++;
        FlashFlowData[17] = i; //9 FSPT_BU.bin /FSPTU 0xdba000 0x6000 0x74a000
        i++;
        FlashFlowData[18] = i; //9 BB_BU.bin /BBU 0xdc0000 0xb0000 0x750000            
        i++;
        FlashFlowData[10] = i; //1 BIOS_FV_DATA_BACKUP.bin /DATABACKUP 0xa70000 0x70000 0xa70000 0x70000 setts
        i++;
        FlashFlowData[13] = i; //1 BIOS_FV_BB1.bin /BB1 0xbc0000 0x40000
        i++;
        FlashFlowData[5] = i; //1 BIOS_FV_AfterBB.bin /AB 0x800000 0xc0000
        i++;
        FlashFlowData[6] = i; //1 BIOS_FV_FSPS.bin /FSPS 0x8c0000 0x73000
        i++;
        FlashFlowData[7] = i; //1 BIOS_FV_FSP_M.bin /FSPM 0x933000 0x87000
        i++;
        FlashFlowData[8] = i; //1 BIOS_FV_FSP_T.bin /FSPT 0x9ba000 0x6000
        i++;
        FlashFlowData[9] = i; //1 BIOS_FV_BB.bin /B 0x9c0000 0xb0000
        i++;
        FlashFlowData[11] = i; //1 BIOS_FV_DATA.bin /DATA 0xae0000 0xa0000 0xae0000 0xa0000 clearts
        i++;
        FlashFlowData[3] = i; //1 BIOS_FV_MAIN.bin /P 0x70000 0x3d0000
        i++;
        FlashFlowData[4] = i; //1 BIOS_FV_NETWORK.bin /NETWORK 0x440000 0x3c0000
        i++;
        FlashFlowData[0] = i; //1 BIOS_FV_NVRAM.bin /N 0x0 0x30000
        i++;
        FlashFlowData[1] = i; //1 BIOS_FV_NVRAM_BACKUP.bin /NB 0x30000 0x30000
        i++;
        FlashFlowData[2] = i; //1 BIOS_FV_OA.bin /OA 0x60000 0x10000
    }
    
    for (j = 0; j < i; j++) {
        DEBUG((DEBUG_INFO,"FlashFlowData[%d] = %d\n", j, FlashFlowData[j]));
    }

    DEBUG((DEBUG_INFO,"sizeof (UINT8):%x \n",sizeof (UINT8)));
    DEBUG((DEBUG_INFO,"sizeof(FlashFlowData):%x \n",TypeSize));

    //
    // New tool use SMM buffer get the Flash flow
    //
    pFuncBlock->FlashFlowSize = TypeSize;
    CopyMem ((UINT8*)&pFuncBlock->FlashFlowData[0] , FlashFlowData, TypeSize);
    return;
}


/**
    Update AmiBiosGuardFVSkipSetting data.

    @param BIOS_GUARD_DESC_INFO BiosGuardImageMap data.

    @retval VOID

**/
VOID
AmiBiosGuardFVSkipSetting(
    IN  BIOS_GUARD_DESC_INFO *BiosGuardRecoveryMap,
    IN OUT AMI_BIOS_GUARD_AREA   *pFuncBlock
){
    EFI_STATUS      Status = EFI_SUCCESS;
    CHAR16          *HostName;
    UINT32          DefaultStrDataSize2 = 0x20;
    UINT32          DefaultStrDataSize = 0x200;
    UINT32          i = 0;
    CHAR16          *StringData;

    //Setup variable
    StringData = (CHAR16*)AllocateZeroPool (DefaultStrDataSize);
    if (StringData == NULL) {
      DEBUG((DEBUG_ERROR, "Alloc DefaultStrDataSize fail.\n"));
      return ;
    }

    HostName = (CHAR16*)AllocateZeroPool (DefaultStrDataSize2);
    if (HostName == NULL) {
      DEBUG((DEBUG_ERROR, "Alloc HostName fail.\n"));
      return ;
    }
    
    for (i = 0; BiosGuardRecoveryMap[i].Name != NULL; i++) {
        DEBUG((DEBUG_INFO,"BiosGuardRecoveryMap[i].Name:%a \n",BiosGuardRecoveryMap[i].Name));
        AsciiStrToUnicodeStrS(BiosGuardRecoveryMap[i].Name, HostName, DefaultStrDataSize2/sizeof(CHAR16));

        //
        // Sample code for skip NVAM and NVRAM_BACK.
		// Porting require.
        //        
        if(!StrCmp(HostName, L"/N")) {
            Status = StrCatS(StringData, DefaultStrDataSize, HostName);
            Status = StrCatS(StringData, DefaultStrDataSize, L":");
        }
        if(!StrCmp(HostName, L"/NB")) {
            Status = StrCatS(StringData, DefaultStrDataSize, HostName);
            Status = StrCatS(StringData, DefaultStrDataSize, L":");
        }

        ZeroMem (HostName, DefaultStrDataSize2);
        if (Status != EFI_SUCCESS) {
            //
            // Look that size had over the DefaultStr data. Skip the SetVariable AMIBiosGuardNonBiosArea
            //
            break;
        }
    }
    
	if(Status == EFI_SUCCESS){
        //
        // New tool use SMM buffer get the FV skip list
        //
        pFuncBlock->FVSkipListSize = (UINT32)(2*(StrLen(StringData)));
        CopyMem ((UINT8*)&pFuncBlock->FVSkipListData[0] , StringData, 2*(StrLen(StringData)));
	}

    FreePool(StringData);
    FreePool(HostName);

    return;
}

VOID UpdateFlashRegionAccess(
    IN EFI_PHYSICAL_ADDRESS Address,
    IN OUT AMI_BIOS_GUARD_AREA   *pFuncBlock)
{
    EFI_STATUS      Status = EFI_SUCCESS;
    BIOS_GUARD_DESC_INFO BiosGuardRecoveryMap[AmiBiosGuardMapSize]={0};
    UINT8                BlockTypeData[AmiBiosGuardBlockTypeSize]={0};

    gBiosGuardFwCapsuleBuffer = Address;

    DEBUG((DEBUG_INFO,"UpdateFlashRegionAccess\n"));
    Status = CreatetheBiosGuardMap(gBiosGuardFwCapsuleBuffer, FlashAddressBase, BiosGuardRecoveryMap, BlockTypeData, 0x0);
    if (EFI_ERROR(Status)) {
        DEBUG((DEBUG_INFO,"UpdateFlashRegionAccess Error - CreateBiosGuardMap \n"));
        return;
    }
    DEBUG((DEBUG_INFO,"CreatetheBiosGuardMap OK \n"));

    //
    // Runtime Flash override Flash flow by setting var.
    //
    AmiBiosGuardFlashFlowSetting((BIOS_GUARD_DESC_INFO*)BiosGuardRecoveryMap, pFuncBlock);

    //
    // Runtime Flash override FV setting, skip the FVs.
    //
    // AmiBiosGuardFVSkipSetting((BIOS_GUARD_DESC_INFO*)BiosGuardRecoveryMap, pFuncBlock);

}

