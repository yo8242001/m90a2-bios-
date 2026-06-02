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
// $Header:\LenovoPkg\Universal\AfuCapsuleOnDisk\AfuCapsuleOnDiskDxe.c  2018/04/12 11:00:11  $
//
// $Revision: 1 $
//
// $Date:2018/04/12 11:00:11  $
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: AfuCapsuleOnDiskDxe.c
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
#include <Library/OEMEMLib.h>
#include <GenericVar.h>
#include <FlashUpd.h>
//#include <Ofbd\Ofbd.h>
#include <Library/LEMPOSTFlagLib.h>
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
    Procedure:   GetFileLength
    Description: Function to Get EFI_FILE Length.
    
    @param  UINT16 index
    
    @retval   
**/
UINTN
GetFileLength(
    IN EFI_FILE_HANDLE              EfiFileHandle
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    EFI_FILE_INFO                   *Buffer = NULL;
    UINTN                           BufferSize = 0;
    
    ///
    /// Initialize for GrowBuffer loop
    ///
    BufferSize  = SIZE_OF_EFI_FILE_INFO + 200;
    
    ///
    /// Call the real function
    ///
    do {
        Status = pBS->AllocatePool(EfiBootServicesData, BufferSize, &Buffer);
        if(EFI_ERROR(Status)){
            return 0;
        }
        pBS->SetMem(Buffer, BufferSize, 0);
        
        Status = EfiFileHandle->GetInfo(
                        EfiFileHandle,
                        &gEfiFileInfoGuid,
                        &BufferSize,
                        Buffer
                        );
        if(!EFI_ERROR(Status)){
            break;
        }
        
        if(Status != EFI_BUFFER_TOO_SMALL){
            if(Buffer){
                pBS->FreePool(Buffer);
                Buffer = NULL;
            }
            break;
        }
        if(Buffer){
            pBS->FreePool(Buffer);
            Buffer = NULL;
        }
    }while(TRUE);
    
    if(Buffer){
        BufferSize = Buffer->FileSize;
        pBS->FreePool(Buffer);
    }else{
        BufferSize = 0;
    }
    
    return BufferSize;
}
 
/**
    Procedure:   SetAmiCapsuleOnDiskCapsuleUpdateFlag
    Description: 
    
    @param  
    
    @retval   
**/
VOID
SetAmiCapsuleOnDiskCapsuleUpdateFlag(
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    EFI_CAPSULE_HEADER              *CapsuleHeader;
    EFI_CAPSULE_BLOCK_DESCRIPTOR    *BlockDescriptors = NULL;
    UINTN                           BlockDescriptorsSize = 0;
    EFI_GUID                        gCapsuleOnDiskUpdateImageCapsuleGuid = CAPSULE_ON_DISK_UPDATE_IMAGE_CAPSULE_GUID;
    
    
    Status = pBS->AllocatePool(EfiReservedMemoryType, sizeof(EFI_CAPSULE_HEADER), (void**)&CapsuleHeader);
    if((!EFI_ERROR(Status)) && (NULL != CapsuleHeader)){
        MemSet((void*)CapsuleHeader, sizeof(EFI_CAPSULE_HEADER), 0);
        MemCpy (&(CapsuleHeader->CapsuleGuid), &gCapsuleOnDiskUpdateImageCapsuleGuid, sizeof(EFI_GUID));
        
        CapsuleHeader->HeaderSize = sizeof(EFI_CAPSULE_HEADER);
        CapsuleHeader->Flags = CAPSULE_FLAGS_POPULATE_SYSTEM_TABLE | CAPSULE_FLAGS_PERSIST_ACROSS_RESET;
        CapsuleHeader->CapsuleImageSize = sizeof(EFI_CAPSULE_HEADER);
        
        BlockDescriptorsSize = 3 * sizeof(EFI_CAPSULE_BLOCK_DESCRIPTOR) + sizeof(EFI_CAPSULE_HEADER);
        Status = pBS->AllocatePool (EfiReservedMemoryType, BlockDescriptorsSize, (void**)&BlockDescriptors);
        if ((!EFI_ERROR (Status)) && (NULL != BlockDescriptors)){
            
            MemSet ((void*)BlockDescriptors, BlockDescriptorsSize, 0 );
            
            BlockDescriptors[0].Length = CapsuleHeader->HeaderSize;
            BlockDescriptors[0].Union.DataBlock = (EFI_PHYSICAL_ADDRESS)CapsuleHeader;
            
            BlockDescriptors[1].Length = 0;
            BlockDescriptors[1].Union.DataBlock = 0;
            
            Status = pRS->UpdateCapsule(&CapsuleHeader, 1, (UINTN) BlockDescriptors);
            LEM_DEBUG (( DEBUG_INFO, "[Afu Capsule on disk] SetAmiCapsuleOnDiskCapsuleUpdateFlag UpdateCapsule %r \n",Status));
        }
    }
    
    return;
}
 
