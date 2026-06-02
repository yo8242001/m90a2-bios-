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
// Name:	OemPeiSample.c
//
// Description:
// 
//<AMI_FHDR_END>
//**********************************************************************
#include <token.h>
#include <AmiPeiLib.h>
#include <AmiCspLib.h>
#include <AmiLib.h>
#include <Library/PeiServicesLib.h>
#include <Ppi/ReadOnlyVariable2.h>
#include <Setup.h>
#include <OemProtocol.h>
#include <Flash.h>
#include <Library/AmiFlashLib.h>

EFI_GUID gOemPeiFlashPpiGuid 	= OEM_PEI_FLASH_PPI_GUID;
EFI_PEI_SERVICES     **gPeiServices;
static BOOLEAN IsFirstBoot = TRUE;

//<AMI_PHDR_START>
EFI_STATUS
OemPeiFlashRead (     
        IN   UINT8   *Dest,
        IN   UINTN   Src,
        IN   UINTN   Length
)
{
    BOOLEAN             Result;

    Result = FlashRead((VOID*)(FLASH_BASE+Src), Dest, Length);

    return (Result)? EFI_SUCCESS: EFI_DEVICE_ERROR;
}

EFI_STATUS 
OemPeiFlashProgram (      
   IN   UINTN   Dest,
   IN   UINT8   *Src,
   IN   UINTN   Length
)
{
    UINT8               TempBuffer[FLASH_BLOCK_SIZE];
    UINTN               Count,BlockCount; 
    UINTN               Remainder=0;
    UINTN               FlashBlockOffset;
    UINTN               i, ByteOffset = Dest%FLASH_BLOCK_SIZE;
    UINT8               SpiCommandSize = 0x40;                    //64KB
    BOOLEAN             Result;

    BlockCount = Length/FLASH_BLOCK_SIZE;
    Remainder = Length % FLASH_BLOCK_SIZE;

    if (Remainder > 0 ) 
        BlockCount++;


            
    FlashDeviceWriteEnable();
	
    for(Count=0;Count<BlockCount;Count++)
    {   
      FlashBlockOffset = FLASH_BASE+(Dest/FLASH_BLOCK_SIZE+Count)*FLASH_BLOCK_SIZE;
                  
      //Read data from Flash to memory buffer, one block one time
      Result = FlashRead((VOID*)FlashBlockOffset, TempBuffer, FLASH_BLOCK_SIZE);
      

      if (Count)
           ByteOffset = 0;
            
      for (i=0;i<Length;i++)
           TempBuffer[i+ByteOffset] = Src[i+Count*FLASH_BLOCK_SIZE]; 

      FlashDeviceWriteEnable();
      FlashBlockWriteEnable((VOID*)FlashBlockOffset);

      FlashEraseBlock((VOID*)FlashBlockOffset);
      
      //Write data to flash block
      for (i=0;i<FLASH_BLOCK_SIZE;i+=SpiCommandSize)
          Result = FlashProgram((VOID*)(FlashBlockOffset+i), TempBuffer+i, SpiCommandSize);
      
      FlashBlockWriteDisable((VOID*)FlashBlockOffset);


        
    }  
    FlashDeviceWriteDisable();

    return (Result)? EFI_SUCCESS: EFI_DEVICE_ERROR;
    
}

EFI_STATUS 
OemPeiFlashErase (   
        IN   UINTN   Dest,
        IN   UINTN   Length
)
{
    EFI_STATUS   Status = EFI_SUCCESS;
    UINT8        TempBuffer[FLASH_BLOCK_SIZE];
    UINTN        i;
    

    for (i=0;i<Length;i++)
        TempBuffer[i] = 0xFF; 
    
    
    Status = OemPeiFlashProgram(Dest, TempBuffer, Length);


    return Status;
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:   OemPeiInitHeader
//
// Description: Create header for OEM data region 
//              
// Input:       
//
// Output:              
//----------------------------------------------------------------------------
EFI_STATUS
OemPeiCreateHeader (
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
    
    Status = OemPeiFlashRead (TempBuffer, 0, OemDataHeaderSize);

    
    if (((OEM_DATA_HEADER*)TempBuffer)->Signature != OEM_DATA_HEADER_SIGNATURE){
        
        Status = OemPeiFlashProgram (OEM_DATA_REGION_OFFSET, (UINT8*)(&DefaultOemDataHeader), OemDataHeaderSize);    
    }

    return Status;
}




OEM_PEI_FLASH_PPI gOemPeiFlashPpi = 	{
                                        OemPeiFlashRead,
                                        OemPeiFlashProgram,
                                        OemPeiFlashErase
									};

EFI_PEI_PPI_DESCRIPTOR OemPeiFlashPpiDesc =
{
    EFI_PEI_PPI_DESCRIPTOR_PPI | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST,
    &gOemPeiFlashPpiGuid, &gOemPeiFlashPpi 
};

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:   OemPeiSampleEntry
//
// Description: 
//              
// Input:       
//
// Output:              
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS
OemPeiSampleEntry (
    IN EFI_FFS_FILE_HEADER        *FfsHeader,
    IN CONST EFI_PEI_SERVICES     **PeiServices
)
{
    EFI_STATUS      Status;

    gPeiServices = PeiServices;
	
    OemPeiCreateHeader();

	Status = PeiServicesInstallPpi (&OemPeiFlashPpiDesc);
    if(EFI_ERROR(Status))
        return Status;


    return Status;
}


