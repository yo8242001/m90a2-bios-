//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
/** @file SgTpvPEI.c
    This file contains the PEI SG Entry point SgPei_Init.
    The function updates SG Policy settings

*/

#include <Token.h>
#include <Efi.h>
#include <Pei.h>
#include <AmiPeiLib.h>

#include <Ppi/SiPolicy.h>
#include <Library/PchInfoLib.h>
#include <Library/TimerLib.h>
#include <Library/DebugLib.h>
#include <Library/PcdLib.h>

#include <ConfigBlock/HybridGraphics/HybridGraphicsConfig.h>
#include <SbGpioConfigDonePpi.h>
#include <HgInfoHob.h>
#include <Library/HobLib.h>
#include <Library/AmiChipsetIoLib.h>
#include <IndustryStandard/Pci.h>
#include <Library/PchPcieRpLib.h>

#define NVIDIA_VID              0x10DE
#define AMD_VID                 0x1002

EFI_STATUS
EFIAPI
TpvGpioConfigDoneNotify(
  IN EFI_PEI_SERVICES **PeiServices,
  IN EFI_PEI_NOTIFY_DESCRIPTOR *NotifyDescriptor,
  IN VOID *NullPpi
  );

EFI_STATUS
EFIAPI
TpvEndOfPeiNotify(
  IN EFI_PEI_SERVICES **PeiServices,
  IN EFI_PEI_NOTIFY_DESCRIPTOR *NotifyDescriptor,
  IN VOID *NullPpi
  );

// PPI that are notified
static EFI_PEI_NOTIFY_DESCRIPTOR gNotifyList[] = {
  {
    (EFI_PEI_PPI_DESCRIPTOR_NOTIFY_CALLBACK),
//EIP503347: [TGL] EDK2 build with enabled TPV_SUPPORT will assert >>>
#if FixedPcdGetBool(PcdFspModeSelection) == 0
      &gSiPreMemPolicyPpiGuid,
#else
      &gAmiSbGpioConfigDonePpiGuid,
#endif
//EIP503347: [TGL] EDK2 build with enabled TPV_SUPPORT will assert <<<
      TpvGpioConfigDoneNotify
  },
  { (EFI_PEI_PPI_DESCRIPTOR_NOTIFY_CALLBACK | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST),
      &gEfiEndOfPeiSignalPpiGuid,
      TpvEndOfPeiNotify
  },
};

VOID
PcieGpioWrite(
  IN       UINT8                        GpioSupport,
  IN       UINT8                        Expander,
  IN       UINT32                       Gpio,
  IN       BOOLEAN                      Active,
  IN       BOOLEAN                      Level
)
{
  EFI_STATUS  Status;

  if (Active == 0) {
    Level = (~Level) & 0x1;
  }

  if (GpioSupport == PchGpio) {
    Status = GpioSetOutputValue(Gpio, (UINT32)Level);
      if (Status != EFI_SUCCESS) {
        return;
      }
  }
    ///
    ///
}

VOID
TpvPowerSequence (
  IN EFI_PEI_SERVICES          **PeiServices,
  IN BOOLEAN                   SgTpvGpioSupport
)
{
   DEBUG ((DEBUG_INFO,  "TpvPowerSequence Start.\n"));
  ///
  ///  Drive DGPU HOLD RST Enable to make sure we hold reset
  ///
  PcieGpioWrite (SgTpvGpioSupport,
  	         EXPANDER_dGPU_HOLD_RST,
  	         GPIO_dGPU_HOLD_RST,
  	         ACTIVE_dGPU_HOLD_RST,
                 GP_ENABLE
                 );
  ///
  /// wait SG_DELAY_AFTER_HOLD_RESET ms
  ///
  MicroSecondDelay ((SG_DELAY_AFTER_HOLD_RESET) * 1000);
  ///
  /// Drive DGPU PWR EN to Power On MXM
  ///
  PcieGpioWrite (SgTpvGpioSupport,
  	         EXPANDER_dGPU_PWR_EN,
  	         GPIO_dGPU_PWR_EN,
  	         ACTIVE_dGPU_PWR_EN,
                 GP_ENABLE
                 );
  ///
  /// wait SG_DELAY_AFTER_POWER_ENABLE ms
  ///
  MicroSecondDelay ((SG_DELAY_AFTER_POWER_ENABLE) * 1000);
  ///
  /// Drive DGPU HOLD RST Disabled to remove reset
  ///
  PcieGpioWrite (SgTpvGpioSupport,
	         EXPANDER_dGPU_HOLD_RST,
	         GPIO_dGPU_HOLD_RST,
	         ACTIVE_dGPU_HOLD_RST,
                 GP_DISABLE
                 );
  ///
  /// wait SG_DELAY_AFTER_HOLD_RESET ms
  ///
  MicroSecondDelay ((SG_DELAY_AFTER_HOLD_RESET) * 1000);

}

