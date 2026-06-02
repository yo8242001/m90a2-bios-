//*****************************************************************
//*****************************************************************
//**                                                             **
//**        (C)Copyright 1985-2019, American Megatrends, Inc.    **
//**                                                             **
//**                       All Rights Reserved.                  **
//**                                                             **
//**    5555 Oakbrook Pkwy, Building 200,Norcross, Georgia 30093 **
//**                                                             **
//**                       Phone (770)-246-8600                  **
//**                                                             **
//*****************************************************************
//*****************************************************************

/** @file uefi21src.c
	Defined HiiServices related functions used by Pldm Library

**/

//---------------------------------------------------------------------------

//#include "Tiano.h"
//#include "EfiDriverLib.h"
//#include "EfiHii.h"

#include "Efi.h"
#include "Protocol/HiiDatabase.h"
#include "Library/UefiHiiServicesLib.h"
#include "Library/MemoryAllocationLib.h"
//----------------------------------------------------------------------------
EFI_HII_DATABASE_PROTOCOL *gHiiDatabaseProtocol = NULL;
//EFI_GUID gEfiHiiDatabaseProtocolGuid = EFI_HII_DATABASE_PROTOCOL_GUID;

extern EFI_BOOT_SERVICES *gBS;

//extern UINT8 *HiiBuffer;
//----------------------------------------------------------------------------

/**
	UEFI 2.1 Hii Database Initialization
     
    @param VOID

    @retval EFI_STATUS
     
**/
EFI_STATUS InitializeUEFI21Protocols()
{
  return gBS->LocateProtocol(&gEfiHiiDatabaseProtocolGuid, NULL, &gHiiDatabaseProtocol);
}

/**
	Retrive UEFI 2.1 Hii Database
     
    @param OUT UINT8 **HIIData - HII DB buffer
	@param OUT UINTN *DataSize - HII DB size

    @retval EFI_STATUS
     
**/
EFI_STATUS RetrieveUEFI21HIIData(UINT8 **HIIData, UINTN *DataSize)
{
  EFI_STATUS Status = EFI_SUCCESS;
  EFI_HII_HANDLE Handle = NULL;

  UINT8 *Buffer = NULL;
  UINTN BufferLength = 0;

  Status = gHiiDatabaseProtocol->ExportPackageLists( gHiiDatabaseProtocol, Handle, &BufferLength,
					                                  ( EFI_HII_PACKAGE_LIST_HEADER *)Buffer );
  if( EFI_ERROR ( Status ) )
  {
    if( Status == EFI_BUFFER_TOO_SMALL)
    {
      //Buffer = ( UINT8 * )EfiLibAllocateZeroPool( BufferLength * sizeof( UINT8 ));
      Buffer = ( UINT8 * )AllocateZeroPool( BufferLength * sizeof(UINT8));
      if( Buffer == NULL)
      {
        Status = EFI_OUT_OF_RESOURCES;
        goto DONE;
      }

      Status = gHiiDatabaseProtocol->ExportPackageLists( gHiiDatabaseProtocol, Handle, &BufferLength,
                                                ( EFI_HII_PACKAGE_LIST_HEADER * )Buffer );
    }
    if( EFI_ERROR( Status ) )
    {
      goto DONE;
    }
  }

  *HIIData = Buffer;
//  HiiBuffer = Buffer;
  *DataSize = BufferLength;

DONE:
  return Status;
}

/**
	Retrive IFR Packages from HII Database buffer
     
    @param IN UINT8 *HIIData - HII DB buffer
	@param IN UINTN HIISize - HII DB size
	@param OUT UINT8 **IFRData - HII DB buffer
	@param OUT UINTN *IFRSize - HII DB size
	

    @retval EFI_STATUS
     
**/
EFI_STATUS GetIFRPackageFromUEFI21HII(UINT8 *HIIData, UINTN HIISize, UINT8 **IFRData, UINTN *IFRSize)
{
  EFI_STATUS Status = EFI_SUCCESS;
  EFI_HII_PACKAGE_LIST_HEADER *PackageListHdr = NULL;
  EFI_HII_PACKAGE_HEADER *PackageHdr = NULL;

  UINT32 Offset = 0;
  UINT32 IFRDataSize = 0;
  // Allocate IFR Buffer
  UINT8 *IFRBuffer = ( UINT8 * )AllocateZeroPool( HIISize * sizeof( UINT8 ));
  UINT8 *BufPtr = IFRBuffer;

  if( IFRBuffer == NULL )
  {
    Status = EFI_OUT_OF_RESOURCES;
    goto DONE;
  }

  do
  {
    UINT32 PkgListOffset = 0;

    PackageListHdr = ( EFI_HII_PACKAGE_LIST_HEADER * )( HIIData + Offset );
    PkgListOffset += sizeof( EFI_HII_PACKAGE_LIST_HEADER );
    do
    {
      PackageHdr = ( EFI_HII_PACKAGE_HEADER * )( HIIData + PkgListOffset );
      if( PackageHdr->Type == EFI_HII_PACKAGE_FORMS )
      {
    	  gBS->CopyMem( BufPtr, PackageHdr, PackageHdr->Length);
        BufPtr += PackageHdr->Length;
        IFRDataSize += PackageHdr->Length;
      }
      PkgListOffset += PackageHdr->Length;
    }while( PkgListOffset < PackageListHdr->PackageLength );
    Offset += PackageListHdr->PackageLength;
  }while( Offset < HIISize );

  *IFRData = IFRBuffer;
  *IFRSize = IFRDataSize;

DONE:
  return Status;
}

//*****************************************************************
//*****************************************************************
//**                                                             **
//**        (C)Copyright 1985-2019, American Megatrends, Inc.    **
//**                                                             **
//**                       All Rights Reserved.                  **
//**                                                             **
//**    5555 Oakbrook Pkwy, Building 200,Norcross, Georgia 30093 **
//**                                                             **
//**                       Phone (770)-246-8600                  **
//**                                                             **
//*****************************************************************
//*****************************************************************