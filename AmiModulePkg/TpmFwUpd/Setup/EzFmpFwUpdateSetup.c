//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

/** @file EzFmpFwUpdateSetup.c
    The file main contain the TSE Setup Callback function Implement.
**/

#include <AmiDxeLib.h>
#include <Token.h>
#include <AutoId.h>
#include <Setup.h>
#include "EzFmpFwUpdateAux.h"

// TSE function declaration
CALLBACK_PARAMETERS* GetCallbackParameters(VOID);

/**
 * Function for Tse Setup callback, the input parameter is follow TSE callback function
 *
 * @param   HiiHandle,      TSE Callback function param1
 * @param   Class,          TSE Callback function param2
 * @param   SubClass,       TSE Callback function param3
 * @param   Key,            TSE Callback function param4
 *
 * @retval  VOID
 *
 */
#if defined(EZFMP_TSE_USE_EFIAPI) && EZFMP_TSE_USE_EFIAPI
VOID EFIAPI EzSetupFmpCallBack(
#else
VOID EzSetupFmpCallBack(
#endif
    IN EFI_HII_HANDLE   HiiHandle,
    IN UINT16           Class,
    IN UINT16           SubClass,
    IN UINT16           Key
)
{

    EFI_STATUS                      Status = EFI_SUCCESS;
    EFI_GUID                        SetupDataSyncGuid = EZ_FILE_BROWSER_SETUP_PROTOCOL_GUID;
    EZ_FILE_BROWSER_SETUP_PROTOCOL  *EzFileBrowserSetupProtocol;
    EFI_GUID                        EzFmpSyncDataGuid = EZ_FMP_SYNC_DATA_PROTOCOL_GUID;
    EZ_FMP_SYNC_DATA_PROTOCOL       *EzFmpSyncDataProtocol;
    EFI_BROWSER_ACTION              BrowserAct;

    BrowserAct = GetCallbackParameters()->Action;

    if( !(EFI_BROWSER_ACTION_CHANGING == BrowserAct || EFI_BROWSER_ACTION_CHANGED == BrowserAct) )
        return;

    Status = pBS->LocateProtocol (&SetupDataSyncGuid, NULL, (VOID**)&EzFileBrowserSetupProtocol);
    if( EFI_ERROR(Status) )
    {
        DEBUG(( DEBUG_INFO, "EzFmpFwUpdateSetup.c[%d]: LocateProtocol EzFileBrowserSetupProtocol:[%r]\n", __LINE__, Status));
        ASSERT_EFI_ERROR(Status);
    }

    Status = pBS->LocateProtocol (&EzFmpSyncDataGuid, NULL, (VOID**)&EzFmpSyncDataProtocol);
    if( EFI_ERROR(Status) )
    {
        DEBUG(( DEBUG_INFO, "EzFmpFwUpdateSetup.c[%d]: LocateProtocol EzFmpSyncDataProtocol:[%r]\n", __LINE__, Status));
        ASSERT_EFI_ERROR(Status);
    }

    DEBUG(( DEBUG_INFO, "EzFmpFwUpdateSetup.c[%d]: Enter EzSetupTpmUpdCallBack(...)\n", __LINE__));

    EzFmpSyncDataProtocol->ExtUsed.FmpBinOrDrv = En_EzFmpBinNone;
    if( EFI_BROWSER_ACTION_CHANGING == BrowserAct )
    {
        if( EZ_FMP_BIN_CALLBACK_KEY == Key)
        {
#if SET_FILE_FILTER == 1
#if defined(SUFFIX_BIN_FILTER)
            EzFileBrowserSetupProtocol->SetSuffixFilterFunc (
                                EzFileBrowserSetupProtocol,
                                SUFFIX_BIN_FILTER
                                );
#endif
#endif
            EzFmpSyncDataProtocol->ExtUsed.FmpBinOrDrv = En_EzFmpBin;
            EzFileBrowserSetupProtocol->SetCallBackSelFunc(
                                                EzFileBrowserSetupProtocol,
                                                EzFmpSyncDataProtocol->ProcessFile,
                                                NULL );
            EzFileBrowserSetupProtocol->SetupItemCallBackFunc( EzFileBrowserSetupProtocol );
        }
        else if( EZ_FMP_DRV_CALLBACK_KEY == Key )
        {
#if SET_FILE_FILTER == 1
#if defined(SUFFIX_FMP_FILTER)
            EzFileBrowserSetupProtocol->SetSuffixFilterFunc (
                                 EzFileBrowserSetupProtocol,
                                 SUFFIX_FMP_FILTER
                                 );
#endif
#endif
            EzFmpSyncDataProtocol->ExtUsed.FmpBinOrDrv = En_EzFmpDrv;
            EzFileBrowserSetupProtocol->SetCallBackSelFunc(
                                                    EzFileBrowserSetupProtocol,
                                                    EzFmpSyncDataProtocol->ProcessFile,
                                                    NULL );
            EzFileBrowserSetupProtocol->SetupItemCallBackFunc( EzFileBrowserSetupProtocol );
        }
    }
}

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************