EFI_STATUS
EFIAPI
TpvGpioConfigDoneNotify (
  IN EFI_PEI_SERVICES **PeiServices,
  IN EFI_PEI_NOTIFY_DESCRIPTOR *NotifyDescriptor,
  IN VOID *NullPpi
  )
{
  EFI_STATUS            Status;
#if FixedPcdGetBool(PcdFspModeSelection) == 0
  SI_PREMEM_POLICY_PPI            *SiPreMemPolicyPpi;
  HYBRID_GRAPHICS_CONFIG          *HgGpioData;
#endif
  DEBUG ((DEBUG_INFO, " TpvGpioConfigDoneNotify Start.\n"));

  Status = (*PeiServices)->LocatePpi (
                             (CONST EFI_PEI_SERVICES **)PeiServices,
                             &gAmiSbGpioConfigDonePpiGuid,
                             0,
                             NULL,
                             NULL
                             );
  if ( EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "TpvGpioConfigDoneNotify::LocatePpi gAmiSbGpioConfigDonePpiGuid == %r\n",Status));
  } else {
#if FixedPcdGetBool(PcdFspModeSelection) == 0
    Status =  (*PeiServices)->LocatePpi  (
                                (CONST EFI_PEI_SERVICES **)PeiServices,
                                &gSiPreMemPolicyPpiGuid,
                                0,
                                NULL,
                                (VOID **) &SiPreMemPolicyPpi
                                );
    ASSERT_EFI_ERROR(Status);

    Status = GetConfigBlock ((VOID *) SiPreMemPolicyPpi, &gHybridGraphicsConfigGuid, (VOID *) &HgGpioData);
    ASSERT_EFI_ERROR (Status);

    DEBUG ((DEBUG_INFO, "TpvGpioConfigDoneNotify::HgGpioData->SgMode == %x\n",HgGpioData->HgMode));
    if ((HgGpioData->HgMode == HgModeMuxless) ||
        (HgGpioData->HgMode == HgModeDgpu)) {
#endif
      DEBUG ((DEBUG_INFO, "TpvGpioConfigDoneNotify::Configure GPIOs for driving the dGPU.\n"));

      if (IsPchH ()) {
        if (SG_PCIE0_GPIO_SUPPORT) {
          TpvPowerSequence(PeiServices, SG_PCIE0_GPIO_SUPPORT);
        }else if (SG_PCIE1_GPIO_SUPPORT) {
          TpvPowerSequence(PeiServices, SG_PCIE1_GPIO_SUPPORT);
        }else if (SG_PCIE2_GPIO_SUPPORT) {
          TpvPowerSequence(PeiServices, SG_PCIE2_GPIO_SUPPORT);
        }
      } else if (IsPchLp ()){
        if (SG_PCIE0_GPIO_SUPPORT) {
          TpvPowerSequence(PeiServices, SG_PCIE0_GPIO_SUPPORT);
        }
      }
#if FixedPcdGetBool(PcdFspModeSelection) == 0
    }
#endif
  }
  return EFI_SUCCESS;
}


