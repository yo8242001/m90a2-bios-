//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
//**                                                             **//
//**         (C)Copyright 2019, American Megatrends, Inc.        **//
//**                                                             **//
//**                     All Rights Reserved.                    **//
//**                                                             **//
//**   5555 Oakbrook Pkwy, Building 200,Norcross, Georgia 30093  **//
//**                                                             **//
//**                     Phone (770)-246-8600                    **//
//**                                                             **//
//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
//<AMI_FHDR_START>
//----------------------------------------------------------------------------
//
// Name:		EsaStrings.c
//
// Description:	
//
//----------------------------------------------------------------------------
//<AMI_FHDR_END>

// For the string compatibility with binary builds
#include "Token.h"
#include <AutoId.h>
#include <AmiDxeLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/MemoryAllocationLib.h>

#if LenovoPKG_SUPPORT
#include <Protocol\LenovoGamingFunctionProtocol.h>

static LENOVO_GAMING_FUNCTION_PROTOCOL *gLenovoGamingFunctionProtocol = NULL;
#else
//[EIP552424] Lenovo request of performance mode change:
//Extreme Performance -> Performance Mode
//Intelligent Cooling -> Balance Mode
//Battery Saving -> Quiet Mode
//Full speed -> Full speed
#define GAMING_PERORMANCE_MODE_PERFORMANCE      1
#define GAMING_PERORMANCE_MODE_BALANCE          2
#define GAMING_PERORMANCE_MODE_QUIET            3
#define GAMING_PERORMANCE_MODE_FULLSPEED        4

#define GAMING_BOOTDEVICE_PRIMARY       0x90
#define GAMING_BOOTDEVICE_MANUFACTURE   0x91

#include "HiiLib.h"
#include "AMITSEStrTokens.h"
extern UINT16 HiiAddString( VOID* handle, CHAR16 *string );
UINT16 gCPUSelectionValue = 0;
UINT16 gRAMSelectionValue = 1;
UINT16 gLEDSelectionValue = 0;
UINT8 gPerformanceModeValue = GAMING_PERORMANCE_MODE_PERFORMANCE;
#endif

typedef struct _PTRTOKENS
{
    UINT16 Option;
    UINT64 Value;
}PTRTOKENS;

typedef struct _COMBOBOXOPTIONS
{
    UINTN OptionCount;
    PTRTOKENS *PtrTokens;
}COMBOBOXOPTIONS;


EFI_STATUS CustomFrontPage_GetBiosInfoByType(UINT8 Type, CHAR16 **TitleStr, CHAR16 **InfoStr)
{
    EFI_STATUS Status = EFI_UNSUPPORTED;

    if(Type > 3)
        return EFI_UNSUPPORTED;

#if LenovoPKG_SUPPORT
    if(gLenovoGamingFunctionProtocol == NULL)
    {
        Status = gBS->LocateProtocol((EFI_GUID *)&gLenovoGamingFunctionProtocolGuid, (void *)NULL, (void **)&gLenovoGamingFunctionProtocol);
        if(EFI_ERROR(Status))
            return Status;
    }
#endif

    Status = EFI_SUCCESS;

    if(Status == EFI_SUCCESS)
    {
        if(Type == 0)// CPU info
        {
#if LenovoPKG_SUPPORT
            Status = gLenovoGamingFunctionProtocol->GetBiosInfoCPUInfo(gLenovoGamingFunctionProtocol, TitleStr, InfoStr);
#else
            *TitleStr = HiiGetString(INVALID_HANDLE, STR_CUSTOMFRONTPAGE_BIOSINFO_CPU_TEXT);
            *InfoStr = (CHAR16 *)L"NO CPU DATA";
#endif
        }
        else if(Type == 1)// GPU info
        {
#if LenovoPKG_SUPPORT
            Status = gLenovoGamingFunctionProtocol->GetBiosInfoGPUInfo(gLenovoGamingFunctionProtocol, TitleStr, InfoStr);
#else
            *TitleStr = HiiGetString(INVALID_HANDLE, STR_CUSTOMFRONTPAGE_BIOSINFO_GPU_TEXT);
            *InfoStr = (CHAR16 *)L"NO GPU DATA";
#endif
        }
        else if(Type == 2)// Bios Version info
        {
#if LenovoPKG_SUPPORT
            Status = gLenovoGamingFunctionProtocol->GetBiosInfoBiosVersionInfo(gLenovoGamingFunctionProtocol, TitleStr, InfoStr);
#else
            *TitleStr = HiiGetString(INVALID_HANDLE, STR_CUSTOMFRONTPAGE_BIOSINFO_BIOSVERSION_TEXT);
            *InfoStr = (CHAR16 *)L"NO BIOS VERSION";
#endif
        }
        else//3: Lenovo SN info
        {
#if LenovoPKG_SUPPORT
            Status = gLenovoGamingFunctionProtocol->GetBiosInfoSNInfo(gLenovoGamingFunctionProtocol, TitleStr, InfoStr);
#else
            *TitleStr = HiiGetString(INVALID_HANDLE, STR_CUSTOMFRONTPAGE_BIOSINFO_SN_TEXT);
            *InfoStr = (CHAR16 *)L"NO SN INFO";
#endif
        }
    }

    return Status;
}

