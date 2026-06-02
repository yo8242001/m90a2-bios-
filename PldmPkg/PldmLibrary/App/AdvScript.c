//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AdvScript.c
    Contain functions for script import.
**/
//----------------------------------------------------------------------------

#define _EFI 1

//extern "C"
//{
#define _UEFI21 1
#include "Efi.h"

#include "AmiSceCommon.h"
#include "Library/MemoryAllocationLib.h"
#include "Library/BaseMemoryLib.h"
#include "os_hook.h"
#include "types.h"
//#include "PldmApi.h"
#include "AdvScript.h"
#include "Utilities.h"

typedef GUID AMI_GUID;
//Variables to be initialzed for StdLib functions
extern int __sse2_available;
//extern struct  __MainData  *gMD;
struct __filedes   *gMfd;
extern EFI_BOOT_SERVICES *gBS;


#if defined(_LNX) || defined(_BSD) || defined(_EFI)
#include "../LIB/UEFI20HIIParser.h"
#include "../LIB/UEFI20StringManagement.h"
#include "../LIB/UEFI21HIIParser.h"
#else
#include "Lib/Uefi20StringManagement.h"
#include "Lib/Uefi20HiiParser.h"
#include "Lib/Uefi21HiiParser.h"
#endif
#include "Special.h"
#include "UEFI21Variable.h"

#if defined(_LNX) || defined(_BSD)
#include "os_hook.h"
#endif

//std and mfg defaults variable name
#define MFG_DEFAULTS L"MfgDefaults"
#define STD_DEFAULTS L"StdDefaults"

#define VALUE_OFFSET  17
#define EFI_IFR_NUMERIC_OP 0x07 // defined the macro here, as including EfiCommon.h leads to lot of redifinition errors
#define EFI_IFR_STRING_OP 0x1C
#define EFI_IFR_CHECKBOX_OP 0x06
#define SPACE_WCHAR L" "

BOOLEAN gIsStdBuf = 0;
BOOLEAN gIsMfgBuf = 0;
char	*gpStdBuf =(char *) NULL;
char	*gpMfgBuf =(char *) NULL;
UINT32	gu32StdAttributes = 0;
UINT32	gu32MfgAttributes = 0;
UINT64	gu64StdSize = 0;
UINT64	gu64MfgSize = 0;
UINT8	gu8ErasePolarity = 0xFF;

wchar_t *gBuffer = NULL;

BOOLEAN g_QuietMode = FALSE; // True, if /q switch is present
UINT8 gUEFIVersion = 0; //UEFI version of BIOS
BOOLEAN gUEFI21 = FALSE;// True, if /u switch is present
BOOLEAN gStdDefaults = FALSE; //True , if /ds switch is present
BOOLEAN gMfgDefaults = FALSE; //True , if /dm switch is present
BOOLEAN gMapLang = TRUE; //True , if /lang switch is present
extern bool ParseScriptFileAndUpdateData (CHAR8 *fpScriptFile, FILE *fpTransFile, BYTE bBiosIdMask, unsigned int HIICrc);
extern wchar_t *UEFI21HiiGetString( UINT8 *PackageList, VOID* HiiPackage, UINT16 Token ,BOOLEAN MapLang);
//extern VOID MemAllocFailure();
BOOLEAN ValidateValue(CONTROL_INFO* Control, UINT64 pValue);
VOID _GetStdMfgDefaultsBuffer();
VOID _SetStdMfgDefaultsBuffer();
BOOLEAN _GetStdDefaults(CONTROL_INFO* Control);
BOOLEAN _GetMfgDefaults(CONTROL_INFO* Control);
BOOLEAN _SetStdDefaults(CONTROL_INFO* Control);
BOOLEAN _SetMfgDefaults(CONTROL_INFO* Control);
VOID _FreeSetupQuestionList();
VOID _FreeVariableList();
extern VOID _Wnstrcpy(unsigned short *NarrowName, wchar_t *WideName);
UINT16 _GetUefiControlPrompt( UINT8 *ifr );
CONTROL_INFO *GetNextControl(UINT8 *CurrentForm, UINT8 * , HII_DATA *AmisceData , UINT8 **CurrentControl);
extern BOOLEAN _VerifySpecialSetupQuestion( SETUP_QUESTION_LIST *SetupQuestion, UINT8 *DataTable, UINT8 *HIIDBData, CONTROL_INFO *Control );
extern VOID ExitStatus(int status);
wchar_t *PldmGetHiiString( UINT8 *DataTable, UINT8 *HiiData, UINT16 Token ,BOOLEAN MapLangFlag)
{
  wchar_t *Text = (wchar_t *)NULL;

  if( UEFI_20_VERSION == gUEFIVersion )
  {
#if 0
	Text = UEFI20HiiGetString( DataTable, HiiData, Token );
#endif
  }
  else if(UEFI_21_VERSION == gUEFIVersion )
  {
	Text = UEFI21HiiGetString( DataTable, HiiData, Token ,MapLangFlag);
  }
  return Text;
}

