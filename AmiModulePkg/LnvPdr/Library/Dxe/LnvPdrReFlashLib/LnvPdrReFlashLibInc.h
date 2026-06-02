#include <Uefi.h>
#include <PiDxe.h>

#include <Library/BaseLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/DebugLib.h>
#include <Library/HobLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>

#include <Library/AmiBiosGuardMiscLib.h>

#include <Protocol/AMIPostMgr.h>

#include <Token.h>
#include <AmiHobs.h>

#include "../../../Include/LnvPdrVar.h"
#include "../../../Include/UpdateLnvPdr.h"