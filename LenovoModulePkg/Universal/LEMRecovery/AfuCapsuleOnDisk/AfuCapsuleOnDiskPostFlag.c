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
// $Header:\LenovoPkg\Universal\AfuCapsuleOnDisk\AfuCapsuleOnDiskPostFlag.c  2018/08/13 11:00:11  $
//
// $Revision: 1 $
//
// $Date:2018/08/13 11:00:11  $
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: AfuCapsuleOnDiskPostFlag.c
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <GenericVar.h>
#include <Library/OEMEMLib.h>
#include <Protocol/LEMPostFlagProtocol.h>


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
    Procedure:   AfuCapsuleOnDiskPostFlagEntryPoint
    Description:  This function is called after actual flashing takes place
    
    @param  [in]EFI_HANDLE       ImageHandle,
    @param  [in]EFI_SYSTEM_TABLE *SystemTable
    
    @retval   EFI_STATUS
**/
EFI_STATUS
AfuCapsuleOnDiskPostFlagEntryPoint(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    //Auto 1;NO 0
    UINT8                       IsHdpRequired = 0;
    LEM_POST_FLAG_PROTOCOL      *PostFlagProtocol = NULL;
    
    
    InitAmiLib(ImageHandle,SystemTable);
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[Afu Capsule on disk] Post Flag \n"));
    if(!AmiCapsuleUpdateOnEsp(NULL)) return EFI_UNSUPPORTED;
    
    Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid, NULL, &PostFlagProtocol);
    if(EFI_ERROR(Status) || (PostFlagProtocol == NULL)) return EFI_UNSUPPORTED;
    
    if(PostFlagProtocol != NULL){
        POST_FLAG_WRITE_MARCO(PostFlagProtocol, IsHdpRequired, sizeof(UINT8), &IsHdpRequired);
        LEM_DEBUG (( DEBUG_VERBOSE , "[Afu Capsule on disk] set IsHdpRequired to NO \n"));
    }
    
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
