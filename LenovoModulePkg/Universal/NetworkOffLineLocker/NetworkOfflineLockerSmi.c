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

//******************************************************************************
// $Header:\LenovoPkg\Universal\NetworkOffLineLocker\NetworkOfflineLockerSmi.c   2013/02/07 13:23:16 lucifer $
//
// $Revision: 1 $
//
// $Date: 2013/02/07 13:23:16
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\NetworkOffLineLocker\NetworkOfflineLockerSmi.c $
//
// 1. 2013/02/07 13:23:16    lucifer
//   Initial Version.
//
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: NetworkOfflineLockerSmi.c
//
// Description: 
//        
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <Token.h>
#include <Efi.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Setup.h>
#include <GenericVar.h>
#include <Protocol\SmmSwDispatch2.h>
#include <Protocol\OemSwSmiDispatchProtocol.h>
#include <Library\OEMEMLib.h>
#include <NOLCommon.h>
#include <NOLVar.h>
#include <Protocol\PasswordEncodeProtocol.h>
#include "NetworkOfflineLockerSmi.h"
#if defined LEM_SMI_BUFFER_VALIDATE && LEM_SMI_BUFFER_VALIDATE == 1
#include <Library\AmiBufferValidationLib.h>
#endif

//----------------------------------------------------------------------
// External Function/Variable Declaration
//---------------------------------------------------------------------

//----------------------------------------------------------------------
// Internal Function Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Global Variable Declaration
//----------------------------------------------------------------------
//(NOL_SUBSMI_FUN EBX) 
NOL_SUBSMI_TABLE NOLSubSmiTable[] = { 
    {NTLKDisable,         NTLKDisableHandler},
    {NTLKEnable,          NTLKEnableHandler},
    {NTLKQueryStatus,     NTLKQueryStatusHandler},
    {NTLKSetServerInfo,   NTLKSetServerInfoHandler},
    {NTLKCSMStatus,       NTLKCSMStatusHandler}
};

//----------------------------------------------------------------------
// Function Definitions
//----------------------------------------------------------------------
 
/**
    Procedure:   EfiStrLen
    Description:  Return the number of Unicode characters in String. This 
                  is not the same as the length of the string in bytes.
    
    @param[in] CHAR16   *String- String to process    
    
    @retval   Number of Unicode characters in String   

**/
static 
UINTN EfiStrLen (
  IN CHAR16   *String
  )
{
  UINTN Length;
  
  for (Length=0; *String; String++, Length++);
  return Length;
}
 
/**
    Procedure:   GetNOLSetupVar
    Description:  
    
    @param[in]NOL_SETUP *pNolSetup
    
    @retval EFI_STATUS

**/
EFI_STATUS GetNOLSetupVar( NOL_SETUP *pNolSetup)
{
    EFI_STATUS    Status = EFI_SUCCESS;
    UINTN         Size = sizeof(NOL_SETUP);

    Status = pRS->GetVariable(
                      L"NOLSetup",
                      &gLenovoGlobalVariableGuid,
                      NULL,
                      &Size,
                      pNolSetup
                      );
    return Status;
}
 
/**
    Procedure:   SetNOLSetupVar
    Description:  
    
    @param[in]NOL_SETUP *pNolSetup
    
    @retval EFI_STATUS

**/
EFI_STATUS SetNOLSetupVar( NOL_SETUP *pNolSetup)
{
    EFI_STATUS    Status = EFI_SUCCESS;
    UINTN         Size = sizeof(NOL_SETUP);

    Status = pRS->SetVariable(
          L"NOLSetup",
          &gLenovoGlobalVariableGuid,
          EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_NON_VOLATILE,
          Size,
          pNolSetup
          );
    return Status;
}
 
/**
    Procedure:   DisableNOLSwitch
    Description:  This routine will swtich the NOL to enable
    
    @param[in] 
    
    @retval NOL_STATUS

**/
NOL_STATUS
DisableNOLSwitch()
{
    EFI_STATUS    Status = EFI_SUCCESS;
    SETUP_DATA    SetupData;
    UINTN         Size = sizeof(SETUP_DATA);
    UINT32        Attributes = 0;
    EFI_GUID      SetupVariableGuid = SETUP_GUID;
    
    Status = pRS->GetVariable(L"Setup", &SetupVariableGuid, &Attributes, &Size, &SetupData);
    if(EFI_ERROR(Status)) return NETLOCK_ERROR;

    if(SetupData.NOLSwitch != 1) return NETLOCK_ERROR; //already disabled

    SetupData.NOLSwitch = 0;
    Status = pRS->SetVariable(L"Setup", &SetupVariableGuid, Attributes, Size, &SetupData);
    if(EFI_ERROR(Status)) return NETLOCK_ERROR;  

    return NETLOCK_SUCCESS;
}
 
