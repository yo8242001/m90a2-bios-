typedef enum
{
    FlashRegionBios = 0,
    FlashRegionMe,
    FlashRegionGbE,
    FlashRegionDescriptor,
    FlashRegionPlatformData,
    FlashRegionMax
}FLASH_REGION_TYPE;

typedef enum
{
    FlashRegionRead = 0,
    FlashRegionErase,
    FlashRegionWrite
}FLASH_OPERATION;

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

//BOOLEAN
//AmiFlashErase(
//    VOID    *BlockAddress,
//    UINT32  Length
//);