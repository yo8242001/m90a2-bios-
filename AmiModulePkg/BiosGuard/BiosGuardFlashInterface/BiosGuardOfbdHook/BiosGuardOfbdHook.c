// #***********************************************************************
// #*                                                                     *
// #*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
// #*                                                                     *
// #*      All rights reserved. Subject to AMI licensing agreement.       *
// #*                                                                     *
// #***********************************************************************

#include <Token.h>
#include <AmiLib.h>
#include <Library/UefiLib.h>
#include <Library/DebugLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/SmmServicesTableLib.h>
#include <Protocol/SecSmiFlash.h>
#include <Protocol/SmiFlash.h>
#include <Protocol/SmmBase.h>
#include <Protocol/SmmSwDispatch.h>
#include <Ofbd.h>
#include <Protocol/SmmVariable.h>
#include <Uefi/UefiBaseType.h>
#include <AmiBiosGuard.h>
#include <Protocol/AmiBiosGuardProtocol.h>

#define OFBD_FS_BGU             BIT22
#define OFBD_EXT_TC_BGU         0x72
#define OFBD_TC_SFU_CHECK_ME_STATE_DISABLE  BIT7

// GUIDs of consumed protocols
static EFI_GUID     gAmiBiosGuardSecSmiFlashProtocolGuid = AMI_BIOSGUARD_SEC_SMI_FLASH_PROTOCOL_GUID;

// Consumed protocols
AMI_BIOSGUARD_SEC_SMI_FLASH_PROTOCOL    *gAmiBiosGuardSecSmiFlash = NULL;
EFI_SMM_VARIABLE_PROTOCOL   *mSmmVariable;

/**    
    This function is check the BiosGuardLoadFirmwareImage.

    @param VOID -    *Data

    @retval EFI_STATUS
**/
EFI_STATUS BiosGuardLoadFirmwareImage (
    VOID        *Data
)
{ 
    EFI_STATUS      Status;

    if (gAmiBiosGuardSecSmiFlash == NULL) return EFI_UNSUPPORTED;

    if (Data == NULL) return EFI_INVALID_PARAMETER;

    Status = gAmiBiosGuardSecSmiFlash->LoadBiosGuardFwImage((FUNC_BLOCK *)Data);
#if BIOS_GUARD_DEBUG_MODE    
    DEBUG((DEBUG_INFO, "LoadBiosGuardFwImage Status = %r\n", Status));
#endif    
    ((FUNC_BLOCK *)Data)->ErrorCode = (EFI_ERROR(Status) ? 1 : 0);

    return Status;
}

/**    
    This function is check the BiosGuardGetFlashUpdatePolicy.

    @param VOID -    *Data

    @retval EFI_STATUS
**/
EFI_STATUS BiosGuardGetFlashUpdatePolicy (
    VOID        *Data
)
{
/*    
    EFI_STATUS                  Status;
    FLASH_POLICY_INFO_BLOCK     *pFlashPolicy = (FLASH_POLICY_INFO_BLOCK *)Data;

    if (NULL == SecSmiFlash) return EFI_UNSUPPORTED;
    
    if (Data == NULL) return EFI_INVALID_PARAMETER;

    Status = SecSmiFlash->GetFlUpdPolicy(pFlashPolicy);

    pFlashPolicy->ErrorCode = (EFI_ERROR(Status) ? 1 : 0);

    return Status;
*/    
    return EFI_SUCCESS;
}

/**    
    This function is check the BiosGuardSetFlashUpdateMethod.

    @param VOID -    *Data

    @retval EFI_STATUS
**/
EFI_STATUS BiosGuardSetFlashUpdateMethod (
    VOID        *Data
)
{    
    EFI_STATUS                  Status;
    FUNC_FLASH_SESSION_BLOCK    *pFlashSessionBlock = (FUNC_FLASH_SESSION_BLOCK *)Data;
    
    if (gAmiBiosGuardSecSmiFlash == NULL) return EFI_UNSUPPORTED;

    if (Data == NULL) return EFI_INVALID_PARAMETER;
    
    Status = gAmiBiosGuardSecSmiFlash->SetBiosGuardFlUpdMethod(pFlashSessionBlock);

    pFlashSessionBlock->ErrorCode = (EFI_ERROR(Status) ? 1 : 0);

    return Status;
}

