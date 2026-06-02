//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
//**                                                             **//
//**         (C)Copyright 2018, American Megatrends, Inc.        **//
//**                                                             **//
//**                     All Rights Reserved.                    **//
//**                                                             **//
//**   5555 Oakbrook Pkwy, Building 200,Norcross, Georgia 30093  **//
//**                                                             **//
//**                     Phone (770)-246-8600                    **//
//**                                                             **//
//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
// $Archive: $
//
// $Author: $
//
// $Revision: $
//
// $Date: $
//
//*****************************************************************//
//*****************************************************************//
//*****************************************************************//

#include <Token.h>

#if SwitchSetupItem_SUPPORT == 1

#include <Setup.h>
#include <AmiDxeLib.h>

extern EFI_RUNTIME_SERVICES 	*pRS;


VOID *AllocateZeroPool (  IN UINTN  AllocationSize  );
BOOLEAN GetSetupMode();
BOOLEAN IsTextMode();
extern EFI_BOOT_SERVICES *gBS;

#define IS_TEXT_MODE      0
#define IS_GRAPHICS_MODE 1


BOOLEAN GetSetupMode()
{	
	BOOLEAN   ErrorInEntryStatus = TRUE;
#ifndef BUILD_FOR_ESA
	if(TRUE == IsTextMode())
		ErrorInEntryStatus = FALSE;
#else
	if(FALSE == IsTextMode() )
		ErrorInEntryStatus = FALSE;
#endif
	return ErrorInEntryStatus;
}

BOOLEAN IsTextMode()
{
	SETUP_DATA *pSetupData = (SETUP_DATA*)NULL;
	EFI_GUID  SetupGuid = SETUP_GUID;
	UINT32 Attributes = 0;
	UINTN SetupDataSize = sizeof(SETUP_DATA);
	UINT8 ConsoleRedirectionStatus = IS_TEXT_MODE;
	BOOLEAN TextModeIsOn = TRUE;
	EFI_STATUS Status = EFI_SUCCESS;

	pSetupData = (SETUP_DATA *)AllocateZeroPool(SetupDataSize);
	Status = pRS->GetVariable((CHAR16*)L"Setup",&SetupGuid,(UINT32*)&Attributes,&SetupDataSize,(VOID *)pSetupData);  
	if( (EFI_SUCCESS == Status)&&(NULL != pSetupData))
	{
		ConsoleRedirectionStatus =pSetupData->TseEsaSwitch;
		if(ConsoleRedirectionStatus == IS_GRAPHICS_MODE)
			TextModeIsOn = FALSE;
		else
			TextModeIsOn = TRUE;
//EIP573983[Lenovo][USI-DT][M90a-2] AMT SOL Redirection, no output on the putty terminal>>++
		// override TextModeIsOn from PcdForceTseMode
		if (PcdGetBool(PcdForceTseMode))
		    TextModeIsOn = TRUE;
		
		gBS->FreePool(pSetupData);
		pSetupData = (SETUP_DATA*)NULL;
	}

	LEM_DEBUG((DEBUG_INFO,"[IsTextMode] return TextModeIsOn = %x\n",TextModeIsOn ));
//EIP573983[Lenovo][USI-DT][M90a-2] AMT SOL Redirection, no output on the putty terminal<<++
	return TextModeIsOn;
}
#else
BOOLEAN SetEsaSetupMode()
{
#ifndef BUILD_FOR_ESA
	return TRUE;
#else
	return FALSE;
#endif
}
#endif
//Lenovo_eModule_Files_Override Start
VOID 
EFIAPI
TseEsaSwitchVarInit(VOID)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    EFI_GUID    SetupGuid = SETUP_GUID;
    SETUP_DATA  *pSetupData = (SETUP_DATA*)NULL;
    UINTN       SetupDataSize = sizeof(SETUP_DATA);
    
    pSetupData = (SETUP_DATA *)AllocateZeroPool(SetupDataSize);
    Status = pRS->GetVariable((CHAR16*)L"Setup",&SetupGuid,NULL,&SetupDataSize,(VOID *)pSetupData);
    if( (EFI_SUCCESS == Status)&&(NULL != pSetupData))
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "Setup.TseEsaSwitch 1 is %x\n" , pSetupData->TseEsaSwitch )) ;
        Status = pRS->SetVariable(L"TseEsaSwitch",
                &SetupGuid,
                EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                1, &pSetupData->TseEsaSwitch);
        
        gBS->FreePool(pSetupData);
        pSetupData = (SETUP_DATA*)NULL;
    }
    
    return;
}

UINT8 CheckTseEsaSwitchValue()
{
    EFI_STATUS  Status = EFI_SUCCESS;
    EFI_GUID    SetupGuid = SETUP_GUID;
    UINT8       TseEsaSwitch;
    UINTN       Size = sizeof(UINT8);
    
    Status = pRS->GetVariable(L"TseEsaSwitch",
            &SetupGuid,
            NULL,
            &Size, &TseEsaSwitch);
    
    return TseEsaSwitch;
}
//Lenovo_eModule_Files_Override End
//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 2018, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**     5555 Oakbrook Pkwy, Building 200,Norcross, Georgia 30093     **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