/**
    Procedure:   AfuCapsuleOnDiskUpdateCapsule
    Description: 
    
    @param  
    
    @retval   
**/
VOID
AfuCapsuleOnDiskUpdateCapsule(
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    EFI_HANDLE                      *FileSysHandle = NULL;
    EFI_FILE_PROTOCOL               *pRootFile = NULL;
    EFI_FILE_PROTOCOL               *pFile = NULL;
    EFI_GUID                        EfiSimpleFileSystemProtocolGuid = EFI_SIMPLE_FILE_SYSTEM_PROTOCOL_GUID;
    EFI_SIMPLE_FILE_SYSTEM_PROTOCOL *gVolume = NULL;
    UINTN                           nHandleNum, nIndex;
    CHAR16                          *OpenFileName = CONVERT_TO_WSTRING(AFU_CAPSULE_ON_DISK_FILE_NAME);
    UINTN                           BufferSize = 0;
    VOID                            *Buffer = NULL;
    EFI_CAPSULE_HEADER              *CapsuleHeader;
    UINT64                          MaxCapsuleSize = 0;
    EFI_RESET_TYPE                  ResetType;
    EFI_CAPSULE_BLOCK_DESCRIPTOR    *BlockDescriptors = NULL;
    UINTN                           BlockDescriptorsSize = 0;
    EFI_GUID                        W8FwUpdateImageCapsuleGuid = W8_FW_UPDATE_IMAGE_CAPSULE_GUID;
    
    
    Status = pBS->LocateHandleBuffer(ByProtocol,
                                        &EfiSimpleFileSystemProtocolGuid,
                                        NULL,
                                        &nHandleNum,
                                        &FileSysHandle);
    if(!EFI_ERROR(Status)){
        for(nIndex=0; nIndex<nHandleNum; nIndex++){
            Status = pBS->HandleProtocol(FileSysHandle[nIndex], &EfiSimpleFileSystemProtocolGuid, (VOID **)&gVolume);
            if(EFI_ERROR(Status)) continue;
            
            Status = gVolume->OpenVolume(gVolume, &pRootFile);
            if(EFI_ERROR(Status)) continue;
            
            Status = pRootFile->Open(pRootFile,
                                &pFile,
                                OpenFileName,
                                EFI_FILE_MODE_READ | EFI_FILE_MODE_WRITE,
                                0);
            if(EFI_ERROR(Status)){
                pRootFile->Close(pRootFile);
                continue;
            }
            
            BufferSize = GetFileLength(pFile);
            if(BufferSize == 0){
                pFile->Close (pFile);
                pRootFile->Close(pRootFile);
                continue;
            }
            
            Status = pBS->AllocatePool (EfiReservedMemoryType, BufferSize, (void**)&Buffer);
            if((EFI_ERROR(Status)) || (Buffer == NULL)){
                pFile->Close(pFile);
                pRootFile->Close(pRootFile);
                continue;
            }
            
            Status = pFile->Read(pFile, &BufferSize, Buffer);
            pFile->Delete(pFile);
            pRootFile->Close(pRootFile);
            if(EFI_ERROR(Status)){
                continue;
            }
            
            Status = pBS->AllocatePool(EfiReservedMemoryType, sizeof(EFI_CAPSULE_HEADER), (void**)&CapsuleHeader);
            if((!EFI_ERROR(Status)) && (NULL != CapsuleHeader)){
                MemSet((void*)CapsuleHeader, sizeof(EFI_CAPSULE_HEADER), 0);
                MemCpy (&(CapsuleHeader->CapsuleGuid), &W8FwUpdateImageCapsuleGuid, sizeof(EFI_GUID));
                
                CapsuleHeader->HeaderSize = sizeof(EFI_CAPSULE_HEADER);
                CapsuleHeader->Flags = CAPSULE_FLAGS_POPULATE_SYSTEM_TABLE | CAPSULE_FLAGS_PERSIST_ACROSS_RESET;
                CapsuleHeader->CapsuleImageSize = (UINT32)BufferSize + sizeof(EFI_CAPSULE_HEADER);
                
                Status = pRS->QueryCapsuleCapabilities(&CapsuleHeader, 1, &MaxCapsuleSize, &ResetType);
                if(EFI_ERROR(Status) || (BufferSize > MaxCapsuleSize)) continue;
                
                BlockDescriptorsSize = 4 * sizeof(EFI_CAPSULE_BLOCK_DESCRIPTOR) + sizeof(EFI_CAPSULE_HEADER);
                Status = pBS->AllocatePool (EfiReservedMemoryType, BlockDescriptorsSize, (void**)&BlockDescriptors);
                if ((!EFI_ERROR (Status)) && (NULL != BlockDescriptors)){
                    
                    MemSet ((void*)BlockDescriptors, BlockDescriptorsSize, 0 );
                    
                    BlockDescriptors[0].Length = CapsuleHeader->HeaderSize;
                    BlockDescriptors[0].Union.DataBlock = (EFI_PHYSICAL_ADDRESS)CapsuleHeader;
                    
                    BlockDescriptors[1].Length = BufferSize;
                    BlockDescriptors[1].Union.DataBlock = (EFI_PHYSICAL_ADDRESS)Buffer;
                    
                    BlockDescriptors[2].Length = 0;
                    BlockDescriptors[2].Union.DataBlock = 0;
                    
                    if((CapsuleHeader->Flags & CAPSULE_FLAGS_PERSIST_ACROSS_RESET) != 0){
                        Status = pRS->UpdateCapsule(&CapsuleHeader, 1, (UINTN) BlockDescriptors);
                        LEM_DEBUG (( DEBUG_INFO, "[Afu Capsule on disk] AfuCapsuleOnDiskUpdateCapsule UpdateCapsule %r \n",Status));
                        if(EFI_ERROR(Status)) continue;
                        
                        SetAmiCapsuleOnDiskCapsuleUpdateFlag();
                        
                        pRS->ResetSystem(ResetType, EFI_SUCCESS, 0, NULL);
                        while(1);   //DEAD LOOP
                    }
                }
            }
        }
    }
    
    LEM_DEBUG (( DEBUG_ERROR , "[Afu Capsule on disk] error !!! AFU_CAPSULE_ON_DISK_FILE_NAME not found in ESP, ResetSystem here \n" )) ;
    pRS->ResetSystem(EfiResetWarm, EFI_SUCCESS, 0, NULL);
    while(1);   //DEAD LOOP
    
    //should never come here
    return;
}