BOOLEAN _ImportSpecialControlToNVRAM( SETUP_QUESTION_LIST *SetupQuestion, UINT8 *DataTable, UINT8 *HiiData, CONTROL_INFO *Control )
{
  BOOLEAN Flag = FALSE;

  switch( GetSpecialKey( Control->ConditionalVariable[0] ))
  {
  case LANGUAGE_CONTROL:
  case PLATFORM_LANGUAGE_CONTROL:
    Flag = ImportLanguageControlToNVRAM( SetupQuestion, DataTable, HiiData, Control );
    break;
  case BOOT_ORDER_CONTROL:
    Flag = ImportBootOrderContrlToNVRAM( SetupQuestion, DataTable, HiiData, Control );
    break;
  case LEGACY_DEV_ORDER_CONTROL:
    Flag = ImportLegacyDevOrderControlToNVRAM( SetupQuestion, DataTable, HiiData, Control );
    break;
  default:
    break;
  }

  return Flag;
}

void FreeLanguageBuffer()
{
	UINT32 Index = 0;
	if(gLanguages)
	{
		while ( Index < gLangCount )
		{
			if ( NULL != gLanguages[Index].LangCode )
			    gBS->FreePool(gLanguages[Index].LangCode);
			Index ++;
		}
		gBS->FreePool(gLanguages);
  		gLanguages = NULL;
	}
}


VOID _GetStdMfgDefaultsBuffer()
{
	GUID DefaultsGuid =
		{ 0x4599d26f, 0x1A11, 0x49b8, { 0xb9, 0x1f, 0x85, 0x87, 0x45, 0xcf, 0xf8, 0x24 } };

	gu32StdAttributes = 0;
	gu64StdSize = 0;
	gpStdBuf = ( char* )VarGetNvramName( STD_DEFAULTS, &DefaultsGuid, &gu32StdAttributes, (UINTN *)&gu64StdSize );
	if(gpStdBuf != NULL)
		gIsStdBuf = 1;

	gu32MfgAttributes = 0;
	gu64MfgSize = 0;
	gpMfgBuf = ( char* )VarGetNvramName( MFG_DEFAULTS, &DefaultsGuid, &gu32MfgAttributes, (UINTN *)&gu64MfgSize );
	if(gpMfgBuf != NULL)
		gIsMfgBuf = 1;
}

VOID _SetStdMfgDefaultsBuffer()
{
	GUID DefaultsGuid =
		{ 0x4599d26f, 0x1A11, 0x49b8, { 0xb9, 0x1f, 0x85, 0x87, 0x45, 0xcf, 0xf8, 0x24 } };
	UINT32 Status = 0;

	if(gIsStdBuf)
	{
		NvramLibInit(gpStdBuf, (UINTN)gu64StdSize, 0xff);
		NvramCompact();
		Status = SetNVRAMVariable( STD_DEFAULTS, ( UINT8 * )&DefaultsGuid,
							gu32StdAttributes, gu64StdSize, (UINT8*)gpStdBuf);
		//if( Status )
			//fwprintf( stderr, L"Error Writing Variable %"_S L"to NVRAM\n", STD_DEFAULTS );
	}

	if(gIsMfgBuf)
	{
		Status = SetNVRAMVariable( MFG_DEFAULTS, ( UINT8 * )&DefaultsGuid,
							gu32MfgAttributes, gu64MfgSize, (UINT8*)gpMfgBuf);
		//if( Status )
		//	fwprintf( stderr, L"Error Writing Variable %"_S L"to NVRAM\n", MFG_DEFAULTS );
	}
}

