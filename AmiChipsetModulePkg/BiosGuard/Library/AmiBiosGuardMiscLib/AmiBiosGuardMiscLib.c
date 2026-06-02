//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmiBiosGuardMiscLib.c


*/

#include <Token.h>
#include <Uefi.h>
#include <Base.h>
#include <Uefi/UefiBaseType.h>
#include <Uefi/UefiSpec.h>
#include <Uefi/UefiMultiPhase.h>
#include <Pi/PiMultiPhase.h>

#include <Library/BaseMemoryLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/HobLib.h>
#include <Library/DebugLib.h>
#include <Library/MmPciLib.h>
#include <Library/IoLib.h>
#include <Library/PciSegmentLib.h>
#include <Library/BaseLib.h>
#include <BiosGuard.h>
#include <CpuRegs.h>
#include <Ppi/SiPolicy.h>
#include <AmiBiosGuard.h>
#include <Sb.h>
#include <Register/PchRegs.h>
#include <Register/CommonMsr.h>
#include <Register/RklMsr.h>
#include <Library/AmiBiosGuardMiscLib.h>
#include <PchBdfAssignment.h>

// #define BG_FLASH_DEVICE_BASE        (0xFFFFFFFF - (BIOSGUARD_RECOVERY_IMAGE_SIZE & 0xFFF00000) + 1)
#define BG_FLASH_DEVICE_BASE        (0xFFFFFFFF - (FULL_BIOS_IMAGE_SIZE) + 1)
#define BG_FLASH_BIOS_BASE        (0xFFFFFFFF - (FLASH_SIZE) + 1)

UINT32  	BiosGuardFlashAddressBase = BG_FLASH_DEVICE_BASE;

/**
    This is StringLength.

    @param string

    @retval UINT32
**/

UINT32
StringLengthAd (
    UINT8 *string
)
{
    UINT32 length = 0;

    while(*(UINT16*)string != 0xa0d) {
        string++;
        length++;
    };
    return length + 2;
}

/**
    This is StringLength.

    @param string

    @retval UINT32
**/

UINT32
StringLength20 (
    UINT8 *string
)
{
    UINT32 length = 0;

    while(*(UINT8*)string != 0x20) {
        string++;
        length++;
    };
    return length + 1;
}

/**
    This function is used for return the IFWI image get the BIOS start offset.
    @param VOID
    @retval UINT32 - Bios start offset.
**/
UINT32
AmiGetBiosGuardStartAddress()
{
    UINT32            PchSpiBase;

    PchSpiBase = PciSegmentRead32 (PCI_SEGMENT_LIB_ADDRESS (
                                     DEFAULT_PCI_SEGMENT_NUMBER_PCH,
                                     DEFAULT_PCI_BUS_NUMBER_PCH,
                                     PCI_DEVICE_NUMBER_PCH_SPI,
                                     PCI_FUNCTION_NUMBER_PCH_SPI,
                                     R_SPI_CFG_BAR0
                                     ));
    PchSpiBase &= ~(B_SPI_CFG_BAR0_MASK);
    ASSERT (PchSpiBase != 0);

    if (PchSpiBase != 0) {
        return (UINT32) LShiftU64 ((*(UINT16*)(UINTN) PchSpiBase), 12);
    }
    return 0;
}

/**
    This function is used pass to BiosGuard FRC code ref.
    @param VOID
    @retval UINT32
**/
UINT32
AmiPassBiosGuardSerivceOffsetAddr()
{

    // Dependent on FRC design code struct.
    // Please check the BiosGuard service code BiosGuardProtocolConstructor function code.
    // If had impleneted code as like below.
    // BiosGuardInstance->BiosOffset  = (UINT32) LShiftU64 ((*(UINT16*)(UINTN) SpiBaseAddress), 12);
    // Then Please return this function "AmiPassBiosGuardSerivceOffsetAddr" to 0.
    return AmiGetBiosGuardStartAddress();
}

