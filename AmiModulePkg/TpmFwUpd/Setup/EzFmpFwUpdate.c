//*****************************************************************//
//*****************************************************************//
//**                                                             **//
//**         (C)Copyright 2018, American Megatrends, Inc.        **//
//**                                                             **//
//**                     All Rights Reserved.                    **//
//**                                                             **//
//**   5555 Oakbrook Pkwy, Building 200,Norcross, Georgia 30093  **//
//**                                                             **//
//**                     Phone (770)-246-8600                    **//
//**                                                             **//
//*****************************************************************//
//*****************************************************************//

/** @file EzFmpFwUpdate.c
    C Source file of main follow with entry point
**/

//**********************************************************************
//  Potential Erroneous:
//  01. [Memory Leak] 'StrTokRefTable' will be initialize on function 'DecideEnterSetup'
//      but it will not release the memory on Bios post time.
//  02. [Memory Lead] 'CurrentDir' will be allocate(initialize) by call 
//      EZ_FILE_EXPLORER_PROTOCOL function everytime, but it will not release after
//      BIOS Setup exit.
//**********************************************************************

#include <Uefi.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/DebugLib.h>
#include <Library/PrintLib.h>
#include <Library/BaseLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/DevicePathLib.h>
#include <Token.h>
#include <Protocol/BlockIo.h>
#include <Protocol/DevicePath.h>
#include <Protocol/AMIPostMgr.h>
#include <Setup.h>
#include <AMIVfr.h>
#include "./EzFileBrowser/FileExplorerLite.h"
#include "EzFmpFwUpdateAux.h"

//
// Define the global variable
//

EZ_FMP_SYNC_DATA_PROTOCOL   EzFmpSyncDataProtocol =
{
    { 0 },                      // ExtUsed
    NULL,                       // SetFmpFwUpdProc
    NULL,                       // ShowSetupMsgBox
    NULL                        // ShowProgressStatus
};

/**
 * The module main entry point
 *
 * @param   ImageHandle     Image Handle
 * @param   SystemTable     Input Parameter for EFI_SYSTEM_TABLE
 *
 * @retval  EFI_SUCCESS
 *
 */
EFI_STATUS EFIAPI EzFmpFwUpdateEntryPoint(
	IN EFI_HANDLE       ImageHandle,
	IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS          Status = EFI_SUCCESS;
    EFI_GUID            EzFmpSyncDataGuid = EZ_FMP_SYNC_DATA_PROTOCOL_GUID;
    SETUP_DATA          SetupDataBuffer;
    SETUP_DATA          *SetupData = &SetupDataBuffer;
    UINTN               SetupVariableSize;
    UINT32              SetupVariableAttributes = 0;
    EFI_GUID            SetupGuid = SETUP_GUID;

    DEBUG(( DEBUG_INFO, "EzFmpFwUpdate.c[%d] Enter EzFmpFwUpdateEntryPoint\n", __LINE__));
    SetupVariableAttributes = 0;
    SetupVariableSize = sizeof(SETUP_DATA);
    Status = gRT->GetVariable (
                    L"Setup",
                    &SetupGuid,
                    &SetupVariableAttributes,
                    &SetupVariableSize,
                    &SetupDataBuffer);
    ASSERT_EFI_ERROR(Status);
    if( EFI_ERROR(Status) )
    {
        DEBUG(( DEBUG_ERROR, "[%d]: Err. GetVariable(Setup)- %r\n", Status ));
        ASSERT_EFI_ERROR(Status);
    }
    else
    {
        EzFmpSyncDataProtocol.ExtUsed.FmpUpdType = SetupData->EzFmpUpdDevType;
    }

    EzFmpSyncDataProtocol.SetFmpFwUpdProc = SetFmpFwUpdProc;

    Status = gBS->InstallMultipleProtocolInterfaces(
                    &ImageHandle,
                    &EzFmpSyncDataGuid,
                    &EzFmpSyncDataProtocol,
                    NULL);
    DEBUG((DEBUG_INFO, "EzFmpFwUpdate.c[%d]: Install Protocol EzFmpSyncDataProtocol- %r\n", __LINE__, Status));
    ASSERT_EFI_ERROR(Status);

	return EFI_SUCCESS;
}
//*****************************************************************//
//*****************************************************************//
//**                                                             **//
//**         (C)Copyright 2018, American Megatrends, Inc.        **//
//**                                                             **//
//**                     All Rights Reserved.                    **//
//**                                                             **//
//**   5555 Oakbrook Pkwy, Building 200,Norcross, Georgia 30093  **//
//**                                                             **//
//**                     Phone (770)-246-8600                    **//
//**                                                             **//
//*****************************************************************//
//*****************************************************************//
