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

/** @file Utilities.c
    Defined functions used by Pldm Library
**/

//---------------------------------------------------------------------------



//extern "C"
//{
#include "Efi.h"
#include "Library/UefiLib.h"
#include "Library/PrintLib.h"
#include <Library/UefiBootServicesTableLib.h>
#include "Library/MemoryAllocationLib.h"
#include "Library/BaseMemoryLib.h"
//}

#define _EFI 1

#if defined(_EFI)
#include "os_hook.h"
#endif

#include "CRC32.h"
#include "Utilities.h"
#include "UEFI21Variable.h"
//----------------------------------------------------------------------------
#define STRING_GUID_LEN 36
#define WC_MAX_LENGTH 1024
#define MAX_LENGTH 1024

#define RFC_4646_LENGTH 3
#define ISO_639_2_LENGTH 5

#define UEFI_21_VERSION		0x021
#define UEFI_20_VERSION		0x020

//#define EFI_GLOBAL_VARIABLE \
//{0x8BE4DF61,0x93CA,0x11d2,0xAA,0x0D,0x00,0xE0,0x98,0x03,0x2B,0x8C}

//----------------------------------------------------------------------------
extern UINT8 gUEFIVersion; //UEFI version of BIOS
extern VARIABLE *GetVariableInfobyName(wchar_t *VariableName);
extern wchar_t WchUppertoLower(wchar_t wch);
extern UINTN ConvertChar16to8Length( char *Dest, const wchar_t *Src, UINTN Length );
extern UINTN ConvertChar8to16Length( wchar_t *Dest, const char *Src, UINTN Length );
int Isspace (int c)
{
  return ((c) == ' ');
}
/**
    Left trims the white space of a String
     
    @param IN CHAR8* StrKey

    @retval CHAR8* String that is left trimmed.
     
**/
char* LTrim(char* StrKey)
{

    char* TempStr = (char*)NULL;
    int i = 0;

    if ( ( StrKey != NULL ) && ( AsciiStrLen( StrKey ) > 0 ) )
    {
        TempStr = StrKey;

        while ( Isspace( *( TempStr + i ) ) )
        {
            TempStr++;
        }

        i = ( int )AsciiStrLen( TempStr );
        // overlapping strcpy fails on later linux glibc
        //strcpy( StrKey,TempStr );
        CopyMem(StrKey, TempStr, AsciiStrLen(TempStr));
        StrKey[i] = 0;
    }

    return StrKey;
}


/**
    Right trims the white space in a String
     
    @param IN CHAR8* StrKey The string that needs to be trimmed

    @retval CHAR8* String that is right trimmed.
     
**/
char* RTrim(char *StrKey)
{
    int n = (int) (AsciiStrLen(StrKey) - 1);

    while (n > 0)
    {
        if (!Isspace(StrKey[n]))
        {
            *(StrKey + n + 1) = '\0';
            break;
        }
        else
        {
            n--;
        }
    }

    return StrKey;
}

/*CHAR16 *StrToLower(CHAR16 *String)
{
  CHAR16 *StrPtr = NULL;
  CHAR16 *Lower = ( CHAR16 * )calloc( wcslen( String ) + 1, sizeof( CHAR16 ));

  if( Lower )
  {
    for( StrPtr = String; *StrPtr; Lower++, StrPtr++ )
      *Lower = towlower( *StrPtr );
  }
  else
	throw(L"Memory Allocation Failure");

  return Lower;
}*/


/**
    String to Lower
     
    @param IN wchar_t *String The string that needs to be converted

    @retval wchar_t String that is converted.
     
**/
wchar_t *StrToLower(wchar_t *String)
{
    wchar_t *StrPtr = (wchar_t *)NULL;
    wchar_t *Lower = ( wchar_t * )AllocateZeroPool( (StrLen( String ) + 1 )* sizeof( wchar_t ));

    if ( Lower )
    {
        for ( StrPtr = String; *StrPtr; Lower++, StrPtr++ )
        {
            *Lower = (wchar_t)WchUppertoLower( *StrPtr );
        }
    }
    else
    {
        throw (L"Memory Allocation Failure");
    }

    return Lower;
}

