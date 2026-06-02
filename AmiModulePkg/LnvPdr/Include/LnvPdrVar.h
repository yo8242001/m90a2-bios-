//D43B134A-0FF9-4C29-99F8-6831C9F5C863
#define LNV_PDR_VAR_GUID \
    { \
        0xD43B134A, 0x0FF9, 0x4C29, { 0x99, 0xF8, 0x68, 0x31, 0xC9, 0xF5, 0xC8, 0x63 } \
    }

#define LNV_PDR_VAR_NAME L"LnvPdrVar"

static CHAR16   gLnvPdrVarName[] = LNV_PDR_VAR_NAME;
static EFI_GUID gLnvPdrVarGuid = LNV_PDR_VAR_GUID;

enum
{
    LnvPdrUpdateRuntime = 0,
    LnvPdrUpdateCapsule = 1,
    LnvPdrUpdateRecovery = 2
};