/**
    Procedure:   EnableNOLSwitch
    Description:  This routine will swtich the NOL to enable
    
    @param[in] 
    
    @retval NOL_STATUS

**/
NOL_STATUS
EnableNOLSwitch()
{
    EFI_STATUS    Status = EFI_SUCCESS;
    UINTN         Size = 0;
    UINT32        Attributes = 0;
    EFI_GUID      SetupVariableGuid = SETUP_GUID;
    SETUP_DATA    SetupData;
    NOL_SERVER_INFO    NOLServerInfo;

    // check NOLServer
    Size = sizeof(NOL_SERVER_INFO);
    Status = pRS->GetVariable(
                    L"NOLServer",
                    &gLenovoGlobalVariableGuid,
                    NULL,
                    &Size,
                    &NOLServerInfo
                    );
    if(EFI_ERROR(Status)) return NETLOCK_ERROR;
    if(NOLServerInfo.IPAddress==0 || NOLServerInfo.IPAddress==0xFFFFFFFF){
        return NETLOCK_ERROR;
    }

    // check NOLSwitch
    Size = sizeof(SETUP_DATA);
    Status = pRS->GetVariable(L"Setup", &SetupVariableGuid, &Attributes, &Size, &SetupData);
    if(EFI_ERROR(Status)) return NETLOCK_ERROR;
    if(SetupData.NOLSwitch == 1) return NETLOCK_ERROR; //already enabled

    // Set NOL Enable
    Size = sizeof(SETUP_DATA);
    SetupData.NOLSwitch = 1;
    Status = pRS->SetVariable(L"Setup", &SetupVariableGuid, Attributes, Size, &SetupData);
    if(EFI_ERROR(Status)) return NETLOCK_ERROR;  

    return    NETLOCK_SUCCESS;
}
 
/**
    Procedure:   IsPAPExist
    Description: This routine will check PAP is exist or not
    
    @param[in] 
    
    @retval BOOLEAN

**/
BOOLEAN IsPAPExist(){
    EFI_STATUS    Status;
    UINTN         VariableSize;
    EFI_GUID      gAMITSESetupGuid = AMITSESETUP_GUID;
    CHAR16        ZeroPassword[SETUP_PASSWORD_LENGTH + 1];
    AMITSESETUP   AMITSESetupVar;

    VariableSize = sizeof(AMITSESETUP);
    Status = pRS->GetVariable(
        L"AMITSESetup",
        &gAMITSESetupGuid,
        NULL,
        &VariableSize,
        &AMITSESetupVar
    );
    if(EFI_ERROR(Status)) return FALSE;

    MemSet( ZeroPassword, sizeof(ZeroPassword), 0 );
    if (!MemCmp( ZeroPassword, &AMITSESetupVar.AdminPassword[0], SETUP_PASSWORD_LENGTH * sizeof(CHAR16) ) )
    {    
       return FALSE;
    }

    return TRUE;
}
 
/**
    Procedure:   NTLKDisableHandler
    Description: 
    
    @param[in] 
    
    @retval NOL_STATUS

**/
NOL_STATUS
NTLKDisableHandler(
    UINT32 BufferAddr
)
{
    NOL_STATUS    NOLStatus = NETLOCK_SUCCESS;
    EFI_STATUS    Status;
    UINT8         pHashBuffer[PW_ASSETID_LENGTH]; 
    CHAR16        PasswordBuffer[PASSWORD_MAX_SIZE];
    CHAR16        *InputStr = NULL;
    UINTN         i,StrLength = 0;
    UINTN         VariableSize = sizeof(AMITSESETUP);
    EFI_GUID      gAMITSESetupGuid = AMITSESETUP_GUID;
    AMITSESETUP   AMITSESetupVar;
    EFI_LENOVO_PASSWORD_ENCODE_PROTOCOL  *gEfiLenovoPasswordEncodeSmmProtocol = NULL;

    if(BufferAddr==0) return NETLOCK_INVALID_PARAMETER;

    InputStr = (CHAR16*)BufferAddr;

    StrLength = EfiStrLen(InputStr);
    if( StrLength > PASSWORD_MAX_SIZE || StrLength==0) {
        return NETLOCK_INVALID_PARAMETER;
    }
    
#if defined LEM_SMI_BUFFER_VALIDATE && LEM_SMI_BUFFER_VALIDATE == 1
    // Validate the buffer 
    Status = AmiValidateMemoryBuffer((VOID*)InputStr, StrLength);
    if (EFI_ERROR(Status)) return NETLOCK_INVALID_PARAMETER;
#endif

    if(!IsPAPExist()) {
        return NETLOCK_PAP_NOTSET;
    }
    
    Status = pSmst->SmmLocateProtocol(&gEfiLenovoPasswordEncodeSmmProtocolGuid, NULL, &gEfiLenovoPasswordEncodeSmmProtocol);
    if(EFI_ERROR(Status)) return NETLOCK_ERROR;

    MemSet( pHashBuffer, PW_ASSETID_LENGTH, 0 ); 
    MemSet( PasswordBuffer, sizeof(CHAR16)*SETUP_PASSWORD_LENGTH, 0 );

    for( i=0; i<StrLength; i++){
        PasswordBuffer[i] = InputStr[i];
        InputStr[i]= 0x00; //clear input buffer
    }

    // encode the input password and save the result into pHashBuffer
    Status = gEfiLenovoPasswordEncodeSmmProtocol->EfiLenovoPapPopEncode (
                    PasswordBuffer,
                    PASSWORD_MAX_SIZE,
                    pHashBuffer,
                    PW_ASSETID_LENGTH);
    if(EFI_ERROR(Status)) return NETLOCK_ERROR;
    
    // get PAP
    Status = pRS->GetVariable(
        L"AMITSESetup",
        &gAMITSESetupGuid,
        NULL,
        &VariableSize,
        &AMITSESetupVar
    );
    if(EFI_ERROR(Status)) return NETLOCK_ERROR;

    // compare pHashBuffer with PAP
    if(MemCmp(pHashBuffer, AMITSESetupVar.AdminPassword, PW_ASSETID_LENGTH)){
        return NETLOCK_PAP_NOT_MATCH;
    }

    NOLStatus = DisableNOLSwitch();

    return NOLStatus;
}
 
