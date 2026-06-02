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

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <LEMCommonDef.h>
#include <AssetIDLib.h>
#include <GenericVar.h>
#include <Protocol\AssetIDProtocol.h>
#include <Protocol\PasswordEncodeProtocol.h>
#include "LEMComputraceApi.h"
#include <LenovoModulePkg\Universal\ExtendedComputrace\Computrace\ComputraceLib.h>


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern EFI_LENOVO_ASSETID_PROTOCOL *pLenovoAssetIDProtocol;
extern EFI_LENOVO_PASSWORD_ENCODE_PROTOCOL  *pLenovoPasswordEncodeProtocol;
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

#if defined(Computrace_SUPPORT) && Computrace_SUPPORT == 1
/**
    Is Computrace Mailbox

    @param 
    
    @retval BOOLEAN
    
**/
BOOLEAN
IsComputraceMailbox()
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    ASSETID_MAILBOX_BLOCK_STRUC     sMailboxBuffer;
    
    
    MemSet(&sMailboxBuffer, sizeof(ASSETID_MAILBOX_BLOCK_STRUC), 0);
    
    Status = pLenovoAssetIDProtocol->ReadAssetIDData(ASSETID_MAILBOX_BLOCK, 0, sizeof(ASSETID_MAILBOX_BLOCK_STRUC), (UINT8 *)&sMailboxBuffer);
    if(!EFI_ERROR(Status))
    {
        if(sMailboxBuffer.MailboxComputrace.ComputraceFeature == COMPUTRACE_IDENTIFY) return TRUE;
    }
    
    return FALSE;
}

/**
    Clear CRCValue To SecurityBlock

    @param 
    
    @retval EFI_STATUS
    
**/
EFI_STATUS 
ClearCRCValueToSecurityBlock()
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    ASSETID_SECURITY_BLOCK_STRUC    TempBuffer;
    UINT16                          LatestCRC = 0;
    
    
    LEM_DEBUG ((DEBUG_VERBOSE, "  ClearCRCValueToSecurityBlock entry \n"));
    
    //Clear Security data related computrace
    Status = pLenovoAssetIDProtocol->ReadAssetIDData(ASSETID_SECURITY_BLOCK, 0, sizeof(ASSETID_SECURITY_BLOCK_STRUC), (UINT8 *)&TempBuffer);
    TempBuffer.ComputraceFlag = 0x0;
    TempBuffer.ComputraceCDROMCRC = 0x0;
    TempBuffer.ComputraceHDDCRC = 0x0;
    TempBuffer.ComputraceMemoryCRC = 0x0;
    TempBuffer.ComputraceDisableKey = 0x0;
    Status = pLenovoAssetIDProtocol->WriteAssetIDData(ASSETID_SECURITY_BLOCK, 0, sizeof(ASSETID_SECURITY_BLOCK_STRUC), (UINT8 *)&TempBuffer);
    
    if(pLenovoPasswordEncodeProtocol != NULL)
    {
        Status = pLenovoPasswordEncodeProtocol->ComputeBufferCRC((UINT8 *)&TempBuffer, (UINT32)LEM_STRUCT_OFFSET(ASSETID_SECURITY_BLOCK_STRUC, Reserved), &LatestCRC);
        Status = pLenovoAssetIDProtocol->WriteAssetIDData(ASSETID_SECURITY_BLOCK, (UINT8)LEM_STRUCT_OFFSET(ASSETID_SECURITY_BLOCK_STRUC, CRC16), ASSETID_WORD_SIZE, (UINT8 *)&LatestCRC);
        LEM_DEBUG (( DEBUG_VERBOSE, "  update CRC %r \n",Status));
    }
    else
    {
        LEM_DEBUG (( DEBUG_VERBOSE, "  error ! pLenovoPasswordEncodeProtocol is null, not able to update CRC, will cause 0175 post error \n"));
    }
    
    return Status;
}

