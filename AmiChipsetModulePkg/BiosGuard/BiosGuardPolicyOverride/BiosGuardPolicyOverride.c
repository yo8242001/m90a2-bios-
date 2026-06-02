//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file BiosGuardPolicyOverride.c
    Code listing file for BiosGuardPolicyOverride

**/

#include "BiosGuardPolicyOverride.h"
#include "BiosGuardSfam.h"
#define SPI_SIZE_BASE_512KB  0x80000

EFI_GUID BiosGuardPubKeyGuid = BIOS_GUARD_PUB_KEY_FFS_FILE_RAW_GUID;

static EFI_PEI_NOTIFY_DESCRIPTOR  mBiosGuardPolicyOverrideNotifyDesc = {
    (EFI_PEI_PPI_DESCRIPTOR_NOTIFY_CALLBACK | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST),
    &gSiPolicyReadyPpiGuid,
    BiosGuardPolicyOverride
};


/**
    Loads binary from RAW section of X firwmare volume

    @param PpSv
    @param Buffer Returns a pointer to allocated memory. Caller
        must free it when done.

    @retval EFI_STATUS

**/
EFI_STATUS
LocateBiosGuardPubKey (
    IN CONST EFI_PEI_SERVICES       **PpSv,
    IN OUT VOID                     **Buffer
)
{
    EFI_STATUS                    Status;
    EFI_FIRMWARE_VOLUME_HEADER    *pFV;
    UINTN                         FvNum=0;
    EFI_FFS_FILE_HEADER           *ppFile=NULL;
    BOOLEAN                       Found = FALSE;

    Status = (*PpSv)->FfsFindNextVolume (PpSv, FvNum, &pFV);

    while ( TRUE ) {
        Status = (*PpSv)->FfsFindNextVolume( PpSv, FvNum, &pFV );
        if ( EFI_ERROR( Status )) {
            return Status;
        }

        ppFile = NULL;

        while ( TRUE ) {
            Status = (*PpSv)->FfsFindNextFile( PpSv,
                                               EFI_FV_FILETYPE_FREEFORM,
                                               pFV,
                                               &ppFile );

            if ( Status == EFI_NOT_FOUND ) break;

            if ( CompareGuid( &ppFile->Name, &BiosGuardPubKeyGuid ) ) {
                Found = TRUE;
                break;
            }
        }

        if ( Found ) {
            break;
        } else {
            FvNum++;
        }
    }

     Status = (*PpSv)->FfsFindSectionData( PpSv,
                                          EFI_SECTION_RAW,
                                          ppFile,
                                          Buffer );

    if ( EFI_ERROR( Status ) ) {
        return EFI_NOT_FOUND;
    }

    return Status;
}

/**
  Get the BIOS Guard Module pointer.

  @param[in, out] ModulePtr - Input is a NULL pointer,
                              and output points BIOS Guard module address if found.

  @retval EFI_SUCCESS       - BIOS Guard Module found.
  @retval EFI_NOT_FOUND     - BIOS Guard Module not found.
**/
EFI_STATUS
UpdateBiosGuardModulePtr (
  IN OUT EFI_PHYSICAL_ADDRESS   *ModulePtr
  )
{
  EFI_STATUS                    Status;
  EFI_FIRMWARE_VOLUME_HEADER    *FvHeader;
  EFI_FFS_FILE_HEADER           *FfsFile;
  UINT32                        ModuleAddr;

  FfsFile                     = NULL;
  Status                      = EFI_SUCCESS;

  ///
  /// Locate Firmware Volume header
  ///
  FvHeader = (EFI_FIRMWARE_VOLUME_HEADER *) FV_BB_BASE;

  while (TRUE) {
    ///
    /// Locate Firmware File System file within Firmware Volume
    ///
    Status = PeiServicesFfsFindNextFile (EFI_FV_FILETYPE_RAW, FvHeader, (VOID **)&FfsFile);

    if (EFI_ERROR(Status)) {
      return EFI_NOT_FOUND;
    }

    ///
    /// Validate that the found Firmware File System file is the BIOS Guard Module
    ///
    if (CompareGuid (&(FfsFile->Name), &gBiosGuardModuleGuid)) {
      ModuleAddr = (UINT32)((UINT8 *) FfsFile + sizeof (EFI_FFS_FILE_HEADER));
      DEBUG(( DEBUG_INFO, "BIOS Guard Module Location: %x\n", ModuleAddr));
      *ModulePtr = (EFI_PHYSICAL_ADDRESS) ModuleAddr;
      return Status;
    }
  }
}