/**    
    This function is check the BiosGuardCheckMeStateDiable.

    @param VOID -    *Data

    @retval EFI_STATUS
**/
EFI_STATUS BiosGuardCheckMeStateDiable (
    VOID        *Data
)
{
    EFI_STATUS                  Status;
    FUNC_FLASH_SESSION_BLOCK    *pFlashSessionBlock = (FUNC_FLASH_SESSION_BLOCK *)Data;
    
    if (gAmiBiosGuardSecSmiFlash == NULL) return EFI_UNSUPPORTED;

    if (Data == NULL) return EFI_INVALID_PARAMETER;

    Status = gAmiBiosGuardSecSmiFlash->CheckMeStateDisable();
    
    pFlashSessionBlock->ErrorCode = (EFI_ERROR(Status) ? 1 : 0);
    
    return Status;
}

/**    
    
    This function is check the BiosGuard status

    @param VOID DATA

    @retval VOID
**/
EFI_STATUS BiosGuardOfbdState (
    VOID        *Data
)
{
    EFI_STATUS Status = EFI_UNSUPPORTED;
    AMI_BIOS_GUARD_AREA *pNvsData;

    if (gAmiBiosGuardSecSmiFlash == NULL) return EFI_UNSUPPORTED;

    if (Data == NULL) return EFI_INVALID_PARAMETER;

    pNvsData = (AMI_BIOS_GUARD_AREA *)((UINT8 *)Data + sizeof(OFBD_HDR) + sizeof(OFBD_EXT_HDR) + sizeof(OFBD_TC_70_SFU_STRUCT) + sizeof(OFBD_END));

    Status = gAmiBiosGuardSecSmiFlash->BiosGuardStatusInfo(pNvsData);

    Status = EFI_SUCCESS;
    
    return Status;
}

/**    
    This function is write the flash data to flash part.

    @param VOID DATA

    @retval VOID
**/
EFI_STATUS BiosGuardOfbdWrite (
    VOID        *Data
)
{

    EFI_STATUS                  Status;
    PUP_SECTIONINFO *pNvsData;

    if (gAmiBiosGuardSecSmiFlash == NULL) return EFI_UNSUPPORTED;

    if (Data == NULL) return EFI_INVALID_PARAMETER;

    pNvsData = (PUP_SECTIONINFO *)((UINT8 *)Data + sizeof(OFBD_HDR) + sizeof(OFBD_EXT_HDR) + sizeof(OFBD_TC_70_SFU_STRUCT) + sizeof(OFBD_END));

    Status = gAmiBiosGuardSecSmiFlash->BiosGuardWriteFlash(pNvsData);
    
    return Status;
}

/**    
    This function is do the BiosGuard secure flash protocol call back.

    @param *Protocol 
    @param *Interface
    @param Handle

    @retval EFI_STATUS
**/
EFI_STATUS 
EFIAPI
AmiBiosGuardSecureFlashProtocolCallback (
    CONST EFI_GUID      *Protocol,
    VOID                *Interface,
    EFI_HANDLE          Handle
)
{
    EFI_STATUS  Status;   
    
    Status = gSmst->SmmLocateProtocol(&gAmiBiosGuardSecSmiFlashProtocolGuid, NULL, (VOID **)&gAmiBiosGuardSecSmiFlash);
    DEBUG((DEBUG_INFO, "Locate gAmiBiosGuardSecSmiFlashProtocolGuid(%r)\n", Status));

    return Status;
}