BOOLEAN _GetStdDefaults(CONTROL_INFO* Control)
{
	UINTN DataSize = 0;
	char* Data = (char* )NULL;
	unsigned int Attributes = 0;
	CHAR16 VarName[MAX_LENGTH] = {0};
	VARIABLE* lpVar = (VARIABLE*)AllocateZeroPool(1 * sizeof(VARIABLE));
	EFI_STATUS Status;

	if(NULL == lpVar)
		throw(L"Memory Allocation Failure");

	if ( !GetVariableById(Control->VariableStorage, lpVar) )
	{
	    gBS->FreePool(lpVar);
		return 0;
	}

	if(gpStdBuf == NULL)
		return 0;
	if(gu8ErasePolarity == 0xFF)
		NvramLibInit(gpStdBuf, (UINTN)gu64StdSize, 0x01); //Assume erase polarity as 1, if erase polarity is not known
	else
		NvramLibInit(gpStdBuf, (UINTN)gu64StdSize, gu8ErasePolarity); //Use gu8ErasePolarity, if it's known. (0 or 1)

	#if defined(_LNX) || defined(_BSD)
		_Wnstrcpy(VarName,lpVar->VariableName);
	#else
		_Wnstrcpy(VarName,lpVar->VariableName);
	#endif

	Status = SceGetVariable(
		VarName, &lpVar->VariableGuid,
		&Attributes,
		&DataSize, NULL);

	if(gu8ErasePolarity == 0xFF) // Execute only if gu8ErasePolarity is not known
	{
		if(DataSize != 0)
			gu8ErasePolarity = 0x01; //Erase polarity is 1, if variable size is non-zero
		else
		{
			NvramLibInit(gpStdBuf, (UINTN)gu64StdSize, 0x00); //Assume erase polarity as 0, if variable size is 0 when using erase polarity 1

			Status = SceGetVariable(
				VarName, &lpVar->VariableGuid,
				&Attributes,
				&DataSize, NULL);

			if(DataSize != 0)
				gu8ErasePolarity = 0x00; //Erase polarity is 0, if variable size is non-zero
		}
	}

	if (Status == EFI_BUFFER_TOO_SMALL)
	{
		Data = (char*)AllocateZeroPool(DataSize * sizeof(char));
		if (Data == NULL)
		{
		    gBS->FreePool(lpVar);
			throw(L"Memory Allocation Failure");
		}
		Status = SceGetVariable(
			VarName, &lpVar->VariableGuid,
			&Attributes,
			&DataSize, Data);
	}
	if((Status == FV_SUCCESS) || (Control->DataOffset < DataSize))
	{
	    SetMem(&Control->ValueInfo->OptimalDefaults, sizeof(UINT64),0);
		CopyMem(&Control->ValueInfo->OptimalDefaults, Data + Control->DataOffset, Control->DataWidth);
		//memcpy(OptimalBuffer, Data + Control->DataOffset, Control->DataWidth);
	}
	if(Status || (Control->DataOffset >= DataSize))
	{
		if(Data)
			gBS->FreePool(Data);
		gBS->FreePool(lpVar);
		return 0;
	}


	gBS->FreePool(Data);
	gBS->FreePool(lpVar);
	return 1;
}

BOOLEAN _GetMfgDefaults(CONTROL_INFO* Control)
{
	UINTN DataSize = 0;
	char* Data = (char*)NULL;
	unsigned int Attributes = 0;
	CHAR16 VarName[MAX_LENGTH] = {0};
	VARIABLE* lpVar = (VARIABLE*)AllocateZeroPool(1 * sizeof(VARIABLE));
	EFI_STATUS Status;

	if(NULL == lpVar)
		throw(L"Memory Allocation Failure");

	if ( !GetVariableById(Control->VariableStorage, lpVar) )
	{
	    gBS->FreePool(lpVar);
		return 0;
	}
	
	if(gpMfgBuf == NULL)
		return 0;
	if(gu8ErasePolarity == 0xFF)
		NvramLibInit(gpMfgBuf, (UINTN)gu64MfgSize, 0x01);
	else
		NvramLibInit(gpMfgBuf, (UINTN)gu64MfgSize, gu8ErasePolarity);

	#if defined(_LNX) || defined(_BSD)
		_Wnstrcpy(VarName,lpVar->VariableName);
	#else
		StrCpy((wchar_t*)VarName,(const wchar_t*)lpVar->VariableName);
	#endif
	Status = SceGetVariable(
		VarName, &lpVar->VariableGuid,
		&Attributes,
		&DataSize, NULL);

	if(gu8ErasePolarity == 0xFF)
	{
		if(DataSize != 0)
			gu8ErasePolarity = 0x01;
		else
		{
			NvramLibInit(gpMfgBuf, (UINTN)gu64MfgSize, 0x00);

			Status = SceGetVariable(
				VarName, &lpVar->VariableGuid,
				&Attributes,
				&DataSize, NULL);

			if(DataSize != 0)
				gu8ErasePolarity = 0x00;
		}
	}

	if (Status == EFI_BUFFER_TOO_SMALL)
	{
		Data = (char*)AllocateZeroPool(DataSize);
		if (Data == NULL)
		{
		    gBS->FreePool(lpVar);
			throw(L"Memory Allocation Failure");
		}
		Status = SceGetVariable(
			VarName, &lpVar->VariableGuid,
			&Attributes,
			&DataSize, Data);
	}
	if((Status == FV_SUCCESS) && (Control->DataOffset < DataSize))
	{
	    SetMem(&Control->ValueInfo->FailSafeDefaults, sizeof(UINT64),0);
		CopyMem(&Control->ValueInfo->FailSafeDefaults, Data + Control->DataOffset, Control->DataWidth);
	}
	if(Status || (Control->DataOffset >= DataSize))
	{
		if(Data)
		    gBS->FreePool(Data);
		gBS->FreePool(lpVar);
		return 0;
	}

	gBS->FreePool(Data);
	gBS->FreePool(lpVar);
	return 1;
}

