//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                 	(C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                       	    All Rights Reserved                           **
//**                                                                          **
//**   	    No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                       	 Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <EFI.h>
#include <AmiDxeLib.h>
#include <Setup.h>
#include <GenericVar.h>
#include <Protocol\LEMPostFlagProtocol.h>
#include "RomHoleReplacement.h"
#include <Protocol\RomHoleReplacementProtocol.h>


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

#define LEM_DEFAULT_VARIABLE_NAME_SIZE     100

#pragma pack(1)
typedef struct {
    CHAR16      *BootVarName;
    EFI_GUID    Guid;
    UINT32      Attrib;
    UINTN       Size;
    UINT8       *Data;
    VOID        *NextData;
} LEM_SAVED_VAR;

typedef struct {
    CHAR16      *Name;
    UINT32      RomHoleReplaceMentType;
} LEM_NVAR_LIST;
#pragma pack()

LEM_SAVED_VAR           *gLemRestoreVarList = NULL;

LEM_NVAR_LIST LemFixedSaveVarsList[] = {
        {RomHoleReplaceOA2VarName, RomHoleReplaceMentOA2},
        {RomHoleReplaceOA2BackupVarName, RomHoleReplaceMentOA2Backup},
        {RomHoleReplaceOA3VarName, RomHoleReplaceMentOA3},
        {RomHoleReplaceLogoVarName, RomHoleReplaceMentLogo},
        {NULL, RomHoleReplaceMentInvalid}
};

/**
    PreserveRomHoleReplacement

    @param
    
    @retval
    
**/
VOID
PreserveRomHoleReplacement()
{
    EFI_STATUS              Status = EFI_SUCCESS;
    UINTN                   VarNameSize, VariableSize, Result;
    UINTN                   MaxVarNameSize;
    CHAR16                  *VarName = NULL, *OldVarName = NULL;
    UINT8                   *VariableData, *pData, i = 0, j = 0;
    UINT32                  VariableAttr;
    EFI_GUID                VarGuid;
    LEM_SAVED_VAR           *pLastVar = NULL;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM]PreserveRomHoleReplacement \n"));
    
    // Locate a big enough buffer for following process.
    VarNameSize = MaxVarNameSize = LEM_DEFAULT_VARIABLE_NAME_SIZE;
    Status = pSmst->SmmAllocatePool (
        EfiRuntimeServicesData,
        VarNameSize, &VarName
    );
    if(EFI_ERROR(Status)) return;

    // Get frist variable
    VarName[0] = 0;
    do{
        VarNameSize = MaxVarNameSize;
        Status = pRS->GetNextVariableName (&VarNameSize, VarName, &VarGuid);

        if(Status == EFI_BUFFER_TOO_SMALL)
        {
            // Default Buffer is not enough, allocate new enough buffer.
            OldVarName = VarName;
            Status = pSmst->SmmAllocatePool (
                          EfiRuntimeServicesData,
                          VarNameSize, &VarName);

            if(EFI_ERROR(Status)) {
                return;
            }

            // Update last Variable Name to New Buffer for continuing search.    
            MemCpy(VarName, OldVarName, MaxVarNameSize);
                
            // Free old working buffer and update Max Buffer size.    
            pSmst->SmmFreePool(OldVarName);
            MaxVarNameSize = VarNameSize;
            continue;
        }
        else if(!EFI_ERROR(Status))
        {
            // 1. Check By Fixed Save Variables list .
            for(i = 0, Result = -1; LemFixedSaveVarsList[i].Name != NULL; i++) {
                
                Result = MemCmp((VOID*)LemFixedSaveVarsList[i].Name, (VOID*)VarName, VarNameSize);
                if (Result != 0) continue;
                break;
            }
            if (Result != 0) continue;
            
            VariableSize = 0;
            Status = pRS->GetVariable(VarName, &VarGuid,
                                      &VariableAttr, &VariableSize, NULL);

            if(Status != EFI_BUFFER_TOO_SMALL) continue;

            Status = pSmst->SmmAllocatePool (
                          EfiRuntimeServicesData,
                          VariableSize, &VariableData);

            if(EFI_ERROR(Status)) continue;

            Status = pRS->GetVariable(VarName, &VarGuid, \
                            &VariableAttr, &VariableSize, \
                            VariableData);

            if(EFI_ERROR(Status))
            {
                pSmst->SmmFreePool(VariableData);
                continue;
            }
            
            // Store variable in Link list
            Status = pSmst->SmmAllocatePool (
                          EfiRuntimeServicesData,
                          sizeof(LEM_SAVED_VAR), &pData);

            if(EFI_ERROR(Status))
                continue;

            Status = pSmst->SmmAllocatePool (
                          EfiRuntimeServicesData,
                          VarNameSize, &OldVarName);

            if(EFI_ERROR(Status))
                continue;

            MemCpy(OldVarName, VarName, VarNameSize);

            MemCpy(&((LEM_SAVED_VAR*)pData)->Guid, &VarGuid, sizeof(EFI_GUID));

            ((LEM_SAVED_VAR*)pData)->BootVarName = OldVarName;
            ((LEM_SAVED_VAR*)pData)->Attrib = VariableAttr;
            ((LEM_SAVED_VAR*)pData)->Size = VariableSize;
            ((LEM_SAVED_VAR*)pData)->Data = VariableData;
            ((LEM_SAVED_VAR*)pData)->NextData = NULL;
            
            // Init Variable List
            if (gLemRestoreVarList == NULL) {
                gLemRestoreVarList = (LEM_SAVED_VAR*)pData;
                pLastVar = NULL;
            }
            if (pLastVar != NULL) pLastVar->NextData = (VOID*)pData;
            pLastVar = (LEM_SAVED_VAR*)pData;
        }
        //If any other error, break for avoiding dead loop
        else
            break;

    }while(Status != EFI_NOT_FOUND);
    
    pSmst->SmmFreePool(VarName);
    
    return;
}

