//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2012, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

//**********************************************************************
// $Header: /Alaska/SOURCE/Core/Modules/NVRAM/NVRAMRead.c 29    11/29/12 5:10p Felixp $
//
// $Revision: 29 $
//
// $Date: 11/29/12 5:10p $
//**********************************************************************
//<AMI_FHDR_START>
//
// Name:	NVRAMRead.c
//
// Description:	NVRAM data area access API
//
//<AMI_FHDR_END>
//**********************************************************************
#include "NVRAM\NVRAM.h"

//Lenovo_eModule_Files_Override Start
//#define VALID_STATE_FLAGS (\
//    EFI_FILE_HEADER_CONSTRUCTION | EFI_FILE_HEADER_VALID |\
//    EFI_FILE_DATA_VALID | EFI_FILE_MARKED_FOR_UPDATE)
//Lenovo_eModule_Files_Override End

//Definitions for Variables that are used
//to store nested defaults images
// {4599D26F-1A11-49b8-B91F-858745CFF824}
const EFI_GUID AmiDefaultsVariableGuid = 
    { 0x4599d26f, 0x1a11, 0x49b8, { 0xb9, 0x1f, 0x85, 0x87, 0x45, 0xcf, 0xf8, 0x24 } };
//const CHAR16 MfgDefaults[] = L"MfgDefaults";
//const CHAR16 StdDefaults[] = L"StdDefaults";
//const EFI_GUID AmiNvramHobGuid = NVRAM_HOB_GUID;

//Low level access routines


/**
  Procedure:   NvGetGuid
  
  @param NVAR* pVar - pointer to Var 
  
  @param NVRAM_STORE_INFO *pInfo - pointer to NVRAM store structure

  @retval EFI_GUID* - pionter to the Var GUID
 
**/
EFI_GUID* NvGetGuid(NVAR* pVar, NVRAM_STORE_INFO *pInfo)
{
    if (pVar->flags&NVRAM_FLAG_GUID) return (EFI_GUID*)(pVar+1);
    else return pInfo->NvramGuidsAddress-*(UINT8*)(pVar+1);
}


/**
  Procedure:   NvGetName
  Description: This function returns pointer to the Var name. 
  
  @param NVAR* pVar - pointer to the Var 
  

  @retval VOID* - pionter to the Var name
 
**/
VOID* NvGetName(NVAR* pVar)
{
    return (INT8*)(pVar+1)+(pVar->flags&NVRAM_FLAG_GUID ? sizeof(EFI_GUID) : 1);
}


/**
  Procedure:   NvGetDataNvar
  Description: This function returns last variable in NVRAM storage. 
  
  @param NVAR* pVar - pointer to the Var 
  @param NVRAM_STORE_INFO *pInfo - pointer to NVRAM store structure

  @retval NVAR* - pointer to the last Var
 
**/
NVAR* NvGetDataNvar(NVAR *pVar, NVRAM_STORE_INFO *pInfo)
{
    NVAR *pLastVar=NULL;
    
    for (
        ; NvIsVariable(pVar,pInfo) //--Check if pVar reccord is correct
        ; pVar = (NVAR*)((UINT8*)pVar + pVar->next)
    )
    {
        if (pVar->next==FLASH_EMPTY_NEXT) return pVar;
        
        pLastVar=pVar;
    }
    
    return pLastVar;
}


/**
  Procedure:   NvGetExtSize
  Description: This function returs pointer to Ext Size feild in Var
  
  @param NVAR* NvStart - pointer to the Var to checksumm  

  @retval UINT16*        Pointer to Ext Size feild in Var
 
**/
VAR_SIZE_TYPE* NvGetExtSize (NVAR* pVar)
{
    return (VAR_SIZE_TYPE*) (((UINT8*) pVar + pVar->size) - sizeof(VAR_SIZE_TYPE));
}


/**
  Procedure:   NvGetExtFlags
  Description: This function returs pointer to Ext Flags feild in Var
  
  @param NVAR* NvStart - pointer to the Var to checksumm

  @retval UINT8*        Pointer to Ext Flags feild in Var
 
**/
UINT8* NvGetExtFlags (NVAR* pVar)
{
    return (UINT8*) ((UINT8*) NvGetExtSize (pVar) - *NvGetExtSize (pVar) + sizeof(VAR_SIZE_TYPE));
}


/**
  Procedure:   NvCalculateNvarChecksum
  Description: This function calculates and Checks the checksum of the Var
  
  @param NVAR* NvStart - pointer to the Var to checksumm
  @param BOOLEAN Calculate - if TRUE - skeep checksumm feild in Var

  @retval UINT8         Checksum value
 
**/
UINT8 NvCalculateNvarChecksum(NVAR* pVar)
{
    UINT8      *p, *Start;
	UINT8		Checksum = 0;

	if (   !(pVar->flags & NVRAM_FLAG_EXT_HEDER)
        || !(*NvGetExtFlags(pVar) & NVRAM_EXT_FLAG_CHECKSUM)
    ) return 0;
    
    //calculate checksum of the variable excluding the header
    Start = (UINT8*)(pVar+1);
	for(p=Start; p < Start+pVar->size - sizeof(NVAR); p++) 
    {
        Checksum += *p; 
    }
    //add variable size
    Start = (UINT8*)&pVar->size;
	for(p=Start; p < Start+sizeof(VAR_SIZE_TYPE); p++) 
    {
        Checksum += *p; 
    }
    //add flags except NVRAM_FLAG_VALID
    Checksum += pVar->flags;

	return 0 - Checksum;
}


