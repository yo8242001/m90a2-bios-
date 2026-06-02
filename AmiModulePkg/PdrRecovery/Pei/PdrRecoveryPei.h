//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

#include <Token.h>
#include <PiPei.h>

#include <Library/BaseMemoryLib.h>
#include <Library/DebugLib.h>
#include <Library/HobLib.h>
#include <Library/PeiServicesLib.h>

#include <Ppi/BootInRecoveryMode.h>
#include <Ppi/DeviceRecoveryModule.h>

#include <Guid/RecoveryDevice.h>

#include <AmiHobs.h>

typedef enum _FLASH_REGION_TYPE FLASH_REGION_TYPE;
typedef enum _FLASH_OPERATION FLASH_OPERATION;

BOOLEAN
ForcePdrRecovery(
    IN  CONST EFI_PEI_SERVICES  **PeiServices
);

EFI_STATUS
GetFlashRegion(
    FLASH_REGION_TYPE   Type,
    UINTN               *Base,
    UINTN               *Limit
);

EFI_STATUS
FlashRegionOperation(
    IN  FLASH_REGION_TYPE   Type,
    IN  FLASH_OPERATION     Operation,
    IN  UINT32              Address,
    IN  UINT32              Length,
    IN  UINT8               *Buffer
);

// Intel Flash Region Definitions 
typedef enum
{
    FlashRegionBios = 0,
    FlashRegionMe,
    FlashRegionGbE,
    FlashRegionDescriptor,
    FlashRegionPlatformData,
    FlashRegionMax

}_FLASH_REGION_TYPE;

// Intel Flash Region Operation
typedef enum
{
    FlashRegionRead = 0,
    FlashRegionErase,
    FlashRegionWrite

}_FLASH_OPERATION;