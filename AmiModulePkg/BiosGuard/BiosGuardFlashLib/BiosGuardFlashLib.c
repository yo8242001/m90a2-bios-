//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file BiosGuardFlashLib.c
    BiosGuard Flash update routines

**/

#include <FlashPart.h>
#include "Token.h"
#include <PiSmm.h>
#include <AmiBiosGuardHeader.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/AmiBiosGuardMiscLib.h>
#include <Library/DebugLib.h>
#include <Protocol/SmmBase2.h>

typedef BOOLEAN (IDENTIFY)(
    volatile UINT8*     pBlockAddress,
    FLASH_PART          **Struct
);

FLASH_PART              *gFlashInitialized = NULL;
BIOSGUARD_PROTOCOL      *gBiosGuardInstance = NULL;
#if FLASH_VERSION < 30
extern IDENTIFY*        FlashList[];
#else
extern IDENTIFY*        gFlashList[];
#endif
EFI_SMM_SYSTEM_TABLE2   *gBiosGuardSmst = NULL;
EFI_SMM_BASE2_PROTOCOL  *gBiosGuardSmmBase2 = NULL;
UINT32                  gBiosGuardBiosStartRomAddress = 0;

extern BOOLEAN OemBGProgramsHookCommand (
    IN volatile UINT8*      pByteAddress,
    IN UINT8                *Byte,
#if FLASH_VERSION < 30
    IN OUT UINT32               *Length
#else
    IN OUT UINT32               *Length,
    IN      BOOLEAN         IsMappedAddress
#endif   
);

extern BOOLEAN OemBGEraseHookCommand (
    IN volatile UINT8*      pByteAddress,
#if FLASH_VERSION < 30
    IN OUT UINT32               Length
#else
    IN OUT UINT32               Length,
    IN      BOOLEAN         IsMappedAddress
#endif   
);

EFI_STATUS
EFIAPI
BiosGuardFlashEraseCommandEx   (
    IN volatile UINT8       *pBlockAddress,
#if FLASH_VERSION < 30
    IN UINT32               Length
#else
    IN UINT32               Length,
    IN BOOLEAN             IsMappedAddress
#endif
);

BOOLEAN
EFIAPI
BiosGuardFlashEraseCommand   (
    IN volatile UINT8          *pBlockAddress
);

BOOLEAN
EFIAPI
BiosGuardProgramCommand (
    IN volatile UINT8          *pByteAddress,
    IN UINT8                   *Byte,
#if FLASH_VERSION < 30    
    IN OUT UINT32                  *Length
#else
    IN OUT UINT32                  *Length,
    IN      BOOLEAN         IsMappedAddress
#endif
);

VOID
EFIAPI
BiosGuardReadCommand    (
    IN volatile UINT8          *pByteAddress,
    IN OUT UINT8                   *Byte,
#if FLASH_VERSION < 30    
    IN OUT UINT32                  *Length
#else
    IN OUT UINT32                  *Length,
    IN      BOOLEAN         IsMappedAddress
#endif    
);

BOOLEAN
EFIAPI
BiosGuardIsEraseCompleted   (
    IN  volatile UINT8      *pBlockAddress,
    OUT BOOLEAN             *pError,
    OUT UINTN               *pStatus
);

BOOLEAN
EFIAPI
BiosGuardProgramCompleted (
    IN volatile UINT8          *pByteAddress,
    IN UINT8                   *Byte,
    OUT UINT32                  Length,
    OUT BOOLEAN                 *pError,
    OUT UINTN                   *pStatus
);

VOID
EFIAPI
BiosGuardBlockWriteEnable(
#if FLASH_VERSION < 30    
    IN volatile UINT8                   *pBlockAddress
#else
    IN  volatile UINT8  *BlockAddress,
    IN  UINT32          Length,
    IN  BOOLEAN         IsMappedAddress
#endif    
);

VOID
EFIAPI
BiosGuardBlockWriteDisable  (
#if FLASH_VERSION < 30    
        IN volatile UINT8                   *pBlockAddress
#else
    IN  volatile UINT8  *BlockAddress,
    IN  UINT32          Length,
    IN  BOOLEAN         IsMappedAddress
#endif    
);

VOID
EFIAPI
BiosGuardDeviceWriteEnable  (
    VOID
);

VOID
EFIAPI
BiosGuardDeviceWriteDisable (
    VOID
);
#if FLASH_VERSION >29    
static BOOLEAN
EFIAPI
BiosGuardGetEraseGranularity(
    IN  OUT UINT32  **Granularity,
    IN  OUT UINT32  *NumberOfEntries
);
#endif 