/**
    Procedure:   NTLKEnableHandler
    Description: 
    
    @param[in] UINT32 BufferAddr
    
    @retval NOL_STATUS

**/
NOL_STATUS
NTLKEnableHandler(
    UINT32 BufferAddr
)
{
    NOL_STATUS NOLStatus = NETLOCK_SUCCESS;
 
    if(!IsPAPExist()) {
        return NETLOCK_PAP_NOTSET;
    }  

    NOLStatus = EnableNOLSwitch();

    return NOLStatus;
}
 
/**
    Procedure:   NTLKQueryStatusHandler
    Description: 
    
    @param[in] UINT32 BufferAddr
    
    @retval NOL_STATUS

**/
NOL_STATUS
NTLKQueryStatusHandler(
    UINT32 BufferAddr
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    SETUP_DATA  SetupData;
    UINTN       Size = sizeof(SETUP_DATA);
    EFI_GUID    SetupVariableGuid = SETUP_GUID;

    // get Setup.NOLSwitch
    Status = pRS->GetVariable(L"Setup", &SetupVariableGuid, NULL, &Size, &SetupData);
    if(EFI_ERROR(Status)) return NETLOCK_ERROR;

    if(SetupData.NOLSwitch==1) return NETLOCK_ENABLED;

    return NETLOCK_DISABLED;
}
 
/**
    Procedure:   NTLKSetServerInfoHandler
    Description: 
    
    @param[in] UINT32 BufferAddr
    
    @retval NOL_STATUS

**/
NOL_STATUS
NTLKSetServerInfoHandler(
    UINT32 BufferAddr
)
{
    EFI_STATUS         Status = EFI_SUCCESS;
    UINTN              Size;
    GET_SERVER_INFO    *ServerInfo = NULL;
    NOL_SERVER_INFO    NolServerInfo;

    if(BufferAddr==0) return NETLOCK_INVALID_PARAMETER;

    ServerInfo = (GET_SERVER_INFO*)BufferAddr;
    
#if defined LEM_SMI_BUFFER_VALIDATE && LEM_SMI_BUFFER_VALIDATE == 1
    // Validate the buffer 
    Status = AmiValidateMemoryBuffer((VOID*)ServerInfo, sizeof(GET_SERVER_INFO));
    if (EFI_ERROR(Status)) return NETLOCK_INVALID_PARAMETER;
#endif

    if(ServerInfo->IPAddress==0 || ServerInfo->IPAddress==0xFFFFFFFF){
        return NETLOCK_INVALID_PARAMETER;
    }

    NolServerInfo.IPAddress = ServerInfo->IPAddress;
    NolServerInfo.ServerPort = ServerInfo->ServerPort;
    
    Size = sizeof(NOL_SERVER_INFO);  
    Status = pRS->SetVariable(
          L"NOLServer",
          &gLenovoGlobalVariableGuid,
          EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_NON_VOLATILE,
          Size,
          &NolServerInfo
          );
    if(EFI_ERROR(Status)) return NETLOCK_ERROR;

    return NETLOCK_SUCCESS;
}
 
