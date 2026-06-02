#include <Uefi.h>
#include <PiSmm.h>

#include <Library/BaseMemoryLib.h>
#include <Library/DebugLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/SmmServicesTableLib.h>

#include <Library/AmiFlashLib.h>

#include <Protocol/SmmVariable.h>

#include "../../../Include/LnvPdrFlash.h"
#include "../../../Include/LnvPdrVar.h"
