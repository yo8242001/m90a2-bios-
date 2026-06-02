#include <Uefi.h>
#include <PiSmm.h>

#include <Library/BaseLib.h>
#include <Library/DebugLib.h>

#include <Library/AmiBufferValidationLib.h>

#include <OfbdFuncInc.h>

EFI_STATUS
LnvPdrUpdateRoutine(
    IN  UINT32  FlashOffset,
    IN  UINT64  BufferAddr,
    IN  UINT32  BufferSize
);

EFI_STATUS
LnvPdrFlagRoutine(
    IN  UINT8   UpdateMode
);

enum
{
    LnvPdrUpdateRuntime = 0,
    LnvPdrUpdateCapsule = 1,
    LnvPdrUpdateRecovery = 2
};

enum
{
    LnvPdrUpdateSuccess = 0,
    LnvPdrUpdateFail = 1
};