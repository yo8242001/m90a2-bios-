//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2017, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
/** @file AmiOemVerbTableLibSample.c
    This file contains code for Verb Table initialization library function
    in the PEI stage

**/

//-------------------------------------------------------------------------
// Include(s)
//-------------------------------------------------------------------------
#include <Efi.h>
#include <Token.h>
#include <Setup.h>
#include <AmiCspLib.h>
#include <AmiPeiLib.h>
#include <SbPeiInitElink.h>
#include <Library/DebugLib.h>
#include <AmiOemHdaVerbTables.h>
#include <Library/PeiServicesLib.h>
#include <Library/SbHdaVerbTableLib.h>

#include "OemVerbTableLib.h"

//----------------------------------------------------------------------------
// GUID Definition(s)
//----------------------------------------------------------------------------

//----------------------------------------------------------------------------
// Constant, Macro and Type Definition(s)
//----------------------------------------------------------------------------
// Constant Definition(s)

// Macro Definition(s)

/////////////////////////////////////////M90A-2_dGPU///////////////////////////////////////////////////////////////////////
// Macro Definition(s)
SB_HDA_VERB_TABLE            M90A_2_OemVerbTb_dGPU[] = {
        {{0x10EC, 0x0235, 0xFF, 0xFF, sizeof (M90A_2_NormalOemVerb_dGPU) / sizeof (UINT32)}, M90A_2_NormalOemVerb_dGPU}};
//Disable Internal Speaker
SB_HDA_VERB_TABLE            M90A_2_DisIntSpkTb_dGPU[] = {
        {{0x10EC, 0x0235, 0xFF, 0xFF, sizeof (M90A_2_DisIntSpkOemVerb_dGPU) / sizeof (UINT32)}, M90A_2_DisIntSpkOemVerb_dGPU}};
//Disable MicroPhone
SB_HDA_VERB_TABLE            M90A_2_DisIntMicTb_dGPU[] = {
        {{0x10EC, 0x0235, 0xFF, 0xFF, sizeof (M90A_2_DisIntMicOemVerb_dGPU) / sizeof (UINT32)}, M90A_2_DisIntMicOemVerb_dGPU}};
//Disable Internal Speaker/MicroPhone
SB_HDA_VERB_TABLE            M90A_2_DisIntSpkAndMicTb_dGPU[] = {
        {{0x10EC, 0x0235, 0xFF, 0xFF, sizeof (M90A_2_DisIntSpkAndMicOemVerb_dGPU) / sizeof (UINT32)}, M90A_2_DisIntSpkAndMicOemVerb_dGPU}};

/////////////////////////////////////////M90A-2_UMA///////////////////////////////////////////////////////////////////////
// Macro Definition(s)
SB_HDA_VERB_TABLE            M90A_2_OemVerbTb_UMA[] = {
        {{0x10EC, 0x0235, 0xFF, 0xFF, sizeof (M90A_2_NormalOemVerb_UMA) / sizeof (UINT32)}, M90A_2_NormalOemVerb_UMA}};
//Disable Internal Speaker
SB_HDA_VERB_TABLE            M90A_2_DisIntSpkTb_UMA[] = {
        {{0x10EC, 0x0235, 0xFF, 0xFF, sizeof (M90A_2_DisIntSpkOemVerb_UMA) / sizeof (UINT32)}, M90A_2_DisIntSpkOemVerb_UMA}};
//Disable MicroPhone
SB_HDA_VERB_TABLE            M90A_2_DisIntMicTb_UMA[] = {
        {{0x10EC, 0x0235, 0xFF, 0xFF, sizeof (M90A_2_DisIntMicOemVerb_UMA) / sizeof (UINT32)}, M90A_2_DisIntMicOemVerb_UMA}};
//Disable Internal Speaker/MicroPhone
SB_HDA_VERB_TABLE            M90A_2_DisIntSpkAndMicTb_UMA[] = {
        {{0x10EC, 0x0235, 0xFF, 0xFF, sizeof (M90A_2_DisIntSpkAndMicOemVerb_UMA) / sizeof (UINT32)}, M90A_2_DisIntSpkAndMicOemVerb_UMA}};

/////////////////////////////////////////M848Z_UMA///////////////////////////////////////////////////////////////////////
// Macro Definition(s)
SB_HDA_VERB_TABLE            M848Z_OemVerbTb_UMA[] = {
        {{0x10EC, 0x0235, 0xFF, 0xFF, sizeof (M848z_NormalOemVerb_UMA) / sizeof (UINT32)}, M848z_NormalOemVerb_UMA}};
