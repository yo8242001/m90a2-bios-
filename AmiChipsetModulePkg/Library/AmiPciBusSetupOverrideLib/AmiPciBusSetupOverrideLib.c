//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

#include <Library/AmiPciBusSetupOverrideLib.h>

/**
    Sets PCI_SETUP_DONT_TOUCH for the common, GEN 1 and GEN 2 PCI Dynamic 
    Setup options.

    @param PciDevInfo         Pointer to PCI Device info structure

    @retval EFI_STATUS

**/
EFI_STATUS 
PciSetupDataOverrideHook (
    IN PCI_DEV_INFO           *PciDevInfo
)
{
#if 0  //Leave PCI Setup setting as it is
    PCI_DEVICE_SETUP_DATA     *PciDev;
#endif
    PCIE1_SETUP_DATA          *Pcie1;
    PCIE2_SETUP_DATA          *Pcie2;

#if 0  //Leave PCI Setup setting as it is
    PciDev  = &PciDevInfo->DevSetup;
#endif
    Pcie1   = NULL;
    Pcie2   = NULL;
    
    if (PciDevInfo->PciExpress != NULL) {
      Pcie1 = &PciDevInfo->PciExpress->Pcie1Setup;
      if (PciDevInfo->PciExpress->Pcie2 != NULL) {
        Pcie2 = &PciDevInfo->PciExpress->Pcie2->Pcie2Setup;
      }
    }
    
#if 0  //Leave PCI Setup setting as it is
    if (PciDev != NULL){
      PciDev->PciLatency        = PCI_SETUP_DONT_TOUCH;
      PciDev->PciXLatency       = PCI_SETUP_DONT_TOUCH;
      PciDev->VgaPallete        = PCI_SETUP_DONT_TOUCH;
      PciDev->PerrEnable        = PCI_SETUP_DONT_TOUCH;
      PciDev->SerrEnable        = PCI_SETUP_DONT_TOUCH;
    }
#endif   
 
    if (Pcie1 != NULL){
      Pcie1->RelaxedOrdering    = PCI_SETUP_DONT_TOUCH;
      Pcie1->ExtTagField        = PCI_SETUP_DONT_TOUCH;
      Pcie1->NoSnoop            = PCI_SETUP_DONT_TOUCH;
      Pcie1->MaxPayload         = PCI_SETUP_DONT_TOUCH;
      Pcie1->MaxReadRequest     = PCI_SETUP_DONT_TOUCH;
      Pcie1->AspmMode           = PCI_SETUP_DONT_TOUCH;
      Pcie1->ExtendedSynch      = PCI_SETUP_DONT_TOUCH;
      Pcie1->ClockPm            = PCI_SETUP_DONT_TOUCH;
      Pcie1->LnkTrRetry         = PCI_SETUP_DONT_TOUCH;
      Pcie1->LnkTrTimeout       = PCI_SETUP_DONT_TOUCH;
      Pcie1->LnkDisable         = PCI_SETUP_DONT_TOUCH;
      Pcie1->IgnoreCommonClock  = PCI_SETUP_DONT_TOUCH;        
      Pcie1->DevCtrDontTouch    = PCI_SETUP_DONT_TOUCH;
      Pcie1->LnkCtrDontTouch    = PCI_SETUP_DONT_TOUCH;
      Pcie1->SltCtrDontTouch    = PCI_SETUP_DONT_TOUCH;
    }
    
    if (Pcie2 != NULL) {      
      Pcie2->ComplTimeOut       = PCI_SETUP_DONT_TOUCH;
      #if (SRIOV_SUPPORT == 1)
      Pcie2->AriFwd             = TRUE;
      #endif
      Pcie2->AtomOpReq          = PCI_SETUP_DONT_TOUCH;
      Pcie2->AtomOpEgressBlk    = PCI_SETUP_DONT_TOUCH;
      Pcie2->IDOReq             = PCI_SETUP_DONT_TOUCH;
      Pcie2->IDOCompl           = PCI_SETUP_DONT_TOUCH;
      Pcie2->LtrReport          = PCI_SETUP_DONT_TOUCH;
      Pcie2->E2ETlpPrBlk        = PCI_SETUP_DONT_TOUCH;
      Pcie2->LnkSpeed           = PCI_SETUP_DONT_TOUCH;
      Pcie2->ComplSos           = PCI_SETUP_DONT_TOUCH;        
      Pcie2->HwAutoWidth        = PCI_SETUP_DONT_TOUCH;
      Pcie2->HwAutoSpeed        = PCI_SETUP_DONT_TOUCH;        
      Pcie2->DevCtr2DontTouch   = PCI_SETUP_DONT_TOUCH;
      Pcie2->LnkCtr2DontTouch   = PCI_SETUP_DONT_TOUCH;
    }
    
    return EFI_SUCCESS;
}

