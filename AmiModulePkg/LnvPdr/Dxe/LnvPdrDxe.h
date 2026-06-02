#include <PiDxe.h>

#include <Library/BaseMemoryLib.h>
#include <Library/DebugLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiDriverEntryPoint.h>
#include <Library/UefiRuntimeServicesTableLib.h>

#include <Library/AmiCriticalSectionLib.h>

#include <Protocol/MmCommunication.h>

#include "../Include/LnvPdrVar.h"
#include "../Include/UpdateLnvPdr.h"

#define UPDATE_LNV_PDR_COMMUNICATE_SIZE \
            (OFFSET_OF(EFI_MM_COMMUNICATE_HEADER, Data) + sizeof(UPDATE_LNV_PDR_INTERFACE))