/**
    BiosGuardPolicyOverride at end of PeiCpuPlatformPolicy
    handler.

    @param PeiServices Pointer to PEI Services Table.
    @param NotifyDesc Pointer to the descriptor for the Notification
        event that caused this function to execute.
    @param Ppi Pointer to the PPI data associated with
        this function.

    @retval EFI_STATUS

**/
EFI_STATUS
EFIAPI
BiosGuardPolicyOverride (
    IN CONST EFI_PEI_SERVICES       **PeiServices,
    IN EFI_PEI_NOTIFY_DESCRIPTOR    *NotifyDesc,
    IN VOID                         *Ppi
)
{
    EFI_STATUS                     Status;
    SI_POLICY_PPI                  *SiPolicyPpi = NULL;
    SI_PREMEM_POLICY_PPI           *SiPreMemPolicyPpi = NULL;
    BIOS_GUARD_CONFIG              *CpuBiosGuardConfig = NULL;
    CPU_SECURITY_PREMEM_CONFIG     *CpuSecurityPreMemConfig = NULL;
    VOID                           *BiosGuardSha256Context;
    VOID                           *BiosGuardData;
    UINT8                          BiosGuardSfamCount,  AmiSfamOemCount =0;
    UINT8                          BiosGuardHash256Val[32];
    UINT8                          *Sha256PubKeyDigest;
    UINT32                         BiosGuardBiosStartRomAddress = 0, PchSpiBase;
    UINTN                          BiosGuardHashDataSize = 0;
    SFAM_DATA                      AmiSfamOemData[] = {
                                                        BIOS_GUARD_SFAM_MAP
                                                        AMI_BIOS_GUARD_SFAM_OEM_1,
                                                        AMI_BIOS_GUARD_SFAM_OEM_2,
                                                        AMI_BIOS_GUARD_SFAM_OEM_3,
                                                        AMI_BIOS_GUARD_SFAM_OEM_4,
                                                        {0xffffffff, 0xffffffff} };
    EFI_PEI_HOB_POINTERS           HobList;
    BIOSGUARD_HOB                  *BiosGuardHobPtr;
    SA_CONFIG_HOB                  *SaConfigHob = NULL;
    VOID                           *FspsUpd = NULL;
    VOID                           **FspHobListPtr = NULL;

    DEBUG ((DEBUG_INFO, "BiosGuardPolicyOverride\n"));

#if FixedPcdGetBool(PcdFspModeSelection) == 1
    FspsUpd = (FSPS_UPD *) PcdGet32 (PcdFspsUpdDataAddress);
    ASSERT (FspsUpd != NULL);

    HobList.Raw = GetFirstGuidHob (&gFspHobGuid);
    if (HobList.Raw == NULL) {
        DEBUG ((DEBUG_ERROR, "Error! Can not get gFspHobGuid HOB!!!\n"));
        return EFI_NOT_FOUND;
    }

    FspHobListPtr = GET_GUID_HOB_DATA(HobList.Raw);
    SaConfigHob = GetNextGuidHob(&gSaConfigHobGuid, *FspHobListPtr);
    if (SaConfigHob == NULL) {
        DEBUG ((DEBUG_ERROR, "Error! Can not get SaConfigHob HOB!!!\n"));
        return EFI_NOT_FOUND;
    }
#else
    Status = PeiServicesLocatePpi (&gSiPolicyPpiGuid, 0, NULL, &SiPolicyPpi);
    ASSERT_EFI_ERROR (Status);

    Status = GetConfigBlock ((VOID *) SiPolicyPpi, &gBiosGuardConfigGuid, (VOID *) &CpuBiosGuardConfig);
    ASSERT_EFI_ERROR (Status);

    Status = PeiServicesLocatePpi (
                  &gSiPreMemPolicyPpiGuid,
                  0,
                  NULL,
                  (VOID **) &SiPreMemPolicyPpi
                  );
    ASSERT_EFI_ERROR (Status);

    Status = GetConfigBlock ((VOID *) SiPreMemPolicyPpi, &gCpuSecurityPreMemConfigGuid, (VOID *) &CpuSecurityPreMemConfig);
    ASSERT_EFI_ERROR (Status);
#endif

    PeiServicesGetHobList (&HobList.Raw);
    BiosGuardHobPtr = NULL;
    HobList.Raw = GetNextGuidHob (&gBiosGuardHobGuid, HobList.Raw);
    if (HobList.Raw == NULL) {
      DEBUG ((DEBUG_ERROR, "Error! Can not get BiosGuard HOB!!!\n"));
      return EFI_NOT_FOUND;
    }

    BiosGuardHobPtr  = (BIOSGUARD_HOB *) ((UINT8 *) (&HobList.Guid->Header));

    BiosGuardHashDataSize = Sha256GetContextSize ();
    Status = ((*PeiServices)->AllocatePool) (PeiServices, BiosGuardHashDataSize, (VOID**)&BiosGuardSha256Context);
    ASSERT_EFI_ERROR(Status);
    if (EFI_ERROR (Status)) {
        return Status;
    }

    Status = LocateBiosGuardPubKey(PeiServices ,&Sha256PubKeyDigest);
    ASSERT_EFI_ERROR (Status);

    //
    // If it fails it might be in non BGUPC mode
    //
    if (!EFI_ERROR (Status)) {
        BiosGuardHobPtr->BgupHeader.PkgAttributes = 0;
        CopyMem (&BiosGuardHobPtr->Bgpdt.PkeySlot0, Sha256PubKeyDigest, 32);
    }

    ///
    /// Select to Flash Map 0 Register to get the number of flash Component
    ///
    PchSpiBase = PciSegmentRead32 (PCI_SEGMENT_LIB_ADDRESS (
                                     DEFAULT_PCI_SEGMENT_NUMBER_PCH,
                                     DEFAULT_PCI_BUS_NUMBER_PCH,
                                     PCI_DEVICE_NUMBER_PCH_SPI,
                                     PCI_FUNCTION_NUMBER_PCH_SPI,
                                     R_SPI_CFG_BAR0
                                     ));
    PchSpiBase &= ~(B_SPI_CFG_BAR0_MASK);
    ASSERT (PchSpiBase != 0);

    MmioAndThenOr32 (
      PchSpiBase + R_SPI_MEM_FDOC,
      (UINT32) (~(B_SPI_MEM_FDOC_FDSS_MASK | B_SPI_MEM_FDOC_FDSI_MASK)),
      (UINT32) (V_SPI_MEM_FDOC_FDSS_FSDM | R_FLASH_FDBAR_FLASH_MAP0)
    );

    ///
    /// Select to Flash Components Register to get Components Density
    ///
    MmioAndThenOr32 (
      PchSpiBase + R_SPI_MEM_FDOC,
      (UINT32) (~(B_SPI_MEM_FDOC_FDSS_MASK | B_SPI_MEM_FDOC_FDSI_MASK)),
      (UINT32) (V_SPI_MEM_FDOC_FDSS_COMP | R_FLASH_FCBA_FLCOMP)
    );

    ///
    /// Get the Bios region base
    ///
    if (PchSpiBase != 0) {
        BiosGuardBiosStartRomAddress = (UINT32) LShiftU64 ((*(UINT16*)(UINTN) PchSpiBase), 12);
    }

    //
    // We only protect the ME, FV_MAIN, FV_DATA and FV_BB and protect regions must to be signed.
    // SfamData[0] : BIOS Guard protects the ME Region from 0 to BIOS Starting address.
    //
    BiosGuardSfamCount = 0;
    BiosGuardHobPtr->Bgpdt.SfamData[BiosGuardSfamCount].FirstByte = 0;
    BiosGuardHobPtr->Bgpdt.SfamData[BiosGuardSfamCount].LastByte  = BiosGuardBiosStartRomAddress - 1;

    //
    // SfamData auto Protect range setting for BiosGuardSfamRangeMapList
    //

    for (AmiSfamOemCount = 0; AmiSfamOemData[AmiSfamOemCount].FirstByte != 0xffffffff; AmiSfamOemCount++) {
        if ( AmiSfamOemData[AmiSfamOemCount].LastByte != 0 ) {
            BiosGuardSfamCount++;
            BiosGuardHobPtr->Bgpdt.SfamData[BiosGuardSfamCount].FirstByte = BiosGuardBiosStartRomAddress + AmiSfamOemData[AmiSfamOemCount].FirstByte;
            BiosGuardHobPtr->Bgpdt.SfamData[BiosGuardSfamCount].LastByte  = BiosGuardBiosStartRomAddress + AmiSfamOemData[AmiSfamOemCount].FirstByte + AmiSfamOemData[AmiSfamOemCount].LastByte -1;
        }
    }

    //
    // LastSfam : Number of SfamData
    //
    BiosGuardHobPtr->Bgpdt.LastSfam = BiosGuardSfamCount;
    if (BiosGuardHobPtr->Bgpdt.LastSfam > (MAX_SFAM_COUNT - 1)) {
        BiosGuardHobPtr->Bgpdt.LastSfam = MAX_SFAM_COUNT - 1;
    }

    for (BiosGuardSfamCount = 0; BiosGuardSfamCount <= BiosGuardHobPtr->Bgpdt.LastSfam; BiosGuardSfamCount++) {
        DEBUG ((DEBUG_INFO, "[BiosGuardPolicyOverride.c] BiosGuardConfig->Bgpdt.SfamData[%d].FirstByte: %X \n", BiosGuardSfamCount, BiosGuardHobPtr->Bgpdt.SfamData[BiosGuardSfamCount].FirstByte));
        DEBUG ((DEBUG_INFO, "[BiosGuardPolicyOverride.c] BiosGuardConfig->Bgpdt.SfamData[%d].LastByte: %X \n", BiosGuardSfamCount, BiosGuardHobPtr->Bgpdt.SfamData[BiosGuardSfamCount].LastByte));
    }

    //Status = UpdateBiosGuardModulePtr(&CpuBiosGuardConfig->BiosGuardModulePtr);
    //ASSERT_EFI_ERROR (Status);

    BiosGuardHobPtr->Bgpdt.BgpdtSize = (sizeof (BGPDT) - sizeof (BiosGuardHobPtr->Bgpdt.SfamData) + ((BiosGuardHobPtr->Bgpdt.LastSfam + 1) * sizeof (SFAM_DATA)));
    //
    // Defined values in the token
    //
    BiosGuardHobPtr->Bgpdt.BiosSvn = BIOS_SVN;
    BiosGuardHobPtr->BgupHeader.BiosSvn = BiosGuardHobPtr->Bgpdt.BiosSvn;

    // Now is KB alignment, Not MB
    //CpuSecurityPreMemConfig->BiosSize = (UINT16) RShiftU64(FLASH_SIZE, KBShift);
// DPR_DIRECTORY_ELEMENT didn't have the EnumDprDirectoryBiosGuard of the "typedef enum" now.
// #if FixedPcdGetBool(PcdFspModeSelection) == 1
//     if (SaConfigHob->DprDirectory[EnumDprDirectoryBiosGuard].Size == 0) {
// #else
//     if (CpuSecurityPreMemConfig->BiosGuardToolsInterface == 0) {
// #endif
//         BiosGuardHobPtr->Bgpdt.BiosGuardAttr |= EnumFlashwearoutProtection;
//     } else {
//         BiosGuardHobPtr->Bgpdt.BiosGuardAttr &= ~EnumFlashwearoutProtection;
//     }

    if (CpuSecurityPreMemConfig->BiosGuardToolsInterface == 0) {
        BiosGuardHobPtr->Bgpdt.BiosGuardAttr |= EnumFlashwearoutProtection;
    } else {
        BiosGuardHobPtr->Bgpdt.BiosGuardAttr &= ~EnumFlashwearoutProtection;
    }
    // cppcheck-suppress nullPointer
    UPDATE_POLICY (((FSPS_UPD *) FspsUpd)->FspsConfig.BiosGuardAttr, CpuBiosGuardConfig->BiosGuardAttr, BiosGuardHobPtr->Bgpdt.BiosGuardAttr);

    //
    // Hash the Bgpdt to BiosGuardConfig->BgpdtHash
    //
    BiosGuardHashDataSize = BiosGuardHobPtr->Bgpdt.BgpdtSize;
    BiosGuardData = (VOID *) &BiosGuardHobPtr->Bgpdt;
    Sha256Init (BiosGuardSha256Context);
    Sha256Update (BiosGuardSha256Context, BiosGuardData, BiosGuardHashDataSize);
    Sha256Final (BiosGuardSha256Context,  BiosGuardHash256Val);
    COPY_POLICY (&((FSPS_UPD *) FspsUpd)->FspsConfig.BgpdtHash[0], &CpuBiosGuardConfig->BgpdtHash[0], &BiosGuardHash256Val[0], 32);

    return Status;
}


