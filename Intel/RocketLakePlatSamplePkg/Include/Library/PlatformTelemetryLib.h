/** @file
  Save LastUpdateTime to variable by different ImageTypeID.

  Copyright (c) 2019, Intel Corporation. All rights reserved.<BR>
  This software and associated documentation (if any) is furnished
  under a license and may only be used or copied in accordance
  with the terms of the license. Except as permitted by such
  license, no part of this software or documentation may be
  reproduced, stored in a retrieval system, or transmitted in any
  form or by any means without the express written consent of
  Intel Corporation.

**/

#ifndef __PLATFORM_TELEMETRY_LIB__
#define __PLATFORM_TELEMETRY_LIB__

/**
  Saves the last update time value of the most recent FMP capsule update to
  a UEFI variable.

  UEFI Variable accessed: GUID = gEfiCallerIdGuid, Name = L"LastUpdateTime"

**/
VOID
SetLastUpdateTimeInVariable (
   EFI_GUID       *ImageTypeGuid
  );

#endif
