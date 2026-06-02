//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

#include <PiPei.h>

#include <Library/BaseMemoryLib.h>
#include <Library/DebugLib.h>
#include <Library/HobLib.h>
#include <Library/MemoryAllocationLib.h>

#include <Ppi/ReadOnlyVariable2.h>

#include "../EnhancePeiVariable.h"
#include "../NVRAM/NVRAM.h"

#include "CacheVariablePei.h"
#include "CachedVariableElink.h"

extern EFI_GUID gCacheVariableHobGuid;

NVAR*
NvGetFirstValid(
    NVRAM_STORE_INFO    *pInfo
);

NVAR*
NvGetNextValid(
    NVAR                *pVar,
    NVRAM_STORE_INFO    *pInfo
);

BOOLEAN
NvVarEq(
    NVAR                *pNvar,
    CHAR16              *sName,
    EFI_GUID            *pGuid,
    UINTN               *pNameSize,
    NVRAM_STORE_INFO    *pInfo
);

BOOLEAN
NvIsVariable(
    NVAR                *pVar,
    NVRAM_STORE_INFO    *pInfo
);

VOID*
NvGetData(
    NVAR                *pVar,
    UINTN               NameLength,
    UINTN               *pDataSize,
    NVRAM_STORE_INFO    *pInfo
);

#pragma pack(1)
typedef struct
{
    BOOLEAN Found;
    NVAR    *Nvar;
    UINTN   NvarNameSize;
    VOID    *NvarData;
    UINTN   NvarDataSize;
    UINT32  NvarDataAttr;
}CACHE_STATE;
#pragma pack()