/**
    This function is the entry point for this BiosGuard Policy Override.

    @param ImageHandle Image handle
    @param SystemTable Pointer to the system table

    @retval Return Status
**/
EFI_STATUS
EFIAPI
BiosGuardPolicyOverrideEntryPoint (
  IN EFI_PEI_FILE_HANDLE        FileHandle,
  IN CONST EFI_PEI_SERVICES     **PeiServices
  )
{
    EFI_STATUS                       Status;
    EFI_PEI_READ_ONLY_VARIABLE2_PPI  *ReadOnlyVariable;
    CPU_SETUP                        CpuSetup;
    UINTN                            VariableSize= sizeof (CPU_SETUP);

    Status = PeiServicesLocatePpi (&gEfiPeiReadOnlyVariable2PpiGuid, 0, NULL, (VOID **) &ReadOnlyVariable);
    if ( EFI_ERROR( Status ) ) {
        return Status;
    }

    Status = ReadOnlyVariable->GetVariable (
            ReadOnlyVariable,
            L"CpuSetup",
            &gCpuSetupVariableGuid,
            NULL,
            &VariableSize,
            &CpuSetup
        );


    if ( EFI_ERROR( Status ) ) {
        // After Bios Update, SetupData size is change.
        Status = PeiServicesNotifyPpi (&mBiosGuardPolicyOverrideNotifyDesc);
        return Status;
    }

    if ( PcdGetBool (PcdBiosGuardEnable) == Enable ) {
        Status = PeiServicesNotifyPpi (&mBiosGuardPolicyOverrideNotifyDesc);
        if ( EFI_ERROR( Status ) ) {
            return   Status;
        }
    }

    return Status;
}