BOOLEAN _SetStdDefaults(CONTROL_INFO* Control)
{
	UINTN DataSize = 0;
	char* Data = (char*)NULL;
	unsigned int Attributes = 0;
	CHAR16 VarName[MAX_LENGTH] = {0};
	VARIABLE* lpVar = (VARIABLE*)AllocateZeroPool(1 * sizeof(VARIABLE));
	EFI_STATUS Status;

	if(NULL == lpVar)
		throw(L"Memory Allocation Failure");

	if ( !GetVariableById(Control->VariableStorage, lpVar) )
	{
	    gBS->FreePool(lpVar);
		return 0;
	}

	if(gpStdBuf == NULL)
		return 0;
	if(gu8ErasePolarity == 0xFF)
		NvramLibInit(gpStdBuf, (UINTN)gu64StdSize, 0x01);
	else
		NvramLibInit(gpStdBuf, (UINTN)gu64StdSize, gu8ErasePolarity);

	#if defined(_LNX) || defined(_BSD)
		_Wnstrcpy(VarName, lpVar->VariableName);
	#else
		StrCpy((wchar_t*)VarName,(const wchar_t*)lpVar->VariableName);
	#endif
	Status = SceGetVariable(
		VarName, &lpVar->VariableGuid,
		&Attributes,
		&DataSize, NULL);

	if(gu8ErasePolarity == 0xFF)
	{
		if(DataSize != 0)
			gu8ErasePolarity = 0x01;
		else
		{
			NvramLibInit(gpStdBuf, (UINTN)gu64StdSize, 0x00);

			Status = SceGetVariable(
				VarName, &lpVar->VariableGuid,
				&Attributes,
				&DataSize, NULL);

			if(DataSize != 0)
				gu8ErasePolarity = 0x00;
		}
	}

	if (Status == EFI_BUFFER_TOO_SMALL)
	{
		Data = (char*)AllocateZeroPool(DataSize);
		if (Data == NULL)
		{
		    gBS->FreePool(lpVar);
			throw(L"Memory Allocation Failure");
		}
		Status = SceGetVariable(
			VarName, &lpVar->VariableGuid,
			&Attributes,
			&DataSize, Data);
	}
	if((Status == FV_SUCCESS) && (Control->DataOffset < DataSize))
	{
	    CopyMem(Data + Control->DataOffset, &Control->ValueInfo->OptimalDefaults, Control->DataWidth);
		Status = SetVariable(
			VarName, &lpVar->VariableGuid,
			Attributes,
			DataSize, Data);
	}
	if(Status || (Control->DataOffset >= DataSize))
	{
		if(Data)
			gBS->FreePool(Data);
		gBS->FreePool(lpVar);
		return 0;
	}

	NvramCompact();  //makes sure no wasted space is left in nvram data area
	gBS->FreePool(Data);
	gBS->FreePool(lpVar);
	return 1;

}

