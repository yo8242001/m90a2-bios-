//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file Special.c
    Defined some special used functions

**/

//---------------------------------------------------------------------------

//extern "C"
//{
#include "Efi.h"
#include "Wrapper.h"
#include "Library/UefiLib.h"
#include "AmiDxeLib.h"
#include "AmiLib.h"
#include "Library/PrintLib.h"
#include "Library/BaseMemoryLib.h"
#include <Library/UefiBootServicesTableLib.h>
#include "Library/MemoryAllocationLib.h"
//}
#define _EFI 1

#include "types.h"
//#include "PldmApi.h"
#include "AdvScript.h"
#if  defined(_EFI)
#include "os_hook.h"
#endif
//#ifdef WIN32
//#include "wchar.h"
//#endif
#if defined(_EFI)
#include "../LIB/UEFI20HIIParser.h"
#include "../LIB/UEFI20Variable.h"
#include "../LIB/UEFI21Variable.h"
#include "../LIB/UEFI20StringManagement.h"
#include "../LIB/UEFI20DevicePath.h"
#endif

#include "Special.h"

#define RFC_3066_ENTRY_SIZE (42 + 1)

extern EFI_GUID gEfiGlobalVariableGuid;
extern VOID _Nwstrcpy(wchar_t *WideName, unsigned short *NarrowName);
extern BOOLEAN g_QuietMode;
extern char* RTrim( char *StrKey );
extern char* LTrim( char *StrKey );

/*
#if defined(_LNX) || defined(_BSD)
extern wchar_t* wcstok(wchar_t* Line, const wchar_t* delim);
//extern VOID _Nwstrcpy(wchar_t *WideName, unsigned short *NarrowName);
#endif
*/

typedef struct _BOOT_OPTION
{
    UINT32	Active;
    UINT16	PathLength;
    CHAR16	Name[1];
    //EFI_DEVICE_PATH_PROTOCOL	DevicePath;
    //UINT8	LoadOptions[];
}
BOOT_OPTION;

LANGUAGE_DATA *gLanguages;
UINT32 gLangCount;

UINT8 *gBootOrder;

BOOT_OPTION **gBootOptions;
UINT64 gBootCount;

UINT8 *gLegacyDevOrder;
UINT64 gLegacyDevOrderCount;
UINT32 gCurLangLength;
extern VOID *GetNVRAMVariable( wchar_t *Name, UINT8 *VendorGuid, UINT32 *Attributes,
                               UINT64 *VarSize );
extern int SetNVRAMVariable( wchar_t *VariableName, UINT8 *VariableGUID,
                             UINT32 Attributes, UINT64 Size, UINT8 *Buffer );
extern wchar_t *PldmGetHiiString( UINT8 *DataTable, UINT8 *HiiData, UINT16 Token, BOOLEAN MapLang );

extern UINT32 GetUefi21HiiLanguages( UINT8 *PackageList, VOID* HiiPackage, LANGUAGE_DATA **Language );

extern UINT16 GetUEFI21LangDataWidth();

extern UINT8 gUEFIVersion;
extern BOOLEAN gMapLang ; //True , if /lang switch is present
extern UINTN ConvertChar16to8Length( char *Dest, const wchar_t *Src, UINTN Length );
extern UINTN ConvertChar8to16Length( wchar_t *Dest, const char *Src, UINTN Length );
wchar_t *Bcpwcstok(wchar_t *  s1, const wchar_t *  s2, wchar_t **  ptr);
void BcpBuildBitmap(unsigned char * bitmap, const wchar_t *s2, UINTN n);
VOID _SceGetNextLanguage(CHAR8 **LangCode, wchar_t *Lang)
{
    UINT32  Index;
    CHAR8  *StringPtr;
//  wchar_t *LangPtr = Lang;

    if (LangCode == NULL || *LangCode == NULL)
    {
        *Lang = 0;
        return;
    }

    Index = 0;
    StringPtr = *LangCode;

    while (StringPtr[Index] != 0 && StringPtr[Index] != ';')
    {
        Index++;
    }

    ConvertChar8to16Length( Lang, ( char * )StringPtr, Index );
    //memcpy(Lang, StringPtr, Index);
    Lang[Index] = 0;

    if (StringPtr[Index] == ';')
    {
        Index++;
    }

    *LangCode = StringPtr + Index;
}

