#include <PiDxe.h>

#include <Library/BaseMemoryLib.h>
#include <Library/DebugLib.h>
#include <Library/HobLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiDriverEntryPoint.h>

#include <Library/AmiCriticalSectionLib.h>
#include <Library/AmiFlashLib.h>

#include <Guid/FmpCapsule.h>

#include "EcRegionAccessProtocol.h"
#include "../Flash/SPI/SpiFlash.h"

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

VOID*
PrepareEcRegionAccess(
    IN  VOID
);

typedef struct _AMI_EC_REGION_ACCESS_INSTANCE {
    UINT32                      Signature;
    EC_REGION_ACCESS_PROTOCOL   EcRegionAccess;
}AMI_EC_REGION_ACCESS_INSTANCE;