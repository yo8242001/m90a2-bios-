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

//******************************************************************************
// $Header:\LenovoPkg\Universal\AfuCapsuleOnDisk\AfuCapsuleOnDiskTse.c  2018/06/01 11:00:11  $
//
// $Revision: 1 $
//
// $Date:2018/06/01 11:00:11  $
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: AfuCapsuleOnDiskTse.c
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <Token.h>
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Library/HobLib.h>
#include <Protocol/SimpleFileSystem.h>
#include <Protocol/Capsule.h>
#include <Guid/FileInfo.h>
#include <Capsule.h>
#include <Setup.h>
#include <Library/OEMEMLib.h>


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
    Procedure:   AfuCapsuleOnDiskUpdateBootFlow
    Description:  
    
    @param  
    
    @retval 
**/
VOID AfuCapsuleOnDiskUpdateBootFlow()
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    UINT32                          BootFlow = BOOT_FLOW_CONDITION_RECOVERY;
    static  EFI_GUID                guidBootFlow = BOOT_FLOW_VARIABLE_GUID;
    BOOLEAN                         CapsuleOnDiskUpdateMode = FALSE;
    
    
    CapsuleOnDiskUpdateMode = IsAmiCapsuleOnDiskUpdate(NULL);
    LEM_DEBUG (( DEBUG_INFO, "[Afu Capsule on disk] CapsuleOnDiskUpdateMode = %x \n",CapsuleOnDiskUpdateMode));
    
    if(!CapsuleOnDiskUpdateMode) return;
    
#if defined LNV_SCCM_BOOT_FLOW_CONDITION_OS_UPD_CAP && LNV_SCCM_BOOT_FLOW_CONDITION_OS_UPD_CAP == 1
    return;
#endif
    
    pRS->SetVariable(L"BootFlow", &guidBootFlow, EFI_VARIABLE_BOOTSERVICE_ACCESS, sizeof(BootFlow), &BootFlow);
    
    return;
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