BOOLEAN _VerifySpecialSetupQuestion( SETUP_QUESTION_LIST *SetupQuestion, UINT8 *DataTable, UINT8 *HIIDBData, CONTROL_INFO *Control )
{
    wchar_t *PromptStr = (wchar_t *)NULL;
    wchar_t *SpecialPrompt = (wchar_t *)NULL;
    char *TempStr = (char *)NULL;
    char TempString[MAX_LENGTH];
//  UINT16 Key = 0;
    BOOLEAN Flag = FALSE;
    UINT16 KeyValue = 0;
    wchar_t *Pos;

    // Check if matching SetupQuestion
    PromptStr = PldmGetHiiString( DataTable, HIIDBData, Control->ControlPrompt , FALSE);
    SpecialPrompt = PromptStr;
    KeyValue = GetSpecialKey( Control->ConditionalVariable[0] );

    if ( ( PLATFORM_LANGUAGE_CONTROL != KeyValue ) && ( LANGUAGE_CONTROL != KeyValue ) )
    {
        SpecialPrompt = Bcpwcstok( PromptStr, L"%d", &Pos );
    }

    TempStr = ( char * )AllocateZeroPool( (StrLen( SpecialPrompt ) + 1) * sizeof( char ));

    if ( TempStr )
    {
        ConvertChar16to8Length( TempStr, SpecialPrompt, StrLen( SpecialPrompt ));
        TempStr = RTrim( LTrim( TempStr ) );

        switch ( KeyValue )
        {
            case LANGUAGE_CONTROL:
            case BOOT_ORDER_CONTROL:
                Flag = AsciiStrCmp( TempStr, SetupQuestion->spScriptVal.cSetupPrompt ) == 0 ? TRUE : FALSE;
                break;

            case PLATFORM_LANGUAGE_CONTROL:
                Flag = AsciiStrCmp( TempStr, SetupQuestion->spScriptVal.cSetupPrompt ) == 0 ? TRUE : FALSE;
                break;

            case LEGACY_DEV_ORDER_CONTROL:
               // UnicodeSPrint( TempString,(AsciiStrLen(TempStr)+1) ," %s", TempStr );
                AsciiStrCpy(TempString, TempStr);
                Flag = AsciiStrStr( SetupQuestion->spScriptVal.cSetupPrompt, TempString ) != NULL ? TRUE : FALSE;
                break;

            default:
                break;
        }

        gBS->FreePool(TempStr);
    }
    else
    {
        if (PromptStr)
        {
            gBS->FreePool(PromptStr);
        }

        throw (L"Memory Allocation Failure");
    }

    if (PromptStr)
    {
        gBS->FreePool(PromptStr);
    }

    return Flag;
}

UINT32 UpdateLanguageCodes(UINT32 ConditionalVariable)
{
    UINT8 *LangCodes = (UINT8 *)NULL;
    UINT8 *LangCodes1 = (UINT8 *)NULL;
    UINT32 Count = 0;
    wchar_t Language[RFC_3066_ENTRY_SIZE] = {0};

    LangCodes1 = LangCodes = GetLangCodes( ConditionalVariable );
    _SceGetNextLanguage( (CHAR8 **)&LangCodes, Language );

    while ( L'\0' != (*(Language)) )
    {
        _SceGetNextLanguage((CHAR8 **) &LangCodes, Language );
        Count++;
    }

    gLanguages = ( LANGUAGE_DATA * )AllocateZeroPool( (Count + 1) * sizeof( LANGUAGE_DATA ) );

    if ( NULL != gLanguages )
    {
        Count = 0;
        _SceGetNextLanguage( (CHAR8 **)&LangCodes1, Language );

        while ( L'\0' != *Language )
        {
            gLanguages[Count].LangCode = (wchar_t *)AllocateZeroPool((StrLen(Language) + 1) * sizeof(wchar_t));
            StrCpy(gLanguages[Count].LangCode , Language);
            _SceGetNextLanguage( (CHAR8 **)&LangCodes1, Language );
            Count++;
        }
    }

    return Count ;
}

