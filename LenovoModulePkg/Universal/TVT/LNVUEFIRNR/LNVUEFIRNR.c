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
// $Header:\LenovoPkg\Universal\TVT\LNVUEFIRNR\LNVUEFIRNR.c  2014/5/30 10:45:55  DerekLun $
//
// $Revision: 1 $
//
// $Date: 2014/5/30 10:46:05  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\TVT\LNVUEFIRNR\LNVUEFIRNR.c $
//
// 2, 2014/5/30 10:46:24  DerekLun
//    Improve the Code style and fix can't invoke RNR issue.
//
// 1. 2013/5/01 10:46:08    Initial Version
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: LNVUEFIRNR.c
//
// Description: 
//      simple description of this file
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <EFI.h>
#include <AmiDxeLib.h>
#include <Setup.h>
#include <boot.h>
#include "minisetup.h"
#include <LEMTseEsa.h>
#include <GenericVar.h>
#include <Library\OEMEMLib.h>
#include <Protocol/SimpleTextOut.h >
#include <Protocol/DevicePath.h>
#include <Protocol/BlockIo.h>
#include <Protocol\UsbIo.h>
//#include <Protocol/LEMPostFlagProtocol.h>
#include "AMIVfr.h"
#include "Protocol\SimpleFileSystem.h"


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
//extern EFI_BOOT_SERVICES    *gBS;
//extern EFI_RUNTIME_SERVICES *gRT;
//extern EFI_SYSTEM_TABLE     *gST;

extern  BOOLEAN     gEnterFunctionKey;
extern  BOOLEAN     gF11FunctionKey;

extern EFI_HANDLE  gImageHandle;
extern UINTN CurrentScreenresolutionX, CurrentScreenresolutionY; //EIP-88430

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
EFI_HANDLE ThisImageHandle = NULL;

VOID MemFreePointer( VOID **ptr );
void SetDesiredTextMode();
EFI_STATUS  _BootLaunchDevicePath( EFI_DEVICE_PATH_PROTOCOL *DevicePath, VOID *Options, UINTN OptionSize, BOOLEAN ValidBootOption );
EFI_STATUS SetGraphicsResolution (UINT32 HorResolution, UINT32 VerResolution);
EFI_DEVICE_PATH_PROTOCOL * EfiFileDevicePath (IN EFI_HANDLE  Device  OPTIONAL, IN CHAR16  *FileName);
//VOID InvalidateStatusInBgrtWrapper (VOID);

VOID DrawOptionKeysMessage(VOID);

EFI_HANDLE  LenovoBtEfiHandle = NULL;
#define     EFI_LENOVOBT_FILE_NAME      L"\\EFI\\BOOT\\LENOVOBT.EFI"

#define BDS_ALL_DRIVERS_CONNECTED_PROTOCOL_GUID \
    {0xdbc9fd21, 0xfad8, 0x45b0, 0x9e, 0x78, 0x27, 0x15, 0x88, 0x67, 0xcc, 0x93}

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    Procedure:    SearchLenovoBtEfi
    Description:  This function Search L"\\EFI\\BOOT\\LENOVOBT.EFI" file
        
    @param[in]EFI_EVENT    Event,
    @param[in]VOID         *Context
    
    @retval VOID
    
**/
VOID
SearchLenovoBtEfi 
(
    IN EFI_EVENT Event,
    IN VOID *Context
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINTN                       Count, n;
    EFI_HANDLE                  *Handle;
    EFI_DEVICE_PATH_PROTOCOL    *PartDevicePath=NULL;
    EFI_USB_IO_PROTOCOL         *UsbIo = NULL;
    EFI_SIMPLE_FILE_SYSTEM_PROTOCOL    *FileSystem = NULL;
    EFI_GUID                    gSimpleFileSystemGuid   = EFI_SIMPLE_FILE_SYSTEM_PROTOCOL_GUID;
    EFI_FILE_PROTOCOL           *pRootFile = NULL;
    EFI_FILE_PROTOCOL           *pFile = NULL;
    UINT8                       UEFIRnRFlag = 0;
    UINTN                       VariableSize = sizeof(UINT8);
    
    //get list of available Block I/O devices    
    Status=gBS->LocateHandleBuffer(ByProtocol, &gEfiBlockIoProtocolGuid, NULL, &Count, &Handle);
    //No BlockIo Present
    if(EFI_ERROR(Status)) goto Exit;
    
    for(n=0; n<Count; n++){
        EFI_BLOCK_IO_PROTOCOL *BlockIo;
        EFI_DEVICE_PATH_PROTOCOL *PartitionDevicePath;
        HARDDRIVE_DEVICE_PATH* PartitionNode;
//      PARTITION_DATA      *PartitionData;
        
        Status = gBS->HandleProtocol(Handle[n], &gEfiBlockIoProtocolGuid, &BlockIo);
        if(EFI_ERROR(Status)) continue;
        
        Status = gBS->HandleProtocol(Handle[n], &gEfiUsbIoProtocolGuid, &UsbIo);
        if(!EFI_ERROR(Status)) continue;    //skip USB device
        
         // if this is not partition, continue
        if(!BlockIo->Media->LogicalPartition) continue;
        
        Status = gBS->HandleProtocol(Handle[n], &gEfiDevicePathProtocolGuid, &PartitionDevicePath);
        if(EFI_ERROR(Status)) continue;
        
        // Get last node of the device path. It should be partition node
        PartitionNode = (HARDDRIVE_DEVICE_PATH*)DPGetLastNode(PartitionDevicePath);
        //Check GPT partiton.
        if(PartitionNode->MBRType != 0x02) continue;
        
        //Check if our partition matches Boot partition
        if(PartitionNode->Header.Type != MEDIA_DEVICE_PATH
            || PartitionNode->Header.SubType != MEDIA_HARDDRIVE_DP
        ) continue;
        
        Status = gBS->HandleProtocol(Handle[n], &gSimpleFileSystemGuid, &FileSystem);
        if(EFI_ERROR(Status)) continue;
        
        Status = FileSystem->OpenVolume(FileSystem,&pRootFile);
        if(EFI_ERROR (Status)) continue;
        
        Status = pRootFile->Open(pRootFile, &pFile, EFI_LENOVOBT_FILE_NAME, EFI_FILE_MODE_READ, 0);
        if(!EFI_ERROR(Status)){
            UEFIRnRFlag = 0x01;
            if(pFile){
                pFile->Close(pFile);
                pFile = NULL;
            }
        }else{
            UEFIRnRFlag = 0x00;
            continue;
        }
        
        //L"\\EFI\\BOOT\\LENOVOBT.EFI" Found
        Status = gRT->SetVariable( L"RnRAPPresent",
                     &gLenovoGlobalVariableGuid,
                     EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                     VariableSize,
                     &UEFIRnRFlag
                 );
        LenovoBtEfiHandle = Handle[n];
        break;
    }
    
Exit:
    //Search L"\\EFI\\BOOT\\LENOVOBT.EFI" finish
    DrawOptionKeysMessage();
    
    if(Handle) gBS->FreePool(Handle);
    if(Event) gBS->CloseEvent(Event);
    
    return;
}

