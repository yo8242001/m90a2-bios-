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

//******************************************************************************
// $Header:\LenovoPkg\Library\OEMEMLib\OEMEMLibDxe.c
//
// $Revision: 1 $
//
// $Date:2015/06/15 10:04:58     $
//*************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Library\OEMEMLib\OEMEMLibDxe.c $
//
// 1. 2015/06/15 10:04:58	
//   Common Library for Lenovo/Think pkg&module
//*************************************************************************
//<AMI_FHDR_START>
//
// Name: OEMEMLibDxe.c
//
// Description: 
//   This file include some library which are common for Lenovo/Think Pkg&modules
//
//<AMI_FHDR_END>
//************************************************************************


//------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------
#include <Efi.h>
#include <token.h>
#include <Dxe.h>
#include <Hob.h>
#include <AmiDxeLib.h>
#include <Library/OEMEMLib.h>
#include <Protocol/LEMPostFlagProtocol.h>
#include <Setup.h>
#include <GenericVar.h>


//------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------

//------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------
//#if defined AFU_CAPSULE_ON_DISK_SUPPORT && AFU_CAPSULE_ON_DISK_SUPPORT

#define AFU_CAPSULE_UPDATE_ON_DISK_GUID \
    {0x974231d5, 0xed4b, 0x44d1, 0x88, 0x70, 0xce, 0x51, 0x5c, 0xc1, 0x4d, 0x68}

//#endif  //#if defined AFU_CAPSULE_ON_DISK_SUPPORT && AFU_CAPSULE_ON_DISK_SUPPORT
//------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------

//------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------


/**
    Procedure:   LEMIsCsmOff
    Description:  This function will return the csm state.
     
    @param Void

    @retval BOOLEAN

**/
BOOLEAN LEMIsCsmOff()
{
#if defined CSM_SUPPORT && CSM_SUPPORT == 1
    EFI_GUID        gEfiSetupGuid = SETUP_GUID;
    UINTN           VariableSize = sizeof(SETUP_DATA);
    SETUP_DATA      gSetupData;
    EFI_STATUS      Status = EFI_SUCCESS;

    Status = pRS->GetVariable(L"Setup", &gEfiSetupGuid, NULL, &VariableSize, &gSetupData);
    if(EFI_ERROR(Status)) return FALSE;
    if (gSetupData.CsmSupport == 1)  return FALSE;

#endif

    return TRUE;
}


/**
    Procedure:   IsLEMManufacturingMode
    Description:  This function will Return the manufacture mode flag.
     
    @param Void

    @retval BOOLEAN

**/
BOOLEAN IsLEMManufacturingMode()
{
    EFI_STATUS      Status;
    UINT8           MfgFlag = 0;
    UINTN           VariableSize = sizeof(UINT8);

    //get smbios MFG flag
    Status = pRS->GetVariable(ManufactureModeVarName,&gEfiManufactureModeVarGuid,NULL,&VariableSize,&MfgFlag);
    if((EFI_ERROR(Status)) || (!MfgFlag)) return FALSE;
    else return TRUE;
}

//#if defined AFU_CAPSULE_ON_DISK_SUPPORT && AFU_CAPSULE_ON_DISK_SUPPORT

/**
    Procedure:   AmiCapsuleUpdateOnEsp
    Description:  
     
    @param[in] VOID     **PeiServices

    @retval BOOLEAN

**/
BOOLEAN
AmiCapsuleUpdateOnEsp(
  IN VOID     **PeiServices
)
{
    EFI_STATUS                          Status = EFI_SUCCESS;
    UINTN                               VarSize = 0;
    UINT8                               AfuCapsuleUpdateOnDisk = 0;
    EFI_GUID                            AfuCapsuleUpdateOnDiskGuid = AFU_CAPSULE_UPDATE_ON_DISK_GUID;
    
    
    VarSize = sizeof(UINT8);
    Status = pRS->GetVariable(L"AmiCapsuleUpdateOnEsp",
            &AfuCapsuleUpdateOnDiskGuid, NULL, &VarSize, &AfuCapsuleUpdateOnDisk);
    if(EFI_ERROR(Status)) return FALSE;
    if(!AfuCapsuleUpdateOnDisk) return FALSE;
    
    return TRUE;
}


/**
    Procedure:   DeleteAmiCapsuleUpdateOnEspVar
    Description:  
     
    @param void

    @retval EFI_STATUS

**/
EFI_STATUS
DeleteAmiCapsuleUpdateOnEspVar(
)
{
    EFI_STATUS                          Status = EFI_SUCCESS;
    EFI_GUID                            AfuCapsuleUpdateOnDiskGuid = AFU_CAPSULE_UPDATE_ON_DISK_GUID;
    
    if(!AmiCapsuleUpdateOnEsp(NULL)) return Status;
    
    Status = pRS->SetVariable(L"AmiCapsuleUpdateOnEsp",
            &AfuCapsuleUpdateOnDiskGuid, VARATTRIBUTES_NV_BS_RS, 0, NULL);
    
    return Status;
}
//#endif    //#if defined AFU_CAPSULE_ON_DISK_SUPPORT && AFU_CAPSULE_ON_DISK_SUPPORT
//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