/**
    This function is used to check the MSR for get the CPU BiosGuard enable bit.
    @param VOID
    @retval BOOLEAN
**/
BOOLEAN
AmiGetBiosGuard()
{
    RKL_MSR_PLATFORM_INFO_REGISTER      MsrValue;
    MSR_PLAT_FRMW_PROT_CTRL_REGISTER    PlatFrmwProtCtrl;
    
    MsrValue.Uint64 = AsmReadMsr64 (RKL_MSR_PLATFORM_INFO);
    PlatFrmwProtCtrl.Uint64 = AsmReadMsr64 (MSR_PLAT_FRMW_PROT_CTRL);
    if ( !((MsrValue.Bits.PfatEnable) && PlatFrmwProtCtrl.Bits.PfatEnable) ) {
        DEBUG ((DEBUG_INFO, "BIOS Guard is disabled or not supported \n"));
        return FALSE;
    }
    return TRUE;
}

/**
    This is GetBiosGuardBlockAddress.
    @param BiosGuardRecoveryImage
    @param BlockIndex
    @param *BlockTypeData
    @param *BlockAddress
    @param *Source

    @retval EFI_STATUS
**/
EFI_STATUS
GetBiosGuardBlockAddress (
    IN  EFI_PHYSICAL_ADDRESS BiosGuardRecoveryImage,
    IN  UINT32               BgAddressBase,
    IN  UINT8   BlockIndex,
    IN  UINT8   *BlockTypeData,
    OUT UINT32  *BlockAddress,
    OUT UINT32  *Source
)
{
    BGUP_HEADER             *BgupHdr;
    UINT8                   *BiosGuardImage;
    UINT32                  i = 0, j =0, Index = 0;

    BiosGuardImage = (UINT8*)(UINTN)(BiosGuardRecoveryImage + *(UINT32*)(UINTN)BiosGuardRecoveryImage);
    BgupHdr = (BGUP_HEADER*)BiosGuardImage;
    do {
        if ( BlockIndex == Index ) {
            *Source = (UINT32)((UINTN)BiosGuardImage + i);
            *BlockAddress = (BgAddressBase + j);
            return EFI_SUCCESS;
        }
        // Skip ScriptSection and BGUP Header
        i += (BgupHdr->ScriptSectionSize + sizeof(BGUP_HEADER));
        // Pointer to next BGUP block.
        i += (BgupHdr->DataSectionSize + BIOSGUARD_PACKAGE_CERT);
        // if(BlockTypeData[Index] != AmiBiosGuardType9)
            j += BgupHdr->DataSectionSize;
        BgupHdr = (BGUP_HEADER*)(BiosGuardImage + i);
        Index++;
    } while (i < BIOSGUARD_RECOVERY_IMAGE_SIZE);

    return EFI_NOT_FOUND;
}