wchar_t *GetLanguageOptions(UINT8 *DataTable, UINT8 *HIIDb, CONTROL_INFO *Control)
{
    wchar_t *StrOutString = ( wchar_t * )AllocateZeroPool( MAX_LENGTH * sizeof( UINT16 ));
    UINT8 *Language = (UINT8 *)NULL;
    UINT8 *LangCodes = (UINT8 *)NULL;
//  UINT32 Index = 0;
    wchar_t Lang[RFC_3066_ENTRY_SIZE] = {0};
    UINT16 LangCount = 0;
    wchar_t CurrLang[MAX_LENGTH] = {0};

    if (NULL == StrOutString)
    {
        throw (L"Memory Allocation Failure");
    }

    if ( gLanguages == NULL )
    {
        gLangCount = UpdateLanguageCodes(Control->ConditionalVariable[0]);
    }

    Language = SceGetQuestionValue( (UINT16)Control->VariableStorage, Control->DataOffset, GetLangDataWidth() );

    if (Language == 0)
    {
        if(StrOutString)
            gBS->FreePool(StrOutString);
        return 0;
    }

    LangCodes = GetLangCodes( Control->ConditionalVariable[0] );

    _SceGetNextLanguage( (CHAR8 **)&LangCodes, Lang );

    do
    {
        ConvertChar8to16Length( CurrLang, ( char * )Language, AsciiStrLen( ( char * )Language ));
        if ( StrCmp( Lang, CurrLang ) == 0 )
        {
#if 0
            UnicodeSPrint(StrOutString, MAX_LENGTH, L"%"_S L"*[%02X]%"_S, StrOutString, LangCount, gLanguages[LangCount].LangCode );
#else
            UnicodeSPrint(StrOutString + StrLen(StrOutString), MAX_LENGTH, L"*[%02X]%"_S, LangCount, gLanguages[LangCount].LangCode );
#endif
        }
        else
        {
#if 0
            UnicodeSPrint(StrOutString, MAX_LENGTH, L"%"_S L"[%02X]%"_S, StrOutString, LangCount, gLanguages[LangCount].LangCode );
#else
            UnicodeSPrint(StrOutString + StrLen(StrOutString), MAX_LENGTH, L"[%02X]%"_S, LangCount, gLanguages[LangCount].LangCode );
#endif
        }

        LangCount++;
        _SceGetNextLanguage( (CHAR8 **)&LangCodes, Lang );

        if ( *Lang )
        {
#if 0
            UnicodeSPrint(StrOutString, MAX_LENGTH, L"%"_S L"\n\t\t", StrOutString );
#else
            UnicodeSPrint(StrOutString + StrLen(StrOutString), MAX_LENGTH, L"\n\t\t");
#endif
        }
    } while ( L'\0'!= *Lang  );

    return StrOutString;
}

VOID _PopulateGlobalBootOptions()
{
    UINT8 *BootOrder = (UINT8 *)NULL;
    UINT64 Size = 0;
    UINT16 Index = 0;
    UINT8 *BootXXXX = (UINT8 *)NULL;
    UINT64 BootSize = 0;
    wchar_t BootStr[MAX_LENGTH] = {0};
    UINT32 Attributes = 0;
    

    // Retrieve the BootOrder Variable
    gBootOrder = GetVariableByName( L"BootOrder", &Size );
    BootOrder = gBootOrder;

    if ( BootOrder != NULL )
    {
        // Allocate gBootOptions
        // use cast because EFI lacks 64 bit divide
        gBootCount = (UINT32)Size / sizeof( UINT16 );
        gBootOptions = ( BOOT_OPTION ** )AllocateZeroPool( sizeof( BOOT_OPTION * ) * ( UINT16 )gBootCount);

        if ( gBootOptions != NULL )
        {
            BOOT_OPTION **BootOptions = gBootOptions;

            // For each Boot Option retrieve the BootXXXX varaible
            for ( Index = 0; Index < Size; Index += 2 )
            {
                DEBUG((DEBUG_ERROR, "\nBootSize: %x", Size));
                // UEFI spec defines Boot Order Index as Upper case eg. "Boot000A".
                // But Aptio uses it in lower case. Change L"Boot%02x%02x" to L"Boot%02X%02X"
                // once Aptio changes it.
                BootSize = 0;
                Attributes = 0;
                UnicodeSPrint( BootStr, MAX_LENGTH, L"Boot%02X%02X", BootOrder[Index + 1], BootOrder[Index]);
                BootXXXX = VarGetNvramName( BootStr, &gEfiGlobalVariableGuid, &Attributes, (UINTN*)&BootSize );

                if ( BootXXXX && BootSize != 0 )
                {
                    // If Valid Add to gBootOptions
                    CopyMem( BootOptions, &BootXXXX, sizeof( BOOT_OPTION * ));
                    BootOptions++;
                }
                else
                {
                    UnicodeSPrint( BootStr, MAX_LENGTH, L"Boot%02x%02x", BootOrder[Index + 1], BootOrder[Index]);
                    BootXXXX = ( UINT8 * )VarGetNvramName( BootStr, &gEfiGlobalVariableGuid, &Attributes, (UINTN*)&BootSize );

                    if ( BootXXXX && BootSize != 0 )
                    {
                        // If Valid Add to gBootOptions
                        CopyMem( BootOptions, &BootXXXX, sizeof( BOOT_OPTION * ));
                        BootOptions++;
                    }
                }
            }
        }
        else
        {
            throw (L"Memory Allocation Failure");
        }
    }
}