BOOLEAN _SetMfgDefaults(CONTROL_INFO* Control)
{
	UINTN DataSize = 0;
	char* Data = (char*) NULL;
	unsigned int Attributes = 0;
	CHAR16 VarName[MAX_LENGTH] = {0};
	VARIABLE* lpVar = (VARIABLE*)AllocateZeroPool(1 * sizeof(VARIABLE));
	EFI_STATUS Status;

	if(NULL == lpVar)
		throw(L"Memory Allocation Failure");

	if ( !GetVariableById(Control->VariableStorage, lpVar) )
	{
	    gBS->FreePool(lpVar);
		return 0;
	}

	if(gpMfgBuf == NULL)
		return 0;
	if(gu8ErasePolarity == 0xFF)
		NvramLibInit(gpMfgBuf, (UINTN)gu64MfgSize, 0x01);
	else
		NvramLibInit(gpMfgBuf, (UINTN)gu64MfgSize, gu8ErasePolarity);

	#if defined(_LNX) || defined(_BSD)
   		_Wnstrcpy(VarName, lpVar->VariableName);
    #else
	    _Wnstrcpy(VarName,lpVar->VariableName);
    #endif

	Status = SceGetVariable(
		VarName, &lpVar->VariableGuid,
		&Attributes,
		&DataSize, NULL);

	if(gu8ErasePolarity == 0xFF)
	{
		if(DataSize != 0)
			gu8ErasePolarity = 0x01;
		else
		{
			NvramLibInit(gpMfgBuf, (UINTN)gu64MfgSize, 0x00);

			Status = SceGetVariable(
				VarName, &lpVar->VariableGuid,
				&Attributes,
				&DataSize, NULL);

			if(DataSize != 0)
				gu8ErasePolarity = 0x00;
		}
	}

	if (Status == EFI_BUFFER_TOO_SMALL)
	{
		Data = (char*)AllocateZeroPool(DataSize);
		if (Data == NULL)
		{
		    gBS->FreePool(lpVar);
			throw(L"Memory Allocation Failure");
		}
		Status = SceGetVariable(
			VarName, &lpVar->VariableGuid,
			&Attributes,
			&DataSize, Data);
	}
	if((Status == FV_SUCCESS) && (Control->DataOffset < DataSize))
	{
	    CopyMem(Data + Control->DataOffset, &Control->ValueInfo->FailSafeDefaults, Control->DataWidth);
		Status = SetVariable(
			VarName, &lpVar->VariableGuid,
			Attributes,
			DataSize, Data);
	}
	if(Status || (Control->DataOffset >= DataSize))
	{
		if(Data)
		    gBS->FreePool(Data);
		gBS->FreePool(lpVar);
		return 0;
	}

	NvramCompact();  //makes sure no wasted space is left in nvram data area
	gBS->FreePool(Data);
	gBS->FreePool(lpVar);
	return 1;
}

// Return data address and length of a variable nested inside "StdDefaults"
VOID *GetVarFromDefaults(wchar_t *Name, EFI_GUID *Guid, UINT32 *Attributes, UINT32 *Size)
{
	CHAR16 Name16[MAX_LENGTH];
	EFI_STATUS Status;
	UINTN VarSize = 0;
	*Size = 0;
	if (gpStdBuf == 0)
		return NULL;
	_Wnstrcpy(Name16, Name);
	if(gu8ErasePolarity == 0xFF)
		NvramLibInit(gpStdBuf, (UINTN)gu64StdSize, 0x01); 
	else
		NvramLibInit(gpStdBuf, (UINTN)gu64StdSize, gu8ErasePolarity); 
    Status = SceGetVariable(
		Name16, Guid,
		Attributes,
		&VarSize, 0);
	*Size = (UINT32)VarSize;

	if(gu8ErasePolarity == 0xFF)
	{	// erase polarity not currently known
		if(Size != 0)
			gu8ErasePolarity = 0x01;
		else
		{
			NvramLibInit(gpStdBuf, (UINTN)gu64StdSize, 0x00);

			Status = SceGetVariable(
				Name16, Guid,
				Attributes,
				&VarSize, NULL);
            *Size = (UINT32)VarSize;
			if(Size != 0)
				gu8ErasePolarity = 0x00;
		}
	}
	if (Status == EFI_BUFFER_TOO_SMALL)
	{
 		void *Data;
		Data = AllocateZeroPool(*Size);
		if (Data == NULL)
			throw(L"Memory Allocation failure");
		Status = SceGetVariable(
			Name16, Guid,
			Attributes,
			&VarSize, Data);
		*Size = (UINT32)VarSize;
		return Data;

	}
	return NULL;
}


