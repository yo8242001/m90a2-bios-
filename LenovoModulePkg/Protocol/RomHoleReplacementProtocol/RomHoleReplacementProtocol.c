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

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <LEMCommonDef.h>
#include <Protocol\RomHoleReplacementProtocol.h>
#include "RomHoleReplacement.h"
#include <OA2RomHoleData.h>
#include <OA3RomHoleData.h>
#include <LogoRomHoleData.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
#pragma pack(1)
typedef struct {
  UINT32        RomHoleReplaceType;
  EFI_GUID      RomHoleReplaceGuid;
} ROMHOLE_REPLACE_GUID_LIST;
#pragma pack()

ROMHOLE_REPLACE_GUID_LIST    RomHoleReplacementGuidList[] = {
        {RomHoleReplaceMentOA2, OA2_ROMHOLE_REPLACEMENT_FFS_GUID},
        {RomHoleReplaceMentOA2Backup, OA2_ROMHOLE_REPLACEMENT_FFS_GUID},
        {RomHoleReplaceMentOA3, OA3_ROMHOLE_REPLACEMENT_FFS_GUID},
        {RomHoleReplaceMentLogo, LOGO_ROMHOLE_REPLACEMENT_FFS_GUID}
};

/**
    ReadGuidFile

    @param EFI_GUID *FfsGuid
    @param VOID *RomHoleReplaceBuffer
    @param UINTN RomHoleReplaceSize
    
    @retval EFI_STATUS
    EFI_STATUS    - Successful
    EFI_NOT_FOUND - Couldn't find the binaries
    
**/
EFI_STATUS
ReadGuidFile(
  IN EFI_GUID *FfsGuid, 
  IN VOID *RomHoleReplaceBuffer,
  IN UINTN RomHoleReplaceSize
)
{
    EFI_STATUS                   Status;
    EFI_HANDLE                   *HandleBuffer;
    UINTN                        NumberOfHandles;
    UINTN                        Index;
    EFI_FIRMWARE_VOLUME_PROTOCOL *FwVol;
    VOID                              *KeyBuffer=0;
    EFI_FV_FILETYPE                   FileType;
    EFI_GUID                          FileName;
    EFI_FV_FILE_ATTRIBUTES            Attributes;
    UINTN                             FileSize;
    VOID                              *FileBuffer;
    UINT32                            AuthenticationStatus;


    Status = pBS->LocateHandleBuffer (
                    ByProtocol,
                    &gEfiFirmwareVolume2ProtocolGuid,
                    NULL,
                    &NumberOfHandles,
                    &HandleBuffer
                );
    if( EFI_ERROR (Status) ) return EFI_NOT_FOUND;
    
    Status = EFI_NOT_FOUND;
    for (Index = 0; Index < NumberOfHandles; Index++)
    {
        Status = pBS->HandleProtocol (
                        HandleBuffer[Index],
                        &gEfiFirmwareVolume2ProtocolGuid,
                        &FwVol
                    );
    
        if( EFI_ERROR (Status) ) continue;
        KeyBuffer = MallocZ (FwVol->KeySize);
        if (KeyBuffer == NULL) {
            return EFI_OUT_OF_RESOURCES;
        }
        
        do {
            FileType = EFI_FV_FILETYPE_RAW;
            Status = FwVol->GetNextFile (
                FwVol,
                KeyBuffer,
                &FileType,
                &FileName,
                &Attributes,
                &FileSize
                );
            if (!EFI_ERROR (Status) &&  
                MemCmp( &FileName, FfsGuid, sizeof(EFI_GUID)) == 0)
            {
                FileBuffer = NULL;
                Status = FwVol->ReadFile (
                    FwVol,
                    &FileName,
                    &FileBuffer,
                    &FileSize,
                    &FileType,
                    &Attributes,
                    &AuthenticationStatus
                    );
                ASSERT_EFI_ERROR (Status);
                if(EFI_ERROR(Status)) return Status;
                
                MemCpy(RomHoleReplaceBuffer, FileBuffer, RomHoleReplaceSize);
                //*RomHoleReplaceSize = FileSize;
                
                pBS->FreePool (FileBuffer);
                goto Exit;
            }
        } while (!EFI_ERROR (Status));
    }
    
Exit:
    pBS->FreePool(HandleBuffer);
    if(KeyBuffer)
        pBS->FreePool (KeyBuffer);
    return Status;
}