EFI_STATUS CustomFrontPage_GetPerformanceMode(UINT8 *Mode)
{
//[EIP552424] Lenovo request of performance mode change:
//Extreme Performance -> Performance Mode
//Intelligent Cooling -> Balance Mode
//Battery Saving -> Quiet Mode
//Full speed -> Full speed
//
// Mode Value - Mode Description
// 1 - Performance Mode
// 2 - Balance Mode
// 3 - Quiet Mode
// 4 - Full Speed
//#define GAMING_PERORMANCE_MODE_PERFORMANCE      1
//#define GAMING_PERORMANCE_MODE_BALANCE          2
//#define GAMING_PERORMANCE_MODE_QUIET            3
//#define GAMING_PERORMANCE_MODE_FULLSPEED        4
    EFI_STATUS Status = EFI_UNSUPPORTED;
    
#if LenovoPKG_SUPPORT
    if(gLenovoGamingFunctionProtocol == NULL)
    {
        Status = gBS->LocateProtocol((EFI_GUID *)&gLenovoGamingFunctionProtocolGuid, (void *)NULL, (void **)&gLenovoGamingFunctionProtocol);
        if(EFI_ERROR(Status))
            return Status;
    }
    
    Status = gLenovoGamingFunctionProtocol->GetPerformanceMode(gLenovoGamingFunctionProtocol, Mode);
#else
    *Mode = gPerformanceModeValue;
    Status = EFI_SUCCESS;
#endif
    
	return Status;
}

EFI_STATUS CustomFrontPage_SetPerformanceMode(VOID)
{
    EFI_STATUS Status = EFI_UNSUPPORTED;
#if LenovoPKG_SUPPORT
    if(gLenovoGamingFunctionProtocol == NULL)
    {
        Status = gBS->LocateProtocol((EFI_GUID *)&gLenovoGamingFunctionProtocolGuid, (void *)NULL, (void **)&gLenovoGamingFunctionProtocol);
        if(EFI_ERROR(Status))
            return Status;
    }
    
    Status = gLenovoGamingFunctionProtocol->SetPerformanceMode(gLenovoGamingFunctionProtocol);
#else
    if(gPerformanceModeValue >= GAMING_PERORMANCE_MODE_FULLSPEED)
        gPerformanceModeValue = GAMING_PERORMANCE_MODE_PERFORMANCE;
    else
        gPerformanceModeValue++;
    Status = EFI_SUCCESS;
#endif
    return Status;
}

