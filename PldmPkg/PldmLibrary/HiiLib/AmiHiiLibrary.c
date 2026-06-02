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

/** @file AmiHiiLibrary.c
	Defined HiiLibrary related functions used by Pldm Library
**/

//---------------------------------------------------------------------------

//#include "Tiano.h"
//#include "EfiDriverLib.h"
#include "AMIHIILibrary.h"
#include "CRC32.h"

extern UINT64 gHiiDataSize;
//----------------------------------------------------------------------------
static BOOLEAN gUEFI_21_Supported = TRUE;
static BOOLEAN gHIIProtocolsInitialized = FALSE;
//----------------------------------------------------------------------------
//extern EFI_STATUS InitializeUEFI20Protocols();
extern EFI_STATUS InitializeUEFI21Protocols();
//extern EFI_STATUS RetrieveUEFI20HIIData(UINT8 **HIIData, UINTN *DataSize);
extern EFI_STATUS RetrieveUEFI21HIIData(UINT8 **HIIData, UINTN *DataSize);
//extern EFI_STATUS GetIFRPackageFromUEFI20HII(UINT8 *HIIData, UINTN HIISize, UINT8 **IFRData, UINTN *IFRSize);
extern EFI_STATUS GetIFRPackageFromUEFI21HII(UINT8 *HIIData, UINTN HIISize, UINT8 **IFRData, UINTN *IFRSize);
//----------------------------------------------------------------------------

extern EFI_BOOT_SERVICES *gBS;

/**
    Initialize EDK Driver LIB
     
    @param EFI_HANDLE ImageHandle
	@param IN EFI_SYSTEM_TABLE *SystemTable

    @retval EFI_STATUS
     
**/
/*EFI_STATUS InitializeDriverLIB( EFI_HANDLE ImageHandle, IN EFI_SYSTEM_TABLE *SystemTable )
{
  return EfiInitializeDriverLib(ImageHandle, SystemTable);
}*/

/**
    Initialize HII protocol if gHIIProtocolsInitialized is not set.
    This function initializes either UEFI 2.1or UEFI 2.0 protocol
    depending on the system and sets gUEFI_21_Supported flag.
     
    @param VOID

    @retval EFI_STATUS
     
**/
EFI_STATUS _InitializeHIIProtocol()
{
  EFI_STATUS Status = EFI_SUCCESS;

  if( gHIIProtocolsInitialized )
  {
    goto DONE;
  }

  Status = InitializeUEFI21Protocols( );
  if( EFI_ERROR( Status ) )
  {
    /*Status = InitializeUEFI20Protocols( );
    if( EFI_ERROR( Status ) )
    {
      // Display Appropriate Error to User
      goto DONE;
    }*/
    gUEFI_21_Supported = FALSE;
  }
  gHIIProtocolsInitialized = TRUE;

DONE:
  return Status;
}

/**
	Retrieve IFR forms buffer from the HII database
     
    @param VOID

    @retval EFI_STATUS
     
**/

EFI_STATUS _GetIFRPackageFromHII(UINT8 *HIIData, UINTN HIISize, UINT8 **IFRData, UINTN *IFRSize)
{
  EFI_STATUS Status = EFI_SUCCESS;

  if( gUEFI_21_Supported )
  {
    Status = GetIFRPackageFromUEFI21HII( HIIData, HIISize, IFRData, IFRSize );
  }else
  {
    //Status = GetIFRPackageFromUEFI20HII( HIIData, HIISize, IFRData, IFRSize );
  }

  return Status;
}

/**
	Retrive the HII Database and its CRC32
     
    @param OUT UINT8 **HiiData - HII DB Buffer
	@param OUT UINTN *DataSize - HII DB Size
	@param OUT UINT32 *CRC32 - HII DB CRC32
	

    @retval EFI_STATUS
     
**/
EFI_STATUS AMI_RetrieveHIIData(UINT8 **HiiData, UINTN *DataSize, UINT32 *CRC32)
{
    EFI_STATUS Status = EFI_SUCCESS;
    
    Status = _InitializeHIIProtocol();
    if( EFI_ERROR ( Status ) )
    {
        goto DONE;
    }
    
    if( gUEFI_21_Supported )
    {
        Status = RetrieveUEFI21HIIData( HiiData, DataSize );
    }else
    {
    //Status = RetrieveUEFI20HIIData( HiiData, DataSize );
    }
    if( EFI_ERROR ( Status ) )
    {
        goto DONE;
    }
    gHiiDataSize = (UINT64)*DataSize;
    CalculateCRC_32( *HiiData, ( UINT32 )*DataSize, ( UINT32 * )CRC32 );
    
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