/**
    Procedure:    BootLenovoBtEfi
    Description:  This function boot L"\\EFI\\BOOT\\LENOVOBT.EFI" file
        
    @param[in]EFI_EVENT    Event,
    @param[in]VOID         *Context
    
    @retval VOID
    
**/
VOID
BootLenovoBtEfi(
    IN EFI_EVENT    Event,
    IN VOID         *Context
){
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_TPL                     CurrentTpl = 0;
    EFI_DEVICE_PATH_PROTOCOL    *FilePath = NULL;
    EFI_HANDLE                  ImageHandle;
    
    if(!gF11FunctionKey) goto Exit;
    if(LenovoBtEfiHandle == NULL) goto Exit;
    FilePath = EfiFileDevicePath (LenovoBtEfiHandle, EFI_LENOVOBT_FILE_NAME);
    
    CurrentTpl = gBS->RaiseTPL(TPL_HIGH_LEVEL);
    gBS->RestoreTPL(TPL_APPLICATION);
    
    Status = gBS->LoadImage (
        TRUE,
        gImageHandle,
        FilePath,
        NULL,
        0,
        &ImageHandle
        );
    gBS->RaiseTPL(TPL_HIGH_LEVEL);
    gBS->RestoreTPL(CurrentTpl);
    
    if (!EFI_ERROR(Status) && gF11FunctionKey){
        CurrentTpl = gBS->RaiseTPL(TPL_HIGH_LEVEL);
        gBS->RestoreTPL(TPL_APPLICATION);
        
        Status = gBS->StartImage( ImageHandle, NULL, NULL );
        
        gBS->RaiseTPL(TPL_HIGH_LEVEL);
        gBS->RestoreTPL(CurrentTpl);
    }
    
Exit:
    if(Event) gBS->CloseEvent(Event);
    return;
}

/**
    Procedure:    SearchAndBootLenovoBtEfi
    Description:  This function Search And Boot L"\\EFI\\BOOT\\LENOVOBT.EFI"
        
    @param[in] 
    
    @retval VOID
    
**/
VOID SearchAndBootLenovoBtEfi()
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    
#if defined(LenovoTSE_SUPPORT) && (LenovoTSE_SUPPORT == 1)
    EFI_EVENT                   AllDriverConnectEvt;
    VOID                        *AllDriverExNotifyReg;
    EFI_GUID                    BdsAllDriversConnectedProtocolGuid = BDS_ALL_DRIVERS_CONNECTED_PROTOCOL_GUID;
    
    EFI_EVENT                   AfterReadyToBootEvent;
    VOID                        *AfterReadyToBootReg = NULL;
    EFI_GUID                    gAfteReadyToBootGuid = LENOVO_AFTER_READY_TO_BOOT_GUID;
    
    Status = RegisterProtocolCallback(
                &BdsAllDriversConnectedProtocolGuid,
                SearchLenovoBtEfi,
                NULL,
                &AllDriverConnectEvt,
                &AllDriverExNotifyReg
            );
    
    Status = RegisterProtocolCallback(
                &gAfteReadyToBootGuid,
                BootLenovoBtEfi,
                NULL,
                &AfterReadyToBootEvent,
                &AfterReadyToBootReg
            );
#endif
    LEM_DEBUG (( DEBUG_VERBOSE, "SearchAndBootLenovoBtEfi Status= %r\n",Status));
    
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