VOID
EFIAPI
BiosGuardDeviceVirtualFixup (
    IN EFI_RUNTIME_SERVICES    *pRS
);

#if FLASH_VERSION >29    
extern EFI_STATUS CommonConvertSpiAddress(
    IN  volatile UINT8  *Address,
    OUT UINT32          *CnvtAddress
);
#endif
#define SECTOR_SIZE_4KB             0x1000  // Common 4kBytes sector size

#if FLASH_VERSION < 30    
FLASH_PART mBiosGuardFlash =
{
    BiosGuardReadCommand,
    BiosGuardFlashEraseCommand,
    BiosGuardFlashEraseCommandEx,
    BiosGuardProgramCommand,
    BiosGuardBlockWriteEnable,
    BiosGuardBlockWriteDisable,
    BiosGuardDeviceWriteEnable,
    BiosGuardDeviceWriteDisable,
    BiosGuardDeviceVirtualFixup,
    1,
    SECTOR_SIZE_4KB,
    NULL
};
#else
FLASH_PART mBiosGuardFlash =
{
    BiosGuardReadCommand,
    BiosGuardFlashEraseCommand,
    BiosGuardFlashEraseCommandEx,
    BiosGuardProgramCommand,
    BiosGuardBlockWriteEnable,
    BiosGuardBlockWriteDisable,
    BiosGuardDeviceWriteEnable,
    BiosGuardDeviceWriteDisable,
    BiosGuardGetEraseGranularity,
    BiosGuardDeviceVirtualFixup,
    1,
    SECTOR_SIZE_4KB,
    NULL
};
#endif
/**
    Identifies whether BiosGuardFlash library should control access to
    SPI flash part

    @param pBlockAddress Address to access flash part
    @param FlashStruc Generic interface pointer for the flash part

    @retval BOOLEAN

**/
BOOLEAN
IdentifyBiosGuardFlash (
    IN  volatile UINT8 *pBlockAddress,
    OUT FLASH_PART     **FlashStruc
)
{
    UINTN         i;
    BOOLEAN       found = FALSE;

    if (!AmiGetBiosGuard()){
        //
        // BIOS Guard is disabled or not supported
        //   	
    	DEBUG((DEBUG_INFO, "[BiosGuardFlashLib.c] BIOS Guard is disabled. \n"));       
      return FALSE;
    } else {
    	DEBUG((DEBUG_INFO, "[BiosGuardFlashLib.c] BIOS Guard is enabled. \n"));      
    }

    //
    // The IdentifyBiosGuardFlash Elink muse is the first one run.
    //
    if ( gFlashInitialized == NULL ) {
#if FLASH_VERSION < 30    
        for(i=1; !found && FlashList[i]; i++) {
            found=FlashList[i](pBlockAddress, &gFlashInitialized);
        }
#else
        for(i=1; !found && gFlashList[i]; i++) {
            found=gFlashList[i](pBlockAddress, &gFlashInitialized);
        }
#endif        
    }

    //
    // Check the gFlashList in Build\FlashElink.h
    // That if identifies the Flash part. that will update 
    // the gFlashInitialized and the return found = true.
    // So if the gFlashInitialized is Null that found also be 
    // FALSE.
    //
    // if ( gFlashInitialized == NULL ) return FALSE;

    // if(found) {
    *FlashStruc = &mBiosGuardFlash;
    // }

    return TRUE;
}

/**
    Verifies whether BiosGuard library has been initialized or not

    @param VOID

    @retval BOOLEAN

**/
BOOLEAN
IsBiosGuardFlashInitialized()
{    
    EFI_GUID        SmmBiosGuardProtocolGuid = SMMBIOSGUARD_PROTOCOL_GUID;
    if (gBiosGuardSmst == NULL) return FALSE;
    
    if( gBiosGuardInstance == NULL ) { 
        gBiosGuardSmst->SmmLocateProtocol (&SmmBiosGuardProtocolGuid, NULL,  (VOID **)&gBiosGuardInstance);
    }
    
    if( gBiosGuardInstance != NULL ) {
        return TRUE;
    }

    gBiosGuardInstance = NULL;
    return FALSE;
}

