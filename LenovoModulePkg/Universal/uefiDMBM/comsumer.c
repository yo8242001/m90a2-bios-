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
// $Header:\LenovoPkg\Universal\uefiDMBM\uefiDMBM.c   2012/12/4 11:00:11 lucifer $
//
// $Revision: 1 $
//
// $Date:2012/12/4 11:00:17  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\uefiDMBM\uefiDMBM.c $
//
// 1. 2012/12/4 11:00:11 lucifer $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: uefiDMBM.c
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "token.h"
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <AMIVfr.h>
#include <Protocol\SimpleFileSystem.h>
#include <GenericVar.h>
#include <UefiDMBMLib.h>
#include <LEMCommonDef.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern BOOLEAN gEnterSetup;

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
    Procedure:  CheckIfLRSBootmgrIsPresent
    Description:  This routine will Check lrsbootmgr.EFI
        
    @param[in]EFI_HANDLE InHandle
    
    @retval  EFI_STATUS
    
**/
EFI_STATUS
CheckIfLRSBootmgrIsPresent(
    IN    EFI_HANDLE InHandle
)
{
    EFI_STATUS    Status;
    EFI_HANDLE    Handle;
    EFI_SIMPLE_FILE_SYSTEM_PROTOCOL    *FileSystem = NULL;
    EFI_FILE_PROTOCOL    *pRootFile=NULL;
    EFI_FILE_PROTOCOL   *pFile=NULL;


    //Initialzie the lrstype
    Handle=InHandle;

    Status=pBS->HandleProtocol(Handle,&gEfiSimpleFileSystemProtocolGuid, &FileSystem);
    if (EFI_ERROR (Status)) return    Status;

    Status=FileSystem->OpenVolume(FileSystem,&pRootFile);
    if (EFI_ERROR (Status)) return    Status;

    Status =pRootFile->Open(pRootFile,&pFile,(CHAR16*)EFI_LRS_BOOTMGR_NAME,EFI_FILE_MODE_READ,0);

    if(pFile)pFile->Close(pFile);                   //must close 
    if(pRootFile)pRootFile->Close(pRootFile);

    return    Status;
}

/**
    Procedure:  ProcessUefiDMBM
    Description:  This routine will invoke the uefi dmbm .efi file 
        
    @param[in]EFI_HANDLE InHandle
    
    @retval  EFI_STATUS
    
**/
EFI_STATUS
ProcessUefiDMBM()
{
    EFI_STATUS      Status = EFI_SUCCESS;
    UINTN           Size=0;
    UINTN           HandleCount,i;
    EFI_HANDLE      *Handles;

    LEM_DEBUG (( DEBUG_VERBOSE , "[Uefi Dmbm] ProcessUefiDMBM entry \n" ));   
    //get handle list which support simple file protocol
    Status=pBS->LocateHandleBuffer(ByProtocol,&gEfiSimpleFileSystemProtocolGuid,NULL, &HandleCount, &Handles);
    if (EFI_ERROR (Status) || HandleCount == 0){ 
            return Status;
     }
    
    for(i=0;i<HandleCount;i++){
    
        Status = CheckIfIsGptPartition(Handles[i]);
        if(EFI_ERROR(Status) || Handles[i]==NULL ) continue;
        
        Status = CheckIfLRSBootmgrIsPresent (Handles[i]);
        if(EFI_ERROR(Status)) continue;
         
        SetDMBMBootKey(0); //set DMBMBootKey to 0 just before invoke LenovoLRS	//LEM_D20140804_FL_ClearDMBMBootKey
        //if find the gpt partition ,then Launch the file
        Status = CreateLaunchLRSImageEvent(Handles[i],EFI_LRS_BOOTMGR_NAME );
        if(EFI_ERROR(Status))    continue;
    }
    return    Status;
}

/**
    Procedure:  DoUefiDMBMComsumer
    Description:   
        
    @param[in] 
    
    @retval  VOID
    
**/
VOID DoUefiDMBMComsumer()
{
    EFI_STATUS    Status = EFI_SUCCESS;
    UINT8       BootKey;
    UINT8       HotKey = UEFI_DMBM_NO_KEYPRESSED;

    if(gEnterSetup)    return;

    //1. Check DMBM BootKey VAR exist?
    Status = GetDMBMBootKey(&BootKey);
    if(EFI_ERROR(Status)){
        BootKey = 0;
        SetDMBMBootKey(BootKey);
    }
    LEM_DEBUG (( DEBUG_VERBOSE , "[Uefi Dmbm] UEFI DMBM BootKey is %x \n" ,BootKey)); 

    //2. Check hot key pressed
    Status = GetDMBMHOTKey(&HotKey);
    if(EFI_ERROR(Status)) HotKey = UEFI_DMBM_NO_KEYPRESSED;

    LEM_DEBUG (( DEBUG_VERBOSE , "[Uefi Dmbm] UEFI DMBM HotKey is %x \n" ,HotKey)); 

    if( HotKey == UEFI_DMBM_BLUE_BUTTON ){
        HotKey = UEFI_DMBM_F2_HOTKEY;
    }

    if( FilterHotKeyWhenErrorShown()==TRUE ){
        if(HotKey == UEFI_DMBM_F2_HOTKEY ){
            HotKey = UEFI_DMBM_NO_KEYPRESSED;
        }
    }

    LEM_DEBUG (( DEBUG_VERBOSE , "  HotKey=%x\n",HotKey));
    LEM_DEBUG (( DEBUG_VERBOSE , "  BootKey=%x\n",BootKey)); 

    SetDMBMHOTKey(HotKey);
    //3. HotKey pressed, then invoke the recovery system
    if(BootKey == UEFI_DMBM_F2_HOTKEY || HotKey == UEFI_DMBM_F2_HOTKEY){
        Status = ProcessUefiDMBM();
    }

    return;  
}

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
//**                     (C)Copyright 1984-2009  Lenovo Group                 **
//**                                                                          **
//**                               All Rights Reserved                         **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
//**                                                                          **
//**                            Phone: 86-10-58868888                         **
//**                                                                          **
//******************************************************************************
//******************************************************************************
