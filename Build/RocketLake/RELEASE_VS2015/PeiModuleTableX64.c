#define BUILD_TOOL_GENERATED_PEIMODULEX64_TABLE_VERSION 1

typedef struct{
    EFI_GUID Guid;
    CHAR8 *Name;
} BUILD_TOOL_GENERATED_PEIMODULEX64_TABLE;

GLOBAL_REMOVE_IF_UNREFERENCED BUILD_TOOL_GENERATED_PEIMODULEX64_TABLE BuildToolGeneratedPeiModuleX64Table[] = {
	{{0xf7fde4a6, 0x294c, 0x493c, {0xb5, 0x0f, 0x97, 0x34, 0x55, 0x3b, 0xb7, 0x57}}, "CapsuleX64"}
};

GLOBAL_REMOVE_IF_UNREFERENCED UINT32 NumberofElementsInBuildToolGeneratedPeiModuleX64Table = (UINT32)(sizeof(BuildToolGeneratedPeiModuleX64Table)/sizeof(BuildToolGeneratedPeiModuleX64Table[0]));
