//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AcpiModeEnable.c
    Provide functions to enable and disable ACPI mode

**/

//----------------------------------------------------------------------------
// Include(s)
//----------------------------------------------------------------------------
#include <Token.h>
#include <AmiDxeLib.h>
#include <Sb.h>
#include <Library/SbCspLib.h>
#include <Protocol/SmmBase2.h>
#include <Protocol/SmmSwDispatch2.h>
#include <Protocol/DevicePath.h>
#include <Protocol/AcpiModeEnable.h>
#include <Library/SmmServicesTableLib.h>
#include <Library/PchInfoLib.h>
#include <SbElinks.h>
#include <Library/GpioPrivateLib.h>

//----------------------------------------------------------------------------
// Variable and External Declaration(s)
//----------------------------------------------------------------------------
// Variable Declaration(s)

EFI_STATUS
EFIAPI
EfiAcpiEnRegister(
    IN EFI_ACPI_DISPATCH_PROTOCOL   *This,
    IN EFI_ACPI_DISPATCH            Function,
    OUT EFI_HANDLE                  *Handle
);

EFI_STATUS
EFIAPI
EfiAcpiEnUnregister(
    IN EFI_ACPI_DISPATCH_PROTOCOL   *This,
    IN EFI_HANDLE                   Handle
);

EFI_STATUS
EFIAPI
EfiAcpiDisRegister(
    IN EFI_ACPI_DISPATCH_PROTOCOL   *This,
    IN EFI_ACPI_DISPATCH            Function,
    OUT EFI_HANDLE                  *Handle
);

EFI_STATUS
EFIAPI
EfiAcpiDisUnregister(
    IN EFI_ACPI_DISPATCH_PROTOCOL   *This,
    IN EFI_HANDLE                   Handle
);

EFI_ACPI_DISPATCH_PROTOCOL gEfiAcpiEnDispatchProtocol = {
    EfiAcpiEnRegister,
    EfiAcpiEnUnregister
};

EFI_ACPI_DISPATCH_PROTOCOL gEfiAcpiDisDispatchProtocol = {
    EfiAcpiDisRegister,
    EfiAcpiDisUnregister
};

ACPI_DISPATCH_LINK  *gAcpiEnDispatchHead = 0; 
ACPI_DISPATCH_LINK  *gAcpiEnDispatchTail = 0;
ACPI_DISPATCH_LINK  *gAcpiDisDispatchHead = 0;
ACPI_DISPATCH_LINK  *gAcpiDisDispatchTail = 0;

typedef VOID (ACPI_MODE_CALLBACK) (
    IN EFI_HANDLE                   DispatchHandle,
    IN CONST EFI_SMM_SW_REGISTER_CONTEXT  	*DispatchContext
);

extern ACPI_MODE_CALLBACK ACPI_ENABLE_CALL_BACK_LIST EndOfAcpiCallBackList;
ACPI_MODE_CALLBACK* AcpiEnableCallbackList[] = {ACPI_ENABLE_CALL_BACK_LIST NULL};

extern ACPI_MODE_CALLBACK ACPI_DISABLE_CALL_BACK_LIST EndOfAcpiCallBackList;
ACPI_MODE_CALLBACK* AcpiDisableCallbackList[] = {ACPI_DISABLE_CALL_BACK_LIST NULL};

UINT8  gFirstInFlag = 0;
UINT16 wPM1_SaveState;
UINT32 dGPE_SaveState;

// GUID Definition(s)

/**
    Create and add link to specified list.

    @param Size - The size of the Link
    @param Head - Pointer to the head of the Link
    @param Tail - Pointer to the tail of the Link

    @retval VOID Pointer

    @note  Here is the control flow of this function:
              1. Allocate Link in SMM Pool.
              2. Add Link to end.
              3. Return Link address.

**/

VOID *
AddLink(
    IN UINT32       Size,
    IN VOID         **Head,
    IN VOID         **Tail
)
{
    VOID *Link;

    if (pSmst->SmmAllocatePool(EfiRuntimeServicesData, Size, (VOID**)&Link) != EFI_SUCCESS) return 0;

    ((GENERIC_LINK*)Link)->Link = 0;
    if (!*Head)
    {
        *Head = *Tail = Link;
    }
    else
    {
        ((GENERIC_LINK*)*Tail)->Link = Link;
        *Tail = Link;
    }

    return Link;
}

