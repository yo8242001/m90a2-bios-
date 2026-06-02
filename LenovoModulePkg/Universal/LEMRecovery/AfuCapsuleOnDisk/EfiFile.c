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
// $Header:\LenovoPkg\Universal\AfuCapsuleOnDisk\EfiFile.c  2018/06/01 11:00:11  $
//
// $Revision: 1 $
//
// $Date:2018/06/01 11:00:11  $
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: EfiFile.c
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
#include <Guid\FileInfo.h>
#include "AfuCapsuleOnDisk.h"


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
    Procedure:   DeleteCapsuleOnDiskEfiFile
    Description: 
    
    @param  [in] 
    
    @retval    
**/
VOID
DeleteCapsuleOnDiskEfiFile(
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    EFI_HANDLE                      *FileSysHandle = NULL;
    EFI_FILE_PROTOCOL               *gFile = NULL;
    EFI_FILE_PROTOCOL               *File = NULL;
    EFI_GUID                        EfiSimpleFileSystemProtocolGuid = EFI_SIMPLE_FILE_SYSTEM_PROTOCOL_GUID;
    EFI_SIMPLE_FILE_SYSTEM_PROTOCOL *gVolume = NULL;
    UINTN                           nHandleNum, nIndex;
    CHAR16                          *OpenFileName = CONVERT_TO_WSTRING(AFU_CAPSULE_ON_DISK_FILE_NAME);
    
    
    Status = pBS->LocateHandleBuffer(ByProtocol,
                                        &EfiSimpleFileSystemProtocolGuid,
                                        NULL,
                                        &nHandleNum,
                                        &FileSysHandle);
    if(!EFI_ERROR(Status)){
        for(nIndex=0; nIndex<nHandleNum; nIndex++){
            Status = pBS->HandleProtocol(FileSysHandle[nIndex], &EfiSimpleFileSystemProtocolGuid, (VOID **)&gVolume);
            if(EFI_ERROR(Status)) continue;
            
            Status = gVolume->OpenVolume(gVolume, &gFile);
            if(EFI_ERROR(Status)) continue;
            
            Status = gFile->Open(gFile,
                                &File,
                                OpenFileName,
                                EFI_FILE_MODE_READ | EFI_FILE_MODE_WRITE,
                                0);
            if(EFI_ERROR(Status)) continue;
            
            Status = File->Delete(File);
            LEM_DEBUG (( DEBUG_INFO , "[Afu Capsule on disk] DEL RECOVERY.CAP %r \n",Status));
            
            if(gFile){
                gFile->Close(gFile);
                gFile = NULL;
            }
        }
    }
    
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