EFI_STATUS
EFIAPI
TpvEndOfPeiNotify (
  IN EFI_PEI_SERVICES **PeiServices,
  IN EFI_PEI_NOTIFY_DESCRIPTOR *NotifyDescriptor,
  IN VOID *NullPpi
  )
{
  EFI_STATUS                    Status;
//  SI_PREMEM_POLICY_PPI          *SiPreMemPolicyPpi;
//  HYBRID_GRAPHICS_CONFIG        *HgGpioData;
  HG_INFO_HOB                   *HgInfoHob;
  UINT8                         EndpointBus;
  UINT8                         RootPortDev;
  UINT8                         RootPortFun;
  UINTN                         RpDev;
  UINTN                         RpFun;

  if (IsPchLp ()) {
    /// For SwitchableGraphics support the dGPU is present on PCH RootPort
    RootPortDev = SG_ULT_PORT_DEV;
    RootPortFun = SG_ULT_PORT_FUNC;
  } else {
    /// For SwitchableGraphics support the dGPU is present on PEG RootPort by default
    RootPortDev = SG_H_PORT_DEV;
    RootPortFun = SG_H_PORT_FUNC;
  }
  DEBUG ((DEBUG_INFO, " TpvEndOfPeiNotify::dGPU Rootport info[B/D/F] : [0x00/0x%x/0x%x]\n", RootPortDev, RootPortFun));

/*  Status =  (*PeiServices)->LocatePpi  (
                              PeiServices,
                              &gSiPreMemPolicyPpiGuid,
                              0,
                              NULL,
                              (VOID **) &SiPreMemPolicyPpi
                              );
  ASSERT_EFI_ERROR (Status);
  if ((Status != EFI_SUCCESS) || (SiPreMemPolicyPpi == NULL)) {
    return EFI_NOT_FOUND;
  }

  Status = GetConfigBlock ((VOID *) SiPreMemPolicyPpi, &gHybridGraphicsConfigGuid, (VOID *) &HgGpioData);
  ASSERT_EFI_ERROR (Status);*/

  HgInfoHob = (HG_INFO_HOB *) GetFirstGuidHob (&gHybridGraphicsInfoHobGuid);
  if (HgInfoHob == NULL) return EFI_NOT_FOUND; // EIP505666 +

  Status = GetPchPcieRpDevFun(SG_ROOT_PORT_INDEX, &RpDev, &RpFun);
  if ((RootPortDev == 0x1c) && (RootPortFun != (UINT8)RpFun)){
    HgInfoHob->HgInfo.RootPortIndex = (UINT8)RpFun;
  }else if ((RootPortDev == 0x1d) && (RootPortFun != (UINT8)RpFun)){
      HgInfoHob->HgInfo.RootPortIndex = (UINT8)RpFun + 8;
  }else {
      HgInfoHob->HgInfo.RootPortIndex = SG_ROOT_PORT_INDEX;
  }
  DEBUG ((DEBUG_INFO, " TpvEndOfPeiNotify:: Update RootPortIndex = %x\n",HgInfoHob->HgInfo.RootPortIndex));

  WRITE_PCI32 (0, RootPortDev, RootPortFun, PCI_BRIDGE_PRIMARY_BUS_REGISTER_OFFSET, 0x00010100);
  WRITE_PCI16 (1, 0, 0, PCI_VENDOR_ID_OFFSET, 0);
  MicroSecondDelay (1000); // 1ms

  EndpointBus  = READ_PCI8 (0, RootPortDev, RootPortFun, PCI_BRIDGE_SECONDARY_BUS_REGISTER_OFFSET);
  DEBUG ((DEBUG_INFO, " TpvEndOfPeiNotify::EndpointBus = %x,TPV card VID = %x \n",EndpointBus,READ_PCI16 (EndpointBus,0, 0, PCI_VENDOR_ID_OFFSET)));
  if ((EndpointBus == 0xff) ||
      ((READ_PCI16 (EndpointBus,0, 0, PCI_VENDOR_ID_OFFSET) != NVIDIA_VID) &&
       (READ_PCI16 (EndpointBus,0, 0, PCI_VENDOR_ID_OFFSET) != AMD_VID))){
    DEBUG ((DEBUG_INFO, " TpvEndOfPeiNotify::nV or ATI dGPU device doesn't exist,disable HG mode..\n"));
    HgInfoHob->HgInfo.HgMode = HgModeDisabled;
  }

  WRITE_PCI32 (0, RootPortDev, RootPortFun, PCI_BRIDGE_PRIMARY_BUS_REGISTER_OFFSET, 0x00000000);
  return EFI_SUCCESS;
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:   TpvPeiInit
//
// Description: This function is the entry point for this PEI.
//
// Input:		FfsHeader	Pointer to the FFS file header
//	    		PeiServices	Pointer to the PEI services table
//
// Output:      Return Status based on errors that occurred while waiting for
//              time to expire.
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS
EFIAPI
TpvPeiInit (
  IN       EFI_PEI_FILE_HANDLE  FileHandle,
  IN CONST EFI_PEI_SERVICES     **PeiServices
)
{
  EFI_STATUS                            Status;

  DEBUG ((DEBUG_INFO, " SgTpvPeiInit start.\n"));

  //
  // Set up necessary PPI notifications
  //
  Status = (*PeiServices)->NotifyPpi(PeiServices, gNotifyList);
  ASSERT_EFI_ERROR ( Status );

  return Status;
}