//Disable Internal Speaker
SB_HDA_VERB_TABLE            M848Z_DisIntSpkTb_UMA[] = {
        {{0x10EC, 0x0235, 0xFF, 0xFF, sizeof (M848Z_DisIntSpkOemVerb_UMA) / sizeof (UINT32)}, M848Z_DisIntSpkOemVerb_UMA}};
//Disable MicroPhone
SB_HDA_VERB_TABLE            M848Z_DisIntMicTb_UMA[] = {
        {{0x10EC, 0x0235, 0xFF, 0xFF, sizeof (M848Z_DisIntMicOemVerb_UMA) / sizeof (UINT32)}, M848Z_DisIntMicOemVerb_UMA}};
//Disable Internal Speaker/MicroPhone
SB_HDA_VERB_TABLE            M848Z_DisIntSpkAndMicTb_UMA[] = {
        {{0x10EC, 0x0235, 0xFF, 0xFF, sizeof (M848Z_DisIntSpkAndMicOemVerb_UMA) / sizeof (UINT32)}, M848Z_DisIntSpkAndMicOemVerb_UMA}};

/////////////////////////////////////////M848Z_dGPU///////////////////////////////////////////////////////////////////////
// Macro Definition(s)
SB_HDA_VERB_TABLE            M848Z_OemVerbTb_dGPU[] = {
        {{0x10EC, 0x0235, 0xFF, 0xFF, sizeof (M848z_NormalOemVerb_dGPU) / sizeof (UINT32)}, M848z_NormalOemVerb_dGPU}};
//Disable Internal Speaker
SB_HDA_VERB_TABLE            M848Z_DisIntSpkTb_dGPU[] = {
        {{0x10EC, 0x0235, 0xFF, 0xFF, sizeof (M848Z_DisIntSpkOemVerb_dGPU) / sizeof (UINT32)}, M848Z_DisIntSpkOemVerb_dGPU}};
//Disable MicroPhone
SB_HDA_VERB_TABLE            M848Z_DisIntMicTb_dGPU[] = {
        {{0x10EC, 0x0235, 0xFF, 0xFF, sizeof (M848Z_DisIntMicOemVerb_dGPU) / sizeof (UINT32)}, M848Z_DisIntMicOemVerb_dGPU}};
//Disable Internal Speaker/MicroPhone
SB_HDA_VERB_TABLE            M848Z_DisIntSpkAndMicTb_dGPU[] = {
        {{0x10EC, 0x0235, 0xFF, 0xFF, sizeof (M848Z_DisIntSpkAndMicOemVerb_dGPU) / sizeof (UINT32)}, M848Z_DisIntSpkAndMicOemVerb_dGPU}};

/////////////////////////////////////////M940Z_dGPU///////////////////////////////////////////////////////////////////////
// Macro Definition(s)
SB_HDA_VERB_TABLE            M940z_OemVerbTb_dGPU[] = {
        {{0x10EC, 0x0235, 0xFF, 0xFF, sizeof (M940z_NormalOemVerb_dGPU) / sizeof (UINT32)}, M940z_NormalOemVerb_dGPU}};
//Disable Internal Speaker
SB_HDA_VERB_TABLE            M940z_DisIntSpkTb_dGPU[] = {
        {{0x10EC, 0x0235, 0xFF, 0xFF, sizeof (M940Z_DisIntSpkOemVerb_dGPU) / sizeof (UINT32)}, M940Z_DisIntSpkOemVerb_dGPU}};
//Disable MicroPhone
SB_HDA_VERB_TABLE            M940z_DisIntMicTb_dGPU[] = {
        {{0x10EC, 0x0235, 0xFF, 0xFF, sizeof (M940Z_DisIntMicOemVerb_dGPU) / sizeof (UINT32)}, M940Z_DisIntMicOemVerb_dGPU}};
//Disable Internal Speaker/MicroPhone
SB_HDA_VERB_TABLE            M940z_DisIntSpkAndMicTb_dGPU[] = {
        {{0x10EC, 0x0235, 0xFF, 0xFF, sizeof (M940Z_DisIntSpkAndMicOemVerb_dGPU) / sizeof (UINT32)}, M940Z_DisIntSpkAndMicOemVerb_dGPU}};







// Type Definition(s)

// Function Prototype(s)