/**
  Procedure:   NvGetData
  Description: This function returns last variable in NVRAM storage.
  
  @param NVAR* pVar - pointer to Var 
  @param UINTN NameLength - Length of the Var name
  @param UINTN* pDataSize - pointer to where the site of data returned will be store
  @param NVRAM_STORE_INFO *pInfo - pointer to NVRAM store structure

  @retval VOID* - pointer to the Data
 
**/
VOID* NvGetData(NVAR* pVar, UINTN NameLength, UINTN* pDataSize, NVRAM_STORE_INFO *pInfo)
{
    UINTN DataOffset;
    UINTN ExtSize;

    pVar = NvGetDataNvar(pVar,pInfo);
    
    if (pVar==NULL) return NULL;
    
    DataOffset = sizeof(NVAR);
    
    if (!(pVar->flags&NVRAM_FLAG_DATA_ONLY))
    {
        DataOffset +=  NameLength
                       + (   pVar->flags&NVRAM_FLAG_GUID
                             ? sizeof(EFI_GUID) : 1
                         );
    }
    
    if (pDataSize) 
    {   // if Ext. Header present - get its size
        if (pVar->flags & NVRAM_FLAG_EXT_HEDER) ExtSize = *NvGetExtSize (pVar);
        else ExtSize = 0;
        *pDataSize = pVar->size - DataOffset - ExtSize;
    }
    
    return (INT8*)pVar+DataOffset;
}


/**
  Procedure:   NvIsValid
  Description: This function checks if passed Var is valid. 
  
  @param NVAR* pVar - pointer to the Var

  @retval BOOLEAN - TRUE of FALSE based on result
 
**/
BOOLEAN NvIsValid(NVAR* pVar)
{
    return  ((pVar->flags^~FLASH_EMPTY_FLAG)&NVRAM_FLAG_VALID) &&
            !(pVar->flags&NVRAM_FLAG_DATA_ONLY);
}


/**
  Procedure:   NvIsVariable
  Description: This function checks if pVar reccord is correct. 
  
  @param NVAR* pVar - pointer to Var 
  @param NVRAM_STORE_INFO *pInfo - pointer to NVRAM store structure

  @retval BOOLEAN - TRUE of FALSE based on result
 
**/
BOOLEAN NvIsVariable(NVAR *pVar, NVRAM_STORE_INFO *pInfo)
{
    return
           pVar->signature==NVAR_SIGNATURE
        && pVar->flags!=FLASH_EMPTY_FLAG
//-     && !(pVar->flags&~ALL_FLAGS) //Lenovo_eModule_Files_Override
        && pVar->size!=FLASH_EMPTY_SIZE && pVar->size>sizeof(NVAR)
        && pVar->size<=(pInfo->pEndOfVars-(UINT8*)pVar)
        && (       pVar->next==FLASH_EMPTY_NEXT
               ||     pVar->next>=pVar->size
                   && pVar->next<=(UINT32)(pInfo->pEndOfVars-(UINT8*)pVar) 
           )
        && (      !(pVar->flags & NVRAM_FLAG_EXT_HEDER)
               || !(*NvGetExtFlags (pVar) & NVRAM_EXT_FLAG_CHECKSUM)
               || !(pVar->flags & NVRAM_FLAG_VALID)
               || !NvCalculateNvarChecksum(pVar)
           )
        ;
}


/**
  Procedure:   NvGetNextNvar
  Description: This function returns the next valid Var after pVar. 
  
  @param NVAR* pVar - pointer to Var 
  @param NVRAM_STORE_INFO *pInfo - pointer to NVRAM store structure

  @retval NVAR* - pointer to next valid Var after pVar, NULL - if none
 
**/
NVAR* NvGetNextNvar(NVAR* pVar, NVRAM_STORE_INFO *pInfo)
{
    if (!pVar || pVar >= (NVAR*)pInfo->pEndOfVars) return NULL;
    
    if (NvIsVariable(pVar,pInfo))
    {
        pVar = (NVAR*)((UINT8*)pVar+pVar->size);
        
        if (pVar >= (NVAR*)pInfo->pEndOfVars) return NULL;
    }
    
    do
    {
        if (pVar >= (NVAR*)pInfo->pEndOfVars) return NULL;
        
        //If we found a variable, we are done
        if (NvIsVariable(pVar,pInfo)) return pVar;
        
        //Otherwise, let's check if record size seems valid
        //If size is valid, skip corrupted NVAR
        //Otherwise give up and return NULL
        if (    pVar->size!=FLASH_EMPTY_SIZE
                && pVar->size>sizeof(NVAR)
                && pVar->size<=(pInfo->pEndOfVars-(UINT8*)pVar)
           ) pVar = (NVAR*)((UINT8*)pVar+pVar->size);
        else return NULL;
    }
    while (TRUE);
}


/**
  Procedure:   NvGetNextValid
  Description: This function returns the next valid Var after pVar.
  
  @param NVAR* pVar - pointer to Var 
  @param NVRAM_STORE_INFO *pInfo - pointer to NVRAM store structure

  @retval NVAR* - pointer to next valid Var after pVar, NULL - if none
 
**/
NVAR* NvGetNextValid(NVAR* pVar, NVRAM_STORE_INFO *pInfo)
{
    do
    {
        pVar = NvGetNextNvar(pVar,pInfo);
    }
    while (pVar && !NvIsValid(pVar));
    
    return pVar;
}


