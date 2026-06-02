/**@file
  Power Loss Notification

@copyright
  INTEL CONFIDENTIAL
  Copyright 2020 Intel Corporation.

  The source code contained or described herein and all documents related to the
  source code ("Material") are owned by Intel Corporation or its suppliers or
  licensors. Title to the Material remains with Intel Corporation or its suppliers
  and licensors. The Material may contain trade secrets and proprietary and
  confidential information of Intel Corporation and its suppliers and licensors,
  and is protected by worldwide copyright and trade secret laws and treaty
  provisions. No part of the Material may be used, copied, reproduced, modified,
  published, uploaded, posted, transmitted, distributed, or disclosed in any way
  without Intel's prior express written permission.

  No license under any patent, copyright, trade secret or other intellectual
  property right is granted to or conferred upon you by disclosure or delivery
  of the Materials, either expressly, by implication, inducement, estoppel or
  otherwise. Any license under such intellectual property rights must be
  express and approved by Intel in writing.

  Unless otherwise agreed by Intel in writing, you may not remove or alter
  this notice or any other notice embedded in Materials by Intel or
  Intel's suppliers or licensors in any way.

  This file contains a 'Sample Driver' and is licensed as such under the terms
  of your license agreement with Intel or your vendor. This file may be modified
  by the user, subject to the additional terms of the license agreement.

@par Specification Reference:
**/

#include "PowerLossNotify.h"

VOID                         *mNvmePassthruRegistration  = NULL;


/**
  Set feature command.

  @param[in]   NvmeDevice       The pointer to the NVME_PASS_THRU_DEVICE data structure.
  @param[in]   EnablePLN        Indicate if PLN is enabled or not.

  @return EFI_SUCCESS           Successfully send command to device.
  @return EFI_DEVICE_ERROR      Fail to send command to device.

**/
EFI_STATUS
NvmeSetFeature (
  IN  EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL    *NvmeDevice,
  IN  UINT8                                 EnablePln
  )
{
  EFI_NVM_EXPRESS_PASS_THRU_COMMAND_PACKET CommandPacket;
  EFI_NVM_EXPRESS_COMMAND                  Command;
  EFI_NVM_EXPRESS_COMPLETION               Completion;
  EFI_STATUS                               Status;
  SAVE_FEATURE_DW3                         *ResultDw3;
  SAVE_FEATURE_DW0                         *ResultDw0;
  NVME_ADMIN_SET_FEATURES                  SetFeatureCdw10;

  if (NvmeDevice == NULL) {
    return EFI_INVALID_PARAMETER;
  }

  ZeroMem (&CommandPacket, sizeof (EFI_NVM_EXPRESS_PASS_THRU_COMMAND_PACKET));
  ZeroMem (&Command, sizeof (EFI_NVM_EXPRESS_COMMAND));
  ZeroMem (&Completion, sizeof (EFI_NVM_EXPRESS_COMPLETION));
  ZeroMem (&SetFeatureCdw10, sizeof (UINT32));

  CommandPacket.NvmeCmd        = &Command;
  CommandPacket.NvmeCompletion = &Completion;

  SetFeatureCdw10.Fid = PLN_FEATURE_ID;
  SetFeatureCdw10.Sv = BIT0;

  Command.Cdw0.Opcode          = NVME_ADMIN_SET_FEATURES_CMD;
  CommandPacket.NvmeCmd->Cdw10 = *((UINT32*) &SetFeatureCdw10);
  CommandPacket.NvmeCmd->Cdw11 = (UINT32)(EnablePln & BIT0);
  CommandPacket.NvmeCmd->Flags = CDW10_VALID | CDW11_VALID;
  CommandPacket.NvmeCmd->Nsid  = NVME_CONTROLLER_ID;
  CommandPacket.CommandTimeout = EFI_TIMER_PERIOD_SECONDS (5);
  CommandPacket.QueueType      = NVME_ADMIN_QUEUE;

  Status = NvmeDevice->PassThru (
                         NvmeDevice,
                         NVME_CONTROLLER_ID,
                         &CommandPacket,
                         NULL
                         );

  if (!EFI_ERROR (Status)) {
    ResultDw3 = (SAVE_FEATURE_DW3*) &Completion.DW3;
    ResultDw0 = (SAVE_FEATURE_DW0*) &Completion.DW0;
    if ((ResultDw3->StatusCode == 0) && (ResultDw3->StatusCodeType == 0) && ((UINT8)ResultDw0->PlnEnable == EnablePln)) {
      return EFI_SUCCESS;
    }
    return EFI_UNSUPPORTED;
  }

  return Status;
}

