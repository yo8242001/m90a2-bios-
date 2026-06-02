//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmiLoadPatchConfigurationDataLib.c
    In OtherBoardPatchConfigurationDataPreMemCallback function, 
    we will change the default setting for different boards.
    Please refer following files for the default variables.
    Intel\RocketLakeBoardPkg\RocketLakeSBoards\Include\RocketLakeSBoardConfigPatchTable.h
    Intel\RocketLakeBoardPkg\RocketLakeUBoards\Include\RocketLakeUBoardConfigPatchTable.h
    Intel\RocketLakeBoardPkg\RocketLakeUBoards\Include\TigerLakeUBoardConfigPatchTable.h
    We need to SetBrowserData to change variables if we load default in SETUP.
**/

#include <Setup.h>
#include <SetupVariable.h>
#include <Library/DebugLib.h>
#include <Library/PcdLib.h>
#include <Library/BoardConfigLib.h>
#include <Library/BaseMemoryLib.h>
#include <AmiDxeLib.h>

extern BOOLEAN gBrowserCallbackEnabled;

typedef struct {
    CHAR16  *VarName;
    GUID    *VarGuid;
    UINTN   VarSize;
    UINTN   ConfigPatchTableTokenNumber;
    UINTN   ConfigPatchTableSizeTokenNumber;
} AMI_CONFIG_PATCH_STRUCTURE;

AMI_CONFIG_PATCH_STRUCTURE  gConfigPatchStruct[] = {
    { L"Setup",    &gSetupVariableGuid,    sizeof(SETUP_DATA), PcdToken(PcdSetupConfigPatchTable), PcdToken(PcdSetupConfigPatchTableSize)},
    { L"SaSetup",  &gSaSetupVariableGuid,  sizeof(SA_SETUP),   PcdToken(PcdSaSetupConfigPatchTable), PcdToken(PcdSaSetupConfigPatchTableSize)},
    { L"CpuSetup", &gCpuSetupVariableGuid, sizeof(CPU_SETUP),  PcdToken(PcdCpuSetupConfigPatchTable), PcdToken(PcdCpuSetupConfigPatchTableSize)},
    { L"PchSetup", &gPchSetupVariableGuid, sizeof(PCH_SETUP),  PcdToken(PcdPchSetupConfigPatchTable), PcdToken(PcdPchSetupConfigPatchTableSize)},
    { L"MeSetup",  &gMeSetupVariableGuid,  sizeof(ME_SETUP),   PcdToken(PcdMeSetupConfigPatchTable), PcdToken(PcdMeSetupConfigPatchTableSize)}
};

/**
    This function is after LoadedConfigDefaultsHook.
    Patch default setup variable when we load default in Setup

    @param VOID
**/

VOID
LoadPatchConfigurationData(
    VOID
)
{
    SETUP_DATA          SetupData;
    SA_SETUP            SaData;
    CPU_SETUP           CpuData;
    PCH_SETUP           PchData;
    ME_SETUP            MeData;
    VOID                *Data;
    UINTN               DataSize;
    UINTN               StructIndex;
    UINTN               TableIndex;
    EFI_STATUS          Status;
    CONFIG_PATCH_TABLE  *ConfigPatchTable;
    UINTN               ConfigPatchTableSize;
    UINTN               ConfigPatchStructSize;
    BOOLEAN             OrgBrowserCallbackEnabled;
    
    DEBUG((DEBUG_INFO, "PatchConfigurationData\n"));
    
    OrgBrowserCallbackEnabled = gBrowserCallbackEnabled;
    
    gBrowserCallbackEnabled = TRUE;
    
    ConfigPatchStructSize = SIZE_OF_TABLE(gConfigPatchStruct, AMI_CONFIG_PATCH_STRUCTURE);
    
    for (StructIndex = 0; StructIndex < ConfigPatchStructSize; StructIndex++) {

        ConfigPatchTableSize = (UINTN)LibPcdGet64(gConfigPatchStruct[StructIndex].ConfigPatchTableSizeTokenNumber);
        
        if (ConfigPatchTableSize == 0) {
            continue;
        }
        
        ConfigPatchTable = (CONFIG_PATCH_TABLE *)(UINT64)LibPcdGet64(gConfigPatchStruct[StructIndex].ConfigPatchTableTokenNumber);
        
        if (ConfigPatchTable == NULL) {
            continue;
        }

        DataSize = gConfigPatchStruct[StructIndex].VarSize;
        
        switch (DataSize) {
            case sizeof(SETUP_DATA):
                Data = (VOID *)&SetupData;
            break;
            case sizeof(SA_SETUP):
                Data = (VOID *)&SaData;
            break;
            case sizeof(CPU_SETUP):
                Data = (VOID *)&CpuData;
            break;
            case sizeof(PCH_SETUP):
                Data = (VOID *)&PchData;
            break;
            case sizeof(ME_SETUP):
                Data = (VOID *)&MeData;
            break;
            default:
            ASSERT(FALSE);
            gBrowserCallbackEnabled = OrgBrowserCallbackEnabled;
            DEBUG((DEBUG_ERROR, "PatchConfigurationDataSetup : Out of setup group and Data is NULL\n"));
            return;
                    
        }

        Status = HiiLibGetBrowserData(&DataSize, Data, gConfigPatchStruct[StructIndex].VarGuid, gConfigPatchStruct[StructIndex].VarName);
        ASSERT(Status == EFI_SUCCESS);
        if (EFI_ERROR(Status)) {
            gBrowserCallbackEnabled = OrgBrowserCallbackEnabled;
            DEBUG((DEBUG_ERROR, "PatchConfigurationDataSetup : HiiGetBrowserData failed\n"));
            return;
        }

        DEBUG((DEBUG_INFO, "Patch Begin - %s\n", 
                gConfigPatchStruct[StructIndex].VarName));
        DEBUG((DEBUG_INFO, "ConfigPatchTableSize : 0x%x\n", ConfigPatchTableSize));
        for (TableIndex = 0; TableIndex < ConfigPatchTableSize; TableIndex++) {
#if !defined(MDEPKG_NDEBUG)
            DEBUG((DEBUG_INFO, "Offset - 0x%x, Size - 0x%x, Data - ", 
                    ConfigPatchTable[TableIndex].Offset, ConfigPatchTable[TableIndex].Size));
            {
                UINTN Index;
                UINT8 *DumpData;
                DumpData = (UINT8 *) &ConfigPatchTable[TableIndex].Data;
                for (Index = 0; Index < ConfigPatchTable[TableIndex].Size; Index++) {
                    DEBUG((DEBUG_INFO, "%02x ", DumpData[Index]));
                }
            }
            DEBUG((DEBUG_INFO, "\n"));
#endif
            CopyMem((UINT8 *)Data + ConfigPatchTable[TableIndex].Offset, &ConfigPatchTable[TableIndex].Data, ConfigPatchTable[TableIndex].Size);
        }
        Status = HiiLibSetBrowserData(DataSize, Data, gConfigPatchStruct[StructIndex].VarGuid, gConfigPatchStruct[StructIndex].VarName);
        ASSERT(Status == EFI_SUCCESS);
        DEBUG((DEBUG_INFO, "Patch End - %s\n", gConfigPatchStruct[StructIndex].VarName));
    }

    gBrowserCallbackEnabled = OrgBrowserCallbackEnabled;
    
    return;  
}