BOOLEAN ImportLanguageControlToNVRAM( SETUP_QUESTION_LIST *SetupQuestion, UINT8 *DataTable, UINT8 *HIIDb, CONTROL_INFO *Control )
{
    BOOLEAN Flag = FALSE;
//  UINT8 *Language = (UINT8 *)NULL;
//  UINT8 *LangCodes = (UINT8 *)NULL;
//  UINT32 Index = 0;
    CHAR8 *Lang = (CHAR8 *)NULL;
    UINT32 Length = 0;

    if ( SetupQuestion )
    {
        // Verify that the setup question is actually pointing to Language
        Flag = _VerifySpecialSetupQuestion( SetupQuestion, DataTable, HIIDb, Control );

        if ( Flag == FALSE )
        {
            goto DONE;
        }
    }

    if ( (SetupQuestion->spStatus.uOptimalSetting || SetupQuestion->spStatus.uFailSafeSetting) && (FALSE == g_QuietMode) )
    {
        DEBUG((DEBUG_ERROR,"Warning : Special controls should not have BIOS/MFG defaults entry in the script file \n"));
    }

    if ( gLanguages == NULL )
    {
        // Populate gLanguages
        gLangCount = UpdateLanguageCodes(Control->ConditionalVariable[0]);
    }

    // Update Selected Language to Variable
    if ( SetupQuestion->spScriptVal.bValue < gLangCount )
    {
        // Update Language Variable with gLanguages
        Length = ( UINT32 )StrLen( gLanguages[(UINT32)SetupQuestion->spScriptVal.bValue].LangCode );
        gCurLangLength = Length + 1;
        Lang = ( CHAR8 * )AllocateZeroPool( sizeof( CHAR8 )* GetLangDataWidth() );

        if ( Lang == NULL )
        {
            throw (L"Memory Allocation Failure");
        }

        ConvertChar16to8Length( ( char * )Lang,gLanguages[(UINT32)SetupQuestion->spScriptVal.bValue].LangCode, gCurLangLength);
        SceSetQuestionValue( (UINT16)Control->VariableStorage, Control->DataOffset, GetLangDataWidth(), ( UINT8 * )Lang );

        if ( Lang )
        {
            gBS->FreePool( Lang );
        }
    }
    else if ( FALSE == g_QuietMode )
    {
        DEBUG((DEBUG_ERROR,"Warning: Invalid Index value for Language Option Control\n"));
    }

DONE:
    return Flag;
}