/**
  Procedure:   NvGetFirstValid
  Description: This function returns the first valid Var in NVRAM. 
  
  @param NVRAM_STORE_INFO *pInfo - pointer to NVRAM store structure

  @retval NVAR* - pointer to first valid Var in NVRAM, NULL - if none
 
**/
NVAR* NvGetFirstValid(NVRAM_STORE_INFO *pInfo)
{
    NVAR* pNvar = (NVAR*)pInfo->pFirstVar;
    
    //We assume that the first variable pInfo->pFirstVar is non-corrupted.
    //We checked for pInfo->pFirstVar validity
    //during NVRAM_STORE_INFO initialization in NvInitInfoBuffer routine.
    if (!NvIsVariable(pNvar,pInfo)) return NULL;
    
    if (NvIsValid(pNvar)) return pNvar;
    
    return NvGetNextValid(pNvar,pInfo);
}


/**
  Procedure:   NvAttribEq
  Description: This function checks if pNvar attributes ara same with Attributes passed. 
  
  @param NVAR* pNVar - pointer to Var 
  @param UINT32 Attributes - Attributes of Var
  @param NVRAM_STORE_INFO *pInfo - pointer to NVRAM store structure

  @retval NVAR* - pointer to next valid Var after pVar, NULL - if none
 
**/
BOOLEAN NvAttribEq(NVAR* pNvar, UINT32 Attributes, NVRAM_STORE_INFO *pInfo)
{
    //--- By ! we convert integer to boolean
    return        !(pNvar->flags & NVRAM_FLAG_RUNTIME)
              ==  !(Attributes & EFI_VARIABLE_RUNTIME_ACCESS)
            &&    !(pInfo->Flags & NVRAM_STORE_FLAG_NON_VALATILE)
              ==  !(Attributes & EFI_VARIABLE_NON_VOLATILE)
            &&    !(pNvar->flags & NVRAM_FLAG_HARDWARE_ERROR_RECORD)
              ==  !(Attributes & EFI_VARIABLE_HARDWARE_ERROR_RECORD)
            &&    !(pNvar->flags & NVRAM_FLAG_AUTH_WRITE)
              ==  !(Attributes & UEFI23_1_AUTHENTICATED_VARIABLE_ATTRIBUTES)
           ;
}


/**
  Procedure:   NvarEqNvar
  Description: This function verifies if two Var are the same 
  
  @param NVAR *Nvar1 - pointer to the first Var 
  @param[in]NVRAM_STORE_INFO *Info1 - pointer to the first NVRAM_STORE_INFO structure
  @param NVAR *Nvar2 - pointer to the second Var 
  @param [in]NVRAM_STORE_INFO *Info2 - pointer to the second NVRAM_STORE_INFO structure

  @retval VOID
 
**/
BOOLEAN NvarEqNvar(
    NVAR *Nvar1, NVRAM_STORE_INFO *Info1,
    NVAR *Nvar2, NVRAM_STORE_INFO *Info2
)
{
    EFI_GUID *Guid1, *Guid2;
    UINT8 *Name1, *Name2;
    BOOLEAN AsciiName = Nvar1->flags&NVRAM_FLAG_ASCII_NAME;

    if (AsciiName != (Nvar2->flags&NVRAM_FLAG_ASCII_NAME)) return FALSE;

    if (   (Info1->Flags & NVRAM_STORE_FLAG_NON_VALATILE)
            != (Info2->Flags & NVRAM_STORE_FLAG_NON_VALATILE)
       ) return FALSE;

    Guid1=NvGetGuid(Nvar1,Info1);
    Guid2=NvGetGuid(Nvar2,Info2);

    if (guidcmp(Guid1,Guid2)) return FALSE;

    Name1=(UINT8*)NvGetName(Nvar1);
    Name2=(UINT8*)NvGetName(Nvar2);

    if (AsciiName)
    {
        while (*Name1 && *Name1==*Name2) {Name1++; Name2++;}

        if (*Name1!=*Name2) return FALSE;
    }

    else
    {
        CHAR16 *N1 = (CHAR16*)Name1;
        CHAR16 *N2 = (CHAR16*)Name2;

        while (*N1 && *N1==*N2) {N1++; N2++;}

        if (*N1!=*N2) return FALSE;
    }

    return TRUE;
}


/**
  Procedure:   NvVarEq
  Description: This function checks if pNvar GUID and Name ara same with passed one. 
  
  @param NVAR* pNVar - pointer to Var 
  @param CHAR16* sName - Name of the Var to compare 
  @param EFI_GUID* pGuid - pointer to GUID to compare with
  @param UINTN* pNameSize - Pointer to memory where Nane size will be returned
  @param NVRAM_STORE_INFO *pInfo - pointer to NVRAM store structure

  @retval BOOLEAN - TRUE of FALSE based on result
 
**/
BOOLEAN NvVarEq(NVAR* pNvar, CHAR16* sName, EFI_GUID* pGuid, UINTN* pNameSize, NVRAM_STORE_INFO *pInfo)
{
    UINT8 *pVarGuid, *pNameStart, *pN;
    pVarGuid=(UINT8*)NvGetGuid(pNvar,pInfo);
    pN=(UINT8*)NvGetName(pNvar);
    pNameStart=pN;
    //-- Check name if ASCII
    if (pNvar->flags&NVRAM_FLAG_ASCII_NAME)
    {
        while (*pN && *pN==*sName) {pN++; sName++;}
        
        if (*pN!=*sName) return FALSE;
        
        pN++;
    }
    
    else   //-- Check name if Unicode
    {
        CHAR16 *sN=(CHAR16*)pN;
        
        while (*sN && *sN==*sName) {sN++; sName++;}
        
        if (*sN!=*sName) return FALSE;
        
        pN=(UINT8*)++sN;
    }
    
    if (!guidcmp(pVarGuid,pGuid))//---Check GUID
    {
        if (pNameSize) *pNameSize=pN-pNameStart;
        
        return TRUE;
    }
    
    return FALSE;
}


