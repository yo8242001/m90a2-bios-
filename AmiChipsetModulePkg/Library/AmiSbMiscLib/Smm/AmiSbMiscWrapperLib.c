//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmiSbMiscWrapperLib.c
    South Bridge Miscellaneous functions Library implementation

*/
// Do NOT include AmiCspLib / SbCspLib / NbCspLib
#include <Token.h>
#include <Sb.h>
#include <SbElinks.h>
#include <Capsule.h>
#include <Guid/CapsuleVendor.h>
#include <AmiLib.h>
#include <Library/AmiChipsetIoLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>

/**
    This function checks L"CapsuleUpdateData" exist or not 
	and perform warm reset during Dxe/Smm phase.

    @param VOID
    @retval VOID
**/
VOID
EFIAPI
CspLibCapsuleUpdateResetWrapper(
    VOID
)
{
    EFI_STATUS              Status = EFI_NOT_FOUND;
    EFI_GUID                EfiCapsuleVendorGuid = EFI_CAPSULE_VENDOR_GUID;
    EFI_PHYSICAL_ADDRESS    IoData;
    UINTN                   Size = sizeof(EFI_PHYSICAL_ADDRESS);
    EFI_GUID                SbWarmResetGuid = SB_WARM_RESET_GUID;
    CHAR16                  SbWarmResetVar[] = SB_WARM_RESET_VARIABLE;
    UINT32                  SbWarmResetFlag = SB_WARM_RESET_TAG;

    Status = gRT->GetVariable(
                    EFI_CAPSULE_VARIABLE_NAME, 
                    &EfiCapsuleVendorGuid, 
                    NULL, 
                    &Size, 
                    &IoData);
                    
    if (Status == EFI_SUCCESS) {
    	Status = gRT->SetVariable( 
                    	SbWarmResetVar, \
                    	&SbWarmResetGuid, \
                    	EFI_VARIABLE_NON_VOLATILE | \
                    	EFI_VARIABLE_BOOTSERVICE_ACCESS | \
                    	EFI_VARIABLE_RUNTIME_ACCESS, \
                    	sizeof(SbWarmResetFlag), \
                    	&SbWarmResetFlag );
    	//
    	// In case there are pending capsules to process, need to flush the cache.
    	//
    	AsmWbinvd ();
    }
}

