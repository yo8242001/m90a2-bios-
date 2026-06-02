//3A291D9D-B91F-4E2A-A6FF-221F0B63E1F2
#define UPDATE_LNV_PDR_GUID \
    { \
        0x3A291D9D, 0xB91F, 0x4E2A, { 0xA6, 0xFF, 0x22, 0x1F, 0x0B, 0x63, 0xE1, 0xF2 } \
    }

#define UPDATE_LNV_PDR_SIGNATURE SIGNATURE_32('_','U','L','P')
#define UPD_LNV_VERIFY_BUFFER_SIZE 0x10000

typedef
EFI_STATUS
(EFIAPI *UPDATE_LNV_PDR_BLOCK)(
    IN  UINT32  Offset,
    IN  UINT32  Size,
    IN  VOID    *Buffer
);

enum{
    UpdateLnvPdrRead,
    UpdateLnvPdrErase,
    UpdateLnvPdrWrite,
    UpdateLnvPdrMax = 0xFF
};

#pragma pack(1)
typedef struct
{
    UINT32      Signature;
    EFI_STATUS  Status;
    UINT8       Operation;
    UINT32      Offset;
    UINT32      Size;
    VOID        *Buffer;
}UPDATE_LNV_PDR_INTERFACE;

typedef struct
{
    UPDATE_LNV_PDR_BLOCK UpdateLnvPdrBlock;
}UPDATE_LNV_PDR_PROTOCOL;
#pragma pack()

static EFI_GUID gUpdateLnvPdrGuid = UPDATE_LNV_PDR_GUID;