/**
    Remove link from specified list.

    @param Handle - EFI Handle
    @param Head - Pointer to the head of the Link
    @param Tail - Pointer to the tail of the Link

    @retval BOOLEAN
            TRUE if link was removed. FALSE if link not in the list.

    @note  Here is the control flow of this function:
              1. Search link list for Link.
              2. Remove link from list.
              3. Free link.

**/

BOOLEAN
RemoveLink(
    IN EFI_HANDLE   Handle,
    IN VOID         **Head,
    IN VOID         **Tail
)
{
    GENERIC_LINK *PrevLink, *Link;

    PrevLink = *Head;

    // Is link first. Link address is the same as the Handle.
    if (((GENERIC_LINK*)*Head) == Handle)
    {
        if (PrevLink == *Tail) *Tail = 0; // If Tail = Head, then 0.
        *Head = PrevLink->Link;
        pSmst->SmmFreePool(PrevLink);
        return TRUE;
    }

    // Find Link.
    for (Link = PrevLink->Link; Link; PrevLink = Link, Link = Link->Link)
    {
        if (Link == Handle)     // Link address is the same as the Handle.
        {
            if (Link == *Tail) *Tail = PrevLink;
            PrevLink->Link = Link->Link;
            pSmst->SmmFreePool(Link);
            return TRUE;
        }
    }

    return FALSE;
}

/**
    Register a Link on ACPI enable SMI.

    @param This - Pointer to ACPI dispatch protocol
    @param Function - A function to be dispatched.
    @param Handle - Pointer to EFI Handle

    @retval EFI Handle & EFI_STATUS

    @note  Here is the control flow of this function:
              1. Verify if Context if valid. If invalid,
                 return EFI_INVALID_PARAMETER.
              2. Allocate structure and add to link list.
              3. Fill link.
              4. Enable SMI Source.

**/

EFI_STATUS
EFIAPI
EfiAcpiEnRegister(
    IN EFI_ACPI_DISPATCH_PROTOCOL   *This,
    IN EFI_ACPI_DISPATCH            Function,
    OUT EFI_HANDLE                  *Handle
)
{
    ACPI_DISPATCH_LINK *NewLink;

    NewLink = AddLink(sizeof(ACPI_DISPATCH_LINK), \
                      (VOID **)&gAcpiEnDispatchHead, \
                      (VOID **)&gAcpiEnDispatchTail);
    if (!NewLink) return EFI_OUT_OF_RESOURCES;

    NewLink->Function   = Function;
    *Handle = NewLink;

    return EFI_SUCCESS;
}

/**
    Unregister a Link on ACPI enable SMI.

    @param This - Pointer to ACPI dispatch protocol
    @param Handle - EFI Handle

    @retval EFI_STATUS

    @note  Here is the control flow of this function:
              1. Remove link. If no link, return EFI_INVALID_PARAMETER.
              2. Disable SMI Source if no other handlers using source.
              3. Return EFI_SUCCESS.

**/

EFI_STATUS
EFIAPI
EfiAcpiEnUnregister(
    IN EFI_ACPI_DISPATCH_PROTOCOL   *This,
    IN EFI_HANDLE                   Handle
)
{
    if (!RemoveLink(Handle,  (VOID **)&gAcpiEnDispatchHead,  (VOID **)&gAcpiEnDispatchTail))
        return EFI_INVALID_PARAMETER;
    return EFI_SUCCESS;
}

/**
    Register a Link on ACPI disable SMI.

    @param This - Pointer to ACPI dispatch protocol
    @param Function - A function to be dispatched.
    @param Handle - EFI Handle

    @retval EFI Handle & EFI_STATUS

    @note  Here is the control flow of this function:
              1. Verify if Context if valid. If invalid,
                 return EFI_INVALID_PARAMETER.
              2. Allocate structure and add to link list.
              3. Fill link.
              4. Enable SMI Source.

**/

EFI_STATUS
EFIAPI
EfiAcpiDisRegister(
    IN EFI_ACPI_DISPATCH_PROTOCOL   *This,
    IN EFI_ACPI_DISPATCH            Function,
    OUT EFI_HANDLE                  *Handle
)
{
    ACPI_DISPATCH_LINK *NewLink;

    NewLink = AddLink(sizeof(ACPI_DISPATCH_LINK), \
                      (VOID **)&gAcpiDisDispatchHead, \
                      (VOID **)&gAcpiDisDispatchTail);
    if (!NewLink) return EFI_OUT_OF_RESOURCES;

    NewLink->Function   = Function;
    *Handle = NewLink;

    return EFI_SUCCESS;
}