/**
    Update Computrace Variable

    @param UINT8 EnableFlag
    @param UINT8 MessageFlag
    
    @retval EFI_STATUS
    
**/
EFI_STATUS 
UpdateComputraceVariable(
    IN UINT8 EnableFlag,
    IN UINT8 MessageFlag
)
{
    EFI_STATUS    Status = EFI_SUCCESS;
    UINT8         ComputraceStatus;
   // UINT8         MessageStatus;
    
    
    //Set Variable of gComputraceStatus
    ComputraceStatus = EnableFlag;
    
    Status = pRS->SetVariable( L"CptEnableFlag",
//-    Status = pRS->SetVariable( L"ComputraceEnableFlag",
                              &gLenovoGlobalVariableGuid,
                              EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                              sizeof(UINT8),
                              &ComputraceStatus);
    
    //update computrace!!!
  // MessageStatus = MessageFlag;
  //   Status = pRS->SetVariable(L"CptMessageFlag",
  //   Status = pRS->SetVariable(L"ComputraceMessageFlag",
  //                            &gLenovoGlobalVariableGuid,
  //                            EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
  //                            sizeof(UINT8),
  //                            &MessageStatus);
    
    return Status;
}

/**
    UPdate CptState

    @param 
    
    @retval EFI_STATUS
    
**/
EFI_STATUS UPdateCptState() 
{
    UINT8                       ComputraceFlag = 0;
    COMPUTRACE_STATE            CptVar;
    UINTN                       VariableSize;
    EFI_STATUS                  Status = EFI_SUCCESS;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, " UPdateCptState entry \n"));
    
    VariableSize = sizeof(COMPUTRACE_STATE);
    Status = pRS->GetVariable( L"CptState",
//-    Status = pRS->GetVariable( L"ComputraceState",
                              &gLenovoGlobalVariableGuid,
                              NULL,
                              &VariableSize,
                              &CptVar);
    LEM_DEBUG (( DEBUG_VERBOSE, "  GetVariable CptState %r \n",Status));
    if(EFI_ERROR(Status))
    {
        CptVar.CurrentState = 0;
        CptVar.PageHidden = 0;
        Status = pRS->SetVariable( L"CptState",
//-        Status = pRS->SetVariable( L"ComputraceState",
                                  &gLenovoGlobalVariableGuid,
                                  EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                                  VariableSize,
                                  &CptVar);
    }
    
    VariableSize = sizeof(UINT8);
    ComputraceFlag = 0;
    Status = pRS->GetVariable( L"CptEnableFlag",
//-    Status = pRS->GetVariable( L"ComputraceEnableFlag",
                      &gLenovoGlobalVariableGuid, NULL, &VariableSize, &ComputraceFlag);
    LEM_DEBUG (( DEBUG_VERBOSE, "  GetVariable CptEnableFlag %r \n",Status));
    if(ComputraceFlag)
    {
        CptVar.CurrentState = 1;
    }else
    {
        CptVar.CurrentState = 0;
    }
    
    VariableSize = sizeof(COMPUTRACE_STATE);
    Status = pRS->SetVariable( L"CptState",
//-    Status = pRS->SetVariable( L"ComputraceState",
                              &gLenovoGlobalVariableGuid,
                              EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                              VariableSize,
                              &CptVar);
    
    LEM_DEBUG (( DEBUG_VERBOSE, " UPdateCptState exit %r \n",Status));
    return Status;
}
#endif

/**
    Automatic Disabling computrace

    @param 
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
CptAutomaticDisablingDxe(
    IN  LEM_COMPUTRACE_PROTOCOL   *This
)
{
    EFI_STATUS          Status = EFI_SUCCESS;
    UINT8               ClearData = 0;
    
    LEM_DEBUG ((DEBUG_VERBOSE, "[LEM] CptAutomaticDisablingDxe entry \n"));
    
#if defined(Computrace_SUPPORT) && Computrace_SUPPORT == 1
    if(pLenovoAssetIDProtocol != NULL)
    {
        if(IsComputraceMailbox())
        {
            Status = pLenovoAssetIDProtocol->WriteAssetIDData(ASSETID_MAILBOX_BLOCK, 0, ASSETID_MAILBOX_BLOCK_SIZE, &ClearData); 
            LEM_DEBUG (( DEBUG_VERBOSE, "  clear computrace mailbox %r \n",Status));
        }
        
        Status = ClearCRCValueToSecurityBlock();
        Status = UpdateComputraceVariable(0, 0);
        Status = UPdateCptState();
    }
    else
    {
        LEM_DEBUG (( DEBUG_VERBOSE, "  error! pLenovoAssetIDProtocol is NULL, CptAutomaticDisabling function fail \n"));
        
        return EFI_ABORTED;
    }
    
    return Status;
#endif
    
    return EFI_UNSUPPORTED;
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
