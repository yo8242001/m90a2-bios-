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


/** @file EzFmpFwUpdateAux.c
    Implementation of EzFmpFwUpd function Source file
**/

#include <Uefi.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/DebugLib.h>
#include <Library/BaseLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Token.h>
#include <Protocol/FirmwareVolume2.h>
#include <Setup.h>
#include <Guid/GlobalVariable.h>
#include "EzFmpFwUpdateAux.h"
//#include "TpmFmpFwUpdLib/Tpm20.h"


extern EZ_FILE_BROWSER_SETUP_PROTOCOL       EzFileBrowserSetupProtocol;
extern EZ_FMP_SYNC_DATA_PROTOCOL            EzFmpSyncDataProtocol;

#ifndef BDS_ALL_DRIVERS_CONNECTED_PROTOCOL_GUID
#define BDS_ALL_DRIVERS_CONNECTED_PROTOCOL_GUID \
    {0xdbc9fd21, 0xfad8, 0x45b0, 0x9e, 0x78, 0x27, 0x15, 0x88, 0x67, 0xcc, 0x93}
#endif

#define EFI_SECURE_BOOT_NAME                L"SecureBoot"
#define TRUST_FMP_EXECUTION                 1

EFI_STATUS
LoadUefiFmpDrv(
    UINT8   *ImageBuf,
    UINTN   ImageSize
);

VOID EFIAPI OnBDSProcUsbFmpFwUpd(
    IN EFI_EVENT Ev,
    IN VOID      *Ctx
);


// The E-Link function define and declaration.
extern DISP_OEM_FMP_FWUPD_FUNC EZFMPUPD_OEM_FUNCTIONS DummyFixBuildForFuncList;

DISP_OEM_FMP_FWUPD_FUNC* EzFmpUpdOemDevFuncList[] = {EZFMPUPD_OEM_FUNCTIONS NULL};

/**
 * The function that process the OEM/Generic/Other Device Update Process
 *
 * @param ImageBuf                          Pointer of Setup file browser choose file data buffer
 * @param ImageSize                         File data buffer size
 *
 * @retval EFI_SUCCESS                      Function Success.
 * @retval others                           Status of function { DISP_OEM_FMP_FWUPD_FUNC() }.
 */
EFI_STATUS EFIAPI SetGenericFmpUpdProc(
    IN UINT8*   ImageBuf,
    IN UINTN    ImageSize )
{
    EFI_STATUS  Status = EFI_SUCCESS;
    UINTN       Index = 0;

    do
    {
        BOOLEAN LoadIntBindFmpDrv;

        LoadIntBindFmpDrv = EzFmpSyncDataProtocol.ExtUsed.LoadIntBindFmpDrv;

        for( Index = 0; Index < sizeof( EzFmpUpdOemDevFuncList)/sizeof(EzFmpUpdOemDevFuncList[0] ); ++Index)
        {
            if( NULL == EzFmpUpdOemDevFuncList[Index] )
            {
                // Dispatcher next function.
                continue;
            }

            Status = EzFmpUpdOemDevFuncList[Index]( ImageBuf, ImageSize, LoadIntBindFmpDrv);
            if( !EFI_ERROR(Status) )
            {
                // Device Update success.
                break;
            }
        }
    } while(FALSE);

    return Status;
}

// The E-Link function define and declaration.
extern DISP_DEV_TYPE_FWUPD_FUNC EZFMPUPD_DEVTYPE_FUNCTIONS DummyFixBuildForFuncList2;

struct {
    EN_EZ_FMP_DEVICE_TYPE       enDevType;
    DISP_DEV_TYPE_FWUPD_FUNC    *DispProcFwUpdFunc;
} gDevTypeDispFuncTbl[] = {
        EZFMPUPD_DEVTYPE_FUNCTION_DISP_TBL
        { En_EzFmpUpdNone, NULL }
};

/**
 * This is the main function that process the buffer contain the selected BIN file.
 *
 * @param ImageBuf                  Pointer of Setup file browser choose file data buffer
 * @param ImageSize                 File data buffer size
 * @param LoadIntBindFmpDrv         The flag, it indicate load the internal FMP UEFI driver.
 *
 * @retval EFI_SUCCESS              Function Success.
 * @retval others                   Status of function { SetTpmFwUpdProc(), SetGenericFmpUpdProc(), LoadUefiFmpDrv() }.
 */
EFI_STATUS EFIAPI SetFmpFwUpdProc(
    IN UINT8* ImageBuf,
    IN UINTN ImageSize )
{
    EFI_STATUS  Status= EFI_SUCCESS;
    UINTN       Index = 0;

    do
    {
        if( EFI_ERROR(Status) )
        {
            break;
        }

        if( En_EzFmpBin == EzFmpSyncDataProtocol.ExtUsed.FmpBinOrDrv )
        {
            for (Index = 0; Index < sizeof(gDevTypeDispFuncTbl)/sizeof(gDevTypeDispFuncTbl[0]); ++Index)
            {
                if (En_EzFmpUpdNone == gDevTypeDispFuncTbl[Index].enDevType)
                {
                    ShowSetupMsgBox(L"Did not select Fmp device target\n", NULL);
                    break;
                }

                if (gDevTypeDispFuncTbl[Index].enDevType == EzFmpSyncDataProtocol.ExtUsed.FmpUpdType)
                {
                    Status = gDevTypeDispFuncTbl[Index].DispProcFwUpdFunc (ImageBuf, ImageSize);
                    break;
                }
            }

            break;
        }

        if( En_EzFmpDrv == EzFmpSyncDataProtocol.ExtUsed.FmpBinOrDrv )
        {
            Status = LoadUefiFmpDrv( ImageBuf, ImageSize );

            if( !EFI_ERROR(Status) )
            {
                ShowSetupMsgBox(L"Load Uefi Driver Success\n", NULL);
            }
            else
            {
                ShowSetupMsgBox(L"Load Uefi Driver Failed\n", NULL);
            }
            break;
        }
    } while(FALSE);

    return Status;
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
