//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                     (C)Copyright 1984-2009  Lenovo Group                 **
//**                                                                          **
//**                               All Rights Reserved                        **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
//**                                                                          **
//**                            Phone: 86-10-58868888                         **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <GenericVar.h>
#include <Protocol\LEMPasswordStoreProtocol.h>


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
DLIST   LemHdpDlistStr;
DLIST   *gLemHdpDlist = &LemHdpDlistStr;

#define LemHdpNvramVarNameLen   40
#define DefaultVariableSize     100
//Must have EFI_VARIABLE_RUNTIME_ACCESS 
//or SmiFlash PreserveVariables can't restore because runtime can't get these variables
#define LemHdpNvramAttribute    EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS

EFI_GUID   gLemHdpNvramVariableGuid = LEM_HDP_NVRAM_VARIABLE_GUID;

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    Procedure:  CreateVariableName
    Description:
    
    @param[in] UINT8   *Serial_Number_10,
    @param[in] UINT8   HdpMasterOrUser
    
    @retval    CHAR16*
    
**/
CHAR16*
CreateVariableName(
  IN     UINT8   *Serial_Number_10,
  IN     UINT8   HdpMasterOrUser
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINTN                       i = 0,j = 0;
    CHAR16                      SerialNumber_Char16[20];
    CHAR16                      *VariableName;
    
    Status = pBS->AllocatePool(EfiBootServicesData, LemHdpNvramVarNameLen * sizeof(CHAR16), &VariableName);
    if(EFI_ERROR(Status)) return NULL;
    pBS->SetMem(VariableName, LemHdpNvramVarNameLen * sizeof(CHAR16), 0);
    
    for(i = 0,j = 0;i < 20/*Serial_Number_10[20]*/;i++){
        if(Serial_Number_10[i] == 0 || Serial_Number_10[i] == ' ') continue;
        
        SerialNumber_Char16[j] = Serial_Number_10[i];
        j++;
    }
    SerialNumber_Char16[j] = 0;
    
    if(HdpMasterOrUser == USER_HDP)
        Swprintf(VariableName,L"%sUserHdp",SerialNumber_Char16);
    if(HdpMasterOrUser == MASTER_HDP)
        Swprintf(VariableName,L"%sMasterHdp",SerialNumber_Char16);
//EIP577869 update OpalPasswordSupport minimum patch >>+
    if(HdpMasterOrUser == USER_NVME_HDP)
        Swprintf(VariableName,L"%sUserNVMeHdp",SerialNumber_Char16);
    if(HdpMasterOrUser == ADMIN_NVME_HDP)
        Swprintf(VariableName,L"%sAdminNVMeHdp",SerialNumber_Char16);
//EIP577869 update OpalPasswordSupport minimum patch <<+
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] CreateVariableName VariableName = %S \n",VariableName));
    
    return VariableName;
}

