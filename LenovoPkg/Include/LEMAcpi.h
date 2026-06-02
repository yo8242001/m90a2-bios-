
#ifndef __LEM_ACPI_H__
#define __LEM_ACPI_H__

#ifdef __cplusplus
extern "C" {
#endif

// {9CAE1533-BD7C-481c-8B6E-013074E1DAD8}
//DEFINE_GUID(<<name>>, 
//0x9cae1533, 0xbd7c, 0x481c, 0x8b, 0x6e, 0x1, 0x30, 0x74, 0xe1, 0xda, 0xd8);
//#define LENOVO_ULTRA_FUNCTION_TABLE_INSTALLED_GUID \
//    {0x9cae1533, 0xbd7c, 0x481c, 0x8b, 0x6e, 0x1, 0x30, 0x74, 0xe1, 0xda, 0xd8}

#pragma pack(push, 1)
typedef struct{
    UINT8   SleepingState;  //offset 1
    UINT8   Reserve1;
    UINT16  Reserve2;
    UINT32  Reserve3;
}ACPI_SLEEPING_STATE_OPERATION_REGION;
#pragma pack(pop)
//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
//extern  EFI_GUID    gLenovoUltraFunctionTableInstalledGuid;

extern ACPI_SLEEPING_STATE_OPERATION_REGION      *mOsSleepStateTableAddr;
/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif  //__LEM_ACPI_H__
