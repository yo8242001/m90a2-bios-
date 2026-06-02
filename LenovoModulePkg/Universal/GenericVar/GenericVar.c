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
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\GenericVar\GenericVar.c  $
//
// 1. 2014/11/20 11:11:11 $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: GenericVar.c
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
#include <Protocol\LEMPostFlagProtocol.h>
#include <Setup.h>
#include <Library\OEMEMLib.h>
#include <Library\LEMPOSTFlagLib.h>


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
    InitAfudosCommandFlagVar
        
    @param UINT32 EfiBootMode
    
    @retval VOID
    
**/
VOID
InitAfudosCommandFlagVar(
  IN UINT32 EfiBootMode
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    UINT32                          Command = 0;
    UINTN                           DataSize = 0;
    LEM_POST_FLAG_PROTOCOL          *PostFlagProtocol = NULL;
    
    
    Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid, NULL, &PostFlagProtocol);
    if(EFI_ERROR(Status)) PostFlagProtocol = NULL;
    
    DataSize = sizeof(UINT32);
    Status = pRS->GetVariable ( LemAfudosCommandVarName,
                                &gLenovoGlobalVariableGuid,
                                NULL,
                                &DataSize,
                                &Command);
    LEM_DEBUG (( DEBUG_INFO, "[LEM] GetVariable LemAfudosCommandVarName %r,Command %x \n",Status,Command));
    if(!EFI_ERROR(Status)){
    //NOT Capsule mode
        if(EfiBootMode != BOOT_ON_FLASH_UPDATE
#if defined AFU_CAPSULE_ON_DISK_SUPPORT && AFU_CAPSULE_ON_DISK_SUPPORT
    //capsule:0, do not delete L"AfudosCommandFlag" variable
    && !GetLEMBootOnSccmPhyRestart()
#endif
        ){
            //delete variable
            //the variable will be re-set when use afu tool to flash bios
            Status = pRS->SetVariable(LemAfudosCommandVarName,
                    &gLenovoGlobalVariableGuid,
                    VARATTRIBUTES_NV_BS_RS,
                    0,
                    NULL );
            LEM_DEBUG (( DEBUG_INFO, "[LEM] DEL AfudosCommandFlag %r \n",Status));
        }else{
            //pass last power cycle afu parameter to flash bios preserve & restore e-link use
            POST_FLAG_WRITE_MARCO(PostFlagProtocol, LEMAfudosCommandFlag, sizeof(UINT32), &Command);
            LEM_DEBUG (( DEBUG_INFO, "[LEM] Write PostFlag LEMAfudosCommandFlag \n"));
        }
    }
    return;
}

/**
    GenericVarEntryPoint
        
    @param EFI_HANDLE       ImageHandle,
    @param EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
GenericVarEntryPoint(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    UINT32                          EfiBootMode = 0;
    
    
    InitAmiLib(ImageHandle,SystemTable);
    EfiBootMode = GetLEMBootMode();
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] GenericVarEntryPoint EfiBootMode %x \n",EfiBootMode));
    InitAfudosCommandFlagVar(EfiBootMode);
    
    
    return EFI_SUCCESS;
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
