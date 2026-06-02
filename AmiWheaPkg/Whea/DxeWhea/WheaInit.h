//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2013, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
//**********************************************************************
// $Header:  $
//
// $Revision:  $
//
// $Date:  $
//
//**********************************************************************
//<AMI_FHDR_START>
//----------------------------------------------------------------------------
//
// Name:		WheaInit.h
//
// Description:	Contains list of include files for Whea
//
//----------------------------------------------------------------------------
//<AMI_FHDR_END>

#ifndef _EFI_WHEA_INIT_H
#define _EFI_WHEA_INIT_H


#include "Efi.h"
#include <IndustryStandard/Acpi.h>
#include <Protocol/AcpiTable.h>
#include <Library/DebugLib.h>
#include <Library/UefiLib.h>
#include "Whea.h"
#include "Token.h"
#include "WheaHest.h"
#include "WheaBert.h"
#include <AmiCompatibilityPkg/Include/AcpiRes.h>


//Niranjani comments
//#include <Include/AmiLib.h>
//#include <Library/BaseMemoryLib/MemLibInternals.h>
//#include <Library/IoLib.h>
//#include <Library/BaseMemoryLib.h>
// #include <Library/UefiBootServicesTableLib.h>
//#include <Library/UefiRuntimeServicesTableLib.h>
//#include <Library/PcdLib.h>


#define AppendDevicePath                    DPAdd


extern EFI_BOOT_SERVICES             *gBS,*pBS;
extern EFI_RUNTIME_SERVICES          *gRT;
extern EFI_SYSTEM_TABLE              *gST;


WHEA_MODULE_PRIVATE_DATA   *mWheaData;

#endif

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2013, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**         5555 Oakbrook Pkwy, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