/**
  Procedure:   NvFindVariable
  Description: This function searches for Var with specific GUID and Name. 
  
  @param CHAR16* sName - Name of the Var to search 
  @param EFI_GUID* pGuid - pointer to GUID to search
  @param UINTN* pNameSize - Pointer to memory where Nane size will be returned
  @param NVRAM_STORE_INFO *pInfo - pointer to NVRAM store structure

  @retval  VOID* - Pointer to found Var, NULL - if not found
**/
VOID* NvFindVariable(
    CHAR16* sName, EFI_GUID* pGuid,
    UINTN* pNameSize, NVRAM_STORE_INFO *pInfo
)
{
    NVAR* pNvar = NvGetFirstValid(pInfo);
    
    for (; pNvar; pNvar=NvGetNextValid(pNvar,pInfo))
    {
        if (NvVarEq(pNvar,sName,pGuid,pNameSize,pInfo)) return pNvar;
    }
    
    return NULL;
}


/**
  Procedure:   NvFindVariableByNvar
  Description: This function searches for Var equal to one passed. 
  
  @param  NVAR* SourceNvar - pointer to Var, which need to be found 
  @param NVRAM_STORE_INFO* SourceInfo - pointer to source NVRAM store structure
  @param NVRAM_STORE_INFO* DestInfo - pointer to NVRAM store structure where to search

  @retval  VOID* - Pointer to found Var, NULL - if not found
**/
VOID* NvFindVariableByNvar(NVAR* SourceNvar, 
        NVRAM_STORE_INFO *SourceInfo, NVRAM_STORE_INFO *DestInfo
)
{
    NVAR* pNvar = NvGetFirstValid(DestInfo);
    
    for (; pNvar; pNvar=NvGetNextValid(pNvar,DestInfo))
    {
        if (NvarEqNvar(SourceNvar, SourceInfo, pNvar, DestInfo)) return pNvar;
    }
    
    return NULL;
}


/**
  Procedure:   NvGetAttributesFromNvar
  Description: This function returns the attributes from a given Nvar
  
  @param NVAR* pNVar - pointer to Var 
  @param OPTIONAL OUT UINT32* Attributes - Pointer to memory where Attributes will be returned 
  @param NVRAM_STORE_INFO *pInfo - pointer to NVRAM store structure

  @retval EFI_STATUS - based on result
**/
EFI_STATUS NvGetAttributesFromNvar(
    IN NVAR *pNvar, IN NVRAM_STORE_INFO *pInfo,
    OUT UINT32 *Attributes
)
{
    if (!pNvar || !pInfo || !Attributes) return EFI_INVALID_PARAMETER;
    
    *Attributes = EFI_VARIABLE_BOOTSERVICE_ACCESS;
    if ( pNvar->flags & NVRAM_FLAG_RUNTIME )
        *Attributes|=EFI_VARIABLE_RUNTIME_ACCESS;
    if ( pInfo->Flags & NVRAM_STORE_FLAG_NON_VALATILE )
        *Attributes|=EFI_VARIABLE_NON_VOLATILE;
    if ( pNvar->flags & NVRAM_FLAG_HARDWARE_ERROR_RECORD )
        *Attributes|=EFI_VARIABLE_HARDWARE_ERROR_RECORD;
    if ( pNvar->flags & NVRAM_FLAG_AUTH_WRITE )
        *Attributes|= (UINT8)(*NvGetExtFlags (pNvar) & UEFI23_1_AUTHENTICATED_VARIABLE_ATTRIBUTES);
    
    return EFI_SUCCESS;
}


/**
  Procedure:   NvGetVariableFromNvar
  Description: This function searches for Var with specific GUID and Name.
  
  @param NVAR* pNVar - pointer to Var 
  @param UINTN NameSize - size of the Var name
  @param [out]OPTIONAL UINT32* Attributes - Pointer to memory where Attributes will be returned 
  @param [in][out] UINTN *DataSize - size of Var - if smaller than actual EFI_BUFFER_TOO_SMALL,will be returned and DataSize will be set to actual size needed
  @param [out]VOID *Data - Pointer to memory where Var will be returned
  @param NVRAM_STORE_INFO *pInfo - pointer to NVRAM store structure 
  @param [out]UINT8 *Flags - Pointer to memory where Var Flags will be returned
  
  @retval EFI_STATUS - based on result
**/
EFI_STATUS NvGetVariableFromNvar(
    NVAR *pNvar, UINTN NameSize, OUT UINT32 *Attributes OPTIONAL,
    IN OUT UINTN *DataSize, OUT VOID *Data,
    IN NVRAM_STORE_INFO *pInfo, OUT UINT8 *Flags
)
{
    UINT8* pN;
    UINTN Size;
    
    if (!pNvar || !NvIsVariable(pNvar,pInfo)) return EFI_NOT_FOUND;
    
    if (Attributes)
        NvGetAttributesFromNvar(pNvar, pInfo, Attributes);
    
    // Data
    pN = (UINT8*)NvGetData(pNvar,NameSize,&Size,pInfo);
    
    if (*DataSize<Size) { *DataSize=Size; return EFI_BUFFER_TOO_SMALL;}
    
    *DataSize=Size;
    MemCpy(Data,pN,Size);
    
    if (Flags) *Flags=pNvar->flags;
    
    return EFI_SUCCESS;
}


