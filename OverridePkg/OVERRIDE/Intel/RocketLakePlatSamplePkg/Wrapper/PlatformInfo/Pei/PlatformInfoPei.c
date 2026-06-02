//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file PlatformInfoPei.c
    This file contains code for Platform Information initialization 
    in the PEI stage.
    
*/

#include <Efi.h>
#include <Token.h>
#include <AmiCspLib.h>
#include <Library/AmiPlatformInfoHob.h>
#include <Library/PchInfoLib.h>
#include <Library/PcdLib.h>
#include <Register/SaRegsHostBridge.h>
#include <PlatformBoardId.h>
#include <PlatformBoardType.h>
#include <Library/AmiBoardInfoLib.h>
#include <Library/MultipleVBiosVbtLib.h>
#include <Library/SaPlatformLib.h>

#define PciD31F0RegBase   PCIEX_BASE_ADDRESS + (UINT32) (31 << 15)

/**
    This function is the entry point for this PEI and detect platform 
    information and set the related PCDs.

  @param - FileHandle   Pointer to image file handle.
  @param - PeiServices  Pointer to PEI Services Table   

  @retval EFI_SUCCESS  Detect platform information and set the related PCDs successfully.

**/
EFI_STATUS
EFIAPI
PlatformInfoPeiInit (
    IN       EFI_PEI_FILE_HANDLE  FileHandle,
    IN CONST EFI_PEI_SERVICES     **PeiServices
)
{
    EFI_STATUS          Status;
    UINT16              BoardId;
    UINT16              LpcIoe;
    UINT16              LpcIoeOrg;
    AMI_OEM_PLATFORM_INFO AmiOemPlatformInfo = {0};
    
    Status = EFI_SUCCESS;
      
    //
    // Enable LPC IO decode temporarily for EC(KSC) access
    //
    LpcIoeOrg = MmioRead16 (PciD31F0RegBase + R_LPC_CFG_IOE);
    
    LpcIoe = LpcIoeOrg | B_LPC_CFG_IOE_ME1;
    
    MmioWrite16 (PciD31F0RegBase + R_LPC_CFG_IOE, LpcIoe);
    
    //
    // Set Platform Info PCD values.
    //
    Status = AmiSetBoardInfo(PlatformInfo_BoardId);
    ASSERT_EFI_ERROR (Status);
//EIP562393 [USI][Lenovo-AIO][M90a-2] Hyper Smart Fan Control >+
//- PcdSetBoolS (PcdEcPresent, FALSE);
    PcdSetBoolS (PcdEcPresent, TRUE);
//EIP562393 [USI][Lenovo-AIO][M90a-2] Hyper Smart Fan Control <+
    PcdSetBoolS (PcdSpdPresent, TRUE);
#ifdef MEM_DOWN_FLAG
    PcdSetBoolS (PcdSpdPresent, FALSE);
#endif
    
    if (IsPchH ()) {
      PcdSet8S (PcdPlatformType, TypeTrad);
    }
    else if (IsPchLp ()) {
      PcdSet8S (PcdPlatformType, TypeUltUlx);
    }
    else {
      PcdSet8S (PcdPlatformType, TypeUnknown);
    }

    PcdSet8S (PcdBoardType, BoardTypeRvp);

    PcdSet8S (PcdPlatformFlavor, FlavorMobile);

    //
    // Restore LPC IO decode setting
    //
    MmioWrite16 (PciD31F0RegBase + R_LPC_CFG_IOE, LpcIoeOrg);
    
    Status = AmiGetBoardInfo (&BoardId);
    ASSERT_EFI_ERROR (Status);
    
    AmiOemPlatformInfo.BoardId = BoardId;
    AmiOemPlatformInfo.SpdPresent = PcdGetBool (PcdSpdPresent);

    /*********************************************************************/
    /** Customers can override this function to pass AmiOemPlatformInfo **/
    /*********************************************************************/
    if( AmiPlatformInfoPeiOverride (PeiServices, &AmiOemPlatformInfo) ) {
        Status = AmiSetBoardInfo(AmiOemPlatformInfo.BoardId);
        ASSERT_EFI_ERROR (Status);
        
        PcdSetBoolS (PcdSpdPresent, AmiOemPlatformInfo.SpdPresent);
    }

    UpdatePcdIntelVBiosVbtFileGuid(AmiOemPlatformInfo.VbiosFileGuid, AmiOemPlatformInfo.VbtFileGuid);
    
    return EFI_SUCCESS;
}