/**
    Procedure:  InitHdpDlist
    Description:
    
    @param[in] UINT8   *VariableData,
    @param[in] UINTN     VariableSize
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
InitHdpDlist(
  UINT8     *VariableData,
  UINTN     VariableSize
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    LEM_HDP_VARIABLE_DLINK      *HdpVarDlink = NULL;
    LEM_HDP_VARIABLE_STRUCT     *HdpVarStr = (LEM_HDP_VARIABLE_STRUCT *)VariableData;
    
    if(VariableSize != sizeof(LEM_HDP_VARIABLE_STRUCT)) return EFI_BAD_BUFFER_SIZE;
    
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(LEM_HDP_VARIABLE_DLINK), &HdpVarDlink);
    if(!EFI_ERROR(Status)){
        MemCpy(&HdpVarDlink->LemHdpVariableStr, HdpVarStr, VariableSize);
        DListAdd(gLemHdpDlist, &HdpVarDlink->Link);
        
        return EFI_SUCCESS;
    }
    
    return EFI_BUFFER_TOO_SMALL;
}
 
/**
    Procedure:  UpdateInHdpDlist
    Description:
    
    @param[in] UINT8   *VariableData,
    @param[in] UINTN     VariableSize
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
UpdateInHdpDlist(
  UINT8     *VariableData,
  UINTN     VariableSize
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    LEM_HDP_VARIABLE_DLINK      *HdpVarDlink = NULL;
    LEM_HDP_VARIABLE_STRUCT     *HdpVarStr = (LEM_HDP_VARIABLE_STRUCT *)VariableData;
    DLINK                       *ListPtr = gLemHdpDlist->pHead;
    
    if(VariableSize != sizeof(LEM_HDP_VARIABLE_STRUCT)) return EFI_BAD_BUFFER_SIZE;
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] UpdateInHdpDlist Start \n"));
    
    //Update
    while (ListPtr != NULL) {
        HdpVarDlink = OUTTER(ListPtr, Link, LEM_HDP_VARIABLE_DLINK);
        
        if(!MemCmp(HdpVarDlink->LemHdpVariableStr.Serial_Number_10, HdpVarStr->Serial_Number_10, 20) &&
           HdpVarDlink->LemHdpVariableStr.HdpMasterOrUser == HdpVarStr->HdpMasterOrUser){
            
            MemCpy(HdpVarDlink->LemHdpVariableStr.HddPasswordHashedBuffer, HdpVarStr->HddPasswordHashedBuffer, PW_ASSETID_LENGTH);
            LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] UpdateInHdpDlist Update Done \n"));
            return EFI_SUCCESS;
        }
        
        ListPtr = ListPtr->pNext;
    }
    
    //ADD
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(LEM_HDP_VARIABLE_DLINK), &HdpVarDlink);
    if(!EFI_ERROR(Status)){
        MemCpy(&HdpVarDlink->LemHdpVariableStr, HdpVarStr, VariableSize);
        DListAdd(gLemHdpDlist, &HdpVarDlink->Link);
        
        LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] UpdateInHdpDlist ADD Done \n"));
        return EFI_SUCCESS;
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] UpdateInHdpDlist Error !!! \n"));
    return EFI_BUFFER_TOO_SMALL;
}
 
/**
    Procedure:  ReadHdpFromNvram
    Description:Save Nvram Hdp to DLIST for FAST BOOT
    
    @param[in] UINT8   *Serial_Number_10,  
    @param[in] UINT8   HdpMasterOrUser,
    @param[in][out]UINT8   *HddPasswordBufferSize,
    @param[in][out]UINT8   **HddPasswordHashedBuffer
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
ReadHdpFromNvram(
  IN     UINT8   *Serial_Number_10,     //UINT8   Serial_Number_10[20];
  IN     UINT8   HdpMasterOrUser,
  IN OUT    UINT8   *HddPasswordBufferSize,
  IN OUT    UINT8   **HddPasswordHashedBuffer  //Input NULL, Pointer return PLEASE DO NOT FREE !!!
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    LEM_HDP_VARIABLE_DLINK      *HdpVarDlink;
    DLINK                       *ListPtr = gLemHdpDlist->pHead;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] ReadHdpFromNvram Start \n"));
    
    while (ListPtr != NULL) {
        HdpVarDlink = OUTTER(ListPtr, Link, LEM_HDP_VARIABLE_DLINK);
        
        if(!MemCmp(HdpVarDlink->LemHdpVariableStr.Serial_Number_10, Serial_Number_10, 20) &&
           HdpVarDlink->LemHdpVariableStr.HdpMasterOrUser == HdpMasterOrUser){
            *HddPasswordBufferSize = PW_ASSETID_LENGTH;
            *HddPasswordHashedBuffer = HdpVarDlink->LemHdpVariableStr.HddPasswordHashedBuffer;
            
            LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] ReadHdpFromNvram SUCCESS \n"));
            return EFI_SUCCESS;
        }
        
        ListPtr = ListPtr->pNext;
    }
    
    return EFI_NOT_FOUND;
}
 
/**
    Procedure:  DeleteHdpInNvram
    Description: 
    
    @param[in] UINT8   *Serial_Number_10,  
    @param[in] UINT8   HdpMasterOrUser,
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
DeleteHdpInNvram(
  IN     UINT8   *Serial_Number_10,     //UINT8   Serial_Number_10[20];
  IN     UINT8   HdpMasterOrUser
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    CHAR16                      *VariableName = NULL;
    LEM_HDP_VARIABLE_DLINK      *HdpVarDlink;
    DLINK                       *ListPtr = gLemHdpDlist->pHead;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] DeleteHdpInNvram Start \n"));
    
    VariableName = CreateVariableName(Serial_Number_10, HdpMasterOrUser);
    if(VariableName == NULL) return EFI_OUT_OF_RESOURCES;
    
    while (ListPtr != NULL) {
        HdpVarDlink = OUTTER(ListPtr, Link, LEM_HDP_VARIABLE_DLINK);
        
        if(!MemCmp(HdpVarDlink->LemHdpVariableStr.Serial_Number_10, Serial_Number_10, 20) &&
            HdpVarDlink->LemHdpVariableStr.HdpMasterOrUser == HdpMasterOrUser){
            DListDelete(gLemHdpDlist, ListPtr);
            
            Status = pRS->SetVariable(VariableName,
                    &gLemHdpNvramVariableGuid,
                    LemHdpNvramAttribute,
                    0,
                    NULL
            );
            
            LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] DeleteHdpInNvram = %r \n",Status));
            return EFI_SUCCESS;
        }
        
        ListPtr = ListPtr->pNext;
    }
    
    return EFI_NOT_FOUND;
}
 
/**
    Procedure:  SaveHdpToNvram
    Description: 
    
    @param[in] UINT8   *Serial_Number_10,  
    @param[in] UINT8   HdpMasterOrUser,
    @param[in][out]UINT8   *HddPasswordBufferSize,
    @param[in][out]UINT8   **HddPasswordHashedBuffer
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
SaveHdpToNvram(
  IN     UINT8   *Serial_Number_10,     //UINT8   Serial_Number_10[20];
  IN     UINT8   HdpMasterOrUser,
  IN     UINT8   HddPasswordBufferSize,
  IN     UINT8   *HddPasswordHashedBuffer
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    CHAR16                      *VariableName = NULL;
    LEM_HDP_VARIABLE_STRUCT     *gLemHdpVariableStr = NULL;
    UINT8                       TempHddPasswordBufferSize;
    UINT8                       *TempHddPasswordHashedBuffer = NULL;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] SaveHdpToNvram Start \n"));
    
    if(HddPasswordBufferSize == 0 && HddPasswordHashedBuffer == NULL) return DeleteHdpInNvram(Serial_Number_10, HdpMasterOrUser);
    if(HddPasswordBufferSize < PW_ASSETID_LENGTH) return EFI_INVALID_PARAMETER;
    
    VariableName = CreateVariableName(Serial_Number_10, HdpMasterOrUser);
    if(VariableName == NULL) return EFI_OUT_OF_RESOURCES;
    
    //already exist ?
    if(!EFI_ERROR(ReadHdpFromNvram(Serial_Number_10, HdpMasterOrUser, &TempHddPasswordBufferSize, &TempHddPasswordHashedBuffer))){
        if((TempHddPasswordBufferSize == PW_ASSETID_LENGTH) &&
           !MemCmp(HddPasswordHashedBuffer, TempHddPasswordHashedBuffer, PW_ASSETID_LENGTH)
          )
            return EFI_ALREADY_STARTED;
    }
    
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(LEM_HDP_VARIABLE_STRUCT), &gLemHdpVariableStr);
    if(EFI_ERROR(Status)) return Status;
    
    gLemHdpVariableStr->HdpMasterOrUser = HdpMasterOrUser;
    MemCpy(gLemHdpVariableStr->Serial_Number_10, Serial_Number_10, 20);
    MemCpy(gLemHdpVariableStr->HddPasswordHashedBuffer, HddPasswordHashedBuffer, PW_ASSETID_LENGTH);
    
    //save to NVRAM
    Status = pRS->SetVariable(VariableName,
                    &gLemHdpNvramVariableGuid,
                    LemHdpNvramAttribute,
                    sizeof(LEM_HDP_VARIABLE_STRUCT),
                    gLemHdpVariableStr
            );
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] SaveHdpToNvram SetVariable = %r \n",Status));
    
    //save to DLIST
    Status = UpdateInHdpDlist((UINT8 *)gLemHdpVariableStr, sizeof(LEM_HDP_VARIABLE_STRUCT));
    
    if(VariableName) pBS->FreePool(VariableName);
    if(gLemHdpVariableStr) pBS->FreePool(gLemHdpVariableStr);
    return EFI_SUCCESS;
}

/**
    Procedure:  CollectLemHdpNvramData
    Description: 
    
    @param[in]
    
    @retval 
    
**/
VOID
CollectLemHdpNvramData(VOID)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINTN                       VarNameSize = 2, VariableSize, Result;
    UINTN                       MaxVarNameSize;
    CHAR16                      *VarName = NULL, *OldVarName = NULL;
    UINT8                       *VariableData;
    UINT32                      VariableAttr;
    EFI_GUID                    VarGuid;
    
    
    VarNameSize = MaxVarNameSize = DefaultVariableSize;
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] CollectLemHdpNvramData Start \n"));
    Status = pBS->AllocatePool (
            EfiBootServicesData,
            VarNameSize, &VarName
    );
    if(EFI_ERROR(Status)) return;
    
    // Get frist variable
    VarName[0] = 0;
    do{
        VarNameSize = MaxVarNameSize;
        Status = pRS->GetNextVariableName(&VarNameSize,
                        VarName, &VarGuid);

        if(Status == EFI_BUFFER_TOO_SMALL)
        {
            // Keep the old variable name for next search
            OldVarName = VarName;
            
            Status = pBS->AllocatePool (
                            EfiBootServicesData,
                            VarNameSize, &VarName);
            
            if(EFI_ERROR(Status))
                goto Exit;
            
            MemCpy(VarName, OldVarName, VarNameSize);
            MaxVarNameSize = VarNameSize;
            
            continue;
        }
        if(!EFI_ERROR(Status))
        {
            // Check gAmiSmbiosNvramGuid.
            Result = guidcmp(&gLemHdpNvramVariableGuid, &VarGuid);
            if (Result != 0)
            {
                continue;
            }

            VariableSize = 0;
            Status = pRS->GetVariable(VarName, &VarGuid,
                                      &VariableAttr, &VariableSize, NULL);

            if(Status != EFI_BUFFER_TOO_SMALL)
                continue;

            Status = pBS->AllocatePool (
                            EfiBootServicesData,
                            VariableSize, &VariableData);

            if(EFI_ERROR(Status))
                continue;

            Status = pRS->GetVariable(VarName, &VarGuid, \
                            &VariableAttr, &VariableSize, \
                            VariableData);
            if(EFI_ERROR(Status))
            {
                pBS->FreePool(VariableData);
                continue;
            }
            LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] VarName = %S \n",VarName));
            Status = InitHdpDlist(VariableData,VariableSize);
            LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] InitHdpDlist = %r \n",Status));
        }
        
        //If any other error, break for avoiding dead loop
        if(EFI_ERROR(Status)&&(Status!=EFI_BUFFER_TOO_SMALL))
        {
            LEM_DEBUG (( DEBUG_INFO , "Error Status = %r \n",Status )) ;
            break;
        }
            
    }while(Status != EFI_NOT_FOUND);
    