/**
    Left trims the white space of a String
     
    @param IN wchar_t* StrKey The string that needs to be trimmed

    @retval wchar_t* String that is right trimmed.
     
**/

wchar_t* UnicodeLTrim(wchar_t* StrKey)
{
    char* TempStr = ( char * )AllocateZeroPool( (StrLen( StrKey ) + 1) * sizeof( UINT8 ) );

    if (TempStr)
    {
        ConvertChar16to8Length( TempStr, StrKey, StrLen( StrKey ) );
        TempStr = LTrim(TempStr);
        ConvertChar8to16Length( StrKey, TempStr, AsciiStrLen( TempStr ) );
        gBS->FreePool( TempStr );
    }
    else
    {
        throw (L"Memory Allocation Failure");
    }

    return StrKey;
}


/**
    Right trims the white space in a String
     
    @param IN wchar_t* StrKey The string that needs to be trimmed

    @retval wchar_t* String that is right trimmed.
     
**/
wchar_t* UnicodeRTrim(wchar_t *StrKey)
{
    char* TempStr = ( char * )AllocateZeroPool( (StrLen( StrKey ) + 1)* sizeof( UINT8 ) );

    if (TempStr)
    {
        ConvertChar16to8Length( TempStr, StrKey, StrLen( StrKey ) );
        TempStr = RTrim(TempStr);
        ConvertChar8to16Length( StrKey, TempStr, AsciiStrLen( TempStr ) );
        gBS->FreePool( TempStr );
    }
    else
    {
        throw (L"Memory Allocation Failure");
    }

    return StrKey;
}

/**
    Convert GUID to String Format
     
    @param IN GUID *Guid

    @retval wchar_t* GUID as String.
     
**/
wchar_t *GetGuidAsUnicodeString( UINT8 *GuidPtr )
{
    wchar_t *GuidString = ( wchar_t * )AllocateZeroPool( (( STRING_GUID_LEN + 1 ) * sizeof( wchar_t ))* sizeof( UINT8 ) );
    GUID *Guid = ( GUID * )GuidPtr;

    if (GuidString)
    {
        UnicodeSPrint( GuidString, STRING_GUID_LEN, L"%08x-%04x-%04x-%02x%02x-%02x%02x%02x%02x%02x%02x",
                  Guid->Data1,
                  Guid->Data2,
                  Guid->Data3,
                  Guid->Data4[0],
                  Guid->Data4[1],
                  Guid->Data4[2],
                  Guid->Data4[3],
                  Guid->Data4[4],
                  Guid->Data4[5],
                  Guid->Data4[6],
                  Guid->Data4[7]
                );
    }
    else
    {
        throw (L"Memory Allocation Failure");
    }

    return GuidString;
}

/**
    Convert GUID to String Format
     
    @param IN GUID *Guid EFI GUID

    @retval UINT8*  GUID as String.
     
**/
UINT8 *GetGuidAsString( GUID *Guid )
{
    UINT8 *GuidString = ( UINT8 * )AllocateZeroPool( (( STRING_GUID_LEN + 1 ) * sizeof( UINT8 )) * sizeof( UINT8 ) );

    if (GuidString)
    {
        AsciiSPrint ( ( char * )GuidString,sizeof(Guid), "%08x-%04x-%04x-%02x%02x-%02x%02x%02x%02x%02x%02x",
                  Guid->Data1,
                  Guid->Data2,
                  Guid->Data3,
                  Guid->Data4[0],
                  Guid->Data4[1],
                  Guid->Data4[2],
                  Guid->Data4[3],
                  Guid->Data4[4],
                  Guid->Data4[5],
                  Guid->Data4[6],
                  Guid->Data4[7]
                );
    }
    else
    {
        throw (L"Memory Allocation Failure");
    }

    return GuidString;
}

/**
    Set Variable to NVRAM
     
    @param IN wchar_t *VariableName - Variable Name
    @param IN GUID *VariableGuid - Variable GUID
    @param IN UINT32 Attributes - Variable Attributes
    @param IN UINT64 Size - Variable Data Size
    @param IN UINT8 *Buffer - Variable Data

    @retval int status will return.
     
**/
int SetNVRAMVariable( wchar_t *VariableName, UINT8 *VariableGUID,
                      UINT32 Attributes, UINT64 Size, UINT8 *Buffer )
{

    EFI_STATUS Status;
    VARIABLE *Var;

    Var = GetVariableInfobyName(VariableName);

    Status = VarSetNVRAMVariable( Var, Buffer, (UINTN)Size );
//   return SCE_SetVariable(VariableName, ( GUID * )VariableGUID, Attributes, Size, Buffer );

    return (int)Status;
}

