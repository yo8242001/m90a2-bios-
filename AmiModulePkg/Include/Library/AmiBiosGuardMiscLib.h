//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmiBiosGuardMiscLib.h
  
*/

#ifndef __AMI_BIOSGUARD_MISC_LIB_H__
#define __AMI_BIOSGUARD_MISC_LIB_H__

typedef struct {
    CHAR8     *Name;
    UINT8     Type;
    UINT8     NumOfBlocks;
    UINT8     BlockIndex;
    UINT32    BlockAddress;
} BIOS_GUARD_DESC_INFO;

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
);


/**    
    This function is used to check the MSR for get the CPU BiosGuard enable bit.

    @retval VOID
**/
BOOLEAN
AmiGetBiosGuard();

/**    
    This function is used to. return the IFWI image get the BIOS start offset.

    @retval VOID
**/
UINT32
AmiGetBiosGuardStartAddress();

/**    
    This function is used to pass the BiosGuard Service if that RC code
    Had ready define the offset that just return 0.
    If not define the offset need to pass the BiosGuard offset addr.

    @retval VOID
**/
UINT32
AmiPassBiosGuardSerivceOffsetAddr();

/** 
    This is GetBiosGuardBlockAddress.

    @param BlockIndex
    @param SkipIndex
    @param *BlockAddress
    @param *Source

    @retval EFI_STATUS
**/
EFI_STATUS
GetBiosGuardBlockAddress (
    IN  EFI_PHYSICAL_ADDRESS BiosGuardRecoveryImage,
    IN  UINT32               BgAddressBase,
    IN  UINT8   BlockIndex,
    IN  UINT8   *SkipIndex,
    OUT UINT32  *BlockAddress,
    OUT UINT32  *Source
);

/** 
    This is CreatetheBiosGuardMap.

    @param IN EFI_PHYSICAL_ADDRESS OriBiosGuardImageAddr

    @retval EFI_STATUS
**/
EFI_STATUS
CreatetheBiosGuardMap (
    IN EFI_PHYSICAL_ADDRESS OriBiosGuardImageAddr,
    IN UINT32  	            BgAddressBase,
    IN BIOS_GUARD_DESC_INFO *BiosGuardRecoveryMap,
    IN UINT8                *BlockTypeData,
    IN UINT32               offset
);

#endif
