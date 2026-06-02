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


//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <Efi.h>
#include <Token.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Protocol\LEMPostFlagProtocol.h>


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
    RomHoleReplacementPostFlagMain

    @param 
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
RomHoleReplacementPostFlagMain()
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINT32                      RomHoleReplaceFlag = 0;
    LEM_POST_FLAG_PROTOCOL      *PostFlagProtocol = NULL;
    
    
    Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid, NULL, &PostFlagProtocol);
    if(EFI_ERROR(Status)) return Status;
    
    POST_FLAG_WRITE_MARCO(PostFlagProtocol, RomHoleReplaceFlag, sizeof(UINT32), &RomHoleReplaceFlag);
    
    POST_FLAG_READ_MARCO(PostFlagProtocol, RomHoleReplaceFlag, sizeof(UINT32), &RomHoleReplaceFlag);
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] RomHoleReplaceFlag = %x \n",RomHoleReplaceFlag));
    
    return EFI_SUCCESS;
}

/**
    RomHoleReplacementPostFlagEntry

    @param EFI_HANDLE        ImageHandle
    @param EFI_SYSTEM_TABLE  *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
RomHoleReplacementPostFlagEntry(
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  )
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    
    
    InitAmiLib(ImageHandle,SystemTable);
    
    Status = RomHoleReplacementPostFlagMain();
    
    return EFI_SUCCESS;
}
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
