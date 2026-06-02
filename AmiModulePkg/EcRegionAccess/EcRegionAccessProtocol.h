#ifndef __EC_REGION_ACCESS_H__
#define __EC_REGION_ACCESS_H__

//BBD67746-255F-4FDD-BD10-90DA8ED151CB
#define EC_REGION_ACCESS_PROTOCOL_GUID \
    { \
        0xBBD67746, 0x255F, 0x4FDD, { 0xBD, 0x10, 0x90, 0xDA, 0x8E, 0xD1, 0x51, 0xCB } \
    }

#define EC_REGION_ACCESS_VER 1

typedef struct _EC_REGION_ACCESS_PROTOCOL  EC_REGION_ACCESS_PROTOCOL;

/**
    Read data from PCH EC region.

    Read() is used to read data from EC region.

    @param  This            Pointer to an EC_REGION_ACCESS_PROTOCOL data structure.
    @param  Length          Read length in bytes.
    @param  Buffer          Pointer to memory buffer to receive data.
**/
typedef
EFI_STATUS
(EFIAPI *EC_REGION_READ)(
    IN  EC_REGION_ACCESS_PROTOCOL   *This,
    IN  UINT32                      Length,
    IN  VOID                        *Buffer
);

/**
    Write data to PCH EC region.

    Write() is used to wrtie data to EC region. Caller must make sure target
    content is clear before writing data.

    @param  This            Pointer to an EC_REGION_ACCESS_PROTOCOL data structure.
    @param  Length          Write length in bytes.
    @param  Buffer          Pointer to memory buffer which contains data.
**/
typedef
EFI_STATUS
(EFIAPI *EC_REGION_WRITE)(
    IN  EC_REGION_ACCESS_PROTOCOL   *This,
    IN  UINT32                      Length,
    IN  VOID                        *Buffer
);

/**
    Erase data in PCH EC region.

    Erase() is used to erase data in EC region. This function will erase 4K block.

    @param  This            Pointer to an EC_REGION_ACCESS_PROTOCOL data structure.
    @param  Length          Erase length in bytes and must be multiplier of 4K bytes.
**/
typedef
EFI_STATUS
(EFIAPI *EC_REGION_ERASE)(
    IN  EC_REGION_ACCESS_PROTOCOL   *This,
    IN  UINT32                      Length
);

struct _EC_REGION_ACCESS_PROTOCOL{
    UINT8           Version;
    UINT8           Reserved[3];
    UINT32          EcRegionLength;
    EC_REGION_READ  Read;
    EC_REGION_WRITE Write;
    EC_REGION_ERASE Erase;
};
#endif