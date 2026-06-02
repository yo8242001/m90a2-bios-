//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

//E5C61161-6BF4-49D0-810D-C7287BBB35E6
#define CACHE_VARIABLE_HOB_GUID \
    { \
        0xE5C61161, 0x6BF4, 0x49D0, {0x81, 0x0D, 0xC7, 0x28, 0x7B, 0xBB, 0x35, 0xE6} \
    }

typedef struct
{
    CHAR16      *CachedVariableName;
    EFI_GUID    CachedVariableGuid;
}VARIABLES_TO_BE_CACHED;

#pragma pack(1)
typedef union
{
    CHAR8   CachedVariableName;
    UINT8   CachedVariableData;
}GUID_NVAR_RAW_DATA;

typedef struct
{
    NVAR                Nvar;
    EFI_GUID            NvarGuid;
    GUID_NVAR_RAW_DATA  NvarRawData;
}GUID_NVAR;
#pragma pack()