//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file

SetCachedVariable main file

**/

#include "SetCachedVariable.h"

static EFI_GUID gCacheVariableHobGuid = CACHE_VARIABLE_HOB_GUID;

VOID            *gEfiVariableWriteArchNotifyReg;

/**
    After gEfiVariableWriteArchProtocolGuid is installed, set the cached Setup variable

    @param Event The Event that is being processed
    @param Context Event Context

    @retval VOID

**/
VOID
EFIAPI
SetCachedVariableEvent(
    IN  EFI_EVENT   Event,
    IN  VOID        *Context
)
{
    UINT8               *Hob;
    UINT8               *CachedRegion;
    UINTN               CachedRegionSize;
    NVRAM_STORE_INFO    CachedInfo;
    VOID                *CachedVarName;
    UINTN               CachedVarNameSize;
    EFI_GUID            CachedVarGuid;
    EFI_STATUS          GetNameStatus;
    UINT32              CachedVarAttr;
    UINTN               CachedVarSize;
    VOID                *CachedVarData;
    EFI_STATUS          GetVarStatus;
    UINTN               VarSize;
    EFI_STATUS          SetVarStatus;

    gBS->CloseEvent( Event );

    //Get CacheVariable hob
    Hob = NULL;
    Hob = (UINT8*)GetFirstGuidHob( &gCacheVariableHobGuid );
    if( Hob == NULL )
        return;

    //Get cached variable region
    CachedRegion = GET_GUID_HOB_DATA(Hob);
    CachedRegionSize = GET_GUID_HOB_DATA_SIZE(Hob);

    SetMem( &CachedInfo, sizeof(CachedInfo), 0x00 );
    CachedInfo.NvramAddress = CachedRegion;
    CachedInfo.NvramSize = CachedRegionSize;

    NvInitInfoBuffer( &CachedInfo, 0x00, NVRAM_STORE_FLAG_NON_VALATILE, NULL );

    //Initial variable name buffer
    CachedVarName = NULL;
    CachedVarNameSize = sizeof(CHAR16);
    CachedVarName = AllocateZeroPool( CachedVarNameSize );
    if( CachedVarName == NULL )
        return;
    SetMem( &CachedVarGuid, sizeof(EFI_GUID), 0x00 );

    do
    {
        //Get cached variable name and guid
        GetNameStatus = NvGetNextVariableName2(
                            &CachedVarNameSize,
                            (CHAR16*)CachedVarName,
                            &CachedVarGuid,
                            0x01,
                            &CachedInfo,
                            NULL,
                            FALSE );
        if( GetNameStatus == EFI_BUFFER_TOO_SMALL )
        {
            VOID    *TempVarName;

            //If name's buffer is too small, free the last buffer and allocate
            //new one.
            TempVarName = AllocateZeroPool( CachedVarNameSize );
            if( CachedVarName == NULL )
                return;

            StrCpyS( TempVarName, CachedVarNameSize, CachedVarName );

            FreePool( CachedVarName );
            CachedVarName = TempVarName;

            //Get name again after allocate memory, should be successful here
            GetNameStatus = NvGetNextVariableName2(
                                &CachedVarNameSize,
                                (CHAR16*)CachedVarName,
                                &CachedVarGuid,
                                0x01,
                                &CachedInfo,
                                NULL,
                                FALSE );
        }

        if( EFI_ERROR(GetNameStatus) )
            continue;

        //Get cached variable from cached region
        CachedVarAttr = 0x00;
        CachedVarSize = 0x00;
        CachedVarData = (VOID*)&CachedVarData;
        GetVarStatus = NvGetVariable2(
                        (CHAR16*)CachedVarName,
                        &CachedVarGuid,
                        &CachedVarAttr,
                        &CachedVarSize,
                        CachedVarData,
                        0x01,
                        &CachedInfo );
        if( EFI_ERROR(GetVarStatus) && (GetVarStatus != EFI_BUFFER_TOO_SMALL) )
            continue;

        CachedVarData = NULL;
        CachedVarData = AllocatePool( CachedVarSize );
        if( CachedVarData == NULL )
            continue;

        GetVarStatus = NvGetVariable2(
                        (CHAR16*)CachedVarName,
                        &CachedVarGuid,
                        &CachedVarAttr,
                        &CachedVarSize,
                        CachedVarData,
                        0x01,
                        &CachedInfo );
        if( EFI_ERROR(GetVarStatus) )
        {
            FreePool( CachedVarData );
            continue;
        }

        //Get current variable for size check
        VarSize = 0x00;
        GetVarStatus = gRT->GetVariable(
                            (CHAR16*)CachedVarName,
                            &CachedVarGuid,
                            NULL,
                            &VarSize,
                            NULL );
        if( EFI_ERROR(GetVarStatus) && (GetVarStatus != EFI_BUFFER_TOO_SMALL) )
        {
            FreePool( CachedVarData );
            continue;
        }

        if( CachedVarSize != VarSize )
        {
            FreePool( CachedVarData );
            continue;
        }

        SetVarStatus = gRT->SetVariable(
                                (CHAR16*)CachedVarName,
                                &CachedVarGuid,
                                CachedVarAttr,
                                CachedVarSize,
                                CachedVarData );
        FreePool( CachedVarData );
    }while( !EFI_ERROR(GetNameStatus) );

    if( (CachedVarName != NULL) )
        FreePool( CachedVarName );

    return;
}
/**
    This constructor will create callback event of gEfiVariableWriteArchProtocolGuid.

    @param ImageHandle The firmware allocated handle for the EFI image.
    @param SystemTable A pointer to the EFI System Table.

    @retval EFI_SUCCESS The constructor executed correctly.

**/
EFI_STATUS
EFIAPI
SetCachedVariableLibConstructor(
    IN  EFI_HANDLE          ImageHandle,
    IN  EFI_SYSTEM_TABLE    *SystemTable
)
{
    EFI_STATUS  Status;

    Status = EfiNamedEventListen(
                &gEfiVariableWriteArchProtocolGuid,
                TPL_NOTIFY,
                SetCachedVariableEvent,
                NULL,
                gEfiVariableWriteArchNotifyReg );

    return EFI_SUCCESS;
}