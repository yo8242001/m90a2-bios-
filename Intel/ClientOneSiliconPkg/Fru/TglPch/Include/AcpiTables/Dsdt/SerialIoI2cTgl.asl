/**@file

  Serial IO I2C ACPI definitions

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

  This file contains an 'Intel Peripheral Driver' and is uniquely identified as
  "Intel Reference Module" and is licensed for Intel CPUs and chipsets under
  the terms of your license agreement with Intel or your vendor. This file may
  be modified by the user, subject to additional terms of the license agreement.

@par Specification Reference:
**/
#define I2C0_MODE         IM00
#define I2C1_MODE         IM01
#define I2C2_MODE         IM02
#define I2C3_MODE         IM03
#define I2C4_MODE         IM04
#define I2C5_MODE         IM05
#define I2C6_MODE         IM06
#define I2C7_MODE         IM07

#define I2C0_PCIE_BASE    IC00
#define I2C1_PCIE_BASE    IC01
#define I2C2_PCIE_BASE    IC02
#define I2C3_PCIE_BASE    IC03
#define I2C4_PCIE_BASE    IC04
#define I2C5_PCIE_BASE    IC05
#define I2C6_PCIE_BASE    IC06
#define I2C7_PCIE_BASE    IC07

#define I2C_DEVICE_ADR       SERIAL_IO_I2C0_ADR
#define I2C_DEVICE_MODE      I2C0_MODE
#define I2C_DEVICE_PCI_BASE  I2C0_PCIE_BASE
Device (I2C0) {
Include ("SerialIoI2cController.asl")
}

#undef I2C_DEVICE_ADR
#undef I2C_DEVICE_MODE
#undef I2C_DEVICE_PCI_BASE
#define I2C_DEVICE_ADR       SERIAL_IO_I2C1_ADR
#define I2C_DEVICE_MODE      I2C1_MODE
#define I2C_DEVICE_PCI_BASE  I2C1_PCIE_BASE
Device (I2C1) {
Include ("SerialIoI2cController.asl")
}

#undef I2C_DEVICE_ADR
#undef I2C_DEVICE_MODE
#undef I2C_DEVICE_PCI_BASE
#define I2C_DEVICE_ADR       SERIAL_IO_I2C2_ADR
#define I2C_DEVICE_MODE      I2C2_MODE
#define I2C_DEVICE_PCI_BASE  I2C2_PCIE_BASE
Device (I2C2) {
Include ("SerialIoI2cController.asl")
}

#undef I2C_DEVICE_ADR
#undef I2C_DEVICE_MODE
#undef I2C_DEVICE_PCI_BASE
#define I2C_DEVICE_ADR       SERIAL_IO_I2C3_ADR
#define I2C_DEVICE_MODE      I2C3_MODE
#define I2C_DEVICE_PCI_BASE  I2C3_PCIE_BASE
Device (I2C3) {
Include ("SerialIoI2cController.asl")
}

#undef I2C_DEVICE_ADR
#undef I2C_DEVICE_MODE
#undef I2C_DEVICE_PCI_BASE
#define I2C_DEVICE_ADR       SERIAL_IO_I2C4_ADR
#define I2C_DEVICE_MODE      I2C4_MODE
#define I2C_DEVICE_PCI_BASE  I2C4_PCIE_BASE
Device (I2C4) {
Include ("SerialIoI2cController.asl")
}

#undef I2C_DEVICE_ADR
#undef I2C_DEVICE_MODE
#undef I2C_DEVICE_PCI_BASE
#define I2C_DEVICE_ADR       SERIAL_IO_I2C5_ADR
#define I2C_DEVICE_MODE      I2C5_MODE
#define I2C_DEVICE_PCI_BASE  I2C5_PCIE_BASE
Device (I2C5) {
Include ("SerialIoI2cController.asl")
}

#undef I2C_DEVICE_ADR
#undef I2C_DEVICE_MODE
#undef I2C_DEVICE_PCI_BASE
#define I2C_DEVICE_ADR       SERIAL_IO_I2C6_ADR
#define I2C_DEVICE_MODE      I2C6_MODE
#define I2C_DEVICE_PCI_BASE  I2C6_PCIE_BASE
Device (I2C6) {
Include ("SerialIoI2cController.asl")
}

#undef I2C_DEVICE_ADR
#undef I2C_DEVICE_MODE
#undef I2C_DEVICE_PCI_BASE
#define I2C_DEVICE_ADR       SERIAL_IO_I2C7_ADR
#define I2C_DEVICE_MODE      I2C7_MODE
#define I2C_DEVICE_PCI_BASE  I2C7_PCIE_BASE
Device (I2C7) {
Include ("SerialIoI2cController.asl")
}
