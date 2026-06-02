//*****************************************************************
//*****************************************************************
//**                                                             **
//**        (C)Copyright 1985-2019, American Megatrends, Inc.    **
//**                                                             **
//**                       All Rights Reserved.                  **
//**                                                             **
//**    5555 Oakbrook Pkwy, Building 200,Norcross, Georgia 30093 **
//**                                                             **
//**                       Phone (770)-246-8600                  **
//**                                                             **
//*****************************************************************
//*****************************************************************

/** @file vars.c
    Pldm tables for SCE environment

**/

//---------------------------------------------------------------------------
//extern "C" {
//#include <Efi.h>
//#include <EfiLib.h>
//}
//#include <Stdio.h>
//#include <Stdlib.h>
//#include <String.h>
//#include <CType.h>
#include <AmiSceCommon.h>

#include "vars.h"
//----------------------------------------------------------------------------
#define STRING_GUID_LEN 36
#define WC_MAX_LENGTH 1024
#define MAX_LENGTH 1024

extern EFI_RUNTIME_SERVICES    *gRT;

/**
    Set Variable to NVRAM
     
	@param IN CHAR16 *VariableName - Variable Name
	@param IN EFI_GUID *VariableGuid - Variable GUID
	@param IN UINT32 Attributes - Variable Attributes
	@param IN UINTN Size - Variable Data Size
	@param IN UINT8 *Buffer - Variable Data
   	
	@retval EFI_STATUS
     
**/

EFI_STATUS SetNvramVariable( CHAR16 *VariableName, EFI_GUID *VariableGuid,
                          UINT32 Attributes, UINTN Size, UINT8 *Buffer )
{
  return gRT->SetVariable ( VariableName, VariableGuid, Attributes, Size,
                          ( VOID* )Buffer );
}

/**
    Get Variable from NVRAM
     
	@param IN CHAR16 *VariableName - Variable Name
	@param IN EFI_GUID *VariableGuid - Variable GUID
	@param IN UINT32 Attributes - Variable Attributes
	@param OUT UINTN *VarSize - Variable Size
   	
	@retval EFI_STATUS
     
**/

#if 1
EFI_STATUS GetNvramVariable( CHAR16 *Name, EFI_GUID *VendorGuid, UINT32 *Attributes,
                       UINTN *VarSize, UINT8 *Buffer )
{
    EFI_STATUS              Status;

    //
    // Call the real function
    //
    Status = gRT->GetVariable (
        Name,
        VendorGuid,
        Attributes,
        VarSize,
        Buffer
        );

    return Status;
}
#else
VOID *GetNvramVariable( CHAR16 *Name, EFI_GUID *VendorGuid, UINT32 *Attributes,
                       UINTN *VarSize )
{
    EFI_STATUS              Status;
    VOID                    *Buffer = NULL;
    UINTN                   BufferSize = 100;

    //
    // Call the real function
    //

    while (GrowBuffer (&Status, &Buffer, BufferSize))
    {
      Status = gRT->GetVariable (
                  Name,
                  VendorGuid,
                  Attributes,
                  &BufferSize,
                  Buffer
                  );
    }

    *VarSize = Buffer? BufferSize : 0;

    return Buffer;
}
#endif

/**
    Get the Next Variable Info from NVRAM
     
	@param OUT UINTN *VariableNameSize - Variable Size
	@param OUT CHAR16 *VariableName - Variable Name
	@param IN EFI_GUID *VariableGuid - Variable GUID
   	
	@retval EFI_STATUS
     
**/
EFI_STATUS GetNextNvramVariable( UINTN *VariableNameSize, CHAR16 *VariableName, EFI_GUID *VariableGuid )
{
  return gRT->GetNextVariableName(VariableNameSize,
                                         VariableName,
                                         VariableGuid
                                         );
}

//*****************************************************************
//*****************************************************************
//**                                                             **
//**        (C)Copyright 1985-2019, American Megatrends, Inc.    **
//**                                                             **
//**                       All Rights Reserved.                  **
//**                                                             **
//**    5555 Oakbrook Pkwy, Building 200,Norcross, Georgia 30093 **
//**                                                             **
//**                       Phone (770)-246-8600                  **
//**                                                             **
//*****************************************************************
//*****************************************************************