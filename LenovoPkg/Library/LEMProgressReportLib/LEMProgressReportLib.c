//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2019, American Megatrends Software(KunShan) Co.,Ltd.  **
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
//**                     (C)Copyright 1984-2019  Lenovo Group                 **
//**                                                                          **
//**                               All Rights Reserved                        **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
//**                                                                          **
//**                            Phone: 86-10-58868888                         **
//**                                                                          **
//******************************************************************************
//******************************************************************************

/** @file LEMProgressReportLib.c

The library class is used by the ReFlash module to show flash process progress

**/
//
#include <Uefi.h>
#include <Library/DebugLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Protocol/AmiPostMgr.h>
#include <Protocol/LEMProgressBarProtocol.h>
#include <Token.h>

/**
    Displays Progress indicator (0 - 100).

    @param UINTN       PercentComplete

    @retval EFI_STATUS

**/
EFI_STATUS AmiShowProgress (
  IN UINTN PercentComplete
) {
    EFI_STATUS                              Status;
    TSE_POST_STATUS                         PostStatus;
    static AMI_POST_MANAGER_PROTOCOL       *AmiPostMgr;
    static LEM_PROGRESS_BAR_PROTOCOL       *LEMProgressBarProtocol = NULL;
    
    if (AmiPostMgr == NULL)
    {
        Status = gBS->LocateProtocol(&gAmiPostManagerProtocolGuid, \
                        NULL, \
                        (VOID **)&AmiPostMgr);
        if (EFI_ERROR(Status)) {
            return Status;
        }
    }
    //Check for the post status. The library supports progress display during 
    // QuietBoot screen or immediately after. It won't display progress during 
    // Post screen due to scrolling.
    
    PostStatus = AmiPostMgr->GetPostStatus();
    if( PostStatus > TSE_POST_STATUS_IN_BOOT_TIME_OUT) {
        return EFI_UNSUPPORTED;
    }
    if(LEMProgressBarProtocol == NULL) {
        Status = gBS->LocateProtocol(
                           &gLEMProgressBarProtocolGuid,
                           NULL,
                           &LEMProgressBarProtocol
                           );
        if (EFI_ERROR(Status)) {
            return Status;
        }
    }
    LEM_DEBUG ((DEBUG_VERBOSE,"AmiShowProgress: %d \n",PercentComplete));
    
    if(!LEMProgressBarProtocol->IsProgressBarInitiated()) {
        // Initiate the progress bar.
        Status = LEMProgressBarProtocol->DisplayProgressBar(\
                                    LEMProgressBarProtocol,
                                    LEM_PROGRESS_BAR_INIT,
                                    0);
    }
    
    Status = LEMProgressBarProtocol->DisplayProgressBar(\
                                    LEMProgressBarProtocol,
                                    LEM_PROGRESS_BAR_UPDATE,
                                    PercentComplete);
    ASSERT_EFI_ERROR(Status);
    
    if(PercentComplete == 100) {
        Status = LEMProgressBarProtocol->DisplayProgressBar(\
                                    LEMProgressBarProtocol,
                                    LEM_PROGRESS_BAR_CLOSE,
                                    0);
        ASSERT_EFI_ERROR(Status);
    }
    
    return EFI_SUCCESS;
}
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                    (C)Copyright 1984-2019  Lenovo Group                  **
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
//**  (C)Copyright 1985-2019, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