BOOLEAN ImportBootOrderContrlToNVRAM( SETUP_QUESTION_LIST *SetupQuestion, UINT8 *DataTable, UINT8 *HIIDb, CONTROL_INFO *Control )
{
    BOOLEAN Flag = FALSE;   
    UINT64 TempDevOrderSize = 0;   
    UINT8 DeviceType = 0;
    LEGACY_ORDER_ENTRY *LegacyDevPtr = (LEGACY_ORDER_ENTRY *)NULL;
    LEGACY_ORDER_ENTRY *TempLegacyDevPtr = (LEGACY_ORDER_ENTRY *)NULL;
    UINT64 DevOrderSize = 0;
    UINT8 *TempDevOrder = (UINT8 *)NULL;	// working buffer for order entry from script
    LEGACY_ORDER_ENTRY *TempDevPtr;
    UINT32 TempSize;       // size of order entry from script
    UINT64 OrderCount = 0;
    UINT16 Index = 0;
    UINT8 *gTempLegacyDevOrder;
//  UINT32 OrderIndex= 0;
    UINT32 ptrIndex = 0;
    UINT16 Length = 0;
    wchar_t BootName[MAX_LENGTH] = {0};
    BOOT_OPTION *BootOption = (BOOT_OPTION *)NULL;

    UINT64 LegacyDevOrderCount = 0;
    UINT8 *LegacyDevOrder;
    UINT16 VariableID;
    

    if ( SetupQuestion )
    {
        //Populate the boot options list
        if (gBootOptions == NULL)
        {
            _PopulateGlobalBootOptions();
        }

        // Verify that the setup question is actually pointing to OrderedList Setup Question
        Flag = _VerifySpecialSetupQuestion( SetupQuestion, DataTable, HIIDb, Control );

        if ( Flag )
        {
            if (gBootCount == (UINT64)SetupQuestion->spScriptVal.bValue)
            {
                if ((SetupQuestion->spStatus.uOptimalSetting || SetupQuestion->spStatus.uFailSafeSetting) && (FALSE == g_QuietMode) )
                {
                    DEBUG((DEBUG_ERROR,"Warning : Special controls should not have BIOS/MFG defaults entry in the script file \n"));
                }

                SceSetQuestionValue( (UINT16)Control->VariableStorage, Control->DataOffset, (UINT16)SetupQuestion->spScriptVal.bValue * sizeof( UINT16 ), ( UINT8 * )SetupQuestion->spScriptVal.bOrder );

//Below Code added to Rearrange the LEGACYDEVORDER in sync with the Boot Order list.
                if (gBootOptions)
                {
                    FreeBootOptions();
                }

                //Populate the boot options list
                if (gBootOptions == NULL)
                {
                    _PopulateGlobalBootOptions();
                }

                LegacyDevOrder = GetVariableByName( L"LegacyDevOrder", &LegacyDevOrderCount );
                VariableID = GetVariableIndexByName(L"LegacyDevOrder");

                LegacyDevPtr = ( LEGACY_ORDER_ENTRY * )LegacyDevOrder;
                DevOrderSize = TempDevOrderSize = LegacyDevOrderCount;

                if ( LegacyDevPtr )
                {
                    gTempLegacyDevOrder = (UINT8 *)AllocateZeroPool((UINT16)DevOrderSize);

                    //Rearrange the gLegacyDevOrder in sync with the Boot Order List and store it in gTempLegacyDevOrder.
                    for ( Index = 0; Index < gBootCount; Index++ )
                    {
                        BootOption = gBootOptions[Index];

                        if ( BootOption )
                        {
                            UINT8 *DevicePath = (UINT8 *)NULL;
                            UINT16 length = 0;
                            _Nwstrcpy(BootName, BootOption->Name);
                            length = (UINT16)StrLen(BootName);
                            SetMem(BootName, (MAX_LENGTH * sizeof(wchar_t)), 0 );
                        
                            TempLegacyDevPtr = ( LEGACY_ORDER_ENTRY * )LegacyDevOrder;

                            DevicePath = ( UINT8 * )(( UINT8 * )BootOption->Name + ( length + 1 ) * sizeof( UINT16 ));

                            if ( GetDevicePathType( DevicePath ) == 0x05 )
                            {
                                DeviceType =  (UINT8)GetBBSDevicePathDeviceType( DevicePath );

                                // find the order list for this device type in legacy lists
                                ptrIndex = 0;

                                do
                                {
                                    if ( TempLegacyDevPtr->DeviceType == DeviceType )
                                    {
                                        Length = sizeof( UINT32 ) + TempLegacyDevPtr->Length;

                                        TempDevOrder = (UINT8 *)AllocateZeroPool(sizeof(UINT8) * (TempSize = Length));
                                        if ( TempDevOrder == NULL )
                                        {
                                            throw (L"Memory Allocation Failure");
                                        }
										
										TempDevPtr = (LEGACY_ORDER_ENTRY *)TempDevOrder;
                                        
                                        //Copy DeviceType
                                        TempDevPtr->DeviceType = TempLegacyDevPtr->DeviceType;

                                        TempDevPtr->Length = TempLegacyDevPtr->Length;

                                        CopyMem(TempDevOrder + sizeof(UINT32) + sizeof(UINT16), (char *)TempLegacyDevPtr + sizeof(UINT32) + sizeof(UINT16), TempLegacyDevPtr->Length - sizeof(UINT16));

                                        break;
                                    }

                                    // Update Index and Move to Next Order
                                    ptrIndex += sizeof( UINT32 ) + TempLegacyDevPtr->Length;
                                    TempLegacyDevPtr = ( LEGACY_ORDER_ENTRY * )(( UINT8 * )TempLegacyDevPtr + sizeof( UINT32 ) + TempLegacyDevPtr->Length );
                                } while ( ptrIndex < DevOrderSize );

                                if (NULL != TempDevOrder)
                                {
                                    CopyMem(gTempLegacyDevOrder + OrderCount, TempDevOrder, Length);
                                    gBS->FreePool(TempDevOrder);
                                }

                                TempDevOrder = NULL;
                                OrderCount += Length;
                            }
                        }
                    }

                    if (OrderCount == LegacyDevOrderCount && gTempLegacyDevOrder)
                    {
                        //Store the Rearranged list in global buffer.
                        SceSetQuestionValue( VariableID, 0, ( UINT16 )OrderCount, gTempLegacyDevOrder  );

                        if (LegacyDevOrder)
                        {
                            gBS->FreePool (LegacyDevOrder);
                        }

                    }

                    if (gTempLegacyDevOrder)
                    {
                        gBS->FreePool(gTempLegacyDevOrder);
                    }
                }
            }
            else
            {
//		  fwprintf(stderr,L"\nWarning : Setup question '%s' is not imported, as Boot count in the script file mismatches with boot count in NVRAM",SetupQuestion->spScriptVal.cSetupPrompt);
            }
        }

        if (gBootOptions)
        {
            FreeBootOptions();
        }
    }

    return Flag;
}