/**
  Get feature command.

  @param[in]   NvmeDevice       The pointer to the NVME_PASS_THRU_DEVICE data structure.
  @param[in]   Sel              Select field for get feature command.
  @param[in]   Capability       The pointer used to store return data structure .

  @return EFI_SUCCESS           Successfully send command to device.
  @return EFI_DEVICE_ERROR      Fail to send command to device.

**/
EFI_STATUS
NvmeGetFeature (
  IN  EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL    *NvmeDevice,
  IN  UINT8                                 Sel,
  OUT UINT32                                *Result
  )
{
  EFI_NVM_EXPRESS_PASS_THRU_COMMAND_PACKET CommandPacket;
  EFI_NVM_EXPRESS_COMMAND                  Command;
  EFI_NVM_EXPRESS_COMPLETION               Completion;
  EFI_STATUS                               Status;
  NVME_ADMIN_GET_FEATURES                  GetFeatureCdw10;

  if (Result == NULL || NvmeDevice == NULL) {
    return EFI_INVALID_PARAMETER;
  }

  ZeroMem (&CommandPacket, sizeof (EFI_NVM_EXPRESS_PASS_THRU_COMMAND_PACKET));
  ZeroMem (&Command, sizeof (EFI_NVM_EXPRESS_COMMAND));
  ZeroMem (&Completion, sizeof (EFI_NVM_EXPRESS_COMPLETION));
  ZeroMem (&GetFeatureCdw10, sizeof (UINT32));

  CommandPacket.NvmeCmd        = &Command;
  CommandPacket.NvmeCompletion = &Completion;

  GetFeatureCdw10.Fid = PLN_FEATURE_ID;
  GetFeatureCdw10.Sel = Sel;

  Command.Cdw0.Opcode          = NVME_ADMIN_GET_FEATURES_CMD;
  CommandPacket.NvmeCmd->Cdw10 = *((UINT32*) &GetFeatureCdw10);
  CommandPacket.NvmeCmd->Flags = CDW10_VALID;
  CommandPacket.NvmeCmd->Nsid  = NVME_CONTROLLER_ID;
  CommandPacket.CommandTimeout = EFI_TIMER_PERIOD_SECONDS (5);
  CommandPacket.QueueType      = NVME_ADMIN_QUEUE;

  Status = NvmeDevice->PassThru (
                         NvmeDevice,
                         NVME_CONTROLLER_ID,
                         &CommandPacket,
                         NULL
                         );

  if (!EFI_ERROR (Status)) {
    CopyMem (Result, &Completion.DW0, sizeof (UINT32));
  }

  return Status;
}

/**
  Extract device info from the device path.

  @param[in]  DevicePath        Device path info for the device.
  @param[in]  DevNum            PCI device number.
  @param[in]  FuncNum           PCI function number.
  @param[out] BridgeDev         PCI device number of PCI bridge which device connected behind.
  @param[out] BridgeFun         PCI function number of PCI bridge which device connected behind.

  @return EFI_SUCCESS           Successfully send command to device.

**/
EFI_STATUS
ExtractBridgeInfoFromDevicePath (
  IN  EFI_DEVICE_PATH_PROTOCOL    *DevicePath,
  IN  UINTN                       DevNum,
  IN  UINTN                       FuncNum,
  OUT UINTN                       *BridgeDev,
  OUT UINTN                       *BridgeFun
  )
{
  EFI_DEVICE_PATH_PROTOCOL      *TmpDevPath;
  EFI_DEVICE_PATH_PROTOCOL      *TmpDevPath2;
  PCI_DEVICE_PATH               *PciDevPath;

  ASSERT (DevicePath != NULL);
  if (BridgeDev == NULL || BridgeFun == NULL || DevicePath == NULL) {
    return EFI_INVALID_PARAMETER;
  }

  ConvertDevicePathToText(DevicePath, TRUE, TRUE);

  //
  // Get device info.
  //
  TmpDevPath = DevicePath;
  TmpDevPath2 = NextDevicePathNode (DevicePath);
  while (!IsDevicePathEnd (TmpDevPath2)) {

    if ((TmpDevPath->Type == HARDWARE_DEVICE_PATH && TmpDevPath->SubType == HW_PCI_DP) &&
        (TmpDevPath2->Type == HARDWARE_DEVICE_PATH && TmpDevPath2->SubType == HW_PCI_DP)) {
      PciDevPath = (PCI_DEVICE_PATH *) TmpDevPath2;
      if (PciDevPath->Device == (UINT8) DevNum && PciDevPath->Function == (UINT8) FuncNum) {
        PciDevPath = (PCI_DEVICE_PATH *) TmpDevPath;
        *BridgeDev = (UINTN) PciDevPath->Device;
        *BridgeFun = (UINTN) PciDevPath->Function;
        return EFI_SUCCESS;
      }
    }

    TmpDevPath  = NextDevicePathNode (TmpDevPath);
    TmpDevPath2 = NextDevicePathNode (TmpDevPath2);
  }

  return EFI_NOT_FOUND;
}

