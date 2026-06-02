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
// Name:	OemDxeSample.c
//
// Description:
// 
//<AMI_FHDR_END>
//**********************************************************************
#include <token.h>
#include <AmiDxeLib.h>
#include <AmiCspLib.h>
#include <AmiLib.h>
#include <OemDxeSample.h>
#include <Library/UefiLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Efi.h>
#include <Setup.h>
#include <Protocol/SmiFlash.h>
#include <Library/IoLib.h>
#include <OemProtocol.h>
#include <Protocol/FlashProtocol.h>


EFI_GUID gOemDxeFlashProtocolGuid 	= OEM_DXE_FLASH_PROTOCOL_GUID;

OEM_DXE_FLASH_PROTOCOL  gOemDxeFlashProtocol = {
                                    DXE_FLASH_READ,         
                                    DXE_FLASH_PROGRAM,      
                                    DXE_FLASH_ERASE    
                                    };


FLASH_PROTOCOL *gFlashProtocol = NULL;

EFI_STATUS DXE_FLASH_READ(
   IN   UINT8   *Dest,
   IN   UINTN   Src,
   IN   UINTN   Length
   )
{  
  EFI_STATUS   Status = EFI_SUCCESS;
  UINTN Count,BlockCount;
  UINTN Remainder=0;


  if (gFlashProtocol == NULL)
      Status = pBS->LocateProtocol(&gFlashProtocolGuid, NULL, &gFlashProtocol);

  if (EFI_ERROR(Status)) 
      return Status; 

  BlockCount = Length/FLASH_BLOCK_SIZE;
  Remainder = Length % FLASH_BLOCK_SIZE;

  if (Remainder > 0 ) 
      BlockCount++;
  
  for(Count=0;Count<BlockCount;Count++)
  {
    Status = gFlashProtocol->Read((UINT8 *)(UINTN)((UINT32)Src + FLASH_BASE + FLASH_BLOCK_SIZE * (UINT32)Count), 
                                  (UINT32)Length, 
                                  Dest+FLASH_BLOCK_SIZE * (UINT32)Count);
    
    if(EFI_ERROR(Status))
        return Status;
  }
 
  return Status;                                                      
}

EFI_STATUS DXE_FLASH_PROGRAM(
   IN   UINTN   Dest,
   IN   UINT8   *Src,
   IN   UINTN   Length
   )
{
  EFI_STATUS   Status = EFI_SUCCESS;
  VOID         *TempBuffer;
  UINTN        Count,BlockCount; 
  UINTN        Remainder=0;
  UINTN        FlashBlockOffset;
  UINTN        i, ByteOffset = Dest%FLASH_BLOCK_SIZE;

  if (gFlashProtocol == NULL)
      Status = pBS->LocateProtocol(&gFlashProtocolGuid, NULL, &gFlashProtocol);
  
  if (EFI_ERROR(Status)) 
      return Status;
  
  BlockCount = Length/FLASH_BLOCK_SIZE;
  Remainder = Length % FLASH_BLOCK_SIZE;

  if (Remainder > 0 ) 
      BlockCount++;

  Status = pBS->AllocatePool(EfiBootServicesData, FLASH_BLOCK_SIZE, &TempBuffer);

  Status = gFlashProtocol->DeviceWriteEnable();
        
  for(Count=0;Count<BlockCount;Count++)
  {   
    FlashBlockOffset = FLASH_BASE+(Dest/FLASH_BLOCK_SIZE+Count)*FLASH_BLOCK_SIZE;
              
    //Read data from Flash to memory buffer, one block one time
    Status = gFlashProtocol->Read((UINT8*)(UINTN)FlashBlockOffset, 
                                  (UINT32)FLASH_BLOCK_SIZE, 
                                  TempBuffer);

    if(!EFI_ERROR(Status)){
        //Write data to memory buffer
        if (Count)
            ByteOffset = 0;
        
        for (i=0;i<Length;i++)
            ((UINT8*)(TempBuffer))[i+ByteOffset] = Src[i+Count*FLASH_BLOCK_SIZE]; 
    }
    else
        break;

    //Write data to flash block
    Status = gFlashProtocol->Update((UINT8*)(UINTN)FlashBlockOffset,
                                    (UINT32)FLASH_BLOCK_SIZE, 
                                    TempBuffer);

    if(EFI_ERROR(Status))
        break;
    
  }  

  Status = gFlashProtocol->DeviceWriteDisable();
  pBS->FreePool(TempBuffer);

  return Status;
}

EFI_STATUS DXE_FLASH_ERASE(
   IN   UINTN   Dest,
   IN   UINTN   Length
   )
{
  EFI_STATUS   Status = EFI_SUCCESS;
  VOID         *TempBuffer;
  UINTN        i, ByteOffset = Dest%FLASH_BLOCK_SIZE;

  Status = pBS->AllocatePool(EfiBootServicesData, Length, &TempBuffer);

  for (i=0;i<Length;i++)
      ((UINT8*)(TempBuffer))[i] = 0xFF; 
  
  DXE_FLASH_PROGRAM(Dest, TempBuffer, Length);
  pBS->FreePool(TempBuffer);

  return Status;
}

EFI_STATUS
OemDxeCreateHeader (
)
{
    EFI_STATUS      Status = EFI_SUCCESS;
    UINTN           OemDataHeaderSize = sizeof(OEM_DATA_HEADER);
    UINT8           TempBuffer[FLASH_BLOCK_SIZE];
    OEM_DATA_HEADER DefaultOemDataHeader = {
        {0x0}, 
        {0x0},
        OEM_DATA_HEADER_GUID,
        OEM_DATA_HEADER_SIGNATURE,
        OEM_DATA_REGION_SIZE,           
        OEM_DATA_REGION_REVISION,   
        0xff027fef,                     //Default Checksum     
        {0x0}, 
        {0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF, 
         0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF} 
    };
    
    Status = DXE_FLASH_READ (TempBuffer, 0, OemDataHeaderSize);
    
    if (((OEM_DATA_HEADER*)TempBuffer)->Signature != OEM_DATA_HEADER_SIGNATURE){
        
        Status = DXE_FLASH_PROGRAM (OEM_DATA_REGION_OFFSET, (UINT8*)(&DefaultOemDataHeader), OemDataHeaderSize);    
    }

    return Status;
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
OemDxeSampleEntry (
    IN EFI_HANDLE         ImageHandle,
    IN EFI_SYSTEM_TABLE   *SystemTable
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    EFI_HANDLE  DummyHandle = NULL;
    
    InitAmiLib(ImageHandle, SystemTable);


    OemDxeCreateHeader();
    
    Status = pBS->InstallMultipleProtocolInterfaces(
                  &ImageHandle,
                  &gOemDxeFlashProtocolGuid,
                  &gOemDxeFlashProtocol,
                  NULL);

    Status = pBS->LocateProtocol(&gFlashProtocolGuid, NULL, &gFlashProtocol);
    if (EFI_ERROR(Status)) return Status;
    

   
    return Status;
}
