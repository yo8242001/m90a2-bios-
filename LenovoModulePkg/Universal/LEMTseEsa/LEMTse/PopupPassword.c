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
// $Header:\EDK\MiniSetup\LenovoSetupUI\LemPopupPassword.c   2013/10/31 11:24:06 DerekLun $
//
// $Revision: 1 $
//
// $Date: 2013/10/31 11:24:15  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\EDK\MiniSetup\LenovoSetupUI\LemPopupPassword.c $
//
// 1. 2013/10/31 11:24:23 DerekLun $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: LemPopupPassword.c
//
// Description: 
//   
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "token.h"
#include <Efi.h>
#include <Dxe.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include "minisetup.h"
#include <Protocol\PasswordEncodeProtocol.h>
#include <Setup.h>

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
    Procedure:   PopupPasswordAuthenticate
    Description: function to check authentication of the password

    @param  POPUP_PASSWORD_DATA *popuppassword, CHAR16 *Password

    @retval TRUE/FALSE

**/
#if OVERRIDE_PopupPasswordAuthenticate
BOOLEAN PopupPasswordAuthenticate( POPUP_PASSWORD_DATA *popuppassword, CHAR16 *Password )
{
    /*
    * Overrided from popuppassword.c
    */
    VOID *data = popuppassword->ControlData.ControlPtr;
    CHAR16 *RealPassword=NULL,*TempEncoded=NULL;
	BOOLEAN AuthenticateStatus=FALSE,SVPExist = FALSE;
    CHAR16 *RealPasswordPAP = NULL,*RealSMP = NULL; //LenovoTSE ADD

    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM]  PopupPasswordAuthenticate start \n"));
	// read real password from nvram
	RealPassword = EfiLibAllocateZeroPool( ((UINT8)UefiGetMaxValue(data)+1) * sizeof(CHAR16) );
	if ( RealPassword == NULL )
        return AuthenticateStatus;
	MemSet( RealPassword, ((UINT8)UefiGetMaxValue(data)+1) * sizeof(CHAR16), 0 );

	VarGetValue( popuppassword->ControlData.ControlVariable, 
		UefiGetQuestionOffset(data), 
		(UINT8)UefiGetMaxValue(data)*2, RealPassword );

//LenovoTSE start
    // read real password PAP from nvram
    RealPasswordPAP = EfiLibAllocateZeroPool( ((UINT8)UefiGetMaxValue(data)+1) * sizeof(CHAR16) );
    if ( RealPasswordPAP == NULL )
        return AuthenticateStatus;
    MemSet( RealPasswordPAP, ((UINT8)UefiGetMaxValue(data)+1) * sizeof(CHAR16), 0 );

    VarGetValue( popuppassword->ControlData.ControlVariable, 
	    STRUCT_OFFSET(AMITSESETUP,AdminPassword),//data->QuestionId, 
	    (UINT8)UefiGetMaxValue(data)*2, RealPasswordPAP );

    if(RealPasswordPAP[0] == L'\0')
        MemCopy(RealPasswordPAP,RealPassword,(UINT8)UefiGetMaxValue(data)*2);
    else
        SVPExist = TRUE;
//LenovoTSE end

	TempEncoded = EfiLibAllocateZeroPool( ((UINT8)UefiGetMaxValue(data)+1) * sizeof(CHAR16) );
	if ( TempEncoded == NULL )
        return AuthenticateStatus;

	MemSet( TempEncoded, ((UINT8)UefiGetMaxValue(data)+1) * sizeof(CHAR16), 0 );
	EfiStrCpy(TempEncoded,Password);

//EIP 23354 : Start
	//PasswordEncodeHook( TempEncoded, (UINT8)UefiGetMaxValue(data) * sizeof(CHAR16));
	if( IsPasswordEncodeEnabled( &popuppassword->ControlData )){
		PasswordEncodeHook( TempEncoded, (UINT8)UefiGetMaxValue(data) * sizeof(CHAR16));
	}
//EIP 23354 : END
//    if( EfiCompareMem(TempEncoded,RealPassword,(UINT8)UefiGetMaxValue(data) * sizeof(CHAR16)))
    if( EfiCompareMem(TempEncoded,RealPassword,(UINT8)UefiGetMaxValue(data) * sizeof(CHAR16)) &&\
        EfiCompareMem(TempEncoded,RealPasswordPAP,(UINT8)UefiGetMaxValue(data) * sizeof(CHAR16))                    
    )
		AuthenticateStatus = FALSE;
	else
		AuthenticateStatus = TRUE;
    
    if(UefiGetQuestionOffset(data) == STRUCT_OFFSET(AMITSESETUP,UserPassword) && !AuthenticateStatus){
        #if LEM_SMP_SUPPORT
        //if( SVPExist ){ // SVP is exist     //Mod: Use SMP to modify POP when entering setup with POP with POP&SMP installed
            // read SMP from nvram
            RealSMP = EfiLibAllocateZeroPool( ((UINT8)UefiGetMaxValue(data)+1) * sizeof(CHAR16) );
            if ( RealSMP == NULL )
                return AuthenticateStatus;
            MemSet( RealSMP, ((UINT8)UefiGetMaxValue(data)+1) * sizeof(CHAR16), 0 );

            VarGetValue( popuppassword->ControlData.ControlVariable, 
                STRUCT_OFFSET(AMITSESETUP,SystemPassword),//data->QuestionId, 
                (UINT8)UefiGetMaxValue(data)*2, RealSMP );
            
            if(RealSMP[0] != L'\0'){
                if( !EfiCompareMem(TempEncoded,RealSMP,(UINT8)UefiGetMaxValue(data) * sizeof(CHAR16)) ) AuthenticateStatus = TRUE;
            }
            MemFreePointer( (VOID **)&RealSMP );
       // }  //Mod: Use SMP to modify POP when entering setup with POP with POP&SMP installed
        #endif
    }

	MemFreePointer( (VOID **)&RealPassword );
	MemFreePointer( (VOID **)&RealPasswordPAP );
	MemFreePointer( (VOID **)&TempEncoded );

	return AuthenticateStatus;
}
#endif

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