/**
    Erases SPI via BiosGuard library

    @param BlockAddress Block that need to be erased
    @param Length Number of bytes that need to be erased
    @param IsMappedAddress Input param BlockAddress is mapping address or not

    @retval VOID

**/
EFI_STATUS
EFIAPI
BiosGuardFlashEraseCommandEx   (
    IN volatile UINT8*      pBlockAddress,
#if FLASH_VERSION < 30    
    IN UINT32               Length
#else
    IN UINT32               Length,
    IN  BOOLEAN             IsMappedAddress
#endif    
)
{
    EFI_STATUS Status;
#if FLASH_VERSION >29        
    volatile UINTN  SectorAddr;
    volatile UINT32 FlashOffset;

    SectorAddr = (UINTN)pBlockAddress;
#endif
    BOOLEAN BiosGuardInterface = TRUE;

#if FLASH_VERSION < 30
    BiosGuardInterface = OemBGEraseHookCommand(pBlockAddress,Length);
#else
    BiosGuardInterface = OemBGEraseHookCommand(pBlockAddress,Length,IsMappedAddress);
#endif

    if(IsBiosGuardFlashInitialized() && BiosGuardInterface) {        
#if BIOS_GUARD_DEBUG_MODE	    
    	DEBUG((DEBUG_INFO, "[BiosGuardFlashLib.c] BiosGuardFlashEraseCommand = %lX \n", (UINTN)(pBlockAddress - BIOS_GUARD_FLASH_START_ADDRESS + gBiosGuardBiosStartRomAddress)));    
#endif        
#if FLASH_VERSION < 30
        gBiosGuardInstance->Erase( gBiosGuardInstance, (UINTN)(pBlockAddress - BIOS_GUARD_FLASH_START_ADDRESS + gBiosGuardBiosStartRomAddress) );
#else
        if( IsMappedAddress == TRUE )
        {
            if( EFI_ERROR(CommonConvertSpiAddress( (volatile UINT8*)SectorAddr, (UINT32*)(&FlashOffset) )) )
                return EFI_INVALID_PARAMETER;
        }
        else
            FlashOffset = (UINT32)SectorAddr;
        DEBUG((DEBUG_INFO, "[BiosGuardFlashLib.c] BiosGuardFlashEraseCommand = %lX \n", (UINTN)(FlashOffset)));    
        gBiosGuardInstance->Erase( gBiosGuardInstance, (UINTN)(FlashOffset) );
#endif
    //    if(((*(UINT8 *)(UINTN)0xFED1F890) & BIT4))
    //    {
    //        (*(UINT16 *)(UINTN)0xFED1F804)|= BIT2;
    //    }

        Status = gBiosGuardInstance->Execute( gBiosGuardInstance, FALSE );
        if( EFI_ERROR(Status) ) {
#if BIOS_GUARD_DEBUG_MODE
            DEBUG((DEBUG_INFO, "[BiosGuardFlashLib.c] BiosGuardFlashEraseCommand RETRY. \n"));           
#endif
#if FLASH_VERSION < 30
            gBiosGuardInstance->Erase( gBiosGuardInstance, (UINTN)(pBlockAddress - BIOS_GUARD_FLASH_START_ADDRESS + gBiosGuardBiosStartRomAddress) );
#else
            gBiosGuardInstance->Erase( gBiosGuardInstance, (UINTN)(FlashOffset) );
#endif

            Status = gBiosGuardInstance->Execute( gBiosGuardInstance, FALSE );
            ASSERT_EFI_ERROR (Status);
        }
    } else {
#if BIOS_GUARD_DEBUG_MODE
    	DEBUG((DEBUG_INFO, "[BiosGuardFlashLib.c] Non-BiosGuardFlashEraseCommand. \n"));      
#endif        
        if ( gFlashInitialized == NULL) return EFI_NOT_READY;
#if FLASH_VERSION < 30
        Status = gFlashInitialized->FlashEraseCommandEx(pBlockAddress, Length);
#else
        Status = gFlashInitialized->FlashEraseCommandEx(pBlockAddress, Length, TRUE);
#endif
    }
    return Status;
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------
// Procedure:   BiosGuardFlashEraseCommand
//
// Description: Erases SPI via BiosGuard library
//
// Input:   IN volatile UINT8*      pBlockAddress
//
// Output:  VOID
//
// Returns: VOID
//
//----------------------------------------------------------------------
//<AMI_PHDR_END>
BOOLEAN
EFIAPI
BiosGuardFlashEraseCommand   (
    IN volatile UINT8*      pBlockAddress
)
{
#if FLASH_VERSION < 30
    return (EFI_ERROR(BiosGuardFlashEraseCommandEx(\
                        pBlockAddress, FlashBlockSize))) ? FALSE : TRUE;
#else
    return (EFI_ERROR(BiosGuardFlashEraseCommandEx( pBlockAddress, mBiosGuardFlash.FlashSectorSize, TRUE ))) ? FALSE : TRUE;
#endif
}


/**
    Checks whether BiosGuard erase command was completed

    @param pBlockAddress Address to access flash part
    @param pError 
    @param pStatus 

    @retval BOOLEAN

**/
BOOLEAN
EFIAPI
BiosGuardIsEraseCompleted (
    IN  volatile UINT8          *pBlockAddress,
    OUT BOOLEAN                 *pError,
    OUT UINTN                   *pStatus
)
{
    UINT32                      dNumBytes;
    
#if BIOS_GUARD_DEBUG_MODE
    DEBUG((DEBUG_INFO, "[BiosGuardFlashLib.c] BiosGuardIsEraseCompleted. \n")); 
#endif

    for ( dNumBytes = 0; dNumBytes < SECTOR_SIZE_4KB; dNumBytes++ ) {
        if ( *(volatile UINT8*)( pBlockAddress + dNumBytes ) != 0xFF ) {
            if ( pError ) *pError = TRUE;
            if ( pStatus ) *pStatus = EFI_DEVICE_ERROR;
            return FALSE;
        }
    }
    if ( pError ) *pError = FALSE;
    if ( pStatus ) *pStatus = EFI_SUCCESS;
    return TRUE;
}

/**
    Programs SPI part via BiosGuard library

    @param pByteAddress
        Byte
        Length

    @retval VOID

**/
BOOLEAN
EFIAPI
BiosGuardProgramCommand (
    IN volatile UINT8*      pByteAddress,
    IN UINT8                *Byte,
#if FLASH_VERSION < 30
    IN OUT UINT32               *Length
#else
    IN OUT UINT32               *Length,
    IN      BOOLEAN         IsMappedAddress
#endif   
)
{
    EFI_STATUS Status;
#if FLASH_VERSION > 29
    UINT32  FlashOffset;
#endif 
    BOOLEAN BiosGuardInterface = TRUE;

#if FLASH_VERSION < 30
    BiosGuardInterface = OemBGProgramsHookCommand(pByteAddress,Byte,Length);
#else
    BiosGuardInterface = OemBGProgramsHookCommand(pByteAddress,Byte,Length,IsMappedAddress);
#endif

    if(IsBiosGuardFlashInitialized() && BiosGuardInterface) {        
#if BIOS_GUARD_DEBUG_MODE	    
    	DEBUG((DEBUG_INFO, "[BiosGuardFlashLib.c] BiosGuardProgramCommand = %lX \n", (UINTN)(pByteAddress - BIOS_GUARD_FLASH_START_ADDRESS + gBiosGuardBiosStartRomAddress)));
#endif        
#if FLASH_VERSION < 30
        gBiosGuardInstance->Write(gBiosGuardInstance,
                                 (UINTN)(pByteAddress - BIOS_GUARD_FLASH_START_ADDRESS + gBiosGuardBiosStartRomAddress),
                                 *Length, Byte);
#else
        if( IsMappedAddress == TRUE )
        {
            if( EFI_ERROR(CommonConvertSpiAddress( pByteAddress, &FlashOffset )) )
                return FALSE;
        }
        else
            FlashOffset = (UINT32)(UINTN)pByteAddress;
        DEBUG((DEBUG_INFO, "[BiosGuardFlashLib.c] BiosGuardProgramCommand = %lX \n", (UINTN)(FlashOffset)));       
        gBiosGuardInstance->Write(gBiosGuardInstance,
                                 (UINTN)(FlashOffset),
                                 *Length, Byte);
#endif
     //   if(((*(UINT8 *)(UINTN)0xFED1F890) & BIT4))
     //   {
     //       (*(UINT16 *)(UINTN)0xFED1F804)|= BIT2;
     //   }

        Status = gBiosGuardInstance->Execute(gBiosGuardInstance, FALSE);
        if( EFI_ERROR(Status) ) {
#if BIOS_GUARD_DEBUG_MODE        	
            DEBUG((DEBUG_INFO, "[BiosGuardFlashLib.c] BiosGuardProgramCommand RETRY. \n"));          
#endif            
#if FLASH_VERSION < 30
            gBiosGuardInstance->Write(gBiosGuardInstance,
                                     (UINTN)(pByteAddress - BIOS_GUARD_FLASH_START_ADDRESS + gBiosGuardBiosStartRomAddress),
                                     *Length, Byte);
#else
            gBiosGuardInstance->Write(gBiosGuardInstance,
                                     (UINTN)(FlashOffset),
                                     *Length, Byte);
#endif
            Status = gBiosGuardInstance->Execute(gBiosGuardInstance, FALSE);
            ASSERT_EFI_ERROR (Status);
            if (EFI_ERROR(Status)) return FALSE;
        }

        *Length = 0;
    } else {
#if BIOS_GUARD_DEBUG_MODE	    
    	DEBUG((DEBUG_INFO, "[BiosGuardFlashLib.c] Non-BiosGuardProgramCommand. \n"));    
#endif        
        if ( gFlashInitialized == NULL) return FALSE;
#if FLASH_VERSION < 30
        return gFlashInitialized->FlashProgramCommand(pByteAddress, Byte, Length);
#else        
        return gFlashInitialized->FlashProgramCommand(pByteAddress, Byte, Length, IsMappedAddress);
#endif
    }
    return TRUE;
}

/**
    Reads the SPI flash part via BiosGuard library

    @param pBlockAddress Address to access flash part
    @param Byte pointer to data to write to the flash part
    @param Length The total amount of data that Byte points to

    @retval VOID

**/
VOID
EFIAPI
BiosGuardReadCommand    (
    IN volatile UINT8          *pByteAddress,
    IN OUT UINT8                   *Byte,
#if FLASH_VERSION < 30
    IN OUT UINT32                  *Length
#else
    IN OUT UINT32                  *Length,
    IN      BOOLEAN         IsMappedAddress
#endif
)
{
#if FLASH_VERSION < 30    
    UINT32              dNumBytes = 0;

    for ( dNumBytes = 0; dNumBytes < *Length ; dNumBytes++ )
        *( Byte + dNumBytes ) = *(UINT8*)((UINTN)pByteAddress + dNumBytes );

    *Length = 0;
#else
    gFlashInitialized->FlashReadCommand( pByteAddress, Byte, Length, IsMappedAddress);
#endif
    return;
}

/**
    Checks whether BiosGuard Flash program was completed


    @param pBlockAddress Address to access flash part
    @param Byte values previously written to the Flash Device
    @param Length The amount of data that needs to be checked
    @param pError Boolean that tells if fatal error occured
    @param pStatus Status of the erase command

    @retval TRUE Program completed, check pError for fatal error
    @retval FALSE programming in progress

**/
BOOLEAN
EFIAPI
BiosGuardProgramCompleted (
    IN  volatile UINT8*     pByteAddress,
    IN  UINT8               *Byte,
    IN  UINT32              Length,
    OUT BOOLEAN             *pError,
    OUT UINTN               *pStatus
)
{
    UINT32                      dNumBytes;
    UINT8                       bByte;

#if BIOS_GUARD_DEBUG_MODE
    DEBUG((DEBUG_INFO, "[BiosGuardFlashLib.c] BiosGuardProgramCompleted. \n"));   
#endif    

    for ( dNumBytes = 0; dNumBytes < Length; dNumBytes++ ) {
        bByte = * ( Byte + dNumBytes );
        if ( bByte != *(volatile UINT8*)( pByteAddress + dNumBytes ) ) {
            if ( pError ) *pError = TRUE;
            if ( pStatus ) *pStatus = EFI_DEVICE_ERROR;
            return FALSE;
        }
    }
    if ( pError ) *pError = FALSE;
    if ( pStatus ) *pStatus = EFI_SUCCESS;
    return TRUE;
}

/**
    This function chooses the correct flash part to call and
    then enables write operations(erase/programming) for a specific block

    @param BlockAddress Location where the block register to be set
    @param Length Length Length to access flash part
    @param IsMappedAddress Input param BlockAddress is mapping address or not

    @retval VOID

**/
VOID
EFIAPI
BiosGuardBlockWriteEnable(
#if FLASH_VERSION < 30    
    IN volatile UINT8      *pBlockAddress
#else    
    IN  volatile UINT8  *BlockAddress,
    IN  UINT32          Length,
    IN  BOOLEAN         IsMappedAddress
#endif
)
{
    if (IsBiosGuardFlashInitialized())return;
    if ( gFlashInitialized == NULL)return;
#if FLASH_VERSION < 30   
    gFlashInitialized->FlashBlockWriteEnable(pBlockAddress);
#else
    gFlashInitialized->FlashBlockWriteEnable(BlockAddress,Length,IsMappedAddress);
#endif
}

/**
    This function chooses the correct flash part to call and
    then disables write operations(erase/programming) for a specific
    block

    @param BlockAddress Location where the block register to be set
    @param Length Length Length to access flash part
    @param IsMappedAddress Input param BlockAddress is mapping address or not

    @retval VOID

**/
VOID
EFIAPI
BiosGuardBlockWriteDisable (
#if FLASH_VERSION < 30    
    IN volatile UINT8      *pBlockAddress
#else
    IN  volatile UINT8  *BlockAddress,
    IN  UINT32          Length,
    IN  BOOLEAN         IsMappedAddress
#endif
)
{
    if (IsBiosGuardFlashInitialized())return;
    if ( gFlashInitialized == NULL)return;
#if FLASH_VERSION < 30    
    gFlashInitialized->FlashBlockWriteDisable(pBlockAddress);
#else
    gFlashInitialized->FlashBlockWriteDisable(BlockAddress,Length,IsMappedAddress);
#endif
}

/**
    This function chooses the correct flash part to call and
    then enables write operation for a flash device

    @param VOID

    @retval VOID

**/
VOID
EFIAPI
BiosGuardDeviceWriteEnable (VOID)
{
    if (IsBiosGuardFlashInitialized())return;
    if ( gFlashInitialized == NULL)return;
    gFlashInitialized->FlashDeviceWriteEnable();
}

/**
    This function chooses the correct flash part to call and
    then disables write operation for a flash device

    @param VOID

    @retval VOID

    @retval VOID

**/
VOID
EFIAPI
BiosGuardDeviceWriteDisable(VOID)
{
    if (IsBiosGuardFlashInitialized())return;
    if ( gFlashInitialized == NULL)return;
    gFlashInitialized->FlashDeviceWriteDisable();
}
#if FLASH_VERSION >29    
/**
    This function returns PCH's erase granularity. It returns 4K granularity by
    default, and detect VSCC value's 64K erase supported bit.

    @param Granularity Pointer to supported granularity array
    @param NumberOfEntries Granularity array entries
**/
static BOOLEAN
EFIAPI
BiosGuardGetEraseGranularity(
    IN  OUT UINT32  **Granularity,
    IN  OUT UINT32  *NumberOfEntries
)
{
    return gFlashInitialized->FlashGetEraseGranularity(Granularity,NumberOfEntries);
}
#endif

/**
    Fixup global data for for a virtual address space.
    This routine must be called by the library consumer in the
    EVT_SIGNAL_VIRTUAL_ADDRESS_CHANGE event handler

    @param pRS pointer to the Runtime Services Table

    @retval VOID

    @retval VOID

**/
VOID
EFIAPI
BiosGuardDeviceVirtualFixup   (
    IN EFI_RUNTIME_SERVICES *RS
)
{
    return;	
}

/** 
    This Lib function will be constructor for update the gBiosGuardBiosStartRomAddress.

    @param ImageHandle
    @param SystemTable

    @retval EFI_STATUS
**/
EFI_STATUS
EFIAPI
BiosGuardFlashLibConstructor (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  )
{
    EFI_STATUS         Status;

#if BIOS_GUARD_DEBUG_MODE    
        DEBUG((DEBUG_INFO, "[BiosGuardFlashLib.c] BiosGuardFlashLibConstructor Start\n"));
#endif        
        
    if (!AmiGetBiosGuard()){
        //
        // BIOS Guard is disabled or not supported
        //
#if BIOS_GUARD_DEBUG_MODE	              
        DEBUG((DEBUG_INFO, "[BiosGuardFlashLib.c - BiosGuardFlashLibConstructor] BIOS Guard  is disabled. \n"));
#endif        
        return EFI_SUCCESS;
    }
    
    if ( gBiosGuardSmst == NULL ) {
        if( gBiosGuardSmmBase2 == NULL ) {
            Status = gBS->LocateProtocol( &gEfiSmmBase2ProtocolGuid, NULL, (VOID **)&gBiosGuardSmmBase2 );
            if ( EFI_ERROR(Status) ) return EFI_SUCCESS;            
        }
    
        gBiosGuardSmmBase2->GetSmstLocation (gBiosGuardSmmBase2, &gBiosGuardSmst);
        
        gBiosGuardBiosStartRomAddress = AmiPassBiosGuardSerivceOffsetAddr();
    }

    return EFI_SUCCESS;
}