/**    
    This function BGUInSmm will register the SMM relate protocol for OFBD 
    BiosGuard use.

    @param VOID

    @retval VOID
**/
VOID BGUInSmm (
    VOID
)
{
    EFI_STATUS      Status;
#if BIOS_GUARD_DEBUG_MODE    
    DEBUG((DEBUG_INFO, "BGUInSmm enter\n"));
#endif    
    
    Status = gSmst->SmmLocateProtocol(&gAmiBiosGuardSecSmiFlashProtocolGuid, NULL, (VOID **)&gAmiBiosGuardSecSmiFlash);
#if BIOS_GUARD_DEBUG_MODE    
    DEBUG((DEBUG_INFO, "Locate gAmiBiosGuardSecSmiFlashProtocolGuid(%r)\n", Status));
#endif    
    if (EFI_ERROR(Status)) {
        VOID        *Registration;
        Status = gSmst->SmmRegisterProtocolNotify(
                            &gAmiBiosGuardSecSmiFlashProtocolGuid,
                            AmiBiosGuardSecureFlashProtocolCallback,
                            &Registration);
        ASSERT_EFI_ERROR(Status);
    }
    //
    // Locate SmmVariableProtocol
    //
    Status = gSmst->SmmLocateProtocol(
                 &gEfiSmmVariableProtocolGuid,
                 NULL,
                 (VOID**)&mSmmVariable
             );
    if ( EFI_ERROR(Status) ) {
        ASSERT_EFI_ERROR (Status);
    }    
}

/**    
    This function BGUEntry check the OFBD 

    @param VOID  - Buffer input data.
    @param UINT8 - return data 0xFF success 0xFE error.

    @retval VOID
**/
VOID BGUEntry (
    VOID        *Buffer,
    UINT8       *pOFBDDataHandled
)
{
    OFBD_HDR                    *pOFBDHdr;
    OFBD_EXT_HDR                *pOFBDExtHdr;
    VOID                        *pOFBDTblEnd;
    OFBD_TC_70_SFU_STRUCT       *ASFUStructPtr;
    EFI_STATUS                  Status = EFI_SUCCESS;
    
#if BIOS_GUARD_DEBUG_MODE
    DEBUG((DEBUG_INFO, "BGUEntry enter\n"));
#endif    

    if (Buffer == NULL) return;

    if (*pOFBDDataHandled == 0) {
        pOFBDHdr = (OFBD_HDR *)Buffer;
        pOFBDExtHdr = (OFBD_EXT_HDR *)((UINT8 *)Buffer + (pOFBDHdr->OFBD_HDR_SIZE));
        ASFUStructPtr = (OFBD_TC_70_SFU_STRUCT *)((UINT8 *)pOFBDExtHdr + sizeof(OFBD_EXT_HDR));
        pOFBDTblEnd = (VOID *)((UINT8 *)Buffer + (pOFBDHdr->OFBD_Size));

        if (pOFBDHdr->OFBD_FS & OFBD_FS_BGU) {
            //Check Type Code ID
            if (pOFBDExtHdr->TypeCodeID == OFBD_EXT_TC_BGU) {
#if BIOS_GUARD_DEBUG_MODE
                DEBUG((DEBUG_INFO, "ASFUStructPtr->Command = %x\n", ASFUStructPtr->Command));
#endif                                
                switch (ASFUStructPtr->Command) {
                    case OFBD_TC_SFU_LOAD_FIRMWARE_IMAGE :
                        Status = BiosGuardLoadFirmwareImage(pOFBDTblEnd);
                        break;
                    //case OFBD_TC_SFU_GET_FLASH_UPDATE_POLICY :
                    //    Status = BiosGuardGetFlashUpdatePolicy(pOFBDTblEnd);
                    //    break;
                    case OFBD_TC_SFU_SET_FLASH_UPDATE_METHOD :
                        Status = BiosGuardSetFlashUpdateMethod(pOFBDTblEnd);
                        break;
                    case OFBD_TC_SFU_CHECK_ME_STATE_DISABLE :
                        Status = BiosGuardCheckMeStateDiable(pOFBDTblEnd);
                        break;
                    case OFBD_TC_SFU_GET_FLASH_INFO :
                        Status = BiosGuardOfbdState(Buffer);
                        break;
                    case OFBD_TC_SFU_RUNTIME_FLASH :
                        Status = BiosGuardOfbdWrite(Buffer);
                        break;
                    default :
                        Status = EFI_UNSUPPORTED;
                        break;
                }
                if (EFI_ERROR(Status)) {
                    *pOFBDDataHandled = 0xFE;
                    ASFUStructPtr->Status = OFBD_TC_SFU_NOT_SUPPORTED;
                } else {
                    *pOFBDDataHandled = 0xFF;
                    ASFUStructPtr->Status = OFBD_TC_SFU_OK;
                }
            }
        }
    }
}
