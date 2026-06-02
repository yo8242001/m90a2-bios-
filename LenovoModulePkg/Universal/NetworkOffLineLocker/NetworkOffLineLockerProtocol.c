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
// $Header:\LenovoPkg\Universal\NetworkOffLineLocker\NetworkOffLineLocker.c   2013/02/07 13:23:16 lucifer $
//
// $Revision: 1 $
//
// $Date: 2013/02/07 13:23:16
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\NetworkOffLineLocker\NetworkOffLineLocker.c $
//
// 1. 2013/02/07 13:23:16    lucifer
//   Initial Version.
//
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: NetworkOffLineLocker.c
//
// Description: 
//        
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Setup.h>
#include <GenericVar.h>
#include <NOLCommon.h>
#include <NOLVar.h>
#include <Protocol\NOLProtocol.h>
#include <Protocol\Udp4CommunicationProtocol.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
NOL_SERVER_INFO  NOLServerInfo;                 

NOL_PROTOCOL gNOLProtocol = {
    SendNOLMsgToServer,
    ReceiveNOLMsgFromServer,
    GetNOLServerInfo
};

//----------------------------------------------------------------------
// Function Definitions
//----------------------------------------------------------------------
 
/**
    Procedure:   SendNOLMsgToServer
    Description: 
    
    @param[in]  UINT32   IPAddress,
    @param[in]  UINT16   ServerPort,
    @param[in]  VOID     *WriteData,
    @param[in]  VOID     *WriteData,
    @retval   EFI_STATUS

**/
EFI_STATUS
SendNOLMsgToServer (
    IN      UINT32   IPAddress,
    IN      UINT16   ServerPort,
    IN      VOID     *WriteData,
    IN      UINT32    WriteSize
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    EFI_UDP4_COMMUNICATION_PROTOCOL  *Udp4Communication = NULL;

    if(WriteData==NULL || WriteSize==0) return EFI_INVALID_PARAMETER;

    Status = pBS->LocateProtocol(&gEfiUpd4CommunicationProtocolGuid, NULL, &Udp4Communication);
    LEM_DEBUG (( DEBUG_VERBOSE, "[LL]LocateProtocol Udp4Communication = %r\n", Status));
    if(EFI_ERROR(Status)||(Udp4Communication==NULL)) return EFI_NOT_FOUND;

    Status = Udp4Communication->EfiUdp4Write(IPAddress,ServerPort,WriteData,WriteSize);

    return Status;
}
 
/**
    Procedure:   ReceiveNOLMsgFromServer
    Description: 
    
    @param[in]  UINT32   IPAddress,
    @param[in]  UINT16   ServerPort,
    @param[in][out] VOID    *ReadData,
    @param[in][out] UINT32  *ReadSize
    
    @retval   EFI_STATUS

**/
EFI_STATUS
ReceiveNOLMsgFromServer (
    IN      UINT32   IPAddress,
    IN      UINT16   ServerPort,
    IN OUT  VOID    *ReadData,
    IN OUT  UINT32  *ReadSize
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    EFI_UDP4_COMMUNICATION_PROTOCOL  *Udp4Communication = NULL;

    if(ReadData==NULL || ReadSize==0) return EFI_INVALID_PARAMETER;
    
    Status = pBS->LocateProtocol(&gEfiUpd4CommunicationProtocolGuid, NULL, &Udp4Communication);
    if(EFI_ERROR(Status)||(Udp4Communication==NULL)) return EFI_NOT_FOUND;

    Status = Udp4Communication->EfiUdp4Read(IPAddress,ServerPort,ReadData,ReadSize);
    return Status;
}
 
/**
    Procedure:   GetNOLServerInfo
    Description: 
    
    @param[in][out]NOL_SERVER_INFO  *pNOLServerInfo
    
    @retval   EFI_STATUS

**/
EFI_STATUS
GetNOLServerInfo(
    IN OUT  NOL_SERVER_INFO  *pNOLServerInfo
)
{

    if(!pNOLServerInfo) return EFI_INVALID_PARAMETER;
    if(NOLServerInfo.IPAddress == 0) return EFI_NOT_FOUND;

    pBS->CopyMem(pNOLServerInfo, &NOLServerInfo, sizeof(NOL_SERVER_INFO));
    return EFI_SUCCESS;
}
 
/**
    Procedure:   NetworkOffLineLockerProtocolEntry
    Description: 
    
    @param[in]EFI_HANDLE          ImageHandle,
    @param[in]EFI_SYSTEM_TABLE    *SystemTable
    
    @retval   EFI_STATUS

**/
EFI_STATUS NetworkOffLineLockerProtocolEntry(
    IN EFI_HANDLE          ImageHandle,
    IN EFI_SYSTEM_TABLE    *SystemTable
)
{
    EFI_STATUS      Status = EFI_SUCCESS;
    UINTN           Size = 0;
    SETUP_DATA      SetupData; 
    EFI_HANDLE      NOLProtocolHandler = NULL;
    EFI_GUID        SetupVariableGuid = SETUP_GUID;
    
    
    InitAmiLib(ImageHandle,SystemTable);
    
    // Get NOLServer variable
    pBS->SetMem(&NOLServerInfo, sizeof(NOLServerInfo), 0);
    Size = sizeof(NOL_SERVER_INFO);
    Status = pRS->GetVariable( L"NOLServer",
          &gLenovoGlobalVariableGuid,
          NULL,
          &Size,
          &NOLServerInfo
          );
    if( EFI_ERROR(Status)) return Status;

    // check SetupData.NOLSwitch
    Size = sizeof(SETUP_DATA);
    Status = pRS->GetVariable( L"Setup", &SetupVariableGuid, NULL, &Size, &SetupData);
    if(EFI_ERROR(Status)) return Status;

    if(SetupData.NOLSwitch != 1) { // not enabled
        Size = 0;
        pBS->SetMem(&NOLServerInfo, sizeof(NOLServerInfo), 0);
        Status = pRS->SetVariable( L"NOLServer",
                            &gLenovoGlobalVariableGuid,
                            EFI_VARIABLE_NON_VOLATILE|EFI_VARIABLE_BOOTSERVICE_ACCESS|EFI_VARIABLE_RUNTIME_ACCESS,
                            Size,
                            &NOLServerInfo
                        );
        
        return EFI_UNSUPPORTED; // if not enabled, clear NOLServer and return
    }
    
    // install protocol
    Status = pBS->InstallProtocolInterface(
                        &NOLProtocolHandler,
                        &gNetworkOfflineLockerProtocolGuid,
                        EFI_NATIVE_INTERFACE,
                        &gNOLProtocol
                        );
    
    return Status;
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
