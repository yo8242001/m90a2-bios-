//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                     (C)Copyright 1984-2009  Lenovo Group                 **
//**                                                                          **
//**                               All Rights Reserved                        **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
//**                                                                          **
//**                            Phone: 86-10-58868888                         **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "Token.h"
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Protocol\MiscFunctionPortingProtocol.h>
#include <MiscFunctionPortingProtocolBuild.h>
#include <LEMAudioLibSample.h>
#include <LEMEthernetLibSample.h>
#include <LEMCpuLibSample.h>
#include <LEMMemoryLibSample.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
EFI_MISC_FUNCTION_PORTING_PROTOCOL gMiscFunctionPortingProtocol;

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

// OEM_FUNCTION_2
typedef EFI_STATUS (OEM_FUNCTION_2) (BOOLEAN *CheckFlag);

OEM_FUNCTION_2 BATTERY_LEVEL_LIST EndOfCheckBatteryLevelList;
OEM_FUNCTION_2 * CheckBatteryLevelList[] = {BATTERY_LEVEL_LIST NULL};

OEM_FUNCTION_2 MAIN_SYSTEM_SUMMARY_ONBOARD_ETHERNET_LIST EndOfMainSystemSummaryOnboardEthernetList;
OEM_FUNCTION_2 * MainSystemSummaryOnboardEthernetList[] = {MAIN_SYSTEM_SUMMARY_ONBOARD_ETHERNET_LIST NULL};

OEM_FUNCTION_2 MAIN_SYSTEM_SUMMARY_ONBOARD_AUDIO_LIST EndOfMainSystemSummaryOnboardAudioList;
OEM_FUNCTION_2 * MainSystemSummaryOnboardAudioList[] = {MAIN_SYSTEM_SUMMARY_ONBOARD_AUDIO_LIST NULL};

// OEM_FUNCTION_3
typedef EFI_STATUS (OEM_FUNCTION_3) (UINT32 * ReturnValue);

OEM_FUNCTION_3 CPU_SPEED_LIST EndOfGetCpuSpeedList;
OEM_FUNCTION_3 * GetCpuSpeedList[] = {CPU_SPEED_LIST NULL};

OEM_FUNCTION_3 CPU_FSB_LIST EndOfGetCpuFsbList;
OEM_FUNCTION_3 * GetCpuFsbList[] = {CPU_FSB_LIST NULL};

OEM_FUNCTION_3 CPU_CORE_COUNT_LIST EndOfGetCoreCountList;
OEM_FUNCTION_3 * GetCoreCountList[] = {CPU_CORE_COUNT_LIST NULL};

OEM_FUNCTION_3 MEMORY_SPEED_LIST EndOfGetMemorySpeedList;
OEM_FUNCTION_3 * GetMemorySpeedList[] = {MEMORY_SPEED_LIST NULL};

// OEM_FUNCTION_4
typedef EFI_STATUS (OEM_FUNCTION_4) (UINTN * ReturnValue);

OEM_FUNCTION_4 MEMORY_SIZE_LIST EndOfGetMemorySizeList;
OEM_FUNCTION_4 * GetMemorySizeList[] = {MEMORY_SIZE_LIST NULL};


//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    DefaultCheckBatteryLevel
        This routine will loop the hook list and return current state.

    @param BOOLEAN *CheckFlag 
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
DefaultCheckBatteryLevel(
    IN OUT BOOLEAN *CheckFlag 
)
{
    EFI_STATUS Status = EFI_UNSUPPORTED;
    UINTN i = 0;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[IH] DefaultCheckBatteryLevel start \n"));
    
//    for(i=0; CheckACBatteryLowFuncList[i] && (*CheckFlag == FALSE); i++) {
//        Status = CheckACBatteryLowFuncList[i](CheckFlag);
//        if(EFI_ERROR(Status)) *CheckFlag = FALSE;
//    }
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[IH] DefaultCheckBatteryLevel end \n"));
    
    return Status;
}