/**
    Procedure:   NTLKCSMStatusHandler
    Description: Return the current CSM setting status
    
    @param[in] UINT32 BufferAddr
    
    @retval On Exit:
                    EAX:  
                        0x80000030 , CSM is DISABLED
                        0x80000040 , CSM is ENABLED
   

**/
NOL_STATUS
NTLKCSMStatusHandler(
    UINT32 BufferAddr
)
{
    if(LEMIsCsmOff()) return NETLOCK_CSM_DISABLED;
    return NETLOCK_CSM_ENABLED;
}
 
/**
    Procedure:   DispatchNOLSmi
    Description:  
    
    @param[in] UINT16     NOLSubSmiNum,
    @param[in][out]UINT32     Buffer,
    @param[in][out]NOL_STATUS *NOLStatus
    
    @retval EFI_STATUS
   

**/
EFI_STATUS
DispatchNOLSmi(
  IN      UINT16     NOLSubSmiNum,
  IN OUT  UINT32     Buffer,
  IN OUT  NOL_STATUS *NOLStatus
)
{
    UINTN      i;
    EFI_STATUS Status = EFI_NOT_FOUND;

    for(i=0; i<sizeof(NOLSubSmiTable)/sizeof(NOL_SUBSMI_TABLE); i++){
        if(NOLSubSmiTable[i].NOLSubSmiNum == NOLSubSmiNum){
            *NOLStatus = NOLSubSmiTable[i].NOLSubSmiHandler(Buffer);
            Status = EFI_SUCCESS;
            break;
        }
    }
    return Status;
}
 
/**
    Procedure:   NOLSwSmiHandler
    Description:  
    
    @param[in][out]EFI_OEM_SWSMI_CPU_STATE    *pOemSwSmiCpuState
    
    @retval EFI_STATUS
   

**/
EFI_STATUS
NOLSwSmiHandler (
  IN OUT EFI_OEM_SWSMI_CPU_STATE    *pOemSwSmiCpuState
)
{
    EFI_STATUS Status = EFI_SUCCESS;
    UINTN       SwSmiInputValue;
    UINT16      SubFunNum;
    UINT32      NOLSmiNum, BufferAddr;
    NOL_STATUS  NOLStatus = NETLOCK_SUCCESS;

    SwSmiInputValue = pOemSwSmiCpuState->RegEAX;
    if(SwSmiInputValue!=NOL_SW_SMI_VALUE) return Status;

    NOLSmiNum = pOemSwSmiCpuState->RegEAX;
    SubFunNum = pOemSwSmiCpuState->RegEBX;
    BufferAddr = pOemSwSmiCpuState->RegEDI;

    Status = DispatchNOLSmi(SubFunNum, BufferAddr,&NOLStatus);

    if(!EFI_ERROR(Status)) {
        pOemSwSmiCpuState->RegEAX = (UINT32)NOLStatus;
    }
    return EFI_SUCCESS;
}
 
/**
    Procedure:   InSmmFunction
    Description:  
    
    @param[in]EFI_HANDLE       ImageHandle,
    @param[in]EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
   

**/
EFI_STATUS 
InSmmFunction(
    EFI_HANDLE       ImageHandle,
    EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS    Status = EFI_SUCCESS;
    EFI_HANDLE    Handle = NULL;
    EFI_OEM_SWSMI_DISPATCH_PROTOCOL  *pOemSwSmiDispatch = NULL;
    EFI_OEM_SWSMI_DISPATCH_CONTEXT   BiosSwSmiContext = { \
                                            NOL_SW_SMI_VALUE,
                                            OemSwSmiValueWidthDword ,
                                            NOLSwSmiHandler
                                            };
    
    InitAmiSmmLib( ImageHandle, SystemTable );
    
    Status = pSmst->SmmLocateProtocol(&gEfiOemSwSmiDispatchProtocolGuid, NULL, &pOemSwSmiDispatch);
    if(EFI_ERROR(Status)) return Status;
    
    //register Swsmi
    Status = pOemSwSmiDispatch->Register(
                    pOemSwSmiDispatch,
                    &BiosSwSmiContext,
                    &Handle
    );
    LEM_DEBUG (( DEBUG_VERBOSE, "[LL]NOL Register SMI(0x%x)=%r\n" , BiosSwSmiContext.OemSwSmiValue ,Status));

    return Status;
}
 
/**
    Procedure:   NetworkOfflineLockerSmiEntry
    Description:  
    
    @param[in]EFI_HANDLE       ImageHandle,
    @param[in]EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
   

**/
EFI_STATUS NetworkOfflineLockerSmiEntry(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    InitAmiLib(ImageHandle,SystemTable);
    return InitSmmHandler(ImageHandle, SystemTable, InSmmFunction, NULL);
}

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