/**
  Enable or disable PLN with EC command on CS or non-CS mode.

  @param[in]  EnablePln        Enable / Disable PLN feature.
  @param[in]  Cs               Connected Standby, 1: enabled, 0: disabled.

**/
VOID
EcControlPln (
  IN  UINT8                     EnablePln,
  IN  UINT8                     Cs
  )
{
  SendEcCommand (EC_C_PLN_ENABLE);

  if (EnablePln == 0) {
    SendEcData(EC_PLN_DISABLED);  // feature is not enabled
  } else if (Cs == 0) {
    SendEcData(EC_PLN_PB_OVR_NO_CS);  // 4 sec
  } else {
    SendEcData(EC_PLN_PB_OVR_CS);  // 10 sec
  }

}

/**
  Enable or disable PLN with GPIO on CS or non-CS mode.

  @param[in]  EnablePln        Enable / Disable PLN feature.
  @param[in]  Cs               Connected Standby, 1: enabled, 0: disabled.

**/
VOID
GpioControlPln (
  IN  UINT8                     EnablePln,
  IN  UINT8                     Cs
  )
{
  UINT32                            PlnDelaySelGpio;
  UINT32                            PlnDelayEnGpio;

  PlnDelayEnGpio = PcdGet32 (PcdPlnDelayEnableGpio);
  PlnDelaySelGpio = PcdGet32 (PcdPlnDelaySelectionGpio);

  //
  // There is no discrete logic to control PLN.
  //
  if (PlnDelayEnGpio == 0 || PlnDelaySelGpio == 0) {
    return;
  }

  if (EnablePln == 0) {
    GpioSetOutputValue (PlnDelayEnGpio, GPIO_PLN_DISABLED);
  } else if (Cs == 0) {
    GpioSetOutputValue (PlnDelaySelGpio, GPIO_PLN_PB_OVR_NO_CS);
  } else {
    GpioSetOutputValue (PlnDelaySelGpio, GPIO_PLN_PB_OVR_CS);
  }

}