EFI_STATUS
SbHdaVerbTableOverride (
    IN EFI_PEI_SERVICES       **PeiServices,
    IN OUT SB_HDA_VERB_TABLE  **VerbTable,
    OUT UINT8                 *TotalVerbTableNumber
)
{

    EFI_STATUS                              Status;
    EFI_PEI_READ_ONLY_VARIABLE2_PPI         *ReadOnlyVariable;
    SETUP_DATA                              SetupData;
    UINTN                                   VariableSize= sizeof (SETUP_DATA);
    EFI_GUID                                gAmiSetupGuid = SETUP_GUID;
    UINT8                                   BoardId;

    DEBUG ((DEBUG_INFO, "Oem override SbHdaVerbTableOverride() Start\n"));

    //*VerbTable = OemVerbTbl;
    //*TotalVerbTableNumber = sizeof(OemVerbTbl) / sizeof(SB_HDA_VERB_TABLE);

    Status = PeiServicesLocatePpi (&gEfiPeiReadOnlyVariable2PpiGuid, 0, NULL, (VOID **) &ReadOnlyVariable);
    PEI_TRACE((-1, PeiServices, "PeiServicesLocatePpi:%r\n", Status));
    ASSERT_PEI_ERROR (PeiServices, Status);

    Status = ReadOnlyVariable->GetVariable (
                                  ReadOnlyVariable,
                                  L"Setup",
                                  &gAmiSetupGuid,
                                  NULL,
                                  &VariableSize,
                                  &SetupData
                                  );
    
    PEI_TRACE((-1, PeiServices, "GetVariable:%r\n", Status));
    ASSERT_PEI_ERROR (PeiServices, Status);
    
    BoardId = OemGetBoardId();
    /*
     * BoardID = 0 : M90a-2 GPU TPM computrace LI 31B817AA
     * BoardID = 1 : M90a-2 UMA TPM computrace LI 31BA17AA
     * BoardID = 2 : M848z  GPU  LC 32C117AA       
     * BoardID = 3 : M90a-2 GPU  LC 31B917AA
     * BoardID = 4 : M848z  UMA LC 32C217AA
     */
    //STrace ("BoardId = %d\n",BoardId);
//EIP591635 [USI][Lenovo-AIO][M90a-2] "internal speaker" set disable, it can work in OS. >>*
//EIP591642 [USI][Lenovo-AIO][M90a-2] "Microphone" set disable, it still can record in OS. >>*
    if (BoardId == 0) {
        *VerbTable = M90A_2_OemVerbTb_dGPU;
        *TotalVerbTableNumber = sizeof(M90A_2_OemVerbTb_dGPU) / sizeof(SB_HDA_VERB_TABLE);  
        if (SetupData.AudioIntelSpeaker == 0 && SetupData.AudioMicroPhone == 0) {
            *VerbTable = M90A_2_DisIntSpkAndMicTb_dGPU;
            *TotalVerbTableNumber = sizeof(M90A_2_DisIntSpkAndMicTb_dGPU) / sizeof(SB_HDA_VERB_TABLE); 
        } else if (SetupData.AudioIntelSpeaker == 0) {
            *VerbTable = M90A_2_DisIntSpkTb_dGPU;
            *TotalVerbTableNumber = sizeof(M90A_2_DisIntSpkTb_dGPU) / sizeof(SB_HDA_VERB_TABLE); 
        } else if (SetupData.AudioMicroPhone == 0) {
            *VerbTable = M90A_2_DisIntMicTb_dGPU;
            *TotalVerbTableNumber = sizeof(M90A_2_DisIntMicTb_dGPU) / sizeof(SB_HDA_VERB_TABLE); 
        }
    } else if (BoardId == 1) {
        *VerbTable = M90A_2_OemVerbTb_UMA;
        *TotalVerbTableNumber = sizeof(M90A_2_OemVerbTb_UMA) / sizeof(SB_HDA_VERB_TABLE); 
        if (SetupData.AudioIntelSpeaker == 0 && SetupData.AudioMicroPhone == 0) {
            *VerbTable = M90A_2_DisIntSpkAndMicTb_UMA;
            *TotalVerbTableNumber = sizeof(M90A_2_DisIntSpkAndMicTb_UMA) / sizeof(SB_HDA_VERB_TABLE); 
        } else if (SetupData.AudioIntelSpeaker == 0) {
            *VerbTable = M90A_2_DisIntSpkTb_UMA;
            *TotalVerbTableNumber = sizeof(M90A_2_DisIntSpkTb_UMA) / sizeof(SB_HDA_VERB_TABLE); 
        } else if (SetupData.AudioMicroPhone == 0) {
            *VerbTable = M90A_2_DisIntMicTb_UMA;
            *TotalVerbTableNumber = sizeof(M90A_2_DisIntMicTb_UMA) / sizeof(SB_HDA_VERB_TABLE); 
        }
    } else if (BoardId == 2) {
        *VerbTable = M848Z_OemVerbTb_dGPU;
        *TotalVerbTableNumber = sizeof(M848Z_OemVerbTb_dGPU) / sizeof(SB_HDA_VERB_TABLE);
        if (SetupData.AudioIntelSpeaker == 0 && SetupData.AudioMicroPhone == 0) {
            *VerbTable = M848Z_DisIntSpkAndMicTb_dGPU;
            *TotalVerbTableNumber = sizeof(M848Z_DisIntSpkAndMicTb_dGPU) / sizeof(SB_HDA_VERB_TABLE); 
        } else if (SetupData.AudioIntelSpeaker == 0) {
            *VerbTable = M848Z_DisIntSpkTb_dGPU;
            *TotalVerbTableNumber = sizeof(M848Z_DisIntSpkTb_dGPU) / sizeof(SB_HDA_VERB_TABLE); 
        } else if (SetupData.AudioMicroPhone == 0) {
            *VerbTable = M848Z_DisIntMicTb_dGPU;
            *TotalVerbTableNumber = sizeof(M848Z_DisIntMicTb_dGPU) / sizeof(SB_HDA_VERB_TABLE); 
        }
    } else if (BoardId == 3) {
        *VerbTable = M940z_OemVerbTb_dGPU;
        *TotalVerbTableNumber = sizeof(M940z_OemVerbTb_dGPU) / sizeof(SB_HDA_VERB_TABLE);
        if (SetupData.AudioIntelSpeaker == 0 && SetupData.AudioMicroPhone == 0) {
            *VerbTable = M940z_DisIntSpkAndMicTb_dGPU;
            *TotalVerbTableNumber = sizeof(M940z_DisIntSpkAndMicTb_dGPU) / sizeof(SB_HDA_VERB_TABLE); 
        } else if (SetupData.AudioIntelSpeaker == 0) {
            *VerbTable = M940z_DisIntSpkTb_dGPU;
            *TotalVerbTableNumber = sizeof(M940z_DisIntSpkTb_dGPU) / sizeof(SB_HDA_VERB_TABLE); 
        } else if (SetupData.AudioMicroPhone == 0) {
            *VerbTable = M940z_DisIntMicTb_dGPU;
            *TotalVerbTableNumber = sizeof(M940z_DisIntMicTb_dGPU) / sizeof(SB_HDA_VERB_TABLE); 
        }
    } else if (BoardId == 4) {
        *VerbTable = M848Z_OemVerbTb_UMA;
        *TotalVerbTableNumber = sizeof(M848Z_OemVerbTb_UMA) / sizeof(SB_HDA_VERB_TABLE);
        if (SetupData.AudioIntelSpeaker == 0 && SetupData.AudioMicroPhone == 0) {
            *VerbTable = M848Z_DisIntSpkAndMicTb_UMA;
            *TotalVerbTableNumber = sizeof(M848Z_DisIntSpkAndMicTb_UMA) / sizeof(SB_HDA_VERB_TABLE); 
        } else if (SetupData.AudioIntelSpeaker == 0) {
            *VerbTable = M848Z_DisIntSpkTb_UMA;
            *TotalVerbTableNumber = sizeof(M848Z_DisIntSpkTb_UMA) / sizeof(SB_HDA_VERB_TABLE); 
        } else if (SetupData.AudioMicroPhone == 0) {
            *VerbTable = M848Z_DisIntMicTb_UMA;
            *TotalVerbTableNumber = sizeof(M848Z_DisIntMicTb_UMA) / sizeof(SB_HDA_VERB_TABLE); 
        }
    }
//EIP591635 [USI][Lenovo-AIO][M90a-2] "internal speaker" set disable, it can work in OS. <<*
//EIP591642 [USI][Lenovo-AIO][M90a-2] "Microphone" set disable, it still can record in OS. <<*    
    
    /*
    if (SetupData.InternalSpeaker == 0 && SetupData.Microphone == 0) {
        *VerbTable = DisIntSpkAndMicTbl;
        PEI_TRACE((-1, PeiServices, "DisIntSpkAndMicTbl\n"));
    }
    else if (SetupData.InternalSpeaker == 0) {
        *VerbTable = DisIntSpkTbl;
        PEI_TRACE((-1, PeiServices, "DisIntSpkTbl\n"));
    }
    else if (SetupData.Microphone == 0) {
        *VerbTable = DisIntMicTbl;
        PEI_TRACE((-1, PeiServices, "DisIntMicTbl\n"));
    }
    */
    DEBUG ((DEBUG_INFO, "Oem override SbHdaVerbTableOverride() End\n"));

    return EFI_SUCCESS;
}

//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2017, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
