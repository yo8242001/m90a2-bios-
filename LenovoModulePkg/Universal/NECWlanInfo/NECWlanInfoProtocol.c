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

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "token.h"
#include <Efi.h>
#include <Dxe.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include "minisetup.h"
#include <NECWlanInfo.h>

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
    NECWlanDrawPrompt
        This routine will  draw a image on screen(X, Y) 

    @param INTN X
    @param INTN Y

    @retval EFI_STATUS

**/
EFI_STATUS
NECWlanDrawPrompt(
    IN INTN X, // Offset from the left edge
    IN INTN Y // Offset from the top edge
)
{
    EFI_GUID     PictureGuid = NEC_WLAN_PIC_GUID;
    EFI_STATUS   Status;
    UINT8        *ImageData = NULL;
    UINTN        ImageSize = 0;
    UINTN        height, width;
    EFI_INPUT_KEY Key;
    
	SaveGraphicsScreen();		//AMI_TW_20210305_EC_NecWlan_EIP599473
	
    Status =  GetGraphicsBitMapFromFV( &PictureGuid, &ImageData, &ImageSize );
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM][NECWlanInfo] get NEC_WLAN_PIC %r \n",Status));
    
    if(EFI_SUCCESS == Status)
    {
        DrawImage( ImageData, ImageSize, CA_AttributeCenter, X, Y, FALSE, &width, &height );
        pBS->FreePool(ImageData);
    }
    do{
          Status = gST->ConIn->ReadKeyStroke( gST->ConIn, &Key );
          if ( Key.ScanCode == 0x17){ //ESC key EFI_SCAN_ESC
               break;
          }
    }while(1);

	RestoreGraphicsScreen();	//AMI_TW_20210305_EC_NecWlan_EIP599473
	
    return EFI_SUCCESS;
}

/**
    LenovoFPPromptProtocol
        Install Lenovo FP Prompt Protocol

    @param 

    @retval EFI_STATUS

**/
EFI_STATUS NECWlanDrawPromptProtocol()
{
    EFI_STATUS  Status = EFI_SUCCESS;
    EFI_HANDLE  NewHandle;
    EFI_GUID    NECWlanDrawPromptProtocolGuid = NEC_WLAN_PROMPT_PROTOCOL_GUID;
    NEC_WLAN_PROMPT_PROTOCOL * NECWlanPromptProtocol = NULL;
    
    
    //allocate buffer and initial NECWlanPromptProtocol
    Status = pBS->AllocatePool(
                    EfiBootServicesData,
                    sizeof(NEC_WLAN_PROMPT_PROTOCOL),
                    &NECWlanPromptProtocol);
    if (EFI_ERROR(Status)) return Status;
   
    NECWlanPromptProtocol->DrawPrompt = NECWlanDrawPrompt;
    
    //install NECWlanPromptProtocol
    NewHandle = NULL; 
    Status = pBS->InstallProtocolInterface (
                    &NewHandle,
                    &NECWlanDrawPromptProtocolGuid, 
                    EFI_NATIVE_INTERFACE,
                    NECWlanPromptProtocol
                    );
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM][NECWlanInfo] Install NECWlanDrawPromptProtocolGuid %r \n",Status));
    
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
