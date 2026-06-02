//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmiCspVariables.h
    Ami Csp Variables Header file.

**/
#ifndef __AMI_CSP_VARIABLES_H__
#define __AMI_CSP_VARIABLES_H__

// Define setup's names
#define AMI_CPU_SETUP_NAME   L"CpuSetup"
#define AMI_ME_SETUP_NAME    L"MeSetup"
#define AMI_NB_SETUP_NAME    L"SaSetup"
#define AMI_SB_SETUP_NAME    L"PchSetup"
#define AMI_SI_SETUP_NAME    L"SiSetup"

// Define setup structure's names
#define AMI_CPU_SETUP   CPU_SETUP
#define AMI_ME_SETUP    ME_SETUP
#define AMI_NB_SETUP    SA_SETUP
#define AMI_SB_SETUP    PCH_SETUP
#define AMI_SI_SETUP    SI_SETUP

// Define setup guids' names
#define AMI_CPU_SETUP_GUID   CPU_SETUP_GUID
#define AMI_ME_SETUP_GUID    ME_SETUP_GUID
#define AMI_NB_SETUP_GUID    SA_SETUP_GUID
#define AMI_SB_SETUP_GUID    PCH_SETUP_GUID
#define AMI_SI_SETUP_GUID    SI_SETUP_GUID

#include <AmiSetupVariable.h>
#endif