/**
    Unregister a Link on ACPI Disable SMI.

    @param This - Pointer to ACPI dispatch protocol
    @param Handle - EFI Handle

    @retval EFI_STATUS

    @note  Here is the control flow of this function:
              1. Remove link. If no link, return EFI_INVALID_PARAMETER.
              2. Disable SMI Source if no other handlers using source.
              3. Return EFI_SUCCESS.

**/

EFI_STATUS
EFIAPI
EfiAcpiDisUnregister(
    IN EFI_ACPI_DISPATCH_PROTOCOL   *This,
    IN EFI_HANDLE                   Handle
)
{
    if (!RemoveLink(Handle, (VOID **)&gAcpiDisDispatchHead, (VOID **)&gAcpiDisDispatchTail))
        return EFI_INVALID_PARAMETER;
    return EFI_SUCCESS;
}

/**
    Programming the corresponding GPIO pin to generate SCI#.

    @param VOID

    @retval VOID
**/
VOID SbGpioSciInit (VOID)
{
    AMI_OEM_GPIO                GpioTable[] = {AMI_GPIO_SCI_OVERRIDE};
    UINTN                       Size = sizeof(GpioTable) / sizeof(AMI_OEM_GPIO);
    UINTN                       Index;
    UINTN                       MapIndex;
    GPIO_GROUP_TO_GPE_MAPPING   *GpioGpeMap;
    UINT32                      GpioGpeMapLength;
    BOOLEAN                     GpioGroupCorrect;
    
    GpioGetGroupToGpeMapping (&GpioGpeMap, &GpioGpeMapLength);
    
    for (Index = 0; Index < Size; Index++) {
      GpioGroupCorrect = FALSE;
      
      for (MapIndex = 0; MapIndex < GpioGpeMapLength; MapIndex++) {
        if (GpioGpeMap[MapIndex].Group == (UINT32)GpioTable[Index].Group) {
          GpioGroupCorrect = TRUE;
          break;
        }
      }
      
      if (GpioGroupCorrect) {
        SbProgramGpioGPE (GpioTable[Index]);
      }
    }
}

/**
    This function enable ACPI mode by clearing all SMI and
    enabling SCI generation
    This routine is also called on a S3 resume for special ACPI
    programming.
    Status should not be cleared on S3 resume. Enables are
    already taken care of.

    PI 1.1, 1.2
    @param DispatchHandle  - SMI dispatcher handle
    @param *DispatchContext- Points to an optional S/W SMI context
    @param CommBuffer      - Points to the optional communication
        buffer
    @param CommBufferSize  - Points to the size of the optional
        communication buffer

    @retval EFI_STATUS if the new SMM PI is applied.

**/

EFI_STATUS
EFIAPI
EnableAcpiMode(
    IN EFI_HANDLE       DispatchHandle,
    IN CONST VOID       *DispatchContext OPTIONAL,
    IN OUT VOID         *CommBuffer OPTIONAL,
    IN OUT UINTN        *CommBufferSize OPTIONAL
)
{
  ACPI_DISPATCH_LINK      *Link;
  UINTN                   Index;

  DEBUG((DEBUG_INFO, "SB: EnableAcpiMode.\n"));

  if (gFirstInFlag == 0) {
      gFirstInFlag = 1;
      wPM1_SaveState = READ_IO16_PM(R_ACPI_IO_PM1_EN); //PM1_EN
  }

  SbGpioSciInit();

  for (Link = gAcpiEnDispatchHead; Link; Link = Link->Link) {
      Link->Function(Link);
  }

  for (Index = 0; AcpiEnableCallbackList[Index] != NULL; Index++) {
      AcpiEnableCallbackList[Index](DispatchHandle, DispatchContext);
  }

  WRITE_IO8(0x80, SW_SMI_ACPI_ENABLE);

  return EFI_SUCCESS;
}

/**
    This function disables ACPI mode by enabling SMI generation

    PI 1.1, 1.2
    @param DispatchHandle  - SMI dispatcher handle
    @param *DispatchContext- Points to an optional S/W SMI context
    @param CommBuffer      - Points to the optional communication
        buffer
    @param CommBufferSize  - Points to the size of the optional
        communication buffer

    @retval EFI_STATUS if the new SMM PI is applied.

**/