/**
    RomHoleReplacementProtocolEntry

    @param EFI_HANDLE       ImageHandle
    @param EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
RomHoleReplacementProtocolEntry(
  IN EFI_HANDLE       ImageHandle,
  IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_HANDLE                  Handle = NULL;
    ROMHOLE_REPLACEMENT_PROTOCOL    *gRomHoleReplacementProtocol = NULL;
    VOID                        *RomHoleReplaceBuff = NULL;
    UINTN                       RomHoleReplaceSize = 0, j = 0;
    UINT8                       i = 0;
    
    InitAmiLib(ImageHandle,SystemTable);
    
    Status = RomHoleReplaceAllocatePool(sizeof(ROMHOLE_REPLACEMENT_PROTOCOL), &gRomHoleReplacementProtocol);
    if(EFI_ERROR(Status)) return Status;
    
    gRomHoleReplacementProtocol->GetRomHoleReplacement = GetRomHoleReplacement;
    gRomHoleReplacementProtocol->SetRomHoleReplacement = SetRomHoleReplacement;
    gRomHoleReplacementProtocol->ResetRomHoleReplacement = ResetRomHoleReplacement;
    gRomHoleReplacementProtocol->GetSysManuSetting = GetSysManuSetting;
    
    // install AssetId protocol
    Status = pBS->InstallProtocolInterface (
	                    &Handle,
	                    &gRomHoleReplacementProtocolGuid, 
	                    EFI_NATIVE_INTERFACE,
	                    gRomHoleReplacementProtocol
                    );
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] RomHoleReplacementProtocolEntry Install gRomHoleReplacementProtocolGuid = %r \n", Status));
    
    for(i=0;i<sizeof(RomHoleReplacementGuidList)/sizeof(ROMHOLE_REPLACE_GUID_LIST);i++)
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "\n"));
        RomHoleReplaceBuff = NULL;
        //whether RomHole replacement variables present
        Status = GetRomHoleReplacement(RomHoleReplacementGuidList[i].RomHoleReplaceType, &RomHoleReplaceSize, &RomHoleReplaceBuff);
        LEM_DEBUG (( DEBUG_VERBOSE , "[LEM]GetRomHoleReplacement = %x, %r \n",i,Status));
        if(!EFI_ERROR(Status)){
            
            //LEM_DEBUG (( DEBUG_VERBOSE , "[LEM]variable data \n"));
            //for(j=0;j<RomHoleReplaceSize;j++){
            //     if(j!=0 && j%16 == 0)LEM_DEBUG (( DEBUG_VERBOSE , "\n"));
            //     LEM_DEBUG (( DEBUG_VERBOSE , "%02x ",((UINT8 *)RomHoleReplaceBuff)[j]));
            //}
             
            if(RomHoleReplaceBuff) RomHoleReplaceFreePool(RomHoleReplaceBuff);
            continue;
        }
        
        switch(RomHoleReplacementGuidList[i].RomHoleReplaceType)
        {
            case RomHoleReplaceMentOA2:
            case RomHoleReplaceMentOA2Backup:
                RomHoleReplaceSize = sizeof(LE_SLP20_ROMHOLE_DATA);
                break;
            
            case RomHoleReplaceMentOA3:
                RomHoleReplaceSize = sizeof(Digital_Marker);
                LEM_DEBUG (( DEBUG_VERBOSE , "[LEM]Digital_Marker = %x \n",RomHoleReplaceSize));
                break;
            
            case RomHoleReplaceMentLogo:
                RomHoleReplaceSize = sizeof(OEM_LOGO_ROMHOLE_STRUCTURE);
                break;
            
            default:
            break;
        }
        
        RomHoleReplaceBuff = NULL;
        RomHoleReplaceAllocatePool(RomHoleReplaceSize, &RomHoleReplaceBuff);
        
        Status = ReadGuidFile(&RomHoleReplacementGuidList[i].RomHoleReplaceGuid, RomHoleReplaceBuff, RomHoleReplaceSize );
        LEM_DEBUG (( DEBUG_VERBOSE , "[LEM]ReadGuidFile = %r \n",Status));
        if(EFI_ERROR(Status)) continue;
        
        //LEM_DEBUG (( DEBUG_VERBOSE , "[LEM]RomHoleReplace Size = %x \n",RomHoleReplaceSize));
        //for(j=0;j<RomHoleReplaceSize;j++){
        //    if(j!=0 && j%16 == 0) LEM_DEBUG (( DEBUG_VERBOSE , "\n"));
        //    LEM_DEBUG (( DEBUG_VERBOSE , "%02x ",((UINT8 *)RomHoleReplaceBuff)[j]));
        //}
        
        //Update RondomNumber
        if(RomHoleReplacementGuidList[i].RomHoleReplaceType == RomHoleReplaceMentOA2)
            Status = InitRandomNumber((LE_SLP20_ROMHOLE_DATA *)RomHoleReplaceBuff);
        
        //Init RomHole replacement variables
        Status = SetRomHoleReplacement(RomHoleReplacementGuidList[i].RomHoleReplaceType, RomHoleReplaceSize, RomHoleReplaceBuff);
        LEM_DEBUG (( DEBUG_VERBOSE , "[LEM]SetRomHoleReplacement = %x, %r \n",i,Status));
        if(RomHoleReplaceBuff) RomHoleReplaceFreePool(RomHoleReplaceBuff);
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
