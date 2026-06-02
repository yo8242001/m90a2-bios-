//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
/** @file 
AmiRomIntegrityCheck.h

*/

#ifndef _AMI_ROM_INTEGRITY_CHECK__H_
#define _AMI_ROM_INTEGRITY_CHECK__H_

#include <AmiRomLayout.h>

typedef enum _STATUS_ROMLAYOUT_CHANGED {
	STATUS_UNCHECKED,	///< Unchecked yet
	STATUS_UNCHANGED,	///< Unchanged
	STATUS_CHANGED		///< Changed
} STATUS_ROMLAYOUT_CHANGED;

/// Defines type to override RomLayout changes
///
typedef enum _OVERRIDE_OPTION {
	OverrideNone,		///< Nothing
	OverrideAbort,		///< Abort Flash Process
	OverrideForce,		///< Continue Flash Process by New Image's RomLayout
	OverrideEntire,		///< Update New Image Entirely
	OverrideMax
} OVERRIDE_OPTION;

EFI_STATUS AmiRomImageIntegrityCheck (
	UINT8					*RomImage,
	UINT32					RomSize
);

EFI_STATUS UefiRomImageIntegrityCheck (
	VOID					*FvHeader,
	UINT32					FvLength
);

EFI_STATUS PromptUserForRomLayoutOverrideOption (
	OVERRIDE_OPTION			*Option
);

EFI_STATUS GetNewRomLayoutTable (
	AMI_ROM_LAYOUT_HEADER	**RomLayout
);

#endif	// _AMI_ROM_INTEGRITY_CHECK__H_