EFI_STATUS
EFIAPI
DisableAcpiMode(
    IN EFI_HANDLE       DispatchHandle,
    IN CONST VOID       *DispatchContext OPTIONAL,
    IN OUT VOID         *CommBuffer OPTIONAL,
    IN OUT UINTN        *CommBufferSize OPTIONAL
)
{
  ACPI_DISPATCH_LINK *Link;
  UINTN              Index;

  //Clear PM Sources and set Enables
  WRITE_IO16_PM(R_ACPI_IO_PM1_STS, 0xffff);
  WRITE_IO16_PM(R_ACPI_IO_PM1_EN, wPM1_SaveState);

  for(Link = gAcpiDisDispatchHead; Link; Link = Link->Link) {
      Link->Function(Link);
  }

  for (Index = 0; AcpiDisableCallbackList[Index] != NULL; Index++) {
      AcpiDisableCallbackList[Index](DispatchHandle, DispatchContext);
  }

  WRITE_IO8(0x80, SW_SMI_ACPI_DISABLE);

  return EFI_SUCCESS;
}

/**
    This function is part of the ACPI mode enable/disable
    driver and invoked during SMM initialization.  As the name
    suggests this function is called from SMM

    @param ImageHandle Handle for this FFS image
    @param SystemTable Pointer to the system table

    @retval EFI_STATUS
**/
EFI_STATUS AcpiModeEnableInSmmFunction(
    IN  EFI_HANDLE          ImageHandle,
    IN  EFI_SYSTEM_TABLE    *SystemTable
)
{
    EFI_STATUS                      Status;
    EFI_HANDLE                      Handle = NULL;
    EFI_SMM_SW_DISPATCH2_PROTOCOL   *SwDispatch = NULL;
    EFI_HANDLE                      DummyHandle = NULL;
    EFI_SMM_SW_REGISTER_CONTEXT     AcpiEnableContext = {SW_SMI_ACPI_ENABLE};
    EFI_SMM_SW_REGISTER_CONTEXT     AcpiDisableContext = {SW_SMI_ACPI_DISABLE};

    Status = InitAmiSmmLib( ImageHandle, SystemTable );
    if (EFI_ERROR(Status)) return Status;

    Status = pSmst->SmmLocateProtocol( &gEfiSmmSwDispatch2ProtocolGuid , \
                                       NULL, \
                                       (VOID **)&SwDispatch );
    if (EFI_ERROR(Status)) return Status;

    Status = SwDispatch->Register( SwDispatch, \
                                   EnableAcpiMode, \
                                   &AcpiEnableContext, \
                                   &Handle );
    if (EFI_ERROR(Status)) return Status;

    Status = pSmst->SmmInstallProtocolInterface (
                      &DummyHandle,
                      &gEfiAcpiEnDispatchProtocolGuid,
                      EFI_NATIVE_INTERFACE,
                      &gEfiAcpiEnDispatchProtocol
                      );
    if (EFI_ERROR(Status)) return Status;

    Status = SwDispatch->Register( SwDispatch, \
                                   DisableAcpiMode, \
                                   &AcpiDisableContext,\
                                   &Handle );
    if (EFI_ERROR(Status)) return Status;

    Status = pSmst->SmmInstallProtocolInterface (
                      &DummyHandle,
                      &gEfiAcpiDisDispatchProtocolGuid,
                      EFI_NATIVE_INTERFACE,
                      &gEfiAcpiDisDispatchProtocol
                      );

    return Status;
}

/**
    This function is the entry point for the ACPI mode enable/disable
    driver.  This function is called twice: first time by the
    DXE dispatcher and the next time when it is loaded into the
    SMRAM

    @param ImageHandle Handle for this FFS image
    @param SystemTable Pointer to the system table

    @retval EFI_STATUS
**/

EFI_STATUS EFIAPI
AcpiModeEnableInit(
    IN  EFI_HANDLE              ImageHandle,
    IN  EFI_SYSTEM_TABLE        *SystemTable
)
{
    InitAmiLib(ImageHandle,SystemTable);

    return InitSmmHandler(ImageHandle,
                          SystemTable,
                          AcpiModeEnableInSmmFunction,
                          NULL);
}