Exit:
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] CollectLemHdpNvramData End \n"));
    return;
}

/**
    Procedure:  HdpBackupToNvramEntryPoint
    Description: Entry point
    
    @param[in]EFI_HANDLE       ImageHandle,
    @param[in]EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
HdpBackupToNvramEntryPoint(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_HANDLE                  Handle = NULL;
    LEM_HDP_BACKUP_TO_NVRAM_PROTOCOL    *LemHdpBackupToNvramProtocol = NULL;
    
    
    InitAmiLib(ImageHandle,SystemTable);
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] HdpBackupToNvramEntryPoint Start \n"));
    DListInit(gLemHdpDlist);
    CollectLemHdpNvramData();
    
    Status = pBS->AllocatePool(EfiBootServicesCode, sizeof(LEM_HDP_BACKUP_TO_NVRAM_PROTOCOL), &LemHdpBackupToNvramProtocol);
    if(EFI_ERROR(Status)) return Status;
    
    LemHdpBackupToNvramProtocol->SaveHdpToNvram = SaveHdpToNvram;
    LemHdpBackupToNvramProtocol->ReadHdpFromNvram = ReadHdpFromNvram;
    
    Status = pBS->InstallProtocolInterface (
            &Handle,
            &gLemHdpBackupToNvramProtocolGuid,
            EFI_NATIVE_INTERFACE,
            LemHdpBackupToNvramProtocol
            );
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] InstallProtocolInterface LemHdpBackupToNvramProtocol = %r \n",Status));
    
    return Status;
}

//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                    (C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                            All Rights Reserved                           **
//**                                                                          **
//**        No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                         Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
