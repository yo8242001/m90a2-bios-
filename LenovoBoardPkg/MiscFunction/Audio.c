//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                 	(C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                       	    All Rights Reserved                           **
//**                                                                          **
//**   	    No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                       	 Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <AmiLib.h>
//EIP567015 [USI][Lenovo-AIO][M90a-2][Internal]LEM OEM porting - PART2. >>
#include <Sb.h>
#include <Library\AmiChipsetIoLib.h>
//EIP567015 [USI][Lenovo-AIO][M90a-2][Internal]LEM OEM porting - PART2. <<

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
  This function Check OnboardAudio Status.
  
  Setup\Main\System Summary\Onboard Audio

  @param[in][out] OnboardAudioStatus - The pointer to the on board status.
                                        TRUE  : "Enabled"
                                        FALSE : "Disabled"

  @retval EFI_NOT_READY                 The OnboardAudio was not ready.
**/
EFI_STATUS 
GetOnboardAudioValueRoutine(
  IN OUT BOOLEAN     *OnboardAudioStatus
)
{
    EFI_STATUS      Status = EFI_SUCCESS;

//NEED OEM+ODM Porting!!!
//"OEM need to update them according to different platform."
    
    LEM_DEBUG (( DEBUG_VERBOSE ,
                "[!!!NEED OEM ODM PORTING!!!] you must porting the %a function according your project, if you have done it, please remove this \n" ,
                __FUNCTION__ )) ;

//EIP567015 [USI][Lenovo-AIO][M90a-2][Internal]LEM OEM porting - PART2. >>
    if (READ_PCI32(SB_HDA_BUS, SB_HDA_DEV, SB_HDA_FUN, 0) != 0xffffffff) {
        *OnboardAudioStatus = TRUE;    
		return Status;
	}
//EIP567015 [USI][Lenovo-AIO][M90a-2][Internal]LEM OEM porting - PART2. <<
/*    
    SETUP_DATA      gSetupData;
    UINTN           VariableSize;
    EFI_GUID        gEfiSetupGuid = SETUP_GUID;
    
    VariableSize = sizeof(SETUP_DATA);
    Status = pRS->GetVariable(
            L"Setup",
            &gEfiSetupGuid,
            NULL,
            &VariableSize,
            &gSetupData
            ); 
    if(!EFI_ERROR(Status) && gSetupData.Azalia)
        *OnboardAudioStatus = TRUE;
    
//After Porting Done, return EFI_SUCCESS; !!!
    return EFI_SUCCESS;
*/
    
    return EFI_NOT_READY;
}

//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                 	(C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                       	    All Rights Reserved                           **
//**                                                                          **
//**   	    No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                       	 Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