UINT16 *CustomFrontPage_GetCPUValue(VOID)
{
    UINT16 *Val = (UINT16*)AllocateZeroPool( sizeof(UINT16) );
    EFI_STATUS Status = EFI_UNSUPPORTED;
#if LenovoPKG_SUPPORT
    if(gLenovoGamingFunctionProtocol == NULL)
    {
        Status = gBS->LocateProtocol((EFI_GUID *)&gLenovoGamingFunctionProtocolGuid, (void *)NULL, (void **)&gLenovoGamingFunctionProtocol);
        if(EFI_ERROR(Status))
            return Val;
    }
    
    Status = gLenovoGamingFunctionProtocol->GetCPUValue(gLenovoGamingFunctionProtocol, Val);
#else
    *Val = gCPUSelectionValue;
#endif
    return Val;
}

UINT16 *CustomFrontPage_GetRAMValue(VOID)
{
    UINT16 *Val = (UINT16*)AllocateZeroPool( sizeof(UINT16) );
    EFI_STATUS Status = EFI_UNSUPPORTED;
#if LenovoPKG_SUPPORT
    if(gLenovoGamingFunctionProtocol == NULL)
    {
        Status = gBS->LocateProtocol((EFI_GUID *)&gLenovoGamingFunctionProtocolGuid, (void *)NULL, (void **)&gLenovoGamingFunctionProtocol);
        if(EFI_ERROR(Status))
            return Val;
    }
    
    Status = gLenovoGamingFunctionProtocol->GetRAMValue(gLenovoGamingFunctionProtocol, Val);
#else
    *Val = gRAMSelectionValue;
#endif
    return Val;
}

UINT16 *CustomFrontPage_GetLEDValue(VOID)
{
    UINT16 *Val = (UINT16*)AllocateZeroPool( sizeof(UINT16) );
    EFI_STATUS Status = EFI_UNSUPPORTED;
#if LenovoPKG_SUPPORT
    if(gLenovoGamingFunctionProtocol == NULL)
    {
        Status = gBS->LocateProtocol((EFI_GUID *)&gLenovoGamingFunctionProtocolGuid, (void *)NULL, (void **)&gLenovoGamingFunctionProtocol);
        if(EFI_ERROR(Status))
            return Val;
    }
    
    Status = gLenovoGamingFunctionProtocol->GetLEDValue(gLenovoGamingFunctionProtocol, Val);
#else
    *Val = gLEDSelectionValue;
#endif
    return Val;
}

VOID *CustomFrontPage_GetCPUDataSrcStruct(VOID)
{
    UINTN Index = 0;
    UINT16 OptionCount = 0;
    UINT16 *OptionStrToken = (UINT16 *)NULL;
    COMBOBOXOPTIONS *CBOptions = (COMBOBOXOPTIONS *)NULL;
    EFI_STATUS Status = EFI_UNSUPPORTED;
    
	CBOptions = (COMBOBOXOPTIONS *)AllocateZeroPool(sizeof(COMBOBOXOPTIONS));
    
#if LenovoPKG_SUPPORT
    if(gLenovoGamingFunctionProtocol == NULL)
    {
        Status = gBS->LocateProtocol((EFI_GUID *)&gLenovoGamingFunctionProtocolGuid, (void *)NULL, (void **)&gLenovoGamingFunctionProtocol);
        if(EFI_ERROR(Status))
            return CBOptions;
    }
    
    Status = gLenovoGamingFunctionProtocol->GetCPUDataSrcStruct(gLenovoGamingFunctionProtocol, &OptionCount, &OptionStrToken);
    if(EFI_ERROR(Status))
        return CBOptions;
    
    CBOptions->OptionCount = OptionCount;
    CBOptions->PtrTokens = (PTRTOKENS*)AllocateZeroPool ( CBOptions->OptionCount *sizeof(PTRTOKENS));
    for(Index = 0; Index < CBOptions->OptionCount; Index++)
    {
        CBOptions->PtrTokens[Index].Option = OptionStrToken[Index];
    }
    FreePool(OptionStrToken);
#else
    CBOptions->OptionCount = 2;
    CBOptions->PtrTokens = (PTRTOKENS*)AllocateZeroPool ( CBOptions->OptionCount *sizeof(PTRTOKENS));
    
    for(Index = 0; Index < CBOptions->OptionCount; Index++ )
    {
        CHAR16 *Str = (CHAR16 *)L"CPUTestStr";
        CBOptions->PtrTokens[Index].Option = HiiAddString( gHiiHandle, Str );
    }
#endif
    return CBOptions;
}

