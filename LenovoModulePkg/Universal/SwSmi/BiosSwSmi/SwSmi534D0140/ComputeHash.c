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
// $Header:Universal\SwSmi\BiosSwSmi\534D0140\ComputeHash.c   2013/8/7 14:57:03    CliffZhu $
//
// $Revision: 1 $
//
// $Date: 2013/8/7 14:57:03  $
//******************************************************************************
// Revision History
// ----------------
// $Log:Universal\SwSmi\BiosSwSmi\534D0140\ComputeHash.c  $
//
// 1. 2013/8/7 14:57:03    CliffZhu 
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: ComputeHash.c
//
// Description: 
//		
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <EFI.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Token.h>
#include <AmiSmm.h>
#include <Setup.h>
#include <GenericVar.h>
#include <AMIVfr.h>
#include <AssetIDLib.h>
#include <Library\OEMEMLib.h>
#include <Protocol\SmmBase.h>
#include <Protocol\SmmSwDispatch.h>
#include <Protocol\OemSwSmiDispatchProtocol.h>
#include <Protocol\PasswordEncodeProtocol.h>
#if defined LEM_SMI_BUFFER_VALIDATE && LEM_SMI_BUFFER_VALIDATE == 1
#include <Library\AmiBufferValidationLib.h>
#endif

extern EFI_LENOVO_PASSWORD_ENCODE_PROTOCOL  *gEfiLenovoPasswordEncodeSmmProtocol;

/**
    ComputeHash
        Comput the hash of the input x bytes password buffer and return the y bytes
        hash result to the input buffer (other fields should be filled with 0)
    
    AH = 01h
    BL = 01h

    @param EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
    
    @retval EFI_STATUS
        EAX ¨C bit 29 = 1 if not meet Strong password policy
        it's sr tool's duty to check ((is to set PAP/POP) && (if meet Strong password policy)) and decide whether report the error message
        only create/change pap/pop need check Strong Password
        check current pap/pop, compare CRC is enough
**/
EFI_STATUS
ComputeHash(
	IN OUT EFI_OEM_SWSMI_CPU_STATE    *pOemSwSmiCpuState
)
{
    EFI_STATUS          Status = EFI_SUCCESS;
    UINT32              CpuESI = pOemSwSmiCpuState->RegESI;
    UINT8               *InputBuffer;
    CHAR16              Temp[SETUP_PASSWORD_LENGTH]; //because default length is 128 bytes (ASCII type), So SETUP_PASSWORD_LENGTH<=128/2
    UINT8               PWBuffer[ASSETID_PW_LENGTH];
    UINTN               i;
    
    InputBuffer =  (UINT8*)CpuESI;

#if defined LEM_SMI_BUFFER_VALIDATE && LEM_SMI_BUFFER_VALIDATE == 1
    Status = AmiValidateMemoryBuffer((VOID*)InputBuffer, SETUP_PASSWORD_LENGTH);
    if (EFI_ERROR(Status)){
        pOemSwSmiCpuState->RegEAX |= BIT2 ;
        return EFI_SECURITY_VIOLATION;
    }
#endif
    
    //all 0
    if(CmpBufferData(InputBuffer,SETUP_PASSWORD_LENGTH,0)) {
        MemSet(InputBuffer, SETUP_PASSWORD_LENGTH, 0 ); 
        return EFI_SUCCESS;
    }
    
    //InputBuffer length is 128 bytes (ASCII type)!!!(use SETUP_PASSWORD_LENGTH 64 )
    MemSet(Temp, sizeof(CHAR16)*SETUP_PASSWORD_LENGTH, 0 ); 
    
    LEM_DEBUG (( DEBUG_INFO,"[LEM] Lenovo tool input ESI 64 bytes password start \n"));
    for(i=0;i<SETUP_PASSWORD_LENGTH;i++){
        if(i%16 == 0 && i) LEM_DEBUG (( DEBUG_INFO,"\n"));
        LEM_DEBUG (( DEBUG_INFO,"%02x ",InputBuffer[i]));
    }
    LEM_DEBUG (( DEBUG_INFO,"\n end \n"));
    
    for(i=0;i<SETUP_PASSWORD_LENGTH;i++)
        MemCpy(&(Temp[i]),&(InputBuffer[i]),1);
    
    Status = gEfiLenovoPasswordEncodeSmmProtocol->EfiLenovoStrongPasswordCheck(Temp, Wcslen(Temp));
    LEM_DEBUG (( DEBUG_INFO,"  EfiLenovoStrongPasswordCheck %r \n",Status));
    if(EFI_ERROR(Status))
    {
        pOemSwSmiCpuState->RegEAX |= BIT29;
    }
    
    //use Lenovo SMM TABLE!
    MemSet( PWBuffer, ASSETID_PW_LENGTH, 0 );
    Status = gEfiLenovoPasswordEncodeSmmProtocol->EfiLenovoPapPopEncode(Temp,sizeof(CHAR16)*SETUP_PASSWORD_LENGTH,PWBuffer,ASSETID_PW_LENGTH);
    if(!EFI_ERROR(Status)) {
        MemSet(Temp, sizeof(CHAR16)*SETUP_PASSWORD_LENGTH, 0 ); 
        MemCpy(Temp, PWBuffer, (sizeof(CHAR16)*SETUP_PASSWORD_LENGTH < ASSETID_PW_LENGTH) ? sizeof(CHAR16)*SETUP_PASSWORD_LENGTH : ASSETID_PW_LENGTH);
        MemSet(InputBuffer, SETUP_PASSWORD_LENGTH, 0 ); 
        MemCpy(InputBuffer, PWBuffer, (SETUP_PASSWORD_LENGTH < ASSETID_PW_LENGTH) ? SETUP_PASSWORD_LENGTH : ASSETID_PW_LENGTH);
    }

    if(EFI_ERROR(Status)) pOemSwSmiCpuState->RegESI = 0x80000000;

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