/**
    This is CreatetheBiosGuardMap.

    @param OriBiosGuardImageAddr
    @param *BiosGuardRecoveryMap
    @param *BlockTypeData

    @retval EFI_STATUS
**/
EFI_STATUS
CreatetheBiosGuardMap (
    IN EFI_PHYSICAL_ADDRESS OriBiosGuardImageAddr,
    IN UINT32  	            BgAddressBase,
    IN BIOS_GUARD_DESC_INFO *BiosGuardRecoveryMap,
    IN UINT8                *BlockTypeData,
    IN UINT32               Offset
)
{
    UINT8       AmiBiosGuardSign[] = "_AMIPFAT", *RecoveryRomAddress = (UINT8*)(UINTN)OriBiosGuardImageAddr;
    UINT32      i, j, AmiBiosGuardHeaderLength, Index, Source;
    UINT32      BiosGuardBiosStartRomAddress = 0;
    UINT32      leng;
    UINT32      k;
    UINT32      bindex = 0;
    VOID        *TempBuffer = NULL;

    BiosGuardBiosStartRomAddress = AmiGetBiosGuardStartAddress();

    BiosGuardBiosStartRomAddress = 0xFFFFFFFF - FULL_BIOS_IMAGE_SIZE + BiosGuardBiosStartRomAddress;
    DEBUG((DEBUG_INFO, "BiosGuardBiosStartRomAddress = %x\n", BiosGuardBiosStartRomAddress));

    //
    // Verify AMI BIOS GUARD Header.
    //
    if (CompareMem (RecoveryRomAddress + 8, AmiBiosGuardSign, 8)) return EFI_INVALID_PARAMETER;
    AmiBiosGuardHeaderLength = *(UINT32*)RecoveryRomAddress;
    //
    // Search Description Strings in AMI BiosGuard Header
    //
    for (j = (StringLengthAd(RecoveryRomAddress + sizeof(UINT32)) + sizeof(UINT32)), i = 0, Index = 0;
        j < AmiBiosGuardHeaderLength;i++) {
#if BIOS_GUARD_DEBUG_MODE
        // if (j == StringLength(RecoveryRomAddress + sizeof(UINT32))){
            DEBUG ((DEBUG_INFO, "Current data = %X ", *(RecoveryRomAddress + j) ));
            DEBUG ((DEBUG_INFO, "Offset = %X ", j ));
            DEBUG ((DEBUG_INFO, "i = %X ", i ));
            // DEBUG ((DEBUG_INFO, "Name = %a ", BiosGuardRecoveryMap[i].Name ));
        // }
#endif

        // skip the Type for the FV, should be 0=ME, 1=BIOS, 2=EC
        // 30 20    Type for the FV.
        // 2F 44 45 53 43 20  sample /DESC <== below j should be here (j + 2)
        // 31 20    Blocknumber sample : 1
        // 3B 44 65 73 63 72 69 70 74 6F 72 52 65 67 69 6F 6E 2E 62 69 6E 0D 0A
        // ;DescriptorRegion.bin
        BiosGuardRecoveryMap[i].Type = (UINT8)AsciiStrDecimalToUintn((char*)(RecoveryRomAddress + j));
        DEBUG ((DEBUG_INFO, "\n BiosGuardRecoveryMap[%d].Type = %X ", i, BiosGuardRecoveryMap[i].Type));
        j = j + 2;
        leng = StringLength20(RecoveryRomAddress + j);

        TempBuffer = (VOID*)AllocateZeroPool (leng);
        if (TempBuffer != NULL){
            CopyMem(TempBuffer, (VOID*)(RecoveryRomAddress + j), (leng - 1));
            BiosGuardRecoveryMap[i].Name = TempBuffer;
            DEBUG ((DEBUG_INFO, "Name = %a ", BiosGuardRecoveryMap[i].Name ));
        }

        // Skip space char.
        // 32 20 30 20    Type for the FV.
        // 2F 45 43 20 20 sample /EC skip the 2 0x20 find
        // 31 20 Blocknumber sample : 1       <== Below j should be here
        // 3B 45 43 52 65 67 69 6F 6E 2E 62 69 6E 0D 0A
        // ;ECRegion.bin
        for (j += (UINT32)leng; *(RecoveryRomAddress + j) == 0x20; j++);
#if BIOS_GUARD_DEBUG_MODE
            DEBUG ((DEBUG_INFO, "\n*Final = %X  Index=%x\n", *(RecoveryRomAddress + j), Index ));
#endif

        // Record each block information.
        BiosGuardRecoveryMap[i].BlockIndex = (UINT8)Index;
        BiosGuardRecoveryMap[i].NumOfBlocks = (UINT8)AsciiStrDecimalToUintn((char*)(RecoveryRomAddress + j));

        for (k = 0; k<BiosGuardRecoveryMap[i].NumOfBlocks;k++){
            BlockTypeData[bindex] = BiosGuardRecoveryMap[i].Type;
            bindex++;
        }
#if BIOS_GUARD_DEBUG_MODE
        DEBUG ((DEBUG_INFO, "BiosGuardRecoveryMap[%d].NumOfBlocks = %d \n", i , BiosGuardRecoveryMap[i].NumOfBlocks));
#endif
        GetBiosGuardBlockAddress ((EFI_PHYSICAL_ADDRESS)OriBiosGuardImageAddr, BgAddressBase, (UINT8)Index, BlockTypeData ,(UINT32*)&BiosGuardRecoveryMap[i].BlockAddress, (UINT32*)&Source);
        BiosGuardRecoveryMap[i].BlockAddress = BiosGuardRecoveryMap[i].BlockAddress - BgAddressBase;
        //
        // usuall offset should be zero.
        // When get 32MB image that offset need to update to get BIOSBLOCK offset value.
        //
        if (BiosGuardRecoveryMap[i].BlockAddress >= Offset)
            BiosGuardRecoveryMap[i].BlockAddress = BiosGuardRecoveryMap[i].BlockAddress - Offset;
        // if ((BiosGuardRecoveryMap[i].BlockAddress > BiosGuardBiosStartRomAddress) && (BiosGuardFlashAddressBase < BiosGuardBiosStartRomAddress)) {
        //    DEBUG ((DEBUG_INFO, "ORG BiosGuardRecoveryMap[%d].BlockAddress = %X \n", i , BiosGuardRecoveryMap[i].BlockAddress));
        //     BiosGuardRecoveryMap[i].BlockAddress = BG_FLASH_BIOS_BASE + (BiosGuardRecoveryMap[i].BlockAddress - BiosGuardBiosStartRomAddress - 1);
        // }
#if BIOS_GUARD_DEBUG_MODE
        // DEBUG ((DEBUG_INFO, "Index = %d \n", Index));
        DEBUG ((DEBUG_INFO, "BiosGuardRecoveryMap[%d].BlockAddress = %X \n\n", i , BiosGuardRecoveryMap[i].BlockAddress));
#endif
        if(BiosGuardRecoveryMap[i].NumOfBlocks == 0){
            DEBUG((DEBUG_INFO,"For the NumOfBlocks is zero Index still need to + 1 \n"));
            Index = Index + 1;
        }
        Index += BiosGuardRecoveryMap[i].NumOfBlocks;
        // 32 20 30 20    Type for the FV.
        // 2F 45 43 20 20 sample /EC skip the 2 0x20 find
        // 31 20 Blocknumber sample : 1       <== Now j in here
        // 3B 45 43 52 65 67 69 6F 6E 2E 62 69 6E 0D 0A
        // ;ECRegion.bin
        leng = StringLength20(RecoveryRomAddress + j); // Add the Blocknumber leng
        j = j + leng;
        leng = StringLengthAd(RecoveryRomAddress + j); // Add the FV bin file name leng
        j = j + leng;
    }

    return EFI_SUCCESS;
}