/**
    Get Variable from NVRAM
     
    @param IN wchar_t *Name - Variable Name
    @param IN GUID *VendorGuid - Variable GUID
    @param OUT UINT32 *Attributes - Variable Attribute
    @param OUT UINT64 *VarSize - Variable Size

    @retval VOID* - Variable Data
     
**/
VOID *GetNVRAMVariable( wchar_t *VariableName, UINT8 *VendorGUID, UINT32 *Attributes, UINT64 *VarSize )
{
//    int Status;
    VOID *Buffer = NULL;
    VARIABLE *Var;

    Var = GetVariableInfobyName(VariableName);

    Buffer = VarGetNVRAMVariable( Var, VarSize );

    /**VarSize = 1;
    Buffer = ( VOID * )calloc( ( UINT32 )*VarSize, sizeof( UINT8 ));
    if( Buffer == NULL )
    	throw(L"Memory Allocation Failure");

    Status = SCE_GetVariable(VariableName, ( GUID * )VendorGUID, Attributes, VarSize, &Buffer );

    if( Status == SCE_BUFFER_TOO_SMALL )
    {
      free( Buffer );
      Buffer = ( VOID * )calloc( ( UINT32 )*VarSize, sizeof( UINT8 ));
      if( Buffer == NULL )
    	throw(L"Memory Allocation Failure");

      Status = SCE_GetVariable(VariableName, ( GUID * )VendorGUID, Attributes, VarSize, &Buffer );
    }

    if( Status != SCE_SUCCESS )
    {
      free( Buffer );
      Buffer = NULL;
      *VarSize = 0;
    }*/

    return Buffer;
}

/**
    Get the Next Variable Info from NVRAM
     
    @param OUT UINT64 *VariableNameSize - Variable Size
    @param OUT wchar_t *VariableName - Variable Name
    @param IN GUID *VariableGuid - Variable GUID

    @retval VOID* - Variable Data
     
**/
int GetNextVariable( UINT64 *VariableNameSize, wchar_t *VariableName, GUID *VariableGUID )
//int GetNextVariable( UINT64 *VariableNameSize, UINT16 *VariableName, GUID *VariableGUID )
{

    return SCE_GetNextVariableName(( UINT32 * )VariableNameSize, &VariableName, VariableGUID );

}

wchar_t *GetCurrentSystemLanguage()
{
    GUID Guid = EFI_GLOBAL_VARIABLE;
  UINTN Size = 0;
    UINT32 Attrib = 0;
    char *Lang = (char *)NULL;
    wchar_t *Language = (wchar_t *)NULL;

#if 0   // not supported
    if ( UEFI_20_VERSION == gUEFIVersion )
    {
        Lang = ( char * )VarGetNvramName( L"Lang", &Guid, &Attrib, (UINTN*)&Size );

        if ( Lang )
        {
            Language = ( wchar_t * )AllocateZeroPool( (RFC_4646_LENGTH + 1) * sizeof( wchar_t ));

            if (NULL == Language)
            {
                throw (L"Memory Allocation Failure");
            }

            ConvertChar8to16Length( Language, Lang, RFC_4646_LENGTH);
            gBS->FreePool( Lang );
        }
    }
    else if ( UEFI_21_VERSION == gUEFIVersion )
#endif
    {
    Lang = (char *)VarGetNvramName(L"PlatformLang", &Guid, &Attrib, &Size);

        if ( Lang )
        {
            Language = ( wchar_t * )AllocateZeroPool( (ISO_639_2_LENGTH + 1 )* sizeof( wchar_t ));

            if (NULL == Language)
            {
                throw (L"Memory Allocation Failure");
            }

            ConvertChar8to16Length( Language, Lang, ISO_639_2_LENGTH);
            gBS->FreePool( Lang );
        }
    }

    return Language;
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