VOID *CustomFrontPage_GetRAMDataSrcStruct(VOID)
{
    UINTN Index = 0;
    UINT16 OptionCount = 0;
    UINT16 *OptionStrToken = (UINT16 *)NULL;
    COMBOBOXOPTIONS *CBOptions = (COMBOBOXOPTIONS *)NULL;
    EFI_STATUS Status = EFI_UNSUPPORTED;
    
    CBOptions = (COMBOBOXOPTIONS *)AllocateZeroPool(sizeof(COMBOBOXOPTIONS));
    
#if LenovoPKG_SUPPORT
    if(gLenovoGamingFunctionProtocol == NULL)
    {
        Status = gBS->LocateProtocol((EFI_GUID *)&gLenovoGamingFunctionProtocolGuid, (void *)NULL, (void **)&gLenovoGamingFunctionProtocol);
        if(EFI_ERROR(Status))
            return CBOptions;
    }
    
    Status = gLenovoGamingFunctionProtocol->GetRAMDataSrcStruct(gLenovoGamingFunctionProtocol, &OptionCount, &OptionStrToken);
    if(EFI_ERROR(Status))
        return CBOptions;
    
    CBOptions->OptionCount = OptionCount;
    CBOptions->PtrTokens = (PTRTOKENS*)AllocateZeroPool ( CBOptions->OptionCount *sizeof(PTRTOKENS));
    for(Index = 0; Index < CBOptions->OptionCount; Index++)
    {
        CBOptions->PtrTokens[Index].Option = OptionStrToken[Index];
    }
    FreePool(OptionStrToken);
#else
    CBOptions->OptionCount = 2;
    CBOptions->PtrTokens = (PTRTOKENS*)AllocateZeroPool ( CBOptions->OptionCount *sizeof(PTRTOKENS));
    
    for(Index = 0; Index < CBOptions->OptionCount; Index++ )
    {
        CHAR16 *Str = (CHAR16 *)L"RAMTestStr";
        CBOptions->PtrTokens[Index].Option = HiiAddString( gHiiHandle, Str );
    }
#endif
    return CBOptions;
}

VOID *CustomFrontPage_GetLEDDataSrcStruct(VOID)
{
    UINTN Index = 0;
    UINT16 OptionCount = 0;
    UINT16 *OptionStrToken = (UINT16 *)NULL;
    COMBOBOXOPTIONS *CBOptions = (COMBOBOXOPTIONS *)NULL;
    EFI_STATUS Status = EFI_UNSUPPORTED;
    
    CBOptions = (COMBOBOXOPTIONS *)AllocateZeroPool(sizeof(COMBOBOXOPTIONS));
    
#if LenovoPKG_SUPPORT
    if(gLenovoGamingFunctionProtocol == NULL)
    {
        Status = gBS->LocateProtocol((EFI_GUID *)&gLenovoGamingFunctionProtocolGuid, (void *)NULL, (void **)&gLenovoGamingFunctionProtocol);
        if(EFI_ERROR(Status))
            return CBOptions;
    }
    
    Status = gLenovoGamingFunctionProtocol->GetLEDDataSrcStruct(gLenovoGamingFunctionProtocol, &OptionCount, &OptionStrToken);
    if(EFI_ERROR(Status))
        return CBOptions;
    
    CBOptions->OptionCount = OptionCount;
    CBOptions->PtrTokens = (PTRTOKENS*)AllocateZeroPool ( CBOptions->OptionCount *sizeof(PTRTOKENS));
    for(Index = 0; Index < CBOptions->OptionCount; Index++)
    {
        CBOptions->PtrTokens[Index].Option = OptionStrToken[Index];
    }
    FreePool(OptionStrToken);
#else
    CBOptions->OptionCount = 2;
    CBOptions->PtrTokens = (PTRTOKENS*)AllocateZeroPool ( CBOptions->OptionCount *sizeof(PTRTOKENS));
    
    for(Index = 0; Index < CBOptions->OptionCount; Index++ )
    {
        CHAR16 *Str = (CHAR16 *)L"LEDTestStr";
        CBOptions->PtrTokens[Index].Option = HiiAddString( gHiiHandle, Str );
    }
#endif
    return CBOptions;
}