BOOLEAN ImportLegacyDevOrderControlToNVRAM( SETUP_QUESTION_LIST *SetupQuestion, UINT8 *DataTable, UINT8 *HIIDb, CONTROL_INFO *Control )
{
    LEGACY_ORDER_ENTRY *LegacyDevPtr = (LEGACY_ORDER_ENTRY *)NULL;
    UINT64 DevOrderSize = 0;
    UINT8 *NewOrder = 0;       // buffer for variable update
    UINT8 *TempDevOrder = (UINT8 *)NULL;	// working buffer for order entry from script
    LEGACY_ORDER_ENTRY *TempDevPtr = (LEGACY_ORDER_ENTRY *)NULL;
    UINT32 TempSize = 0;       // size of order entry from script
    UINT64 VarSize = 0;
    UINT64 TempDevOrderSize = 0;
    UINT8 DeviceType = 0;
    UINT16 Index = 0;
    wchar_t *DeviceTypeStr = (wchar_t *)NULL;
    CHAR8 *DPString = (CHAR8 *)NULL;
    UINT16 Length = 0;
    UINT16 OrderIndex = 0;

    UINT64 LegacyDevOrderCount = 0;
    UINT8 *LegacyDevOrder = NULL;

    /*
    Limitations:
      1. An order may be replaced but neither created nor deleted.
      2. Only first occurence in script ends up in a call to this function.
         This is because a single control generates what look like multiple
         controls in the script.
      3. Changes that result in variable length change are ignored.
      4. LegacyDevChecksum variable is not updated.
    */

    BOOLEAN Flag = FALSE;

    if ( SetupQuestion )
    {
        // Verify that the setup question is actually pointing to LegacyDevOrder Setup Question
        Flag = _VerifySpecialSetupQuestion( SetupQuestion, DataTable, HIIDb, Control );

        if ( Flag )
        {
            if ((SetupQuestion->spStatus.uOptimalSetting || SetupQuestion->spStatus.uFailSafeSetting) && (FALSE == g_QuietMode) )
            {
                DEBUG((DEBUG_ERROR,"Warning : Special controls should not have BIOS/MFG defaults entry in the script file \n"));
            }

            LegacyDevOrder = GetVariableByName( L"LegacyDevOrder", &LegacyDevOrderCount );

            LegacyDevPtr = ( LEGACY_ORDER_ENTRY * )LegacyDevOrder;
            DevOrderSize = TempDevOrderSize = LegacyDevOrderCount;

            if ( LegacyDevPtr )
            {
                // Get DeviceType String
                for ( Index = 1; Index <= GetBBSDeviceCount(); Index++ )
                {
                    // Compare DeviceType String with Setup Question Prompt
                    DeviceTypeStr = GetDevicePathTypeString( Index );

                    DPString = ( CHAR8 * )AllocateZeroPool( sizeof( CHAR8 ) * (StrLen( DeviceTypeStr ) + 1) );

                    if ( DPString == NULL )
                    {
                        throw (L"Memory Allocation Failure");
                    }

                    ConvertChar16to8Length( ( char * )DPString, DeviceTypeStr, StrLen( DeviceTypeStr ));

                    // Check if DevicePath String is part of Setup Question Prompt
                    if ( AsciiStrStr( SetupQuestion->spScriptVal.cSetupPrompt, ( char * )DPString ) != NULL )
                    {
                        if ( DPString )
                        {
                            gBS->FreePool( DPString );
                        }

                        break;
                    }

                    if ( DPString )
                    {
                        gBS->FreePool( DPString );
                    }
                }

                // Check if Index is Valid
                if ( Index == GetBBSDeviceCount() )
                {
                    // device type not found in table
                    goto DONE;
                }

                DeviceType = GetBBSDeviceTypeByIndex( Index - 1 );

                // Iterate LegacyDevOrder for DeviceType
                Index = 0;

                do
                {
                    if ( LegacyDevPtr->DeviceType == DeviceType )
                    {
                        // For matching Dev Path get setup question order and enter in temp LegacyDevOrder
                        OrderIndex = 0;

                        // Length is SetupQuestion->spScriptVal.bValue + size of Length field
                        Length = ( (UINT16) SetupQuestion->spScriptVal.bValue + 1 ) * sizeof( UINT16 );

                        TempDevOrder = (UINT8 *)AllocateZeroPool(sizeof(UINT8) * (TempSize = Length + sizeof(UINT32)));
                        if ( TempDevOrder == NULL )
                        {
                            throw (L"Memory Allocation Failure");
                        }
						
						TempDevPtr = (LEGACY_ORDER_ENTRY *)TempDevOrder;
									               
                        //Copy DeviceType
                        TempDevPtr->DeviceType = LegacyDevPtr->DeviceType;

                        TempDevPtr->Length = Length;

                        for ( OrderIndex = 0; OrderIndex < SetupQuestion->spScriptVal.bValue; OrderIndex++ )
                        {
                            // Copy DeviceOrder (structure not packed!)
                            ((UINT16 *)(TempDevOrder + sizeof(UINT32) + sizeof(UINT16)))[OrderIndex] = SetupQuestion->spScriptVal.bOrder[OrderIndex];
                        }

                        break;
                    }

                    // Update Index and Move to Next Order
                    Index += sizeof( UINT32 ) + LegacyDevPtr->Length;
                    LegacyDevPtr = ( LEGACY_ORDER_ENTRY * )(( UINT8 * )LegacyDevPtr + sizeof( UINT32 ) + LegacyDevPtr->Length );
                } while ( Index < DevOrderSize );

                // Save Value back to NVRAM
                if ( Index < DevOrderSize )
                {
                    //SetNVRAMVariable( L"LegacyDevOrder", ( UINT8 * )&LegacyDevGuid, Attributes, TempDevOrderSize, TempLegacyDevOrder );
                    // compute size of new variable
                    VarSize = TempDevPtr->Length - LegacyDevPtr->Length;
                    VarSize += DevOrderSize;
                    NewOrder = (UINT8 *)AllocateZeroPool((UINT16)VarSize);

                    if ( NewOrder == NULL )
                    {
                        throw (L"Memory Allocation Failure");
                    }

                    // copy data before updated listorder
                    CopyMem(NewOrder, LegacyDevOrder, Index);
                    // copy updated listorder
					if(TempDevOrder != NULL)
					    CopyMem(NewOrder + Index, TempDevOrder, TempSize);
                    // copy data after updated listorder
					CopyMem(NewOrder + Index + TempSize, (char *)LegacyDevPtr + LegacyDevPtr->Length + sizeof(UINT32), (UINT16)(DevOrderSize - LegacyDevPtr->Length - sizeof(UINT32) - Index));

                    // SetQuestion value cannot change the size of a variable
                    // so ignore for now
                    if (VarSize == LegacyDevOrderCount)
                    {
                        SceSetQuestionValue( (UINT16)Control->VariableStorage, Control->DataOffset, ( UINT16 )VarSize, NewOrder  );
                    }

                    if ( TempDevOrder )
                    {
                        gBS->FreePool( TempDevOrder );
                    }
                }
                else
                {
                    // didn't find in variable
                    Flag = FALSE;
                }
            }
        }
    }

DONE:

    if (NewOrder)
    {
        gBS->FreePool(LegacyDevOrder);
        LegacyDevOrder = NewOrder;
        LegacyDevOrderCount = VarSize;
    }

    return Flag;
}