/**
    RestoreRomHoleReplacement

    @param
    
    @retval
    
**/
VOID
RestoreRomHoleReplacement()
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINT32                      RomHoleReplaceFlag = 0;
    LEM_POST_FLAG_PROTOCOL      *SmmPostFlagProtocol = NULL;
    LEM_SAVED_VAR               *TempPoint;
    UINTN                       i = 0,Result = 0;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM]RestoreRomHoleReplacement \n"));
    Status = pSmst->SmmLocateProtocol(&gEfiLEMPostFlagSmmProtocolGuid, NULL, &SmmPostFlagProtocol);
    if(EFI_ERROR(Status)) SmmPostFlagProtocol = NULL;
    
    if(SmmPostFlagProtocol){
        POST_FLAG_READ_MARCO(SmmPostFlagProtocol, RomHoleReplaceFlag, sizeof(UINT32), &RomHoleReplaceFlag);
        LEM_DEBUG (( DEBUG_VERBOSE , "[LEM]RomHoleReplaceFlag = %x \n", RomHoleReplaceFlag));
    }
    
    //
    while (gLemRestoreVarList != NULL) {
        TempPoint = gLemRestoreVarList;
        gLemRestoreVarList = TempPoint->NextData;
        
        for(i = 0, Result = -1; LemFixedSaveVarsList[i].Name != NULL; i++) {
            
            Result = MemCmp((VOID*)LemFixedSaveVarsList[i].Name, (VOID*)TempPoint->BootVarName, Wcslen(LemFixedSaveVarsList[i].Name)*sizeof(CHAR16));
            if (Result == 0) {
                if(RomHoleReplaceFlag & LemFixedSaveVarsList[i].RomHoleReplaceMentType)
                    Result = -1;
                break;
            }
        }
        
        LEM_DEBUG (( DEBUG_VERBOSE , "[LEM]Result = %x \n",Result));
        
        if(Result == 0) //Same
        {
            LEM_DEBUG (( DEBUG_VERBOSE , "[LEM]SetVariable = %S \n",TempPoint->BootVarName));
            
            pRS->SetVariable (TempPoint->BootVarName, &TempPoint->Guid, \
                        TempPoint->Attrib, TempPoint->Size, TempPoint->Data );
        }
        pSmst->SmmFreePool(TempPoint->BootVarName);
        pSmst->SmmFreePool(TempPoint->Data);
        pSmst->SmmFreePool(TempPoint);
    }
    
    //AT LAST
    if(SmmPostFlagProtocol){
        RomHoleReplaceFlag = 0; //Re-init
        POST_FLAG_WRITE_MARCO(SmmPostFlagProtocol, RomHoleReplaceFlag, sizeof(UINT32), &RomHoleReplaceFlag);
    }
    
    return;
}

//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                 	(C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                       	    All Rights Reserved                           **
//**                                                                          **
//**   	    No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                       	 Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
