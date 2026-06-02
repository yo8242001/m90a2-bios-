//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file SbHdaVerbTableLib.h
    This header file define South bridge HDA Verb Table Override  
    function and the necessary structures

*/
#ifndef  _AMI_SB_HDA_VERB_TABLE_LIB_H   //To Avoid this header get compiled twice
#define  _AMI_SB_HDA_VERB_TABLE_LIB_H

#include <Include/HDAVBTBL.h>

EFI_STATUS
SbHdaVerbTableOverride (
    IN CONST EFI_PEI_SERVICES   **PeiServices,
    IN OUT SB_HDA_VERB_TABLE    **VerbTable,
    OUT UINT8                   *TotalVerbTableNumber
);
VOID 
AmiInstallOemHdaVerbTables (
    IN CONST EFI_PEI_SERVICES    **PeiServices,
    IN SI_POLICY_PPI     	     *SiPolicy,
    IN VOID                      *FspsUpd
);

#endif