EFI_STATUS CustomFrontPage_SetCPUValue(UINT16 Value)
{
    EFI_STATUS Status = EFI_UNSUPPORTED;
#if LenovoPKG_SUPPORT
    if(gLenovoGamingFunctionProtocol == NULL)
    {
        Status = gBS->LocateProtocol((EFI_GUID *)&gLenovoGamingFunctionProtocolGuid, (void *)NULL, (void **)&gLenovoGamingFunctionProtocol);
        if(EFI_ERROR(Status))
            return Status;
    }
    
    Status = gLenovoGamingFunctionProtocol->SetCPUValue(gLenovoGamingFunctionProtocol, Value);
#else
    gCPUSelectionValue = Value;
#endif
    return EFI_SUCCESS;
}

EFI_STATUS CustomFrontPage_SetRAMValue(UINT16 Value)
{
    EFI_STATUS Status = EFI_UNSUPPORTED;
#if LenovoPKG_SUPPORT
    if(gLenovoGamingFunctionProtocol == NULL)
    {
        Status = gBS->LocateProtocol((EFI_GUID *)&gLenovoGamingFunctionProtocolGuid, (void *)NULL, (void **)&gLenovoGamingFunctionProtocol);
        if(EFI_ERROR(Status))
            return Status;
    }
    
    Status = gLenovoGamingFunctionProtocol->SetRAMValue(gLenovoGamingFunctionProtocol, Value);
#else
    gRAMSelectionValue = Value;
#endif
    return EFI_SUCCESS;
}

EFI_STATUS CustomFrontPage_SetLEDValue(UINT16 Value)
{
    EFI_STATUS Status = EFI_UNSUPPORTED;
#if LenovoPKG_SUPPORT
    if(gLenovoGamingFunctionProtocol == NULL)
    {
        Status = gBS->LocateProtocol((EFI_GUID *)&gLenovoGamingFunctionProtocolGuid, (void *)NULL, (void **)&gLenovoGamingFunctionProtocol);
        if(EFI_ERROR(Status))
            return Status;
    }
    
    Status = gLenovoGamingFunctionProtocol->SetLEDValue(gLenovoGamingFunctionProtocol, Value);
#else
    gLEDSelectionValue = Value;
#endif
    return EFI_SUCCESS;
}

EFI_STATUS CustomFrontPage_GetGamingBootDeviceType(UINT8 *Type)
{
    EFI_STATUS Status = EFI_UNSUPPORTED;
#if LenovoPKG_SUPPORT
    if(gLenovoGamingFunctionProtocol == NULL)
    {
        Status = gBS->LocateProtocol((EFI_GUID *)&gLenovoGamingFunctionProtocolGuid, (void *)NULL, (void **)&gLenovoGamingFunctionProtocol);
        if(EFI_ERROR(Status))
            return Status;
    }
    
    Status = gLenovoGamingFunctionProtocol->GetBootDeviceType(gLenovoGamingFunctionProtocol, Type);
#else
    *Type = GAMING_BOOTDEVICE_PRIMARY;
    Status = EFI_SUCCESS;
#endif
    return Status;
}
//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2011, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**     5555 Oakbrook Pkwy, Building 200,Norcross, Georgia 30093     **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
