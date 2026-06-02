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

/** @file AdvScript.h
    Contain definitions for advanced script processing.
	
**/
//<AMI_FHDR_END>
#ifndef _ADV_SCRIPT_H_
#define _ADV_SCRIPT_H_

#define _EFI 1

#if defined(_LNX) || defined(_BSD) || defined(_EFI)
#include "../LIB/NvramLib.h"
#include "../LIB/UEFI20Variable.h"
#endif


typedef struct _HII_DATA HII_DATA;
struct _HII_DATA
{
  UINT32 HIIDBCRC;  // CRC32 for the HiiDb
  UINT8 *HIIDBData; // Buffer containing the HII Database
};



typedef struct _CONTROL_RESET_FLAGINFO CONTROL_RESET_FLAGINFO;


struct _CONTROL_RESET_FLAGINFO
{
	UINT16	VariableIndex;
	UINT16 DataOffset;
	UINT16	DataWidth;
	CONTROL_RESET_FLAGINFO  *Next;
};

wchar_t *PldmGetHiiString( UINT8 *DataTable, UINT8 *HiiData, UINT16 Token ,BOOLEAN MapLang);
VOID FindUefiVersion( UINT8 *AmisceData );
//void	CleanUpPldmLibrary(INTN ExitVal);
//VOID InitializePldmLibrary(VOID);
#endif /* _ADV_SCRIPT_H_ */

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