/**
    Is Boot On Sccm Physical Restart

    @param 
    
    @retval BOOLEAN
    
**/
BOOLEAN
IsBootOnSccmPhyRestart()
{
    BOOLEAN                 BootOnSccmPhyRestart = FALSE;
    
    
    if(GetLEMBootOnSccmPhyRestart()) BootOnSccmPhyRestart = TRUE;
    LEM_DEBUG (( DEBUG_VERBOSE , "[Afu Capsule on disk] LEMBootOnSccmPhysicalRestart %x \n",BootOnSccmPhyRestart )) ;
    
    return BootOnSccmPhyRestart;
}
 
/**
    Procedure:   AfuCapsuleOnDiskReadyToBoot
    Description: 
    
    @param  [in]EFI_EVENT    Event,
    @param  [in]VOID         *Context
    
    @retval   
**/
VOID
AfuCapsuleOnDiskReadyToBoot (
    IN EFI_EVENT    Event,
    IN VOID         *Context
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    
    
    if(Event) pBS->CloseEvent (Event);
    
    if(IsBootOnSccmPhyRestart())
    {
        DeleteAmiCapsuleUpdateOnEspVar();
        AfuCapsuleOnDiskUpdateCapsule();
    }
    
    DeleteAmiCapsuleUpdateOnEspVar();
    
    return;
}
 
/**
    Procedure:   AfuCapsuleOnDiskDxeEntryPoint
    Description: 
    
    @param  [in]EFI_HANDLE       ImageHandle,
    @param  [in]EFI_SYSTEM_TABLE *SystemTable
    
    @retval   EFI_STATUS
**/
EFI_STATUS
AfuCapsuleOnDiskDxeEntryPoint(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS      Status = EFI_SUCCESS;
    EFI_EVENT       ReadyToBootEvent;
    
    
    InitAmiLib(ImageHandle, SystemTable);
    
    Status = CreateReadyToBootEvent(
                    TPL_CALLBACK,
                    AfuCapsuleOnDiskReadyToBoot,
                    NULL,
                    &ReadyToBootEvent);
    
    if(IsBootOnSccmPhyRestart())
    {
#if defined(AFU_CAPSULE_ON_DISK_LOCK_KBD) && (AFU_CAPSULE_ON_DISK_LOCK_KBD == 1)
        AfuCapsuleOnDiskLockKbd();
#endif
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