/**
  Procedure:   NvGetVariable
  Description: This function searches for a Var after Var  with specific GUID and Name.
  
  @param[in] CHAR16 *VariableName - pointer to Var Name in Unicode
  @param[in] EFI_GUID *VendorGuid - pointer to Var GUID
  @param[out] OPTIONAL  UINT32* Attributes - Pointer to memory where Attributes will be returned 
  @param[in][out]UINTN *DataSize - size of Var - if smaller than actual EFI_BUFFER_TOO_SMALL,will be returned and DataSize will be set to actual size needed
  @param[out]VOID *Data - Pointer to memory where Var will be returned
  @param NVRAM_STORE_INFO *pInfo - pointer to NVRAM store structure 
  @param[out]NVAR **Var - pointer to found Var variable
  
  @retval EFI_STATUS - based on result
**/
EFI_STATUS NvGetVariable(
    IN CHAR16 *VariableName, IN EFI_GUID *VendorGuid,
    OUT UINT32 *Attributes OPTIONAL,
    IN OUT UINTN *DataSize, OUT VOID *Data,
    IN NVRAM_STORE_INFO *pInfo, OUT NVAR **Var
)
{
    UINTN NameSize;
    NVAR* pNvar;
    
    if (!VariableName || !VendorGuid || !DataSize || !Data && *DataSize)
        return EFI_INVALID_PARAMETER;
        
    pNvar = (NVAR*)NvFindVariable(VariableName,VendorGuid,&NameSize,pInfo);
    if ((Var != NULL) && (pNvar != NULL))
       *Var = pNvar;
    return NvGetVariableFromNvar(pNvar,NameSize,Attributes,DataSize,Data,pInfo, NULL);
}


/**
  Procedure:   NvGetNameFromNvar
  Description: This function searches for a Var after Var with specific GUID and returns it's Name. 
  
  @param[in][out] UINTN *VariableNameSize - size of Varname - if smaller than actual EFI_BUFFER_TOO_SMALL ,will be returned and DataSize will be set to actual size needed
  @param[in][out] CHAR16 *VariableName - pointer where Var Name in Unicode will be stored
  @param[in][out] EFI_GUID *VendorGuid - pointer to menory where Var GUID will be stored
  @param NVRAM_STORE_INFO *pInfo - pointer to NVRAM store structure
  @param BOOLEAN Runtime - search for Var with NVRAM_FLAG_RUNTIME set
  
  @retval EFI_STATUS - based on result
**/
EFI_STATUS NvGetNameFromNvar(
    IN NVAR *pNvar, IN OUT CHAR16 *VariableName,
    IN OUT UINTN *VariableNameSize,
    IN OUT EFI_GUID *VendorGuid, NVRAM_STORE_INFO *pInfo
)
{
    UINTN NameSize;
    UINT8 *pN, *pNameStart;
    EFI_GUID* pVarGuid;
    
    if (!pNvar || !VariableNameSize || !VariableName || !VendorGuid) return EFI_INVALID_PARAMETER;
    
    
    pN = pNameStart = (UINT8*)NvGetName(pNvar);
    
    if (pNvar->flags&NVRAM_FLAG_ASCII_NAME)
    {
        while (*pN++);
        
        NameSize = (pN - pNameStart)*2;
    }
    
    else
    {
        CHAR16* sN=(CHAR16*)pN;
        
        while (*sN++);
        
        pN=(UINT8*)sN;
        NameSize = pN - pNameStart;
    }
    
    if (NameSize>*VariableNameSize)
    {
        *VariableNameSize=NameSize;
        return EFI_BUFFER_TOO_SMALL;
    }
    
    *VariableNameSize=NameSize;
    pVarGuid=NvGetGuid(pNvar,pInfo);
    
    if (pNvar->flags&NVRAM_FLAG_ASCII_NAME) while (*VariableName++=*pNameStart++);
    else
    {
        CHAR16* sN = (CHAR16*)pNameStart;
        
        while (*VariableName++=*sN++);
    }
    
    MemCpy(VendorGuid,pVarGuid,sizeof(EFI_GUID));
    pInfo->pLastReturned = pNvar;
    return EFI_SUCCESS;
}


