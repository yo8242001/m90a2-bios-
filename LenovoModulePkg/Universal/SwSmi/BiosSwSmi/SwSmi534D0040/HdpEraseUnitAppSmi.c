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
// $Header:\Universal\SwSmi\BiosSwSmi\534D0040\HdpEraseUnitAppSmi.c   2012/12/3 11:09:55  DerekLun $
//
// $Revision: 1 $
//
// $Date:2012/12/3 11:10:00  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\Universal\SwSmi\BiosSwSmi\534D0040\HdpEraseUnitAppSmi.c $
//
// 1. 2012/12/3 11:10:25	DerekLun
//   Initial version
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: HdpEraseUnitAppSmi.c
//
// Description: 
//
//      This file will co-work with HDP ERASE APP module
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "Efi.h"
#include "token.h"
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <AmiSmm.h>
#include <GenericVar.h>
#include <Protocol\SmmBase.h>
#include <Protocol\SmmSwDispatch.h>
#include <Protocol\OemSwSmiDispatchProtocol.h>
#include <Protocol\LEMPasswordStoreProtocol.h>
#if defined LEM_SMI_BUFFER_VALIDATE && LEM_SMI_BUFFER_VALIDATE == 1
#include <Library\AmiBufferValidationLib.h>
#endif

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


/**
    Procedure:   CompareFasswordFail
    Description: This function will compare the password between APP password and bios stored password.
    

    @param[in]UINT8 PortNumber
    @param[in]VOID*     address
    @param[in]UINTN Length
                        
    @retval BOOLEAN
            
**/
BOOLEAN
CompareFasswordFail(
	IN UINT8	PortNumber,
	IN VOID* 	address ,
	IN UINTN	Length
)
{
	EFI_STATUS	Status = EFI_SUCCESS;
	UINT8       Password[32];
	UINT32      PasswordSize = 32;
	LEM_PASSWORD_SMM_READ_PROTOCOL * SmmPswReadProtocol = NULL;
	
	
	Status = pSmst->SmmLocateProtocol (&gLemPasswordSmmStoreProtocolGuid, NULL, &SmmPswReadProtocol);
    if(EFI_ERROR(Status)) return TRUE;
    
    //only compare user password

	Status = SmmPswReadProtocol->SmmReadHddPasswordByPrintPort(LEM_ATA_HARDDISK_PASSWORD, PortNumber, 0, &PasswordSize, Password);
	if(EFI_ERROR(Status)) return TRUE;
	    
//	password = (UINT8*)((UINT8*)pHddSecPassword + (PortNumber * 2 + 1) * PW_ASSETID_LENGTH);

	if(MemCmp((UINT8*)address,(UINT8*)Password,Length))	return TRUE;

	return	FALSE;
}