/**
    DefaultCheckEthernetState
        This routine will loop the hook list and return current state.
    
    Setup\Main\System Summary\Onboard Ethernet
    
    @param BOOLEAN *CheckFlag 
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
DefaultCheckEthernetState(
    IN OUT BOOLEAN *CheckFlag 
)
{
    EFI_STATUS Status = EFI_UNSUPPORTED;
    UINTN i = 0;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[IH] DefaultCheckEthernetState start \n"));
    
#if defined LEM_OEM_PORTING_STYLE && LEM_OEM_PORTING_STYLE == 1
    Status = LEMGetOnboardEthernetValueRoutine(CheckFlag);
#else
    for(i = 0; MainSystemSummaryOnboardEthernetList[i] && (*CheckFlag == FALSE); i++) {
        Status = MainSystemSummaryOnboardEthernetList[i](CheckFlag);
        if(EFI_ERROR(Status)) *CheckFlag = FALSE;
    }
#endif
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[IH] CheckFlag = %x \n",*CheckFlag));
    LEM_DEBUG (( DEBUG_VERBOSE, "[IH] DefaultCheckEthernetState end \n"));
    
    return Status;
}

/**
    DefaultCheckAudioState
        This routine will loop the hook list and return current state.
    
    Setup\Main\System Summary\Onboard Audio
    
    @param BOOLEAN *CheckFlag 
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
DefaultCheckAudioState(
    IN OUT BOOLEAN *CheckFlag 
)
{
    EFI_STATUS Status = EFI_UNSUPPORTED;
    UINTN i = 0;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[IH] DefaultCheckAudioState start \n"));
    
#if defined LEM_OEM_PORTING_STYLE && LEM_OEM_PORTING_STYLE == 1
    Status = LEMGetOnboardAudioValue(CheckFlag);
#else
    for(i = 0; MainSystemSummaryOnboardAudioList[i] && (*CheckFlag == FALSE); i++) {
        Status = MainSystemSummaryOnboardAudioList[i](CheckFlag);
        if(EFI_ERROR(Status)) *CheckFlag = FALSE;
    }
#endif
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[IH] CheckFlag = %x \n",*CheckFlag));
    LEM_DEBUG (( DEBUG_VERBOSE, "[IH] DefaultCheckAudioState end \n"));
    
    return Status;
}


/**
    DefaultGetCpuSpeed
        This routine will loop the hook list and return a value.

    @param BOOLEAN *CheckFlag 
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
DefaultGetCpuSpeed(
    IN OUT UINT32 *ReturnValue 
)
{
    EFI_STATUS Status = EFI_UNSUPPORTED;
    UINTN i = 0;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[IH] DefaultGetCpuSpeed start \n"));
    
#if defined LEM_OEM_PORTING_STYLE && LEM_OEM_PORTING_STYLE == 1
    Status = LEMGetCpuSpeedValue(ReturnValue);
#else
    for(i = 0; GetCpuSpeedList[i] && (EFI_ERROR(Status)); i++) {
        Status = GetCpuSpeedList[i](ReturnValue);
        if(EFI_ERROR(Status)) *ReturnValue = 0;
    }
#endif
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[IH]ReturnValue = %x \n",*ReturnValue));
    LEM_DEBUG (( DEBUG_VERBOSE, "[IH] DefaultGetCpuSpeed end \n"));
    
    return Status;
}

/**
    DefaultGetCpuFsb
        This routine will loop the hook list and return a value.

    @param UINT32 *ReturnValue 
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
DefaultGetCpuFsb(
    IN OUT UINT32 *ReturnValue 
)
{
    EFI_STATUS Status = EFI_UNSUPPORTED;
    UINTN i = 0;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[IH]DefaultGetCpuFsb start \n"));
    
#if defined LEM_OEM_PORTING_STYLE && LEM_OEM_PORTING_STYLE == 1
    Status = LEMGetCpuFSBValue(ReturnValue);
#else
    for(i = 0; GetCpuFsbList[i] && (EFI_ERROR(Status)); i++) {
        Status = GetCpuFsbList[i](ReturnValue);
        if(EFI_ERROR(Status)) *ReturnValue = 0;
    }
#endif
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[IH]ReturnValue = %x \n",*ReturnValue));
    LEM_DEBUG (( DEBUG_VERBOSE, "[IH]DefaultGetCpuFsb end \n"));
    
    return Status;
}

/**
    DefaultGetCpuCoreCount
        This routine will loop the hook list and return a value.

    @param UINT32 *ReturnValue 
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
DefaultGetCpuCoreCount(
    IN OUT UINT32 *ReturnValue 
)
{
    EFI_STATUS Status = EFI_UNSUPPORTED;
    UINTN i = 0;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[IH]DefaultGetCpuCoreCount start \n"));
    
#if defined LEM_OEM_PORTING_STYLE && LEM_OEM_PORTING_STYLE == 1
    Status = LEMGetCpuCoreCountValue(ReturnValue);
#else
    for(i = 0; GetCoreCountList[i] && (EFI_ERROR(Status)); i++) {
        Status = GetCoreCountList[i](ReturnValue);
        if(EFI_ERROR(Status)) *ReturnValue = 0;
    }
#endif
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[IH]ReturnValue = %x \n",*ReturnValue));
    LEM_DEBUG (( DEBUG_VERBOSE, "[IH]DefaultGetCpuCoreCount end \n"));
    
    return Status;
}

/**
    DefaultGetMemorySpeed
        This routine will loop the hook list and return a value.

    @param UINT32 *ReturnValue 
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
DefaultGetMemorySpeed(
    IN OUT UINT32 *ReturnValue 
)
{
    EFI_STATUS Status = EFI_UNSUPPORTED;
    UINTN i = 0;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[IH] DefaultGetMemorySpeed start \n"));
    
#if defined LEM_OEM_PORTING_STYLE && LEM_OEM_PORTING_STYLE == 1
    Status = LEMGetMemoryBusSpeed(ReturnValue);
#else
    for(i = 0; GetMemorySpeedList[i] && (EFI_ERROR(Status)); i++) {
        Status = GetMemorySpeedList[i](ReturnValue);
        if(EFI_ERROR(Status)) *ReturnValue = 0;
    }
#endif
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[IH] ReturnValue = %x \n",ReturnValue));
    LEM_DEBUG (( DEBUG_VERBOSE, "[IH] DefaultGetMemorySpeed end \n"));
    
    return Status;
}

/**
    DefaultGetMemorySize
        This routine will loop the hook list and return a value.

    @param UINT32 *ReturnValue 
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
DefaultGetMemorySize(
    IN OUT UINTN *ReturnValue 
)
{
    EFI_STATUS Status = EFI_UNSUPPORTED;
    UINTN i = 0;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[IH] DefaultGetMemorySpeed start \n"));
    
#if defined LEM_OEM_PORTING_STYLE && LEM_OEM_PORTING_STYLE == 1
    Status = LEMGetMemoryTotalSize(ReturnValue);
#else
    for(i = 0; GetMemorySizeList[i] && (EFI_ERROR(Status)); i++) {
        Status = GetMemorySizeList[i](ReturnValue);
        if(EFI_ERROR(Status)) *ReturnValue = 0;
    }
#endif
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[IH] ReturnValue = %x \n",ReturnValue));
    LEM_DEBUG (( DEBUG_VERBOSE, "[IH] DefaultGetMemorySpeed end \n"));
    
    return Status;
}

/**
    MiscFunctionPortingProtocolEntry

    @param EFI_HANDLE ImageHandle,
    @param EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS MiscFunctionPortingProtocolEntry(
    IN EFI_HANDLE ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS Status = EFI_SUCCESS;
    EFI_HANDLE NewHandle = NULL;
    BOOLEAN CheckFlag = FALSE;

    InitAmiLib(ImageHandle,SystemTable);
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[IH] MiscFunctionPortingProtocolEntry \n"));
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(EFI_MISC_FUNCTION_PORTING_PROTOCOL), (VOID**)&gMiscFunctionPortingProtocol);
    
    //default 
    gMiscFunctionPortingProtocol.CheckBatteryLevelState = (OEM_FUNCTION_2_RELATED)DefaultCheckBatteryLevel;
    gMiscFunctionPortingProtocol.CheckEthernetState = (OEM_FUNCTION_2_RELATED)DefaultCheckEthernetState;
    gMiscFunctionPortingProtocol.CheckAudioState = (OEM_FUNCTION_2_RELATED)DefaultCheckAudioState;
    gMiscFunctionPortingProtocol.GetCpuSpeedValue = (OEM_FUNCTION_3_RELATED)DefaultGetCpuSpeed;
    gMiscFunctionPortingProtocol.GetCpuFsbValue = (OEM_FUNCTION_3_RELATED)DefaultGetCpuFsb;
    gMiscFunctionPortingProtocol.GetCpuCoreCountValue = (OEM_FUNCTION_3_RELATED)DefaultGetCpuCoreCount;
    gMiscFunctionPortingProtocol.GetMemorySpeedValue = (OEM_FUNCTION_3_RELATED)DefaultGetMemorySpeed;
    gMiscFunctionPortingProtocol.GetMemorySizeValue = (OEM_FUNCTION_4_RELATED)DefaultGetMemorySize;
    
    Status = pBS->InstallProtocolInterface(&NewHandle,
                                           &gMiscFunctionPortingProtocolGuid, 
                                           EFI_NATIVE_INTERFACE,
                                           &gMiscFunctionPortingProtocol);

    LEM_DEBUG (( DEBUG_VERBOSE, "[IH] InstallProtocol MiscFunctionPortingProtocol Status %r \n",Status));
    
    return Status;
}

//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                    (C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                            All Rights Reserved                           **
//**                                                                          **
//**        No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                         Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************

