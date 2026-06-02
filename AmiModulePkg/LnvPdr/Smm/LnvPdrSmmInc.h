#include <PiSmm.h>

#include <Library/BaseLib.h>
#include <Library/DebugLib.h>
#include <Library/SmmServicesTableLib.h>
#include <Library/UefiDriverEntryPoint.h>

#include <Library/AmiBiosGuardMiscLib.h>

#include <Library/AmiBufferValidationLib.h>
#include <Library/AmiFlashLib.h>

#include <Protocol/SmmVariable.h>

#include <Token.h>

#include "../Include/LnvPdrFlash.h"
#include "../Include/LnvPdrVar.h"
#include "../Include/UpdateLnvPdr.h"