#include "EcRegionAccessDxeInc.h"

#undef DEBUG
#define DEBUG(Arg) DebugPrint Arg
#undef DEBUG_VERBOSE
#define DEBUG_VERBOSE 0xFFFFFFFF
#undef DEBUG_ERROR
#define DEBUG_ERROR 0xFFFFFFFF
#undef DEBUG_WARN
#define DEBUG_WARN 0xFFFFFFFF

BOOLEAN
EcRegionAvailable(
    OUT UINT32  *Base,
    OUT UINT32  *Length
)
{
    EFI_STATUS  Status;
    UINTN       EcBase;
    UINTN       EcLimit;

    Status = GetFlashRegion( FlashRegionEc, &EcBase, &EcLimit );
    if( EFI_ERROR(Status) )
        return FALSE;

    *Base = (UINT32)EcBase;
    *Length = (UINT32)((EcLimit - EcBase) + 1);

    return TRUE;
}

EFI_STATUS
EFIAPI
EcRegionRead(
    IN  EC_REGION_ACCESS_PROTOCOL   *This,
    IN  UINT32                      Length,
    IN  VOID                        *Buffer
)
{
    EFI_STATUS  Status;
    UINTN       Index, Index_1;
    UINT8       *BufferTemp;
    UINT8       BufferValue;
    
    DEBUG (( -1 , "EcRegionRead() Length = %x,\n" , Length )) ;
    Status = FlashRegionOperation(
                FlashRegionEc,
                FlashRegionRead,
                0,
                Length,
                (UINT8*)Buffer );    
    BufferTemp = (UINT8 *) Buffer;
    for (Index = 0;Index < 0x40; Index ++){        
        BufferValue = *BufferTemp;
        Index_1 = Index%16;
        if(Index_1 == 0)    DEBUG (( -1 , "\nIndex[%x]:\n" , Index)) ;
        DEBUG (( -1 , "%2x," ,BufferValue )) ;
        BufferTemp++;
    }
    DEBUG (( -1 , "\n")) ;

    return Status;
}

EFI_STATUS
EFIAPI
EcRegionWrite(
    IN  EC_REGION_ACCESS_PROTOCOL   *This,
    IN  UINT32                      Length,
    IN  VOID                        *Buffer
)
{
    EFI_STATUS  Status;

    DEBUG (( -1 , "EcRegionWrite() Start\n")) ;
    Status = FlashRegionOperation(
                FlashRegionEc,
                FlashRegionWrite,
                0,
                Length,
                (UINT8*)Buffer );

    DEBUG (( -1 , "EcRegionWrite() return = %d\n", Status)) ;
    return Status;
}

EFI_STATUS
EFIAPI
EcRegionErase(
    IN  EC_REGION_ACCESS_PROTOCOL   *This,
    IN  UINT32                      Length
)
{
    EFI_STATUS  Status;
    DEBUG (( -1 , "EcRegionErase() Start\n")) ;
    Status = FlashRegionOperation(
                FlashRegionEc,
                FlashRegionErase,
                0,
                Length,
                NULL );
    DEBUG (( -1 , "EcRegionErase() return = %d\n", Status)) ;
    return Status;
}

VOID*
PrepareEcRegionAccess(
    IN  VOID
)
{
    UINT32                      EcBase;
    UINT32                      EcLength;
    EC_REGION_ACCESS_PROTOCOL   *EcRegionAccess;

    if( EcRegionAvailable( &EcBase, &EcLength ) == FALSE )
        return NULL;

    EcRegionAccess = (EC_REGION_ACCESS_PROTOCOL*)AllocateZeroPool( sizeof(EC_REGION_ACCESS_PROTOCOL) );
    if( EcRegionAccess == NULL )
        return NULL;

    EcRegionAccess->Version = EC_REGION_ACCESS_VER;
    EcRegionAccess->EcRegionLength = EcLength;
    EcRegionAccess->Read = EcRegionRead;
    EcRegionAccess->Write = EcRegionWrite;
    EcRegionAccess->Erase = EcRegionErase;

    return (VOID*)EcRegionAccess;
}