/**
  Procedure:   NvGetNextVariableNvar
  Description: This function searches for a Var after Var with specific GUID and returns 
  
  @param[in]CHAR16 *VariableName - pointer to a Var Name in Unicode
  @param[in]OUT EFI_GUID *VendorGuid - pointer to Var GUID
  @param NVRAM_STORE_INFO *pInfo - pointer to NVRAM store structure
  @param BOOLEAN Runtime - search for Var with NVRAM_FLAG_RUNTIME set
  @param NVAR **NextNvar - pointer to the next varaible's NVAR
  
  @retval EFI_STATUS - based on result
**/
EFI_STATUS NvGetNextVariableNvar(
    IN OUT CHAR16 *VariableName, IN OUT EFI_GUID *VendorGuid,
    NVRAM_STORE_INFO *pInfo, BOOLEAN Runtime, NVAR **NextNvar
)
{
    NVAR* pNvar;

    if (!VariableName || !VendorGuid) return EFI_INVALID_PARAMETER;
    
    if (VariableName[0]==0)
    {
        pNvar = NvGetFirstValid(pInfo);
    }
    
    else
    {
        if (   pInfo->pLastReturned!=NULL
                && NvIsVariable(pInfo->pLastReturned, pInfo)
                && NvVarEq(pInfo->pLastReturned,VariableName,VendorGuid,NULL, pInfo)
           )
        {
            pNvar=pInfo->pLastReturned;
        }
        
        else
        {
            UINTN NameSize;
            pNvar=(NVAR*)NvFindVariable(VariableName,VendorGuid,&NameSize,pInfo);
            
            if (!pNvar) return EFI_INVALID_PARAMETER;
        }
        
        pNvar=NvGetNextValid(pNvar,pInfo);
    }
    
    if (!pNvar)
    {
        pInfo->pLastReturned = NULL;
        return EFI_NOT_FOUND;
    }
    
    if (Runtime)
    {
        while (pNvar && !(pNvar->flags & NVRAM_FLAG_RUNTIME))
            pNvar=NvGetNextValid(pNvar,pInfo);
            
        if (!pNvar)
        {
            pInfo->pLastReturned = NULL;
            return EFI_NOT_FOUND;
        }
    }
    if (NextNvar) *NextNvar = pNvar;
    return EFI_SUCCESS;
}


/**
  Procedure:   NvGetNextVariableName
  Description: This function searches for a Var after Var with specific GUID and returns it's Name. 
  
  @param[in][out]UINTN *VariableNameSize - size of Varname - if smaller than actual EFI_BUFFER_TOO_SMALL ,will be returned and DataSize will be set to actual size needed
  @param[in][out]CHAR16 *VariableName - pointer where Var Name in Unicode will be stored
  @param[in][out]EFI_GUID *VendorGuid - pointer to menory where Var GUID will be stored
  @param NVRAM_STORE_INFO *pInfo - pointer to NVRAM store structure
  @param BOOLEAN Runtime - search for Var with NVRAM_FLAG_RUNTIME set
  
  @retval EFI_STATUS - based on result
**/
EFI_STATUS NvGetNextVariableName(
    IN OUT UINTN *VariableNameSize,
    IN OUT CHAR16 *VariableName, IN OUT EFI_GUID *VendorGuid,
    NVRAM_STORE_INFO *pInfo, BOOLEAN Runtime
)
{
    NVAR* pNvar;
    EFI_STATUS Status;
    
    Status=NvGetNextVariableNvar(VariableName,VendorGuid,pInfo,Runtime,&pNvar);
    if (EFI_ERROR(Status)) return Status;
    return NvGetNameFromNvar(
        pNvar, VariableName, VariableNameSize, VendorGuid, pInfo
    );
}


/**
  Procedure:   NvInitInfoBuffer
  Description: This function inits NVRAM_STORE_INFO structure. 
  
  @param NVRAM_STORE_INFO *pInfo - pointer to NVRAM store structure
  @param UINTN HeaderSize - Size of the header
  @param UINT8 Flags - default Flags
  
  @retval VOID
**/
//Lenovo_eModule_Files_Override Start
VOID NvInitInfoBuffer(IN NVRAM_STORE_INFO *pInfo, UINTN HeaderSize, UINT8 Flags, NVRAM_STORE_INTERFACE *Interface)
//Lenovo_eModule_Files_Override End
{
    NVAR *pVar;
    pInfo->NvramGuidsAddress = (EFI_GUID*)(pInfo->NvramAddress+pInfo->NvramSize-sizeof(EFI_GUID));
    pInfo->pFirstVar = pInfo->NvramAddress+HeaderSize;
    pInfo->NextGuid = 0;
    pInfo->Flags = Flags;
    pInfo->LastVarSize = 0;
    pInfo->pLastReturned = NULL;
    
    if (!(Flags & NVRAM_STORE_FLAG_NON_VALATILE))
    {
        pInfo->pEndOfVars = pInfo->pFirstVar;
        return;
    }
    
    pInfo->pEndOfVars = pInfo->NvramAddress+pInfo->NvramSize;
    pVar = NvGetFirstValid(pInfo);
    
    if ((NVAR*)pInfo->pFirstVar!=pVar)
    {
        if (pVar!=NULL)
        {
            pInfo->pFirstVar=(UINT8*)pVar;
        }
        
        else //if pVar==NULL
        {
            //there are no valid variables
            //set pEndOfVars equal to pFirstVar to indicate that variable store is empty
            pInfo->pEndOfVars = pInfo->pFirstVar;
        }
    }
}


