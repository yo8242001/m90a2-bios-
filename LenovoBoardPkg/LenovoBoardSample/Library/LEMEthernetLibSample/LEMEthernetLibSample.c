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
#include <Token.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <LEMEthernetLibSample.h>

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
  This function will check OnboardEthernetStatus .
  Setup\Main\System Summary\Onboard Ethernet
  
  @param[in] OnboardEthernetStatus   The status of OnboardEthernet should be put in.
                                     TRUE  : "Enabled"
                                     FALSE : "Disabled"

  @retval    EFI_STATUS
**/
EFI_STATUS 
LEMGetOnboardEthernetValueRoutine(
  IN OUT BOOLEAN     *OnboardEthernetStatus
)
{
    EFI_STATUS      Status = EFI_SUCCESS;

//NEED OEM+ODM Porting!!!
//"OEM need to update them according to different platform."
    
    LEM_DEBUG (( DEBUG_VERBOSE ,
            "[!!!NEED OEM ODM PORTING!!!] you must porting the %a function according your project, if you have done it, please remove this \n" ,
            __FUNCTION__ )) ;
    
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
    if(!EFI_ERROR(Status) && gSetupData.SBGbELan)
        *OnboardEthernetStatus = TRUE;
    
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
