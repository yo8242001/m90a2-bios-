//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
/** @file 
PlfmHelper.c

This provides functions for creating the pldm table.

*///**********************************************************************

#include <Token.h>
#include "PldmHelper.h"

extern UINT8 * gpIntrBuf;


EFI_FILE * SearchRoot()
{
    EFI_SIMPLE_FILE_SYSTEM_PROTOCOL *SimpleFileSystem;

    EFI_HANDLE  *HandleBuffer;
    UINTN       BufferSize = 0;
    EFI_HANDLE  device = NULL;
    EFI_STATUS  Status;
    UINT8       i = 0;
    EFI_FILE    *root_dir;
    

    Status = gBS->LocateHandleBuffer(ByProtocol,&gEfiSimpleFileSystemProtocolGuid,NULL,&BufferSize,&HandleBuffer);
    if (!EFI_ERROR(Status))
    {
        for (i = 0; i < BufferSize; i++)
        {
            Status = gBS->HandleProtocol(HandleBuffer[i],&gEfiSimpleFileSystemProtocolGuid,(VOID **)&SimpleFileSystem);
            if (!EFI_ERROR(Status))
            {
                device = HandleBuffer[i];
                Status = SimpleFileSystem->OpenVolume(SimpleFileSystem,&root_dir);

                if (!root_dir)
                    return NULL;
                
                return root_dir;
            }
        }
        pBS->FreePool(HandleBuffer);
    }
        
    return NULL;
}

UINTN FileWrite(EFI_FILE_HANDLE dir,CHAR16 *FileName, CHAR8 *content, UINTN len, UINTN FileAttributes)
{
    EFI_FILE_HANDLE FileHandle;
    EFI_STATUS Status;

    if (NULL == dir)
        return 0;
    Status = dir->Open(dir, &FileHandle, FileName,  EFI_FILE_MODE_WRITE|EFI_FILE_MODE_READ|EFI_FILE_MODE_CREATE, FileAttributes);

    if (EFI_ERROR(Status))
        goto out;
    
    Status = FileHandle->Write(FileHandle, &len, content);

out:
    FileHandle->Close(FileHandle);
    return len;
}

EFI_STATUS FileDelete(EFI_FILE_HANDLE dir,CHAR16 *FileName,UINTN FileAttributes)
{
    EFI_FILE_HANDLE FileHandle;
    EFI_STATUS Status;

    if (NULL == dir)
        return EFI_SUCCESS;
    Status = dir->Open(dir, &FileHandle, FileName,  EFI_FILE_MODE_WRITE|EFI_FILE_MODE_READ|EFI_FILE_MODE_CREATE, FileAttributes);

    if (EFI_ERROR(Status))
        goto out;
    
    Status = FileHandle->Delete(FileHandle);

out:
    return Status;
}