UINT32 GetHiiLanguages( UINT8 *IFRDataTable, VOID* HiiPackage, LANGUAGE_DATA **Language )
{
    UINT32 LangCount;
#if 0

    if ( UEFI_20_VERSION == gUEFIVersion )
    {
        LangCount = GetUefi20HiiLanguages( IFRDataTable, HiiPackage, Language );
    }
    else if ( UEFI_21_VERSION == gUEFIVersion )
#endif
        LangCount = GetUefi21HiiLanguages( IFRDataTable, HiiPackage, Language );

    return LangCount;

}

UINT16 GetLangDataWidth()
{

#if 0

    if ( UEFI_20_VERSION == gUEFIVersion )
    {
        return GetUEFI20LangDataWidth();
    }
    else
    {
#endif
        return GetUEFI21LangDataWidth();
#if 0
    }

#endif
}

VOID FreeBootOptions()
{
    int i;

    for (i = 0; i < gBootCount; i++)
    {
        if (gBootOptions[i])
        {
            gBS->FreePool(gBootOptions[i]);
        }
    }

    if (gBootOptions)
    {
        gBS->FreePool(gBootOptions);
        gBootOptions = NULL;
    }
}
UINT8 *wchar_bitmap       = NULL;
UINTN  wchar_bitmap_size;

