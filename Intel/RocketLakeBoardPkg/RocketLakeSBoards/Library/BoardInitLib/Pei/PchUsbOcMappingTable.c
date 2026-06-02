/** @file
  PCH USB OverCurrent Port mapping tables

@copyright
 Copyright (c) 2020 Intel Corporation. All rights reserved
 This software and associated documentation (if any) is furnished
  under a license and may only be used or copied in accordance
  with the terms of the license. Except as permitted by such
  license, no part of this software or documentation may be
  reproduced, stored in a retrieval system, or transmitted in any
  form or by any means without the express written consent of
  Intel Corporation.
  This file contains an 'Intel Peripheral Driver' and is
  licensed for Intel CPUs and chipsets under the terms of your
  license agreement with Intel or your vendor. This file may
  be modified by the user, subject to additional terms of the
  license agreement.
**/

#include "PchUsbOcMappingTable.h"

USB_OC_MAP_TABLE mRklSUsb2OverCurrentMappingTable = USB_OC_MAP_TABLE_INIT (
  0,              // Port 0
  0,              // Port 1
  1,              // Port 2
  1,              // Port 3
  2,              // Port 4
  2,              // Port 5
  3,              // Port 6
  4,              // Port 7
  3,              // Port 8
  5,              // Port 9
  5,              // Port 10
  5,              // Port 11
  4,              // Port 12
  USB_OC_SKIP     // Port 13
);

USB_OC_MAP_TABLE mRklSAepUsb2OverCurrentMappingTable = USB_OC_MAP_TABLE_INIT (
  USB_OC_SKIP,    // Port 0
  3,              // Port 1
  6,              // Port 2
  1,              // Port 3
  USB_OC_SKIP,    // Port 4
  1,              // Port 5
  7,              // Port 6
  1,              // Port 7
  USB_OC_SKIP,    // Port 8
  1,              // Port 9
  0,              // Port 10
  2,              // Port 11
  4,              // Port 12
  USB_OC_SKIP     // Port 13
);

USB_OC_MAP_TABLE mRklSOcUsb2OverCurrentMappingTable = USB_OC_MAP_TABLE_INIT (
  0,              // Port 0
  0,              // Port 1
  1,              // Port 2
  1,              // Port 3
  2,              // Port 4
  2,              // Port 5
  USB_OC_SKIP,    // Port 6
  USB_OC_SKIP,    // Port 7
  USB_OC_SKIP,    // Port 8
  USB_OC_SKIP,    // Port 9
  USB_OC_SKIP,    // Port 10
  USB_OC_SKIP,    // Port 11
  3,              // Port 12
  3               // Port 13
);

USB_OC_MAP_TABLE mRklSUdimmUsb3OverCurrentMappingTable = USB_OC_MAP_TABLE_INIT (
  3,              // Port 0
  3,              // Port 1
  3,              // Port 2
  3,              // Port 3
  4,              // Port 4
  2,              // Port 5
  2,              // Port 6
  4,              // Port 7
  USB_OC_SKIP,    // Port 8
  USB_OC_SKIP     // Port 9
);

USB_OC_MAP_TABLE mRklSSodimmUsb3OverCurrentMappingTable = USB_OC_MAP_TABLE_INIT (
  3,              // Port 0
  3,              // Port 1
  3,              // Port 2
  3,              // Port 3
  5,              // Port 4
  5,              // Port 5
  4,              // Port 6
  4,              // Port 7
  2,              // Port 8
  2               // Port 9
);

USB_OC_MAP_TABLE mRklSSodimmAepUsb3OverCurrentMappingTable = USB_OC_MAP_TABLE_INIT (
  0,              // Port 0
  6,              // Port 1
  4,              // Port 2
  7,              // Port 3
  3,              // Port 4
  2,              // Port 5
  USB_OC_SKIP,    // Port 6
  USB_OC_SKIP,    // Port 7
  USB_OC_SKIP,    // Port 8
  USB_OC_SKIP     // Port 9
);

USB_OC_MAP_TABLE mRklSOcUsb3OverCurrentMappingTable = USB_OC_MAP_TABLE_INIT (
  0,              // Port 0
  0,              // Port 1
  USB_OC_SKIP,    // Port 2
  USB_OC_SKIP,    // Port 3
  2,              // Port 4
  2,              // Port 5
  USB_OC_SKIP,    // Port 6
  USB_OC_SKIP,    // Port 7
  USB_OC_SKIP,    // Port 8
  USB_OC_SKIP     // Port 9
);