#if FLASH_INTERFACE_TYPE == 2
#if defined (BIOS_CONFIG_PRESERVE_BIN_SUPPORT) && (BIOS_CONFIG_PRESERVE_BIN_SUPPORT == 1)
//<AMI_PHDR_START>
//-------------------------------------------------------------------------------------------
// Procedure: OFBDHeaderGen
//
// Description: Helper generates OFBD BIOS Preserve Setup Config packet header.
//
// Input:
//      IN UINT8 Command    The Command being sent to Preserve Setup Config module in BIOS.
//
// Output:
//      POFBD_STRUCT_V2     The pointer points to the OFBD header.
//
//--------------------------------------------------------------------------------------------
//<AMI_PHDR_END>
static POFBD_STRUCT_V2 OFBDHeaderGen(UINT8 Command)
{
    PBYTE pOFBD_Buffer = gpIntrBuf;
    POFBD_PRESERVE_SETUP_CONFIG pOFBD_PreserveConfig = (POFBD_PRESERVE_SETUP_CONFIG)NULL;;
    
    if (pOFBD_Buffer == NULL) 
    {
        return 0;
    }
    
    MemSet(pOFBD_Buffer, FLASH_PAGE_SIZE * FLASH_PAGE_COUNT, 0);
    // Ofbd_Desc
    Ofbd_Desc_Header(pOFBD_Buffer, OFBD_FS_BIOS_CFG_PRESERVE);
    // Ofbd_Ext
    Ofbd_Ext_Header(pOFBD_Buffer, OFBD_EXT_TC_BIOS_CFG_PRESERVE, 1);
    pOFBD_PreserveConfig = (POFBD_PRESERVE_SETUP_CONFIG)(pOFBD_Buffer + ((POFBD_STRUCT_V2)pOFBD_Buffer)->dwSize);
    // Ofbd_TypeCode
    Ofbd_TC_End_Header(pOFBD_Buffer, OFBD_EXT_TC_BIOS_CFG_PRESERVE, 1);
    
    pOFBD_PreserveConfig->Command = Command;
    
    return (POFBD_STRUCT_V2)pOFBD_Buffer;
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure: OFBD_SetBiosConfigPreserveInfo
//
// Description: Pass BiosConfig Preserve Information in BIOS.
//
// Input:       BIOS_PRESERVE_INFO *pBiosPreserveInfo
//                                 Pointer to BiosPreserveInfo Structure
//
// Output:
//              UINT8 - 0, Success
//                    - 0xff, Unable to generate header
//                    - 1, If data passed to BIOS is not correct
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
UINT8 OFBD_SetBiosConfigPreserveInfo(
    IN BIOS_CONFIG_PRESERVE_INFO *pBiosConfigPreserveInfo
)
{
    POFBD_STRUCT_V2 pHeader = (POFBD_STRUCT_V2)NULL;
    PBYTE pBuffer = (PBYTE)NULL;
    UINT32 Length = 0;
    POFBD_PRESERVE_SETUP_CONFIG pOFBD_PreserveSetupConfig = (POFBD_PRESERVE_SETUP_CONFIG)NULL;

    
    // Prepare the OFBD header
    pHeader = OFBDHeaderGen(OFBD_TC_BCP_SET_BIOS_CFG_PRESERVE_INFO);
    if (NULL == pHeader)
    {
        return 0xff;
    }
    
    pBuffer = (PBYTE)pHeader + pHeader->dwSize;
    MemCpy(pBuffer, pBiosConfigPreserveInfo, sizeof(BIOS_CONFIG_PRESERVE_INFO));
    pBuffer += sizeof(BIOS_CONFIG_PRESERVE_INFO);
    MemCpy(pBuffer, PLDMDATA_FILENAME, AsciiStrLen(PLDMDATA_FILENAME)+1);
    pOFBD_PreserveSetupConfig = (POFBD_PRESERVE_SETUP_CONFIG)((PBYTE)pHeader + sizeof(OFBD_STRUCT_V2) + sizeof(OFBD_TYPECODE_V2));  
    // Filling the status to OFBD_TC_BCP_RS_NOT_SUPPORTED to identify the case when BiosConfigPreserve module is not present.
    pOFBD_PreserveSetupConfig->Status = OFBD_TC_BCP_RS_NOT_SUPPORTED;
    
    Ofbd_SMI_26();
    
    return pOFBD_PreserveSetupConfig->Status;
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure: OFBD_LoadPldmData
//
// Description: Pass Pldm Data Block in BIOS.
//
// Input:       BCP_PLDM_DATA_BLOCK *pPldmDataBlock
//                                 Pointer to PldmDataBlock Structure
//
// Output:
//              UINT8 - 0, Success
//                    - 0xff, Unable to generate header
//                    - 1, If data passed to BIOS is not correct
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
UINT8 OFBD_LoadPldmData(
    IN BCP_PLDM_DATA_BLOCK *pPldmDataBlock
)
{
    POFBD_STRUCT_V2 pHeader = (POFBD_STRUCT_V2)NULL;
    PBYTE pBuffer = (PBYTE)NULL;
    UINT32 Length = 0;
    POFBD_PRESERVE_SETUP_CONFIG pOFBD_PreserveSetupConfig = (POFBD_PRESERVE_SETUP_CONFIG)NULL;
    
    pHeader = OFBDHeaderGen(OFBD_TC_BCP_LOAD_PLDM_DATA);
    if(NULL == pHeader)
    {
        return 0xff;
    }
    
    pBuffer = (PBYTE)pHeader + pHeader->dwSize;
    MemCpy(pBuffer, pPldmDataBlock, sizeof(BCP_PLDM_DATA_BLOCK));

    pBuffer += sizeof(BCP_PLDM_DATA_BLOCK);

    Length = pPldmDataBlock->Length - sizeof(BCP_PLDM_DATA_BLOCK);
    MemCpy(pBuffer, pPldmDataBlock + sizeof(BCP_PLDM_DATA_BLOCK), Length);
    pOFBD_PreserveSetupConfig = (POFBD_PRESERVE_SETUP_CONFIG)((PBYTE)pHeader + sizeof(OFBD_STRUCT_V2) + sizeof(OFBD_TYPECODE_V2));  
    
    pOFBD_PreserveSetupConfig->Status = OFBD_TC_BCP_RS_NOT_SUPPORTED;
    
    Ofbd_SMI_26();
    
    return pOFBD_PreserveSetupConfig->Status;
}

EFI_STATUS CreatePldmTable(UINTN Selection, UINT8 FlashOpType)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    
    AMIPLDM_PRESERVE_INTERFACE_PROTOCOL *AmiPreservePldmInterfaceProtocol = NULL;
    
    EFI_GUID  gAmiPldmBmcProtocolGuid = AMIPLDM_BMC_DRIVER_PROTOCOL_GUID;
    AMIPLDM_INTERFACE_PROTOCOL *AmiPldmInterfaceProtocol = NULL;
    
    UINT32      PldmBufferSize = 0; 
    SCE_PLDM_DATA_HEADER    *PldmBuffer = NULL;
        
    PresrvePLDMTables GetPldmData;
    
    BIOS_CONFIG_PRESERVE_INFO *BiosPreserveInfo;
    BCP_PLDM_DATA_BLOCK *PldmDataBlock;
    
    UINT8   *AfuPldmFileName = PLDMDATA_FILENAME;
    CHAR16  *AfuPldmFileName_Uni = PLDMDATA_FILENAME_WIDTH;
    EFI_FILE    *root_dir = NULL;
    UINTN Len = 0;
    
    UINT32      Version = 0x1;
    UINT32      Signature = 'MDLP';
    
    UINT8 RetStatus = 0;              // Return value
    UINT32 Size = 0;
    UINT32 BlockSize;
    UINT32 Count = 0;
    
    UINTN Operation;
    
    Status = pBS->LocateProtocol(&gAmiPreservePldmInterfaceProtocolGuid, NULL, &AmiPreservePldmInterfaceProtocol);
    if (EFI_ERROR (Status))
        return ERROR_PLDM_LOCATE_PROTOCOL;
    

    //Create the Pldm tables(last parameter for BCP ALL or changed only)
    //keep second parameter FALSE like AFU tool
    //keep 3th and 4th parameter NULL and 0, it is reserved for future use.
    if (Selection & BCPALL)
        Operation = BCP_ALL;
    else
        Operation = BCP_ONLY_DEFAULTS;

    Status = AmiPreservePldmInterfaceProtocol->CreatePldm(&GetPldmData,FALSE, NULL, 0, Operation);
    if (EFI_ERROR (Status))
        return ERROR_PLDM_CREATE_TABLE;
/*
    Print(L"GetPldmData.StringSize: %d\n",GetPldmData.StringSize);
    Print(L"GetPldmData.AttributeSize: %d\n",GetPldmData.AttributeSize);
    Print(L"GetPldmData.ValueSize: %d\n",GetPldmData.ValueSize);
    Print(L"GetPldmData.MapSize: %d\n",GetPldmData.MapSize);
  */  
    PldmBufferSize = sizeof (SCE_PLDM_DATA_HEADER) + GetPldmData.StringSize + GetPldmData.AttributeSize + GetPldmData.ValueSize + GetPldmData.MapSize;
    PldmBuffer = (SCE_PLDM_DATA_HEADER *)Malloc(PldmBufferSize) ;
        
    if (NULL == PldmBuffer)
        return ERROR_BUFFER_ALLOC;
    
    MemSet((void*)PldmBuffer, PldmBufferSize, 0 );
    PldmBuffer->Version = Version;
    PldmBuffer->Signature = Signature;
    PldmBuffer->StringOffset = sizeof (SCE_PLDM_DATA_HEADER);
    PldmBuffer->StringSize = GetPldmData.StringSize;
    PldmBuffer->AttribOffset = PldmBuffer->StringOffset + PldmBuffer->StringSize ;
    PldmBuffer->AttribSize = GetPldmData.AttributeSize;
    PldmBuffer->ValueOffset = PldmBuffer->AttribOffset + PldmBuffer->AttribSize; 
    PldmBuffer->ValueSize = GetPldmData.ValueSize;
    PldmBuffer->MappingString = PldmBuffer->ValueOffset + PldmBuffer->ValueSize;
    PldmBuffer->MapStringSize = GetPldmData.MapSize;
            
        
    if( (NULL == GetPldmData.StringTable) || (NULL == GetPldmData.AttributeTable) || (NULL == GetPldmData.ValueTable) || (NULL == GetPldmData.MapStringTable) )
    {
        return ERROR_PLDM_UNSUPPORT;
    }
    else
    {
        MemCpy ((UINT8 *)PldmBuffer + (PldmBuffer->StringOffset) , GetPldmData.StringTable, GetPldmData.StringSize);
        MemCpy ((UINT8 *)PldmBuffer + (PldmBuffer->AttribOffset), GetPldmData.AttributeTable, GetPldmData.AttributeSize);
        MemCpy ((UINT8 *)PldmBuffer + (PldmBuffer->ValueOffset), GetPldmData.ValueTable, GetPldmData.ValueSize);
        MemCpy ((UINT8 *)PldmBuffer + (PldmBuffer->MappingString), GetPldmData.MapStringTable, GetPldmData.MapSize); 
    }
    
    BiosPreserveInfo = Malloc(sizeof(BIOS_CONFIG_PRESERVE_INFO) + AsciiStrLen(AfuPldmFileName) + 1);
    if (NULL == BiosPreserveInfo)
        return ERROR_BUFFER_ALLOC;
    BiosPreserveInfo->FlashOpType = FlashOpType;
    BiosPreserveInfo->Length = sizeof(BIOS_CONFIG_PRESERVE_INFO) + (UINT32)(AsciiStrLen(AfuPldmFileName)) + 1;
    //Print(L"BiosPreserveInfo->Length: %d\n",BiosPreserveInfo->Length);
    MemCpy (  BiosPreserveInfo + sizeof (BIOS_CONFIG_PRESERVE_INFO), AfuPldmFileName, AsciiStrLen(AfuPldmFileName));

    RetStatus = OFBD_SetBiosConfigPreserveInfo(BiosPreserveInfo); //Pass filled BiosPreserveInfo structure to BIOS

    if(OFBD_TC_BCP_RS_FV_SUPPORT_ENABLED != (RetStatus & OFBD_TC_BCP_RS_FV_SUPPORT_ENABLED) && OFBD_TC_BCP_RS_PRESERVE_CFG_FAILED != RetStatus 
                && OFBD_TC_BCP_RS_NOT_SUPPORTED != RetStatus && 0 != RetStatus )
    {
        if (FlashOpType != CAPSULE_FLASH_UPDATE)
        {
            root_dir = SearchRoot();
        
            if (NULL != root_dir)
            {
                FileDelete(root_dir,AfuPldmFileName_Uni,0ULL);
                Len = FileWrite(root_dir, AfuPldmFileName_Uni, (CHAR8 *)PldmBuffer, PldmBufferSize, 0ULL);
                if (Len != PldmBufferSize)
                {
                    FileDelete(root_dir,AfuPldmFileName_Uni,0ULL);
                    return ERROR_PLDM_VOLUME_FULL;
                }
            }
            else
                return ERROR_PLDM_NO_MEDIA;
        }
    }
    

    //Print(L"OFBD_SetBiosConfigPreserveInfo RetStatus: %x\n",RetStatus);
    if(OFBD_TC_BCP_RS_PRESERVE_CFG_FAILED == RetStatus)
    {
        FileDelete(root_dir,AfuPldmFileName_Uni,0ULL);
        return ERROR_PLDM_PRESERVE_CFG_FAILED;
    }
        
    if(OFBD_TC_BCP_RS_FV_SUPPORT_ENABLED == (RetStatus & OFBD_TC_BCP_RS_FV_SUPPORT_ENABLED) )
    {
        FileDelete(root_dir,AfuPldmFileName_Uni,0ULL);
    }
    else if (OFBD_TC_BCP_RS_OK == (RetStatus & OFBD_TC_BCP_RS_OK))
    {
    }
    else
        return ERROR_PLDM_PRESERVE_CFG_FAILED;

    
    Size = PldmBufferSize; //Size of Pldm Data
    BlockSize = (FLASH_PAGE_SIZE * FLASH_PAGE_COUNT) / 2; //Max no of bytes to be passed to bios at a time
    while(Size > 0)
    {    
        if(Size < BlockSize)
        {
            BlockSize = Size;
        }
        
        PldmDataBlock = Malloc(BlockSize + sizeof(BCP_PLDM_DATA_BLOCK));
        if (NULL == PldmDataBlock)
            return ERROR_BUFFER_ALLOC;
        

        MemCpy(PldmDataBlock + sizeof(BCP_PLDM_DATA_BLOCK), (UINT8*)PldmBuffer + Count, BlockSize);
    
        PldmDataBlock->Length = sizeof(BCP_PLDM_DATA_BLOCK) + BlockSize;

        RetStatus = OFBD_LoadPldmData(PldmDataBlock); //Pass filled PldmDataBlock structure to BIOS
        //Print(L" OFBD_LoadPldmDataRetStatus: %x\n",RetStatus);
        if(OFBD_TC_BCP_RS_PRESERVE_CFG_FAILED == RetStatus)
        {
            return ERROR_PLDM_PRESERVE_CFG_FAILED;
        }
        
        if(OFBD_TC_BCP_RS_FV_SIZE_EXCEED_FAILED == RetStatus)
        {
            return ERROR_PLDM_EXCEEDS_PLDM_SIZE;
        }

        Size = Size - BlockSize;
        Count = Count + BlockSize;
        

        //pBS->FreePool(PldmDataBlock); //free PldmDataBlock.Data buffer

    }   


    //pBS->FreePool(PldmBuffer); //free PldmData buffer to avoid memory leak

    
    return Status;
}
#endif

#endif
//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
