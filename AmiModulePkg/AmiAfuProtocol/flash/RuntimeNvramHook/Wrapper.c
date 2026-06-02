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
/** @file 
Wrapper.c

This file provides AFRI read/write and wrapper functions.

*/
//**********************************************************************
//<AMI_FHDR_START>
//
// Name: Wrapper.cpp
//
// Description:
//
//<AMI_FHDR_END>
//**********************************************************************
#include <AmiDxeLib.h>
#include <AmiLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include "FakeNvramVar.h"

#define MAX_VAR_SIZE 1024

static EFI_GUID guidFakeVar		= AMI_FIRMWARE_RUNTIME_INTERFACE_GUID;
static EFI_GUID guidSsiFlash	= AMI_FRI_FLASH_HANDLER_GUID;
static EFI_GUID guidOfbd		= AMI_FRI_OFBD_HANDLER_GUID;
static EFI_GUID guidCapsule		= AMI_FRI_CAPSULE_HANDLER_GUID;

static AMI_FRI_WRAP_DATA	var;

const UINT32    SizeStringBuffer = 0x40;


static EFI_STATUS WRAP_FlashApiWrite()
{
    EFI_STATUS			status;
 
    status = gRT->SetVariable(
                            AMI_FIRMWARE_RUNTIME_INTERFACE_WSTR, // convert to wide string
                            &guidFakeVar, // pointer to GUID
                            EFI_VARIABLE_NON_VOLATILE,                          // attribute
                            (UINTN)sizeof(AMI_FRI_WRAP_DATA),                                        // variable size
                            (VOID *)&var);
	return status;
}

static EFI_STATUS WRAP_FlashApiRead()
{
    EFI_STATUS			status;
	UINT8				varData[1024];
	UINT32				varSize = 1024;

	status = gRT->GetVariable(
	                    AMI_FIRMWARE_RUNTIME_INTERFACE_WSTR, // convert to wide string
	                    &guidFakeVar,                                               // pointer to GUID
	                    0,                                                  // attribute
	                    (UINTN *)&varSize,                                      // variable size
	                    varData);
	
	
	
	if (EFI_SUCCESS == status)
	{
		MemCpy((VOID *)&var, (VOID *)varData, sizeof(AMI_FRI_WRAP_DATA));
	}

	return status;
}

EFI_STATUS WRAP_FlashApiWrapper(UINT8 *Data, UINT32 Size, BOOLEAN IsRead)
{
    EFI_STATUS			status;

	var.AmiFriDataHdr.HeaderLength	= sizeof(AMI_FRI_DATA_HEADER);
	var.AmiFriDataHdr.Revision		= 0;
	var.AmiFriDataHdr.UintnSize		= sizeof(UINTN);
	var.AmiFriDataHdr.ReturnValue	= AFRI_SUCCESSFUL;

	var.AmiEfiSmmCommHdr.HeaderGuid		= guidSsiFlash;
	var.AmiEfiSmmCommHdr.MessageLength	= Size;

	MemCpy((VOID *)&(var.Buffer), (VOID *)Data, Size);
	status = WRAP_FlashApiWrite();

	if (IsRead && status == EFI_SUCCESS) {
		status = WRAP_FlashApiRead();
		MemCpy((VOID *)Data, (VOID *)&(var.Buffer), Size);
	}

	return status;
}

EFI_STATUS WRAP_OfbdApiWrapper(UINT8 *Data, UINT32 Size, BOOLEAN IsRead)
{
    EFI_STATUS			status;

	var.AmiFriDataHdr.HeaderLength	= sizeof(AMI_FRI_DATA_HEADER);
	var.AmiFriDataHdr.Revision		= 0;
	var.AmiFriDataHdr.UintnSize		= sizeof(UINTN);
	var.AmiFriDataHdr.ReturnValue	= AFRI_SUCCESSFUL;

	var.AmiEfiSmmCommHdr.HeaderGuid		= guidOfbd;
	var.AmiEfiSmmCommHdr.MessageLength	= Size;

	MemCpy((VOID *)&(var.Buffer), (VOID *)Data, Size);
	status = WRAP_FlashApiWrite();

	if (IsRead && status == EFI_SUCCESS) {
		status = WRAP_FlashApiRead();
		MemCpy((VOID *)Data, (VOID *)&(var.Buffer), Size);
	}

	return status;
}

EFI_STATUS WRAP_CapsuleApiWrapper(UINT8 *Data, UINT32 Size, BOOLEAN IsRead)
{
    EFI_STATUS			status;

	var.AmiFriDataHdr.HeaderLength	= sizeof(AMI_FRI_DATA_HEADER);
	var.AmiFriDataHdr.Revision		= 0;
	var.AmiFriDataHdr.UintnSize		= sizeof(UINTN);
	var.AmiFriDataHdr.ReturnValue	= AFRI_SUCCESSFUL;

	var.AmiEfiSmmCommHdr.HeaderGuid		= guidCapsule;
	var.AmiEfiSmmCommHdr.MessageLength	= Size;

	MemCpy((VOID *)&(var.Buffer), (VOID *)Data, Size);
	status = WRAP_FlashApiWrite();

	if (IsRead && status == EFI_SUCCESS) {
		status = WRAP_FlashApiRead();
		MemCpy((VOID *)Data, (VOID *)&(var.Buffer), Size);
	}

	return status;
}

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

