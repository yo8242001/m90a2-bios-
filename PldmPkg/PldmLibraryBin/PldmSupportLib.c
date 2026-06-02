//*****************************************************************//
//*****************************************************************//
//**                                                             **//
//**         (C)Copyright 2017, American Megatrends, Inc.        **//
//**                                                             **//
//**                     All Rights Reserved.                    **//
//**                                                             **//
//**    5555 Oakbrook Pkwy, Norcross, Suite 200, Georgia 30093   **//
//**                                                             **//
//**                     Phone (770)-246-8600                    **//
//**                                                             **//
//*****************************************************************//
//*****************************************************************//
//*****************************************************************//

//**********************************************************************
// $Header:  $
//
// $Revision: $
//
// $Date:  $
//**********************************************************************
// Revision History
// ----------------
// $Log:  $
//
//
//**********************************************************************
//<AMI_FHDR_START>
//
// Name:  		PldmSupportLib.c
//
// Description:	 Pldm support library
//
//<AMI_FHDR_END>

#include "Efi.h"
#include "Token.h"
#include <Library/DebugLib.h>
#include "PldmImportTableElink.h"

CHAR8 *gMappingLangArr[] = {PLDM_MAPPING_LANGUAGE };
UINTN gMappingLangCount = sizeof(gMappingLangArr)/sizeof(const CHAR8 *);

UINTN GetPLDMMappingCount()
{
    return gMappingLangCount;
}

CHAR8** GetPLDMMappingLanguageID()
{
	    return (CHAR8**)gMappingLangArr;
}

/**
  Before execution of Importing PLDM table, this function will invoke all the 
  before hook function which is provided by the user according to requirement.

  @retval VOID
 
**/
VOID BeforeImportingPldmTableHooks()
{
    UINTN FnCount = 0;
    DEBUG((DEBUG_ERROR, "BeforeImportingPldmTableHooks executing\n"));

    for ( FnCount = 0; NULL != PldmImportTblBefore_HookList[FnCount]; FnCount++ )
    {
        DEBUG((DEBUG_ERROR, "BeforeImportingPldmTableHooks: FnCount =  %d\n", FnCount));
        PldmImportTblBefore_HookList[FnCount]();  
    }
}

/**
  After completion of Importing PLDM table, this function will invoke all the 
  after hook function which is provided by the user according to requirement.

  @retval VOID
 
**/
VOID AfterImportingPldmTableHooks()
{
    UINTN FnCount = 0;
    DEBUG((DEBUG_ERROR, "AfterImportingPldmTableHooks Executing\n"));

    for ( FnCount = 0; NULL != PldmImportTblAfter_HookList[FnCount]; FnCount++ )
        {
        DEBUG((DEBUG_ERROR, "AfterImportingPldmTableHooks: FnCount Count =  %d\n", FnCount));
        PldmImportTblAfter_HookList[FnCount]();  
        }
}

/**
  Before execution of Exporting PLDM table, this function will invoke all the 
  after hook function which is provided by the user according to requirement.

  @retval VOID
 
**/
VOID BeforeExportingPldmTableHooks()
{
    UINTN FnCount = 0;
    DEBUG((DEBUG_ERROR, "gExportTblBeforeSize \n"));

    for ( FnCount = 0; NULL != PldmExportTblBefore_HookList[FnCount]; FnCount++ )
    {
        DEBUG((DEBUG_ERROR, "Export Tbl FnCount =  %d\n", FnCount));
        PldmExportTblBefore_HookList[FnCount]();  
    }
}

/**
  After completion of Exporting PLDM table, this function will invoke all the 
  after hook function which is provided by the user according to requirement.

  @retval VOID
 
**/
VOID AfterExportingPldmTableHooks()
{
    UINTN FnCount = 0;
    DEBUG((DEBUG_ERROR, "gExportTblAfterSize\n"));

    for ( FnCount = 0; NULL != PldmExportTblAfter_HookList[FnCount]; FnCount++ )
        {
        DEBUG((DEBUG_ERROR, "FnCount Count =  %d\n", FnCount));
        PldmExportTblAfter_HookList[FnCount]();  
        }
}

BOOLEAN PCDValue_SignalSetupEnterGuid()
{
    return PcdGetBool (PcdSignalSetupEnterGuidBeforeImport) ;
}


/**
  Return the token value CAPSULE_PLDM_SIZE.

  @retval UINTN
 
**/

UINTN GetCapsulePldmSize ()
{
    return CAPSULE_PLDM_SIZE;
}


//*****************************************************************//
//*****************************************************************//
//**                                                             **//
//**         (C)Copyright 2017, American Megatrends, Inc.        **//
//**                                                             **//
//**                     All Rights Reserved.                    **//
//**                                                             **//
//**    5555 Oakbrook Pkwy, Norcross, Suite 200, Georgia 30093   **//
//**                                                             **//
//**                     Phone (770)-246-8600                    **//
//**                                                             **//
//*****************************************************************//
//*****************************************************************//