/**
    To find the version of the System BIOS
     
    @param IN UINT8 * pValue
	
	@retval VOID
     
**/
VOID FindUefiVersion( UINT8 * pValue )
{
	//BOOLEAN UefiVersion = 0;

	if( TRUE == gUEFI21 ) // '/u' switch present
	{
		if( TRUE == IsValidUefi21Pack( pValue))
		{
			gUEFIVersion = UEFI_21_VERSION;
		}
#if 0
		else if( TRUE == IsValidUefi20Pack( pValue ))
		{
			gUEFIVersion = UEFI_20_VERSION;
		}
#endif
		else
		{
			//fwprintf( stderr, L"BIOS UEFI version not supported.\n");
		    ExitStatus(1);
		}
	}
	else // if /u switch is not present
	{
#if 0
		if( TRUE == IsValidUefi20Pack( pValue))
		{
			gUEFIVersion = UEFI_20_VERSION;
		}
#endif
		if( TRUE == IsValidUefi21Pack( pValue ))
		{
			gUEFIVersion = UEFI_21_VERSION;
		}
		else
		{
			//fwprintf( stderr, L"BIOS UEFI version not supported.\n");
		    ExitStatus(1);
		}
	}
}
extern VARIABLE *gVariable;

VOID _FreeVariableList()
{
	VARIABLE *Variable = gVariable;
	VARIABLE *TempVariable = (VARIABLE *)NULL;

	while( Variable )
	{
		if( Variable->VariableBuffer )
		{
			FreePool( Variable->VariableBuffer );
		}
		TempVariable = Variable->Next;
		FreePool( Variable );
		Variable = TempVariable;
	}
    gVariable = 0;
}
//Fix for EIP 87038
//Add function to validate the value
BOOLEAN ValidateValue(CONTROL_INFO* Control, UINT64 pValue)
{

	BOOL Flag=FALSE;
	OPTION_LIST *OptList;

	if( IfControlHasOptions( Control->ControlType ) == TRUE )
	{
		OptList = ( OPTION_LIST * )Control->ValueInfo->Options;
		for( ; OptList; OptList = OptList->Next )
		{
		  if( OptList->Value == pValue)
		  {
			return 1;
		  }
		}
		if(Flag==FALSE)
		{
			return 0;
		}
	}

	return 1;
}

/**
    Clean up data as required by the exit() function.

    @param  INTN

    @retval VOID

**/

/*
void	CleanUpPldmLibrary(INTN ExitVal)
{
	void (*CleanUp)(void);   // Pointer to Cleanup Function
	int i = 0;

	if(gMD != NULL) {
		gMD->ExitValue = (int)ExitVal;
		CleanUp = gMD->cleanup; // Preserve the pointer to the Cleanup Function

		// Call all registered atexit functions in reverse order
		i = gMD->num_atexit;
		if( i > 0) {
			do {
				(gMD->atexit_handler[--i])();
			} while( i > 0);
		}

		if (CleanUp != NULL) {
			CleanUp();
		}
	}
	for(i = OPEN_MAX - 1; i >= 0; --i) {
			(void)close(i);   // Close properly handles closing a closed file.
		}

		 Free the global MainData structure 
		if(gMD != NULL) {
			if(gMD->NCmdLine != NULL) {
				FreePool( gMD->NCmdLine );
			}
			FreePool( gMD );
		}
}
*/

/**
    Initialize gMD structure, which is used by StdLib library functions.

    @param  INTN

    @retval VOID

**/


/*VOID InitializePldmLibrary(VOID)
{
	UINTN   ExitVal;
	UINTN i = 0;
	ExitVal = (INTN)RETURN_SUCCESS;
	gMD = (struct  __MainData  *)AllocateZeroPool(sizeof(struct __MainData));
	if( gMD == NULL ) 
	{
		ExitVal = (INTN)RETURN_OUT_OF_RESOURCES;
	}
	else 
	{
		 Initialize data 
		__sse2_available      = 0;
		_fltused              = 1;
		errno                 = 0;
		EFIerrno              = 0;

		gMD->ClocksPerSecond  = 1;
		gMD->AppStartTime     = (clock_t)((UINT32)time(NULL));

		// Initialize file descriptors
		gMfd = gMD->fdarray;
		for(i = 0; i < (FOPEN_MAX); ++i)
		{
			gMfd[i].MyFD = (UINT16)i;
		}
	}
}*/


