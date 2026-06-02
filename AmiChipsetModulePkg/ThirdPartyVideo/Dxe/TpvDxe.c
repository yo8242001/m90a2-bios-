//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
/** @file SgTpvDXE.c
    This file contains the entry point of SgTpv Support driver

*/
#include <TpvDxe.h>

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:   TpvDxeEntryPoint
//
// Description: Entry point of EFI SG Support driver.
//
// Input:       EFI_HANDLE           ImageHandle,
//              EFI_SYSTEM_TABLE     *SystemTable
//
// Output:      EFI_STATUS
//
// Modified:
//
// Referrals:
//
// Notes:
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS
EFIAPI
TpvDxeEntryPoint (
  IN EFI_HANDLE         ImageHandle,
  IN EFI_SYSTEM_TABLE   *SystemTable
  )
{
  EFI_STATUS      Status;    
  EFI_EVENT       Event;
  VOID            *p;
  UINTN           VariableSize = 0;
  SA_SETUP        SaSetup;
  UINT32          Attributes = 0;
  
  InitAmiLib(ImageHandle, SystemTable);
  
  DEBUG ((DEBUG_ERROR, " ==========TpvDxeEntryPoint========\n"));

  Status = RegisterProtocolCallback(
             &gSaNvsAreaProtocolGuid,
             TpvAcpiTablesInit,
             NULL,
             &Event,
             &p
             );
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "TpvDxe:: Register TpvAcpiTablesInit failed.\n"));  
    return Status;
  }   
  
  Status = pBS->CreateEventEx (
                  EVT_NOTIFY_SIGNAL,
                  TPL_CALLBACK,
                  TpvDgpuVbios,
                  NULL,
                  &gEfiEndOfDxeEventGroupGuid,
                  &Event
                  );
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "TpvDxe:: Create EndOfDxeEvent of TpvDgpuVbios failed.\n"));  
    return Status;
  }   
  
  // Initialize Setup Data 
  VariableSize  = sizeof (SA_SETUP);
  Status = pRS->GetVariable (
                  L"SaSetup",
                  &gSaSetupVariableGuid,
                  &Attributes,
                  &VariableSize,
                  &SaSetup
                  );
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "TpvDxe:: Get SetupVariable failed.\n"));  
    return Status;
  }

  //
  // If Select SG mode
  //
#if defined(TPV_ACPITABLE_DSC_SUPPORT) && (TPV_ACPITABLE_DSC_SUPPORT == 1)
#if ((defined(TPV_DSC_SSDT_ATI_SUPPORT) && (TPV_DSC_SSDT_ATI_SUPPORT == 1)) || \
  (defined(TPV_DSC_SSDT_NVIDIA_SUPPORT) && (TPV_DSC_SSDT_NVIDIA_SUPPORT == 1)))
  if ((SaSetup.PrimaryDisplay == 1) || (SaSetup.PrimaryDisplay == 3) || (SaSetup.PrimaryDisplay == 4)) {
#endif
#else  
  if (SaSetup.PrimaryDisplay == 4) {
#endif      
    Status = pBS->CreateEventEx (
                    EVT_NOTIFY_SIGNAL,
                    TPL_CALLBACK,
                    SgTpvAcpiS3Save,
                    NULL,
                    &gEfiEndOfDxeEventGroupGuid,
                    &Event
                    );
    if (EFI_ERROR (Status)) {
      DEBUG ((DEBUG_ERROR, "TpvDxe:: Create EndOfDxeEvent of SgTpvAcpiS3Save failed.\n"));  
      return Status;
    }      
  }  
  
  return EFI_SUCCESS;
}