/**
  Procedure:   NvGetDefaultsInfo
  Description: This function returns Default Variables info. 
  
  @param[in]const CHAR16* DefaultsVar - name of the defaults Vars
  @param NVRAM_STORE_INFO *pInfo - pointer to NVRAM store structure
  @param[out]NVRAM_STORE_INFO *pOutInfo - pointer to memory where defaults vill be stored
  @param NULL - if not found
  
  @retval NVRAM_STORE_INFO*
**/
NVRAM_STORE_INFO* NvGetDefaultsInfo(IN const CHAR16* DefaultsVar, IN NVRAM_STORE_INFO *pInInfo, OUT NVRAM_STORE_INFO *pOutInfo)
{
    UINTN NameSize;
    NVAR* pNvar;
    pNvar = (NVAR*)NvFindVariable(
                (CHAR16*)DefaultsVar, (EFI_GUID*)&AmiDefaultsVariableGuid,
                &NameSize,pInInfo
            );
            
    if (!pNvar) return NULL;
    
    pOutInfo->NvramAddress = (UINT8*)NvGetData(
                                 pNvar,NameSize,
                                 &pOutInfo->NvramSize,pInInfo
                             );
                             
    if (pOutInfo->NvramAddress==NULL) return NULL;
    
    NvInitInfoBuffer(
        pOutInfo, 0,
        NVRAM_STORE_FLAG_NON_VALATILE
        | NVRAM_STORE_FLAG_READ_ONLY
//Lenovo_eModule_Files_Override Start
        | NVRAM_STORE_FLAG_DO_NOT_ENUMERATE,NULL
//Lenovo_eModule_Files_Override End
    );
    return pOutInfo;
}


/**
  Procedure:   NvGetVariable2
  Description: This function searches for Var with specific GUID, Name and Enty number 
               not bigger than InfoCount parameter. 
               
  @param[in]CHAR16 *VariableName - pointer to Var Name in Unicode
  @param[in]EFI_GUID *VendorGuid - pointer to Var GUID
  @param[out]OPTIONAL UINT32* Attributes - Pointer to memory where Attributes will be returned 
  @param[in][out]UINTN *DataSize - size of Var - if smaller than actual EFI_BUFFER_TOO_SMALL ,will be returned and DataSize will be set to actual size needed
  @param[out] VOID *Data - Pointer to memory where Var will be returned
  @param UINT32 InfoCount - Max NVRAM entry number 
  @param NVRAM_STORE_INFO *pInfo - pointer to NVRAM store structure
  
  @retval EFI_STATUS - based on result
**/
EFI_STATUS NvGetVariable2(
    IN CHAR16 *VariableName, IN EFI_GUID *VendorGuid,
    OUT UINT32 *Attributes OPTIONAL,
    IN OUT UINTN *DataSize, OUT VOID *Data,
    UINT32 InfoCount, NVRAM_STORE_INFO *Info
)
{
    UINT32 i;
    
    for (i=0; i<InfoCount; i++)
    {
        EFI_STATUS Status = NvGetVariable(
                                VariableName,VendorGuid,Attributes,DataSize,Data,&Info[i],NULL
                            );
                            
        if (Status!=EFI_NOT_FOUND) return Status;
    }
    
    return EFI_NOT_FOUND;
}


/**
  Procedure:   NvGetNextVariableName2
  Description: This function searches for Var with specific GUID and Enty number 
               not betwin LastInfoIndex - InfoCount parameter and returns it's Name. 
               
  @param[in][out]UINTN *VariableNameSize - size of Varname - if smaller than actual EFI_BUFFER_TOO_SMALL 
                 will be returned and DataSize will be set to actual size needed
  @param[in][out]CHAR16 *VariableName - pointer where Var Name in Unicode will be stored
  @param UINT32 InfoCount - Max NVRAM entry number 
  @param NVRAM_STORE_INFO *pInfo - pointer to NVRAM store structure
  @param UINT32 *LastInfoIndex - NVRAM entry number to starf from
  @param BOOLEAN Runtime - search for Var with NVRAM_FLAG_RUNTIME set
  
  @retval EFI_STATUS - based on result
**/
EFI_STATUS NvGetNextVariableName2(
    IN OUT UINTN *VariableNameSize,
    IN OUT CHAR16 *VariableName, IN OUT EFI_GUID *VendorGuid,
    UINT32 InfoCount, NVRAM_STORE_INFO *pInfo, UINT32 *LastInfoIndex,
    BOOLEAN Runtime
)
{
    UINT32 i;
    EFI_STATUS Status;
    NVAR* Nvar;

    if (VariableName[0]==0 && LastInfoIndex) *LastInfoIndex=0;
    
    for ( i=(LastInfoIndex) ? *LastInfoIndex : 0
            ; i<InfoCount; i++
        )
    {
        Status=NvGetNextVariableNvar(VariableName,VendorGuid,&pInfo[i],Runtime,&Nvar);
        if (!EFI_ERROR(Status) && pInfo[i].Flags & NVRAM_STORE_FLAG_DO_NOT_ENUMERATE){
            while ( Nvar ){
                UINT32 j;
                for (j = 0; j < i; j++)
                    if (NvFindVariableByNvar(Nvar, &pInfo[i], &pInfo[j] )) 
                        break;
                if (j==i) break;
                Nvar=NvGetNextValid(Nvar,&pInfo[i]);
            }
            if (!Nvar)
            {
                pInfo[i].pLastReturned = NULL;
                Status=EFI_NOT_FOUND;
            }
        }

        if (!EFI_ERROR(Status))
        {
            if (LastInfoIndex) *LastInfoIndex=i;
            return NvGetNameFromNvar(
                Nvar, VariableName, VariableNameSize, VendorGuid, &pInfo[i]
            );
        }
        
        //When variable with VariableName/VendorGuid
        //is not is the store EFI_INVALID_PARAMETER is returned
        //and we have to keep searching.
        //EFI_NOT_FOUND is returned when variable with VariableName/VendorGuid
        //is found but it's the last variable in the store.
        //In this case we have to return first variable from the next store
        //In order to do that we need to reset the name
        if (Status==EFI_NOT_FOUND)
        {
            VariableName[0]=0;
        }
        
        else
        {
            //If we are here the Status should be EFI_INVALID_PARAMETER,
            //which means the variable with VariableName/VendorGuid has not been found.
            //If we were using LastInfoIndex, the fact that variable has not been found
            //indicates that LastInfoIndex is invalid and we have to restart the search.
            //The condition below checks if LastInfoIndex has been used during this iteration.
            //Seting i to -1 in conjunction with i++ at the end of the iteration restarts
            //the search from 0.
            if (LastInfoIndex && i!=0 && i==*LastInfoIndex){
                i=(UINT32)-1;
                *LastInfoIndex = 0;
            }
        }
    }
    
    if (LastInfoIndex) *LastInfoIndex=0;
    
    return Status;
}


