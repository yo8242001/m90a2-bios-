//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file SbLinkLib.c
    South Bridge Library for ELINK functions

**/

//-------------------------------------------------------------------------
// Include(s)
//-------------------------------------------------------------------------
#include <Token.h>
#include <PiPei.h>
#include <Setup.h>
#include <SbSetupData.h>
#include <Library/DebugLib.h>
#include <Library/PchInfoLib.h>

//-------------------------------------------------------------------------
// Variable and External Declaration(s)
//-------------------------------------------------------------------------
// Variable Declaration(s)
#if defined USB_OVERCURRENT_PIN_OVERRIDE_SUPPORT && USB_OVERCURRENT_PIN_OVERRIDE_SUPPORT == 1 && USB_OVERCURRENT_PIN_OVERRIDE_USE_ELINK
static UINT8 USB20OverCurrentMapping[] = {USB_OVER_CURRENT_MAPPING_SETTINGS};
static UINT8 USB30OverCurrentMapping[] = {USB30_OVER_CURRENT_MAPPING_SETTINGS};
#endif

/**
    This function returns SB Chipset setup data from system SetupData
    variable

    @param *Services    - Pointer to PeiServices or RuntimeServices
        structure
    @param *SbSetupData - Pointer to custom setup data to return
    @param *SetupData   - Pointer to system setup data.
    @param Pei          - Pei flag. If TRUE we are in PEI phase

    @retval VOID
**/
VOID SbSetupCallbacks (
  IN VOID              *Services,
  IN OUT SB_SETUP_DATA *SbSetupData,
  IN SETUP_DATA        *SetupData,
  IN BOOLEAN           Pei )
{
  UINT8     Index;
  
  DEBUG((DEBUG_INFO, "SbSetupCallbacks starts.....\n"));
  
  for (Index = 0; Index < GetPchMaxPciePortNum(); Index++) {
    SbSetupData->PcieRPDetectNonComplaint[Index] = 0;
    SbSetupData->PciePFMemRsvd[Index]            = 10;
    SbSetupData->PcieMemRsvdalig[Index]          = 1;  
    SbSetupData->PciePFMemRsvdalig[Index]        = 1;     
  }  
  
#ifndef AMI_CRB_EC_SUPPORT_FLAG 
#if defined USB_OVERCURRENT_PIN_OVERRIDE_SUPPORT && USB_OVERCURRENT_PIN_OVERRIDE_SUPPORT == 1 && USB_OVERCURRENT_PIN_OVERRIDE_USE_ELINK
    SbSetupData->UsbOverCurrentPinMapping.UsbOverCurrentPinOverride = 1;    
    
    // Check PCH spec for the total USB overcurrent pin num
    // And set the correct amount data to USB_OVER_CURRENT_MAPPING_SETTINGS and USB30_OVER_CURRENT_MAPPING_SETTINGS 
    // If the Pin number is not match the PCH, code will not override
    SbSetupData->UsbOverCurrentPinMapping.Usb20PinNum = sizeof(USB20OverCurrentMapping);
    SbSetupData->UsbOverCurrentPinMapping.Usb30PinNum = sizeof(USB30OverCurrentMapping);
    SbSetupData->UsbOverCurrentPinMapping.Usb20PinMapping = USB20OverCurrentMapping;
    SbSetupData->UsbOverCurrentPinMapping.Usb30PinMapping = USB30OverCurrentMapping;    
#endif  
#endif  
  
  if (SetupData != NULL) {
#if defined(SB_SETUP_SUPPORT) && (SB_SETUP_SUPPORT == 1)                  
    for (Index = 0; Index < GetPchMaxPciePortNum(); Index++) {  
      SbSetupData->PcieRPDetectNonComplaint[Index] = SetupData->PcieRPDetectNonComplaint[Index];
      SbSetupData->PciePFMemRsvd[Index]            = SetupData->PciePFMemRsvd[Index];    
      SbSetupData->PcieMemRsvdalig[Index]          = SetupData->PcieMemRsvdalig[Index];
      SbSetupData->PciePFMemRsvdalig[Index]        = SetupData->PciePFMemRsvdalig[Index];
    }
#endif  
  }

  DEBUG((DEBUG_INFO, "SbSetupCallbacks ends.....\n"));
}

