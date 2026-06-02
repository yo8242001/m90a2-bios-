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
FlashLibHelper.c

*/
//**********************************************************************
//<AMI_FHDR_START>
//
// Name: FlashLib.cpp
//
// Description:
//
//<AMI_FHDR_END>
//**********************************************************************
#include <AmiLib.h>

#include "FakeNvramVar.h"

#define ANCHOR_POINT	45

static AFRI_FLASH_UTILITY_BUFFER	AfriFlashBuffer;

EFI_STATUS Flash_PhysicalMemorySave (
	UINT32		Operation,
	VOID		*Data
)
{
	UINT8	Implemented;

	switch (Operation) {
		case WRAP_FLASH_ENABLE :
		case WRAP_FLASH_ERASE :
		case WRAP_FLASH_WRITE :
		case WRAP_FLASH_READ :
			MemCpy((VOID *)&AfriFlashBuffer, (VOID *)Data, sizeof(AFRI_FLASH_UTILITY_BUFFER));
			break;
		case WRAP_GET_FLASH_INFO :
			Implemented = ((AFRI_FLASH_UTILITY_BUFFER *)Data)->ControlBlock.BiosInfo.Implemented;
			MemCpy((VOID *)&AfriFlashBuffer, (VOID *)Data, sizeof(AFRI_FLASH_UTILITY_BUFFER));
			((AFRI_FLASH_UTILITY_BUFFER *)Data)->ControlBlock.BiosInfo.Implemented = Implemented;
			break;
	}
	return EFI_SUCCESS;
}

EFI_STATUS Flash_PhysicalMemoryLoad (
	UINT32		Operation,
	VOID		*Data
)
{
	UINT8	Implemented;

	switch (Operation) {
		case WRAP_FLASH_ENABLE :
		case WRAP_FLASH_ERASE :
		case WRAP_FLASH_WRITE :
		case WRAP_FLASH_READ :
			MemCpy((VOID *)Data, (VOID *)&AfriFlashBuffer, sizeof(AFRI_FLASH_UTILITY_BUFFER));
			break;
		case WRAP_GET_FLASH_INFO :
			Implemented = ((AFRI_FLASH_UTILITY_BUFFER *)Data)->ControlBlock.BiosInfo.Implemented;
			MemCpy((VOID *)Data, (VOID *)&AfriFlashBuffer, sizeof(AFRI_FLASH_UTILITY_BUFFER));
			((AFRI_FLASH_UTILITY_BUFFER *)Data)->ControlBlock.BiosInfo.Implemented = Implemented;
			break;
	}
	return EFI_SUCCESS;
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
//**********************************************************************
