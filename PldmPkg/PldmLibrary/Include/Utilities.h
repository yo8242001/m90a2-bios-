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

/** @file Utilities.h
	Defined Utilities functions used by Pldm Library
   

**/


//----------------------------------------------------------------------------
#ifndef _UTILITIES_H_
#define _UTILITIES_H_


// return codes
#define SCE_SUCCESS             0
#define SCE_BUFFER_TOO_SMALL    0x85
#define SCE_NOT_FOUND           0x8e
typedef CHAR16 wchar_t;
typedef VOID  *FILE;
VOID *GetNVRAMVariable( wchar_t *Name, UINT8 *VendorGuid, UINT32 *Attributes,
                       UINT64 *VarSize );


wchar_t* ReadUnicodeLine(wchar_t* StrKey, FILE *ParsingFile);

int GetGuidFromString( GUID *Guid, wchar_t *StringGuid );
int SetNVRAMVariable( wchar_t *VariableName, UINT8 *VariableGuid,
                          UINT32 Attributes, UINT64 Size, UINT8 *Buffer );
int GetNextVariable( UINT64 *VariableNameSize, wchar_t *VariableName,
                           GUID *VariableGuid );

UINT8 *GetGuidAsString( GUID *GUID );

wchar_t *GetGuidAsUnicodeString( UINT8 *GUID );
wchar_t *GetCurrentSystemLanguage();
wchar_t *StrToLower(wchar_t *String);
wchar_t* UnicodeLTrim(wchar_t* StrKey);
wchar_t* UnicodeRTrim(wchar_t *StrKey);

char* LTrim( char *StrKey );
char* RTrim( char *StrKey );

#endif /* #ifndef _UTILITIES_H_ */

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
