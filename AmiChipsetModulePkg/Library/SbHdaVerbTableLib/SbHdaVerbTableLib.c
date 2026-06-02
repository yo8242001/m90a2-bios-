//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file SbHdaVerbTableLib.c
    This file contains code for South bridge HDA Verb Table Override  
    function

*/

// Module specific Includes
#include <Efi.h>
#include <Token.h>
#include <Library/SbHdaVerbTableLib.h>
#include <Library/DebugLib.h>
#include <PolicyUpdateMacro.h>
#if FixedPcdGetBool(PcdFspModeSelection) == 1
#include <FspsUpd.h>
#endif

EFI_STATUS
SbHdaVerbTableOverride (
    IN CONST EFI_PEI_SERVICES **PeiServices,
    IN OUT SB_HDA_VERB_TABLE  **VerbTable,
    OUT UINT8                 *TotalVerbTableNumber
);

VOID 
AmiPrintOemHdaVerbTables (
    IN HDAUDIO_CONFIG     *HdAudioConfig,
    IN VOID                   *FspsUpd
)
{
    HDAUDIO_VERB_TABLE        *HdaVerbTable;
    UINTN                     Num;
    UINTN                     Index;
    UINTN                     NumOfData;

    DEBUG ((DEBUG_INFO, "AmiPrintOemHdaVerbTables - START\n"));

#if FixedPcdGetBool(PcdFspModeSelection) == 1
    for (Num = 0; Num < ((FSPS_UPD *)FspsUpd)->FspsConfig.PchHdaVerbTableEntryNum; ++Num) {
        HdaVerbTable = ((HDAUDIO_VERB_TABLE **) (((FSPS_UPD *)FspsUpd)->FspsConfig.PchHdaVerbTablePtr)) [Num];
#else
    if (HdAudioConfig == NULL) return;
    for (Num = 0; Num < HdAudioConfig->VerbTableEntryNum; ++Num) {
        HdaVerbTable = ((HDAUDIO_VERB_TABLE **) (HdAudioConfig->VerbTablePtr)) [Num];
#endif
        DEBUG ((DEBUG_INFO, "HdaVerbTable[%u]\n", Num));
        NumOfData = HdaVerbTable->Header.DataDwords;
        for (Index = 0; Index < NumOfData; ++Index) {
            DEBUG ((DEBUG_INFO, "0x%08X\n", HdaVerbTable->Data[Index]));
        }
    }

    DEBUG ((DEBUG_INFO, "AmiPrintOemHdaVerbTables - END\n"));

    return;
}

VOID 
AmiInstallOemHdaVerbTables (
    IN CONST EFI_PEI_SERVICES   **PeiServices,
    IN SI_POLICY_PPI        *SiPolicy,
    IN VOID                 *FspsUpd
)
{
    EFI_STATUS              Status;
    HDAUDIO_VERB_TABLE      *HdaVerbTable;
    SB_HDA_VERB_TABLE       *VerbTblSourcePtr = NULL;
    UINT8                   Index, TotalVerbTableNumber;
    UINT32                  NumOfData;
    HDAUDIO_CONFIG          *HdAudioConfig;
    UINT32                  VerbTableArray[32];
    UINT32                  *VerbTablePtr;
#ifdef OEM_HDA_VERB_TABLE_INSTALL
    BOOLEAN                 PrintHdaVerbTables = PRINT_OEM_HDA_VERB_TABLE_SUPPORT;
#else
    BOOLEAN                 PrintHdaVerbTables = FALSE;
#endif

    DEBUG ((DEBUG_INFO, "AmiInstallOemHdaVerbTables() Start\n"));

    HdAudioConfig = NULL;
    
#if FixedPcdGetBool(PcdFspModeSelection) == 0    
    Status = GetConfigBlock ((VOID *) SiPolicy, &gHdAudioConfigGuid, (VOID *) &HdAudioConfig);
    if (EFI_ERROR(Status)) {
        DEBUG ((DEBUG_WARN, "Fail to get HdAudioConfig, Skip pass Verb Table.\n"));
        return;
    }
#endif    
    
    /*******************************************************************/
    /** Customers can override this function to pass their Verb Table **/
    /*******************************************************************/
    Status = SbHdaVerbTableOverride( PeiServices, &VerbTblSourcePtr, &TotalVerbTableNumber );
    ASSERT_EFI_ERROR (Status);
    
    DEBUG ((DEBUG_INFO, "TotalVerbTableNumber = %x\n", TotalVerbTableNumber));
    
    if((VerbTblSourcePtr == NULL) || (TotalVerbTableNumber == 0)) {
        DEBUG ((DEBUG_INFO, "Verb Table Source is NULL!! \n"));
        DEBUG ((DEBUG_INFO, "AmiInstallOemHdaVerbTables() End \n"));
        return;
    } // end if
    
    for (Index = 0 ; Index < TotalVerbTableNumber ; Index++)
    {
        NumOfData = VerbTblSourcePtr[Index].VerbTableHeader.DataDwords;
        
        Status = (*PeiServices)->AllocatePool (
                                     PeiServices,
                                     (sizeof (HDA_VERB_TABLE_HEADER)) + (sizeof (UINT32) * NumOfData),
                                     (VOID**)&HdaVerbTable
                                     );
        ASSERT_EFI_ERROR (Status);
        
        (*PeiServices)->CopyMem (
                            &HdaVerbTable->Header,
                            &VerbTblSourcePtr[Index].VerbTableHeader,
                            sizeof (HDA_VERB_TABLE_HEADER)
                            );
        DEBUG ((DEBUG_INFO, "HdaVerbTable->Header = 0x%08X\n", HdaVerbTable->Header));
        
        (*PeiServices)->CopyMem (
                            &HdaVerbTable->Data[0],
                            VerbTblSourcePtr[Index].VerbPtr,
                            sizeof (UINT32) * NumOfData
                            );
        DEBUG ((DEBUG_INFO, "HdaVerbTable->Data[0] = 0x%08X\n", HdaVerbTable->Data[0]));
        
#if defined (INTEL_DISPLAY_AUDIO_VERB_TABLE_SUPPORT) && (INTEL_DISPLAY_AUDIO_VERB_TABLE_SUPPORT == 1)
        if (HdaVerbTable->Header.VendorId == 0x8086) {
            if (HDMI_CODEC_PORT_B == 0) {
                HdaVerbTable->Data[4] |= 0x40;
            }
            
            if (HDMI_CODEC_PORT_C == 0) {
                HdaVerbTable->Data[8] |= 0x40;
            }
            
            if (HDMI_CODEC_PORT_D == 0) {
                HdaVerbTable->Data[12] |= 0x40;
            }
        }
#endif
        VerbTableArray[Index] = (UINT32) &HdaVerbTable->Header;
    } // end for loop

    Status = (*PeiServices)->AllocatePool (
                                 PeiServices,
                                 sizeof (UINT32) * TotalVerbTableNumber,
                                 (VOID**)&VerbTablePtr
                                 );
    ASSERT_EFI_ERROR (Status);

    (*PeiServices)->CopyMem (
                        VerbTablePtr,
                        VerbTableArray,
                        sizeof (UINT32) * TotalVerbTableNumber
                        );

    //
    // Pass the address to HdAudioConfig.
    //
    // cppcheck-suppress nullPointer
    UPDATE_POLICY (((FSPS_UPD *)FspsUpd)->FspsConfig.PchHdaVerbTablePtr, HdAudioConfig->VerbTablePtr, (UINT32) VerbTablePtr);
    // cppcheck-suppress nullPointer
    UPDATE_POLICY (((FSPS_UPD *)FspsUpd)->FspsConfig.PchHdaVerbTableEntryNum, HdAudioConfig->VerbTableEntryNum, TotalVerbTableNumber);

    //
    // Print OEM HDA VerbTables (Optional).
    //    
    if (PrintHdaVerbTables) AmiPrintOemHdaVerbTables (HdAudioConfig, FspsUpd);


    DEBUG ((DEBUG_INFO, "AmiInstallOemHdaVerbTables() End\n"));
}