/**
  Nvme Pass Thru Protocol notification event handler.

  @param[in] Event    Event whose notification function is being invoked.
  @param[in] Context  Pointer to the notification function's context.

**/
VOID
EFIAPI
NvmePassthruNotificationEvent (
  IN  EFI_EVENT       Event,
  IN  VOID            *Context
  )
{
  EFI_STATUS                         Status;
  UINTN                              BufferSize;
  EFI_HANDLE                         Handle;
  EFI_PCI_IO_PROTOCOL                *PciIo;
  UINTN                              SegNum;
  UINTN                              BusNum;
  UINTN                              DevNum;
  UINTN                              FuncNum;
  UINTN                              BridgeDev;
  UINTN                              BridgeFun;
  UINT8                              RpNum;
  UINTN                              M2BridgeDev;
  UINTN                              M2BridgeFun;
  EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL *NvmePassthru;
  EFI_DEVICE_PATH_PROTOCOL           *DevicePath;
  GET_FEATURE_ATTR_CUR               CurrentAttr;
  UINT8                              PlnEnabled;
  UINTN                              VarDataSize;
  SETUP_DATA                         SystemConfiguration;
  BOOLEAN                            IsDeviceConnected;

  IsDeviceConnected = FALSE;
  M2BridgeFun = 0;
  M2BridgeDev = 0;

  BufferSize = sizeof (EFI_HANDLE);
  Status = gBS->LocateHandle (
                  ByRegisterNotify,
                  NULL,
                  mNvmePassthruRegistration,
                  &BufferSize,
                  &Handle
                  );
  if (EFI_ERROR (Status)) {
    return ;
  }

  //
  // Get PCI bridge information
  //
  Status = gBS->HandleProtocol (
                  Handle,
                  &gEfiPciIoProtocolGuid,
                  (VOID **) &PciIo
                  );
  if (EFI_ERROR (Status)) {
    return;
  }

  Status = PciIo->GetLocation (
                    PciIo,
                    &SegNum,
                    &BusNum,
                    &DevNum,
                    &FuncNum
                    );
  if (EFI_ERROR (Status)) {
    return;
  }

  //
  // Get Device path and extract root port PCIe dev/fun number
  //
  Status = gBS->HandleProtocol (
                  Handle,
                  &gEfiDevicePathProtocolGuid,
                  (VOID **) &DevicePath
                  );
  if (EFI_ERROR (Status)) {
    return;
  }

  Status = ExtractBridgeInfoFromDevicePath (DevicePath, DevNum, FuncNum, &BridgeDev, &BridgeFun);
  if (EFI_ERROR (Status)) {
    return;
  }

  //
  // Check if device connect on PCH M.2 port.
  //
  RpNum = PcdGet8 (PcdM2SsdRootPort1Number);
  if (RpNum > 0) {
    Status = GetPchPcieRpDevFun (RpNum - 1, &M2BridgeDev, &M2BridgeFun); // zero-based
    if (!EFI_ERROR (Status) && (M2BridgeDev == BridgeDev && M2BridgeFun == BridgeFun)) {
      IsDeviceConnected = TRUE;
    }
  }

  //
  // Check if device connect on PCH M.2 port.
  //
  RpNum = PcdGet8 (PcdM2SsdRootPort2Number);
  if (RpNum > 0) {
    Status = GetPchPcieRpDevFun (RpNum - 1, &M2BridgeDev, &M2BridgeFun); // zero-based
    if (!EFI_ERROR (Status) && (M2BridgeDev == BridgeDev && M2BridgeFun == BridgeFun)) {
      IsDeviceConnected = TRUE;
    }
  }

  //
  // Check if device connect on PCH M.2 port.
  //
  RpNum = PcdGet8 (PcdM2SsdRootPort3Number);
  if (RpNum > 0) {
    Status = GetPchPcieRpDevFun (RpNum - 1, &M2BridgeDev, &M2BridgeFun); // zero-based
    if (!EFI_ERROR (Status) && (M2BridgeDev == BridgeDev && M2BridgeFun == BridgeFun)) {
      IsDeviceConnected = TRUE;
    }
  }

  if (!IsDeviceConnected) {
    return;
  }

  DEBUG ((DEBUG_INFO, "NvmePassthruNotificationEvent - M.2 port \n"));

  //
  // Get NvmePassThruProtocol interface
  //
  Status = gBS->HandleProtocol (
                  Handle,
                  &gEfiNvmExpressPassThruProtocolGuid,
                  (VOID **) &NvmePassthru
                  );
  if (EFI_ERROR (Status)) {
    return;
  }

  //
  // Check PLN SETUP option
  //
  VarDataSize = sizeof (SETUP_DATA);
  Status = gRT->GetVariable (
                  L"Setup",
                  &gSetupVariableGuid,
                  NULL,
                  &VarDataSize,
                  &SystemConfiguration
                  );
  if (EFI_ERROR (Status)) {
    return;
  }

  //
  // Test if PLN is supported
  //
  Status = NvmeGetFeature (NvmePassthru, SEL_CURRENT, (UINT32*) &CurrentAttr);
  if (EFI_ERROR (Status)) {
    return;
  }

  PlnEnabled = (UINT8) CurrentAttr.PlnEnable;
  DEBUG ((DEBUG_INFO, "NvmePassthruNotificationEvent - PlnEnabled = %d \n", PlnEnabled));

  //
  // Set NVMe feature command to enable/disable PLN
  //
  if (SystemConfiguration.PlnEnable != PlnEnabled) {
    Status = NvmeSetFeature (NvmePassthru, SystemConfiguration.PlnEnable);
    if (EFI_ERROR (Status)) {
      return;
    }
  }

  //
  // 1. Send command to EC to notify the power button override time if go with EC path
  // 2. Set GPIO
  //
    EcControlPln (SystemConfiguration.PlnEnable, SystemConfiguration.LowPowerS0Idle);
    GpioControlPln (SystemConfiguration.PlnEnable, SystemConfiguration.LowPowerS0Idle);

  return;
}

/**
  Driver entry point to register Nvme PassThru Protocol callback.

  @param[in] ImageHandle      The firmware allocated handle for the EFI image.
  @param[in] SystemTable      A pointer to the EFI System Table.

  @retval EFI_SUCCESS         Notify event has been created
**/
EFI_STATUS
EFIAPI
PowerLostNotifyEntryPoint (
  IN EFI_HANDLE                       ImageHandle,
  IN EFI_SYSTEM_TABLE                 *SystemTable
  )
{

  DEBUG ((DEBUG_INFO, "PLN :: PowerLostNotifyEntryPoint\n"));

  //
  // Register NvmePassthruNotificationEvent() notify function.
  //
  EfiCreateProtocolNotifyEvent (
    &gEfiNvmExpressPassThruProtocolGuid,
    TPL_CALLBACK,
    NvmePassthruNotificationEvent,
    NULL,
    &mNvmePassthruRegistration
    );

  return EFI_SUCCESS;
}