/**
  Procedure:   GetNvramFfsFileStatePtr
  Description: This function searches for firmvare vol header and returns pointer to its State field
               
  @param NVRAM_STORE_INFO *Info - pointer to NVRAM store structure
  
  @retval EFI_FFS_FILE_STATE* - pointer to Ffs header State field
  
**/
EFI_FFS_FILE_STATE* GetNvramFfsFileStatePtr(NVRAM_STORE_INFO *Info)
{
    EFI_FFS_FILE_HEADER *FfsFileHeader;
    EFI_FIRMWARE_VOLUME_HEADER *FwVolHeader;
    
    FwVolHeader = (EFI_FIRMWARE_VOLUME_HEADER *)Info->NvramAddress;
    
    if (FwVolHeader->FvLength == Info->NvramSize)
    {
        FfsFileHeader = (EFI_FFS_FILE_HEADER *)(
                            Info->NvramAddress + FwVolHeader->HeaderLength
                        );
        return &FfsFileHeader->State;
    }
    
    return NULL;
}


/**
  Procedure:   GetNvramFfsFileState
  Description: This function searches for the header of the NVRAM image FFS file and returns the value of its State field
               
  @param NVRAM_STORE_INFO *Info - pointer to NVRAM store structure
  
  @retval EFI_FFS_FILE_STATE -  Ffs header State 
  
**/
EFI_FFS_FILE_STATE GetNvramFfsFileState(NVRAM_STORE_INFO *Info)
{
    EFI_FFS_FILE_STATE State;
    EFI_FFS_FILE_STATE *StatePtr = GetNvramFfsFileStatePtr(Info);
    if (StatePtr==NULL) return EFI_FILE_HEADER_INVALID;
    State = (FlashEmpty==0) ? *StatePtr : ~*StatePtr;
    if (State==0) State = EFI_FILE_HEADER_INVALID;
    return State;
}


/**
  Procedure:   IsMainNvramStoreValid
  Description: This function verifies if main NVRAM storage is valid
               
  @param NVRAM_STORE_INFO *MainInfo - pointer to Main NVRAM storage descriptor
  @param VOID *BackUpAddress - address of the back up storage
  
  @retval BOOLEAN
                  TRUE - the main NVRAM storage is valid
                  FALSE - the main NVRAM storage is invalid. Back up srorage should be used.
**/

BOOLEAN IsMainNvramStoreValid(
    NVRAM_STORE_INFO *MainInfo, VOID *BackUpAddress, 
    BOOLEAN *BackupStoreValid
){
    NVRAM_STORE_INFO BackupNvram;
    EFI_FFS_FILE_STATE MainState;
    EFI_FFS_FILE_STATE BackupState;

    if (BackUpAddress==NULL) return TRUE;
    BackupNvram.NvramAddress = BackUpAddress;
    BackupNvram.NvramSize = MainInfo->NvramSize;
    MainState = GetNvramFfsFileState(MainInfo);
    BackupState = GetNvramFfsFileState(&BackupNvram);
// State Transitions:
//    Main              Backup            Valid Store
// = Initial State After Firmware Flashing
// 1. DATA_VALID        HEADER_INVALID    Main
// = Update  Cycle 1
// 2. DATA_VALID        HEADER_VALID      Main
// 3. MARKED_FOR_UPDATE HEADER_VALID      Main
// 4. MARKED_FOR_UPDATE DATA_VALID        Backup
// = Update  Cycle 1 is Over
// = Update  Cycle 2
// 5. HEADER_VALID      DATA_VALID        Backup
// 6. HEADER_VALID      MARKED_FOR_UPDATE Backup
// 7. DATA_VALID        MARKED_FOR_UPDATE Main
// = Update  Cycle 2 is Over
// = Update  Cycle 3
// 8. DATA_VALID        HEADER_VALID      Main
// Stae 8 == State 2
    if (  (MainState & EFI_FILE_DATA_VALID)==0
        ||  (MainState & EFI_FILE_MARKED_FOR_UPDATE)!=0
          &&(BackupState & EFI_FILE_DATA_VALID)!=0
        ||(MainState & ~VALID_STATE_FLAGS)!=0
    ){
        if (BackupStoreValid)
            *BackupStoreValid=
                  ((BackupState & EFI_FILE_DATA_VALID)!=0)
                &&((BackupState & ~VALID_STATE_FLAGS)==0)
                ;
        return FALSE;
    }
    return TRUE;
}

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2012, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