/**
    This function is used to re-organize original Bios image.

    @param OriBiosGuardImageAddr - Original BiosGuard image address.
    @param ReOrgImageAddr        - Address to put image after organization.
    @param ImageSize             - Size of BiosGuard image.
    @param CurrentBGUPAddress    - Pointer to the end of image(Equal to the size of ReOrgImage).
    @param Offset                - Bios offset

    @retval VOID
**/
VOID
AmiBiosGuardReOrgnizeRomImage(
  EFI_PHYSICAL_ADDRESS     OriBiosGuardImageAddr,
  EFI_PHYSICAL_ADDRESS     ReOrgImageAddr,
  UINT32                   ImageSize,
  UINT32                   *CurrentBGUPAddress,
  UINT32                   Offset
)
{
    UINT32               AmiBiosGuardHeaderLength = 0;
    BGUP_HEADER          *BgupHdr;
    BIOS_GUARD_DESC_INFO BiosGuardRecoveryMap[AmiBiosGuardMapSize];
    UINT8                BlockTypeData[AmiBiosGuardBlockTypeSize];
    UINT32               index=0;

    // error LNK2001: unresolved external symbol _memset
    // The following C constructs lead to usage of compiler intrinsics in 32-bit(IA32,x86) and 64-bit(x64) mode
    // - Structure assignment
    // - Array initialization with a single value. For example: UINT32 x[50] = { 0 }
    // - memcpy-like and memset-like loops. For example
    // for(i=0; i<sizeof(x); i++) x[i] = i[i]; // compiler recognizes that the loop implements memcpy operation and replaces it with memcpy call
    // To prevent generation of code with intrinsics, it is recommended to use CopyMem and SetMem functions from BaseMemoryLib.

    SetMem(BlockTypeData, AmiBiosGuardBlockTypeSize, 0);
    SetMem(BiosGuardRecoveryMap, AmiBiosGuardMapSize*sizeof(BIOS_GUARD_DESC_INFO), 0);

    AmiBiosGuardHeaderLength = *(UINT32*)(UINTN)OriBiosGuardImageAddr;
    BgupHdr = (BGUP_HEADER*)(UINTN)(OriBiosGuardImageAddr + AmiBiosGuardHeaderLength);
    DEBUG((DEBUG_INFO,"AmiBiosGuardHeaderLength:%x \n",AmiBiosGuardHeaderLength));
    DEBUG((DEBUG_INFO,"BgupHdr:%x \n",BgupHdr));
    CreatetheBiosGuardMap(OriBiosGuardImageAddr, BiosGuardFlashAddressBase, BiosGuardRecoveryMap, BlockTypeData, Offset);

    index = 0;
    do {
        if ( BgupHdr->ScriptSectionSize == 0xFFFFFFFF ) break;

        //
        // Skip ScriptSection and BGUP Header
        //
        AmiBiosGuardHeaderLength += (BgupHdr->ScriptSectionSize + sizeof(BGUP_HEADER));
        DEBUG((DEBUG_INFO,"After skip ScriptSection and BGUP hader AmiBiosGuardHeaderLength:%x \n",AmiBiosGuardHeaderLength));
//LEN-78118_EIP668511+ =>
        // 
        // Avoid that BiosGuardImage point big than ImageSize.
        // 
        // DEBUG((DEBUG_INFO,"AmiBiosGuardHeaderLength + BgupHdr->DataSectionSize:%x \n",(AmiBiosGuardHeaderLength + BgupHdr->DataSectionSize)));
        if ((AmiBiosGuardHeaderLength + BgupHdr->DataSectionSize ) > ImageSize) {
            DEBUG((DEBUG_INFO," Error AmiBiosGuardHeaderLength big than ImageSize!!! \n"));
            return;
        }
//<= LEN-78118_EIP668511+
        //
        // Collect DataSection only to buffer.
        //
        DEBUG((DEBUG_INFO,"copy the date to (UINT8*)(ReOrgImageAddr + *(CurrentBGUPAddress)):%x \n",(UINT8*)(ReOrgImageAddr + *(CurrentBGUPAddress))));
        DEBUG((DEBUG_INFO,"BgupHdr->DataSectionSize:%x \n",BgupHdr->DataSectionSize));
        DEBUG((DEBUG_INFO,"ImageSize:%x \n",ImageSize)); //LEN-78118_EIP668511+
        if(BlockTypeData[index] != AmiBiosGuardType9){
//LEN-78118_EIP668511+ =>
            // DEBUG((DEBUG_INFO,"*CurrentBGUPAddress + BgupHdr->DataSectionSize:%x \n",*CurrentBGUPAddress + BgupHdr->DataSectionSize));
            if (*CurrentBGUPAddress + BgupHdr->DataSectionSize > ImageSize){
                DEBUG((DEBUG_INFO," Error copy OutPut Image size big than ImageSize!!! \n"));
                return;
            } 
//<= LEN-78118_EIP668511+
            CopyMem ((UINT8*)(UINTN)(ReOrgImageAddr + *(CurrentBGUPAddress)), (UINT8*)(UINTN)OriBiosGuardImageAddr + AmiBiosGuardHeaderLength, BgupHdr->DataSectionSize);
            DEBUG ((DEBUG_INFO, "ROM Address : %X \n", *CurrentBGUPAddress));
            *CurrentBGUPAddress += BgupHdr->DataSectionSize;
        }
        else
        {
            DEBUG((DEBUG_INFO,"Skip the block area \n"));
            /* code */
        }
        index ++;

// #if BIOS_GUARD_DEBUG_MODE
        // DEBUG ((DEBUG_INFO, "ROM Address : %X \n", *CurrentBGUPAddress));
        // DEBUG ((DEBUG_INFO, "ROM Length  : %X \n\n", BgupHdr->DataSectionSize));
// #endif

        //
        // Pointer to next BGUP block.
        //
        AmiBiosGuardHeaderLength += (BgupHdr->DataSectionSize + BIOSGUARD_PACKAGE_CERT);
        // *CurrentBGUPAddress += BgupHdr->DataSectionSize;
        DEBUG((DEBUG_INFO,"Pointer to next BGUP block.AmiBiosGuardHeaderLength:%x \n",AmiBiosGuardHeaderLength));
        DEBUG((DEBUG_INFO,"*CurrentBGUPAddress:%x \n\n",*CurrentBGUPAddress));

        BgupHdr = (BGUP_HEADER*)(UINTN)(OriBiosGuardImageAddr + AmiBiosGuardHeaderLength);

    } while ( AmiBiosGuardHeaderLength < ImageSize );
}