/**
    Procedure:   IssueSecurityEraseCommand
    
    Description: 
        In the SMI handler, BIOS should first read register CH to see whether need to compare the hard disk password. 
    If so, BIOS should compare the input hard disk password with the copy kept in SMRAM. If validation passed, 
    BIOS will write a flag accompany with the current hard disk password into NVRAM.
    On next boot, BIOS detects this flag and read previous stored hard disk password, 
    then start to erase HDD data with ATA SECURITY_ERASE_UINT command. 
    Register ECX bit 16~23 contains the erase times.
    BIOS read register ECX bit 16~23 to decide how many times to do the erase action. 
    Register CL contains the actual HDD port number.
    Note: This flag and stored hard disk password should be cleared once they have been read. On next boot, 
    if the previous stored hard disk password is not correct, BIOS should ignore the security erase HDD request.
    Before generating this SMI, it is recommended to send SMI ※Check the Presence of Hard Disk Password§ to check the status of hard disk password.

    @param  AH  =   01h
            BL  =   06h
            CL  =   Actual HDD port number
            CH  =   0 每Proceed with validating the hard disk password
                    1 每 Proceed without validating the hard disk password
                    
            ECX bit 16~23 = Erase times
                             0 每 Erase 1 time (default erase 1 time)
                             1 每 Erase 1 time
    N每 Erase n times
                ECX bit 24~31 = 0 每 Normal Erase Mode
                              1 每 Enhanced Erase Mode/
            ESI =   32-bit physical address of the hashed hard disk password buffer whose size is 12 bytes.
                        
    @retval EAX 每bit 0  = 1 if password check failed
            EAX 每bit 1  = 1 if password retry count exceed
            EAX 每 bit 3 = 1 if fail to write flag or hard disk password into NVRAM
            EAX 每 bit 4   = 1 if no hard disk password is present
            The password buffer which was pointed by ESI should be destroyed (by fill with 0).

            
**/
EFI_STATUS
IssueSecurityEraseCommand(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
)
{   
    EFI_STATUS  Status=EFI_SUCCESS;
#if defined HdpEraseUnitApp_SUPPORT && HdpEraseUnitApp_SUPPORT    
    UINT8	PortNumber,CompareFlag,EraseMode,EraseTime;
    UINT32	CpuEcx,CpuEsi;
    UINT8 	*p; 
	UINT8	Command;
	UINT8	data[PW_ASSETID_LENGTH+1]={0};
    
	
	CpuEcx = pOemSwSmiCpuState->RegECX;
	CpuEsi = pOemSwSmiCpuState->RegESI;
	


	PortNumber = (UINT8)CpuEcx;
	CompareFlag = (UINT8)(CpuEcx >>8);
	EraseTime = (UINT8)(CpuEcx>>16);
	EraseMode =(UINT8)(CpuEcx >>24);
	
	p=(UINT8*)CpuEsi;
	
#if defined LEM_SMI_BUFFER_VALIDATE && LEM_SMI_BUFFER_VALIDATE == 1
    Status = AmiValidateMemoryBuffer((VOID*)p, PW_ASSETID_LENGTH);
    if (EFI_ERROR(Status)){
        pOemSwSmiCpuState->RegEAX |= BIT2 ;
        return EFI_SECURITY_VIOLATION;
    }
#endif
	
	//1.Check if need compare password
	if(CompareFlag)	return	EFI_SUCCESS;
	
	//2. Compare password 
	
	if(CompareFasswordFail(PortNumber, p,PW_ASSETID_LENGTH))
	{
		pOemSwSmiCpuState->RegEAX |=BIT0 ;
		return EFI_NOT_FOUND;
	}
	

	//3.Set security erase command
	Command = 0x55;
    Status = pRS->SetVariable (
                LEMHDPERASEAppEnableVarName,
                &gLenovoGlobalVariableGuid,
                EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                sizeof(UINT8),
                &Command
                );
	if(EFI_ERROR(Status))
	{
		pOemSwSmiCpuState->RegEAX |= BIT3; 
		return	Status;
	}

	//Store the data for next boot
	MemCpy(data,p,PW_ASSETID_LENGTH);
	data[PW_ASSETID_LENGTH] = PortNumber;

    Status = pRS->SetVariable (
                LEMHDPEraseAppDataVarName,
                &gLenovoGlobalVariableGuid,
                EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                sizeof(data),
                data
                );

	if(EFI_ERROR(Status))
	{
		pOemSwSmiCpuState->RegEAX |= BIT3; 
		return	Status;
	}
#endif
	return Status;
}


/**
    Procedure:   EnableSetup
    Description: Lenovo APP will generate this smi ,this routine will set a variable to enter to setup on next boot cycle.
    

    @param[in][OUT]EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
                        
    @retval EFI_STATUS
            
**/
EFI_STATUS
EnterSetup(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
)
{   
	EFI_STATUS	Status = EFI_SUCCESS;
#if defined HdpEraseUnitApp_SUPPORT && HdpEraseUnitApp_SUPPORT
	UINT8		Data = ENTER_TO_SETUP_VALUE;

    Status = pRS->SetVariable ( \
                LemEnterToSetupVarName, \
                &gLenovoGlobalVariableGuid,\
                VARATTRIBUTES_NV_BS_RS,
                sizeof(UINT8),
                &Data
                );

#endif
	if(EFI_ERROR(Status))   pOemSwSmiCpuState->RegEAX |= BIT3;   //set flag error 

	return	Status;

}

/**
    Procedure:   CheckHdpEraseFeatureSupport
    Description: In this SMI handler, BIOS should feedback that does this platform support HDD Erase Function.

    @param[in][out]EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
    
    @retval EFI_STATUS
            
**/
EFI_STATUS
CheckHdpEraseFeatureSupport(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
)
{   
	EFI_STATUS	Status =EFI_SUCCESS;

	#if defined HdpEraseUnitApp_SUPPORT && HdpEraseUnitApp_SUPPORT == 1
	    pOemSwSmiCpuState->RegEAX =0;
	#else
		pOemSwSmiCpuState->RegEAX |=BIT0;
	#endif

	return	Status;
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
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************

