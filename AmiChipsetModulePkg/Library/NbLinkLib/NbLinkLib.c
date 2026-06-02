//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

//-------------------------------------------------------------------------
// Include(s)
//-------------------------------------------------------------------------
#include <Token.h>
#include <PiPei.h>
#include <Setup.h>
#include <NbSetupData.h>
#include <Library/DebugLib.h>

//-------------------------------------------------------------------------
// Variable and External Declaration(s)
//-------------------------------------------------------------------------
// Variable Declaration(s)


/**
    This function returns NB Chipset setup data from system SetupData
    variable 

    @param Services Pointer to PeiServices or RuntimeServices
        structure  
    @param NbSetupData Pointer to custom setup data to return
    @param SetupData Pointer to system setup data.
    @param Pei Pei flag. If TRUE we are in PEI phase

    @retval VOID
**/
VOID
NbSetupCallbacks (
    IN VOID              *Services,
    IN OUT NB_SETUP_DATA *NbSetupData,
    IN SETUP_DATA        *SetupData,
    IN BOOLEAN           Pei
    )
{

    if (NbSetupData == NULL) {
        DEBUG ((DEBUG_INFO, "NbSetupCallbacks: NbSetupData is NULL !!\n"));
        ASSERT_EFI_ERROR (EFI_INVALID_PARAMETER);
        return;
    }

    DEBUG ((DEBUG_INFO, "NbSetupCallbacks start.....\n"));
	
    NbSetupData->PrimaryPeg             = 0;
    NbSetupData->PrimaryPcie            = 0;
    NbSetupData->DetectNonComplaint     = 0;

    if (SetupData != NULL) {
#if defined (NB_SETUP_SUPPORT) && (NB_SETUP_SUPPORT == 1)
        NbSetupData->PrimaryPeg             = SetupData->PrimaryPeg;
        NbSetupData->PrimaryPcie            = SetupData->PrimaryPcie;
        NbSetupData->DetectNonComplaint     = SetupData->DetectNonComplaint;
#endif
    }

    DEBUG ((DEBUG_INFO, "NbSetupCallbacks ends.....\n"));

}

