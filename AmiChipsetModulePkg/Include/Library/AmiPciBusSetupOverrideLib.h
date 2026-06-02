//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file
    Contains the function declarations for PCI Express Setup override
    function.
*/

#ifndef __AmiPciBusSetupOverrideLib__H__
#define __AmiPciBusSetupOverrideLib__H__

//---------------------------------------------------------------------------
#include <Token.h>
#include <PciBus.h>
#include <PciSetup.h>

//---------------------------------------------------------------------------

#ifdef __cplusplus
extern "C" {
#endif

EFI_STATUS 
PciSetupDataOverrideHook (
    IN PCI_DEV_INFO               *PciDevInfo
);

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif

