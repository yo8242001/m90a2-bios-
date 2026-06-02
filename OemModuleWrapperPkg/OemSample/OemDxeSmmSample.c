//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2009, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

//**********************************************************************
// $Header: $
//
// $Revision: $
//
// $Date: $
//
// $Log:  $
// 
//**********************************************************************
//<AMI_FHDR_START>
//
// Name:	OemDxeSmmSample.c
//
// Description:
// 
//<AMI_FHDR_END>
//**********************************************************************
#include <token.h>
#include <AmiDxeLib.h>
#include <AmiCspLib.h>
#include <AmiLib.h>
#include <OemDxeSmmSample.h>
#include <Library/UefiLib.h>
#include <Protocol/SmmBase2.h>
#include <Protocol/SmmPowerButtonDispatch2.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Efi.h>
#include <Setup.h>
#include <Protocol/SmmSwDispatch2.h>
#include <Protocol/SmiFlash.h>
#include <Library/IoLib.h>
#include <OemProtocol.h>
#include <Protocol/FlashProtocol.h>
#include <Protocol/SmmVariable.h>
//BOOLEAN IsSetReadyToBootEvent = FALSE;

EFI_SMM_BASE2_PROTOCOL                  *pSmmBase2;
EFI_SMM_SYSTEM_TABLE2                   *pSmst2;

EFI_GUID gOemSmmFlashProtocolGuid 	= OEM_SMM_FLASH_PROTOCOL_GUID;
EFI_GUID gSetupGuid                 = SETUP_GUID;

OEM_SMM_FLASH_PROTOCOL	gOemSmmFlashProtocol = {
                                    SMM_FLASH_GET_SIZE,
                                    SMM_FLASH_GET_ERASE_SIZE,
                                    SMM_FLASH_GET_NAME,
                                    SMM_FLASH_READ,         //0x1000 BLOCK SIZE
                                    SMM_FLASH_PROGRAM,      //FLASH_SIZE
                                    SMM_FLASH_ERASE,     
									};
//01.   OemSmmFlashErase
//02.   OemSmmFlashRead
//03.   OemSmmFlashProgram
//04.   OemSmmFlashGetEraseSize          ;0X1000 BLOCK SIZE
//05.   OemSmmFlashGetSize    ;FLASH_SIZE
//06.   OemSmmFlashGetName



EFI_SMI_FLASH_PROTOCOL  *pSmiFlash=NULL;
EFI_GUID gEfiSmiFlashProtocolGuid = EFI_SMI_FLASH_GUID;
FUNC_BLOCK  MainBlock;//BbBlock, MainBlock, NvramBlock;
 
UINT32 SMM_FLASH_GET_SIZE(
   )
{
   return FLASH_BLOCK_SIZE;
}                

UINT32 SMM_FLASH_GET_ERASE_SIZE(
   )
{
   return FLASH_BLOCK_SIZE;
}

EFI_STATUS SMM_FLASH_GET_NAME(
   OUT  CHAR8   *String
   )
{
    EFI_STATUS  Status;  
    UINT8       *pFlashInfo = NULL;
    UINTN       FlashInfoSize = 2 * sizeof (INFO_BLOCK) ;
    Status = pSmst->SmmLocateProtocol (&gEfiSmiFlashProtocolGuid, NULL, &pSmiFlash);

    if (EFI_ERROR(Status)) return Status;

    Status = pSmst->SmmAllocatePool (EfiRuntimeServicesData, FlashInfoSize, &pFlashInfo);

    if(!EFI_ERROR(Status)) {
        Status = pSmiFlash->GetFlashInfo ((INFO_BLOCK *)pFlashInfo);
        if (!EFI_ERROR(Status)) {
            Strcpy (String, ((CHAR8 *) pFlashInfo + sizeof (INFO_BLOCK) + 14) ); //form +8 mod to +14
        }
        Status = pSmst->SmmFreePool (pFlashInfo); 
    }//if(!EFI_ERROR(Status))

  return Status; 
}

//------------------------------------------------------------------------------
// Procedure:   SMM_FLASH_READ
//
// Description: This function will write data to SPI flash part
//
// Input:       UINTN   *Dest: Memory buffer for the data we want to read
//              UINT8   Src: Target SPI ROM layout offset for the data we want to read form SPI rom
//              UINTN   Length: Data size
//
// Output:      EFI_STATUS
//
//------------------------------------------------------------------------------
EFI_STATUS SMM_FLASH_READ(
   IN   UINT8   *Dest,
   IN   UINTN   Src,
   IN   UINTN   Length
   )
{  
  EFI_STATUS   Status = EFI_SUCCESS;
  EFI_SMM_VARIABLE_PROTOCOL   *mSmmVariable;
  UINTN        VariableSize = sizeof(UINT32);
  UINTN        FlashBlockOffset = (Src/FLASH_BLOCK_SIZE)*FLASH_BLOCK_SIZE;
  UINTN        i, ByteOffset = Src%FLASH_BLOCK_SIZE;
  UINTN        Count,BlockCount;
  UINTN        Remainder=0;
  UINT8        *FileBuf = NULL;
  UINT32       OemDataRegionBuffer;

  Status = pSmst->SmmLocateProtocol (&gEfiSmiFlashProtocolGuid, NULL, &pSmiFlash);
  ASSERT_EFI_ERROR (Status);      
  if (EFI_ERROR(Status)) return Status; 
  
  Status = pSmst->SmmLocateProtocol(
                  &gEfiSmmVariableProtocolGuid,
                  NULL,
                  (VOID**)&mSmmVariable
              );  
  if (EFI_ERROR(Status)) return Status;

  Status = mSmmVariable->SmmGetVariable( 
                                  L"OemDataRegionBuffer",
                                  &gSetupGuid,
                                  NULL,
                                  &VariableSize,
                                  &OemDataRegionBuffer);
  if (EFI_ERROR(Status)) return Status;

  FileBuf = (UINT8 *)(OemDataRegionBuffer);

  BlockCount = Length/FLASH_BLOCK_SIZE;
  Remainder = Length % FLASH_BLOCK_SIZE;

  if (Remainder > 0 ) BlockCount++;
  for(Count=0;Count<BlockCount;Count++)
  {    
    MainBlock.BufAddr = (UINTN)FileBuf + FLASH_BLOCK_SIZE * (UINT32)Count; 
    MainBlock.BlockSize = (UINT32)Length;
    MainBlock.BlockAddr = (UINT32)FlashBlockOffset + FLASH_BLOCK_SIZE * (UINT32)Count;
    MainBlock.ErrorCode = 0; 

    Status = pSmiFlash->ReadFlash(&MainBlock);
    if(EFI_ERROR(Status))return Status;

    if (Count == 0)
        for (i=0;i<Length;i++)
            Dest[i] = FileBuf[i+ByteOffset];
  }
 
  return Status;                                                      
}


//------------------------------------------------------------------------------
// Procedure:   SMM_FLASH_PROGRAM
//
// Description: This function will write data to SPI flash part
//
// Input:       UINTN   Dest: Target SPI ROM layout offset
//              UINT8   *Src: Memory buffer for the written data
//              UINTN   Length: Data size
//
// Output:      EFI_STATUS
//
//------------------------------------------------------------------------------
EFI_STATUS SMM_FLASH_PROGRAM(
   IN   UINTN   Dest,
   IN   UINT8   *Src,
   IN   UINTN   Length
   )
{
  EFI_STATUS   Status;
  EFI_SMM_VARIABLE_PROTOCOL   *mSmmVariable;
  UINTN        VariableSize = sizeof(UINT32);
  UINTN        FlashBlockOffset = (Dest/FLASH_BLOCK_SIZE)*FLASH_BLOCK_SIZE;
  UINTN        i, ByteOffset = Dest%FLASH_BLOCK_SIZE;
  UINTN        Count,BlockCount; 
  UINTN        Remainder=0;
  UINT8        *FileBuf = NULL;
  UINT32       OemDataRegionBuffer;
  
  Status = pSmst->SmmLocateProtocol (&gEfiSmiFlashProtocolGuid, NULL, &pSmiFlash);
  ASSERT_EFI_ERROR (Status);      
  if (EFI_ERROR(Status)) return Status;

  Status = pSmst->SmmLocateProtocol(
                &gEfiSmmVariableProtocolGuid,
                NULL,
                (VOID**)&mSmmVariable
            );  
  if (EFI_ERROR(Status)) return Status;
  

  Status = mSmmVariable->SmmGetVariable( 
                                  L"OemDataRegionBuffer",
                                  &gSetupGuid,
                                  NULL,
                                  &VariableSize,
                                  &OemDataRegionBuffer);
  if (EFI_ERROR(Status)) return Status;
  

  FileBuf = (UINT8 *)(OemDataRegionBuffer);
  
  if (!FileBuf) //If it is Illegal address
      return EFI_ACCESS_DENIED;            
  
  BlockCount = Length/FLASH_BLOCK_SIZE;
  Remainder = Length % FLASH_BLOCK_SIZE;

  if (Remainder > 0 ) BlockCount++;
        
  for(Count=0;Count<BlockCount;Count++)
  {   
    Status = SMM_FLASH_READ(FileBuf, FlashBlockOffset + FLASH_BLOCK_SIZE * (UINT32)Count, FLASH_BLOCK_SIZE);
    
    if (Count == 0)
        for (i=0;i<Length;i++)
            FileBuf[i+ByteOffset] = Src[i];

    MainBlock.BlockAddr = (UINT32)FlashBlockOffset + FLASH_BLOCK_SIZE * (UINT32)Count;
    MainBlock.BlockSize = (UINT32)FLASH_BLOCK_SIZE; 
    MainBlock.BufAddr = (UINT32)FileBuf + FLASH_BLOCK_SIZE * (UINT32)Count; 
    Status = pSmiFlash->EnableFlashWrite(&MainBlock); 
    Status = pSmiFlash->EraseFlash(&MainBlock); 
    Status = pSmiFlash->WriteFlash(&MainBlock);
    Status = pSmiFlash->DisableFlashWrite(&MainBlock); 
    
    if(EFI_ERROR(Status)) return Status;
  }  


  return Status;
}


//------------------------------------------------------------------------------
// Procedure:   SMM_FLASH_ERASE
//
// Description: This function will erase SPI flash ROM block before write
//
// Input:       UINTN   Dest: Target SPI ROM layout offset
//              UINTN   Length: Data size
//
// Output:      EFI_STATUS
//
//------------------------------------------------------------------------------
EFI_STATUS SMM_FLASH_ERASE(
   IN   UINTN   Dest,
   IN   UINTN   Length
   )
{
  EFI_STATUS   Status;
  UINT8        TempBuffer[FLASH_BLOCK_SIZE];
  UINTN        i = 0;
  for (i=0;i<Length;i++)
      TempBuffer[i] = 0xFF;
      
  
  Status = SMM_FLASH_PROGRAM(Dest, TempBuffer, Length);

  return Status;
}


/**
  Doing some configuration/command before booting to OS

  @param[in] Event                      A pointer to the Event that triggered the callback.
  @param[in] Context                    A pointer to private data registered with the callback function.
**/
VOID EFIAPI ProjectReadyToBoot (
  IN EFI_EVENT    Event,
  IN VOID         *Context
  )
{
  EFI_STATUS   Status = EFI_SUCCESS;

  DEBUG ((DEBUG_INFO, "Project ReadyToBoot() Start\n"));

  if (Event != NULL) {
    gBS->CloseEvent (Event);
  }

  //TODO Project set some configuration
  //Disable power keeping during ready to boot
//  EcNotKeepPower();

  DEBUG ((DEBUG_INFO, "Project ReadyToBoot() End\n"));
}


//<AMI_PHDR_START>
//----------------------------------------------------------------------
// Procedure:   InSmmFunction
//
// Description: 
//
// Input:   
//
// Output: 
//
// Returns: 
//
//----------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS InSmmFunction(EFI_HANDLE ImageHandle, EFI_SYSTEM_TABLE *SystemTable)
{
	EFI_STATUS  Status = EFI_SUCCESS;
    EFI_HANDLE  DummyHandle = NULL;
    //OEM_PROTOCOL    *SmmOemFlashProtocol;

    Status = InitAmiSmmLib( ImageHandle, SystemTable );
    if (EFI_ERROR(Status)) return Status;

    Status = pSmst->SmmInstallProtocolInterface (
                      &DummyHandle,
                      &gOemSmmFlashProtocolGuid,
                      EFI_NATIVE_INTERFACE,
                      &gOemSmmFlashProtocol
                      );    
   
    ASSERT_EFI_ERROR (Status);  
    if (EFI_ERROR(Status)) return Status;

    TRACE((-1, "[INNO] SmmInstallProtocolInterface gOemSmmProtocol %r \n",Status));
  
//    Status = pSmst->SmmLocateProtocol ( 
//                       &gOemProtocolGuid, 
//                       NULL,
//                       &SmmOemFlashProtocol);

//    TRACE((-1, "[INNO] SmmLocateProtocol SmmOemFlashProtocol %r \n",Status));

	return Status;
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
//
// Procedure:   NotInSmmFunction
//
// Description: This function is called from outside of SMM during SMM registration.
//
// Input:
//  IN EFI_HANDLE       ImageHandle
//  IN EFI_SYSTEM_TABLE *SystemTable
//
// Output: EFI_STATUS
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS NotInSmmFunction(EFI_HANDLE ImageHandle, EFI_SYSTEM_TABLE *SystemTable)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    EFI_EVENT   ReadyToBoot;

    //Create the Ready to Boot Event for project used.

    Status = EfiCreateEventReadyToBootEx(
               TPL_CALLBACK,
               ProjectReadyToBoot,
               NULL,
               &ReadyToBoot
               );
    ASSERT_EFI_ERROR (Status);

    return Status;
}

VOID
EFIAPI
OemDxeSmmSetRegionBuffer(
)
{
    EFI_STATUS              Status;
    SETUP_DATA              SetupData;
    UINT8                   *FileBuf = NULL; 
    UINT32                  VarAttributes = 0;
    UINTN                   VariableSize = sizeof(SETUP_DATA);
    UINT32                  OemDataRegionBuffer;

    Status = pBS->AllocatePool( EfiRuntimeServicesData, FLASH_BLOCK_SIZE, &FileBuf);
    
    Status = pRS->GetVariable( L"Setup",
                        &gSetupGuid,
                        &VarAttributes,
                        &VariableSize,
                        &SetupData
                );
    
    OemDataRegionBuffer = (UINT32)FileBuf;
    SetupData.OemDataRegionSmiData = 0;
    
                
    Status = pRS->SetVariable( L"Setup",
                        &gSetupGuid,
                        VarAttributes,
                        VariableSize,
                        &SetupData
                );
    
    VariableSize = sizeof(UINT32);
    Status = pRS->SetVariable( L"OemDataRegionBuffer",
                        &gSetupGuid,
                        VarAttributes,
                        VariableSize,
                        &OemDataRegionBuffer
                );
    
    return;
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:   OemDxeSmmSampleEntry
//
// Description: 
//              
// Input:       
//
// Output:              
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS
OemDxeSmmSampleEntry (
    IN EFI_HANDLE         ImageHandle,
    IN EFI_SYSTEM_TABLE   *SystemTable
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    InitAmiLib(ImageHandle, SystemTable);
    
    OemDxeSmmSetRegionBuffer();

    Status = pBS->LocateProtocol(&gEfiSmmBase2ProtocolGuid, NULL, &pSmmBase2);
    if (EFI_ERROR(Status)) 
        return Status;

   
    return InitSmmHandlerEx(ImageHandle, SystemTable, InSmmFunction, NotInSmmFunction);
}