static UINT8  BitMask[] = {
  0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80
  };

#define WHICH8(c)     ((unsigned short)(c) >> 3)
#define WHICH_BIT(c)  (BitMask[((c) & 0x7)])
#define BITMAP64      ((UINT64 *)bitmap)

/** A sequence of calls to the wcstok function breaks the wide string pointed
    to by s1 into a sequence of tokens, each of which is delimited by a wide
    character from the wide string pointed to by s2. The third argument points
    to a caller-provided wchar_t pointer into which the wcstok function stores
    information necessary for it to continue scanning the same wide string.

    The first call in a sequence has a non-null first argument and stores an
    initial value in the object pointed to by ptr. Subsequent calls in the
    sequence have a null first argument and the object pointed to by ptr is
    required to have the value stored by the previous call in the sequence,
    which is then updated. The separator wide string pointed to by s2 may be
    different from call to call.

    The first call in the sequence searches the wide string pointed to by s1
    for the first wide character that is not contained in the current separator
    wide string pointed to by s2. If no such wide character is found, then
    there are no tokens in the wide string pointed to by s1 and the wcstok
    function returns a null pointer. If such a wide character is found, it is
    the start of the first token.

    The wcstok function then searches from there for a wide character that is
    contained in the current separator wide string. If no such wide character
    is found, the current token extends to the end of the wide string pointed
    to by s1, and subsequent searches in the same wide string for a token
    return a null pointer. If such a wide character is found, it is overwritten
    by a null wide character, which terminates the current token.

    In all cases, the wcstok function stores sufficient information in the
    pointer pointed to by ptr so that subsequent calls, with a null pointer for
    s1 and the unmodified pointer value for ptr, shall start searching just
    past the element overwritten by a null wide character (if any).

    @return   The wcstok function returns a pointer to the first wide character
              of a token, or a null pointer if there is no token.
**/
wchar_t *Bcpwcstok(wchar_t *  s1, const wchar_t *  s2, wchar_t **  ptr)
{
  wchar_t        *Token = NULL;
  int             index;
  UINT8           bit;

  if(     (s1 == NULL)
      &&  ((s1 = *ptr) == NULL))
  {
    return  NULL;
  }

  // s2 can be different on each call, so build the bitmap each time.
  BcpBuildBitmap( wchar_bitmap, s2, wchar_bitmap_size);

  // skip leading delimiters: all chars in s2
  for( ; *s1 != 0; ++s1) {
    index = WHICH8(*s1);
    bit = WHICH_BIT(*s1);
    if( (wchar_bitmap[index] & bit) == 0)   break;
  }
  if( *s1 != 0)
  {
    // Remember this point, it is the start of the token
    Token = s1++;

    // find the next delimiter and replace it with a '\0'
    for( ; *s1 != 0; ++s1) {
      index = WHICH8(*s1);
      bit = WHICH_BIT(*s1);
      if( (wchar_bitmap[index] & bit) != 0) {
        *s1++ = 0;
        *ptr = s1;
        return Token;
      }
    }
  }
  *ptr = NULL;
  return Token;
}

void
BcpBuildBitmap(unsigned char * bitmap, const wchar_t *s2, UINTN n)
{
  UINT8 bit;
  UINTN index;

  //// Initialize bitmap.  Bit 0 is always 1 which corresponds to '\0'
  //for (BITMAP64[0] = index = 1; index < n; index++)
  //  BITMAP64[index] = 0;
  (void)SetMem16( (wchar_t *)bitmap, 0, (UINT16)n / sizeof(wchar_t));
  bitmap[0] = 1;

  // Set bits in bitmap corresponding to the characters in s2
  for (; *s2 != 0; ++s2) {
    index = WHICH8(*s2);
    bit = WHICH_BIT(*s2);
    bitmap[index] |= bit;
  }
}

