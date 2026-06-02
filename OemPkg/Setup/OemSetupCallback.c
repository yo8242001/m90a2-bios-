#include <Token.h>
#include <Setup.h>
#include <AmiDxeLib.h>
#include "SetupStrTokens.h"
#include <Protocol\AMIPostMgr.h>
#include <Protocol\SetupItemLinkageProtocol.h>
#include <AutoId.h>
#include <Protocol\AMIPostMgr.h>
///EIP568882 [USI][Lenovo-AIO][M90a-2] BIOS Item "After Power loss" test fail >>++
#include <SetupVariable.h>
//EIP568882 [USI][Lenovo-AIO][M90a-2] BIOS Item "After Power loss" test fail <<++
#include "NetworkStackSetup.h" //EIP573593 [USI][Lenovo-AIO][M90a-2][Internal] Integrate CloudBootMenu module ++

#include <AmiChipsetIoLib.h> //EIP576893 >>+

extern VOID * gHiiHandle;
extern CHAR16 *HiiGetString( VOID* handle, UINT16 token );
static AMI_POST_MANAGER_PROTOCOL *mPostMgr = NULL;
static EFI_GUID SetupGuid = SETUP_GUID;

#define StrMaxSize 500
#define MSGBOX_TYPE_CONTINUE    8
static  CHAR16 StrTitle[StrMaxSize], StrMessage[StrMaxSize];

SETUP_DATA  *SetupData = NULL;
UINTN       SetupVarSize = sizeof(SETUP_DATA);
//EIP568882 [USI][Lenovo-AIO][M90a-2] BIOS Item "After Power loss" test fail >>++
extern EFI_GUID  gPchSetupVariableGuid;
//EIP568882 [USI][Lenovo-AIO][M90a-2] BIOS Item "After Power loss" test fail <<++

//<AMI_PHDR_START>
//------------------------------------------------------------------------------
//
// Procedure:         PowerLossItemsCallback
//
// Description:       This function is PowerLossItemsCallback
//
// Input:             EFI_HII_HANDLE     HiiHandle
//                    UINT16             Class
//                    UINT16             SubClass
//                    UINT16             Key
//
// Output:            EFI_STATUS    
//
//------------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS
PowerLossItemsCallback(
    IN EFI_HII_HANDLE HiiHandle, 
    IN UINT16         Class, 
    IN UINT16         SubClass, 
    IN UINT16         Key
)
{
    SETUP_DATA          *SetupData = NULL;
    EFI_STATUS          Status;
    EFI_GUID            SetupGuid = SETUP_GUID ;

    UINTN               SelectionBufferSize = sizeof(SETUP_DATA);

    //EIP568882 [USI][Lenovo-AIO][M90a-2] BIOS Item "After Power loss" test fail >>++
        PCH_SETUP   PchData;
        UINTN       PchVarSize= sizeof(PCH_SETUP);
    //EIP568882 [USI][Lenovo-AIO][M90a-2] BIOS Item "After Power loss" test fail <<++
    
    CALLBACK_PARAMETERS *CallbackParameter = GetCallbackParameters();

    if (CallbackParameter->Action == EFI_BROWSER_ACTION_CHANGED
        && (Key == OEM_AFTERG3_KEY))
    {
        Status = pBS->AllocatePool(EfiBootServicesData, SelectionBufferSize, &SetupData);
        if(EFI_ERROR(Status)) return Status;
       
        Status = HiiLibGetBrowserData(&SelectionBufferSize,
                                        SetupData,
                                        &SetupGuid,
                                        L"Setup"
                                      );
									  
//EIP568882 [USI][Lenovo-AIO][M90a-2] BIOS Item "After Power loss" test fail >>++
        Status = HiiLibGetBrowserData(&PchVarSize, &PchData, &gPchSetupVariableGuid, L"PchSetup");
//EIP568882 [USI][Lenovo-AIO][M90a-2] BIOS Item "After Power loss" test fail <<++
        
        
        if(EFI_ERROR(Status)){ 
            return Status;
        }

        SetupData->AC_Support=CallbackParameter->Value->u8;
        if(SetupData->AC_Support == 1)
        {
            //-SetupData->StateAfterG3 = 1;
        //EIP568882 [USI][Lenovo-AIO][M90a-2] BIOS Item "After Power loss" test fail >>++
            PchData.StateAfterG3 = 1;
        //EIP568882 [USI][Lenovo-AIO][M90a-2] BIOS Item "After Power loss" test fail <<++
        }
        else if(SetupData->AC_Support == 0 || SetupData->AC_Support == 2)            
        {
            //-SetupData->StateAfterG3 = 0;
        //EIP568882 [USI][Lenovo-AIO][M90a-2] BIOS Item "After Power loss" test fail >>++
            PchData.StateAfterG3 = 0; 
        //EIP568882 [USI][Lenovo-AIO][M90a-2] BIOS Item "After Power loss" test fail <<++
        }
        
        Status = HiiLibSetBrowserData(
                    SelectionBufferSize, SetupData,
                    &SetupGuid, L"Setup"
                  );

        //EIP568882 [USI][Lenovo-AIO][M90a-2] BIOS Item "After Power loss" test fail >>++
            Status = HiiLibSetBrowserData(PchVarSize, &PchData, &gPchSetupVariableGuid, L"PchSetup");
        //EIP568882 [USI][Lenovo-AIO][M90a-2] BIOS Item "After Power loss" test fail <<++
        
        ASSERT_EFI_ERROR(Status);
        if(SetupData)
            pBS->FreePool(SetupData);
        ASSERT_EFI_ERROR(Status);
        
        return EFI_SUCCESS;
    }
    
    if (CallbackParameter->Action == EFI_BROWSER_ACTION_FORM_OPEN
            || CallbackParameter->Action == EFI_BROWSER_ACTION_RETRIEVE
            || CallbackParameter->Action == EFI_BROWSER_ACTION_FORM_CLOSE
            || CallbackParameter->Action == EFI_BROWSER_ACTION_CHANGING)
        return EFI_SUCCESS;
    else
        return EFI_UNSUPPORTED;
}

//<AMI_PHDR_START>
//------------------------------------------------------------------------------
//
// Procedure:         LanSupportCallback
//
// Description:       This function is LanSupportCallback
//
// Input:             EFI_HII_HANDLE     HiiHandle
//                    UINT16             Class
//                    UINT16             SubClass
//                    UINT16             Key
//
// Output:            EFI_STATUS    
//
//------------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS
LanSupportCallback(
    IN EFI_HII_HANDLE HiiHandle,
    IN UINT16         Class,
    IN UINT16         SubClass,
    IN UINT16         Key
)
{
    SETUP_DATA                  *SetupData = NULL;
    EFI_STATUS                  Status;
    CALLBACK_PARAMETERS         *CallbackParameter = NULL;
    UINTN                       SelectionBufferSize = sizeof(SETUP_DATA);
    EFI_GUID                    SetupGuid = SETUP_GUID; 

    CallbackParameter = GetCallbackParameters();
    if( Class != CHIPSET_FORM_SET_CLASS )
        return EFI_SUCCESS;

    if( CallbackParameter->Action != EFI_BROWSER_ACTION_CHANGING)
        return EFI_UNSUPPORTED;

    Status = pBS->AllocatePool(EfiBootServicesData, SelectionBufferSize, &SetupData);
    if(EFI_ERROR(Status))
        return Status;

    Status = HiiLibGetBrowserData(&SelectionBufferSize, SetupData, &SetupGuid, L"Setup");
    if(EFI_ERROR(Status))
        return Status;

//EIP603746 >>* //EIP593783 [Lenovo][USI][M90a-2]In M838z2, "Onboard Ethernet Controller" set Disabled. In Win 10, Realtek LAN still can work. >>
#if Project_Type != 0
    {
        PCH_SETUP                   *PchSetup; 
        UINTN                       PchSetupSize= sizeof(PCH_SETUP);
        
        if(2==SetupData->OemBoardID || 4==SetupData->OemBoardID) { // M838z boards                 
            Status = pBS->AllocatePool(EfiBootServicesData, PchSetupSize, &PchSetup);
            if(EFI_ERROR(Status)) 
                return Status;
              
            Status = HiiLibGetBrowserData(&PchSetupSize, PchSetup, &gPchSetupVariableGuid, L"PchSetup");
            if(EFI_ERROR(Status))  
                return Status;
            
                switch (CallbackParameter->Value->u8){
                    case 0:  //RTK_LAN disabled
                        PchSetup->PcieRootPortEn[4] = 0;
                        break;
                        
                    case 1:  //RTK_LAN enabled
                        PchSetup->PcieRootPortEn[4] = 1;
                        break;
                 }
                 
            Status = HiiLibSetBrowserData(PchSetupSize, PchSetup, &gPchSetupVariableGuid, L"PchSetup");
            ASSERT_EFI_ERROR(Status);
            pBS->FreePool(PchSetup);
        }
    }
#endif
//EIP603746 <<* //EIP593783 [Lenovo][USI][M90a-2]In M838z2, "Onboard Ethernet Controller" set Disabled. In Win 10, Realtek LAN still can work.  <<

    Status = HiiLibSetBrowserData(SelectionBufferSize, SetupData, &SetupGuid, L"Setup");
    ASSERT_EFI_ERROR(Status);
    pBS->FreePool(SetupData); 

    return EFI_SUCCESS;
}

//<AMI_PHDR_START>
//------------------------------------------------------------------------------
//
// Procedure:         USBCallback
//
// Description:       This function is USBCallback
//
// Input:             EFI_HII_HANDLE     HiiHandle
//                    UINT16             Class
//                    UINT16             SubClass
//                    UINT16             Key
//
// Output:            EFI_STATUS    
//
//------------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS
USBCallback( 
    IN EFI_HII_HANDLE HiiHandle, 
    IN UINT16         Class, 
    IN UINT16         SubClass, 
    IN UINT16         Key
)
{
    SETUP_DATA                  *SetupData = NULL;
    EFI_STATUS                  Status;
    CALLBACK_PARAMETERS         *CallbackParameter = NULL;
    UINTN                       SelectionBufferSize = sizeof(SETUP_DATA);
    UINT8                       Sel=1;
    
    //EIP569649 [USI][Lenovo-AIO][M90a-2] CardReader item displays by actual connecting. >>++
    PCH_SETUP                   *PchSetup; 
    UINTN                       PchSetupSize= sizeof(PCH_SETUP);
    //EIP569649 [USI][Lenovo-AIO][M90a-2] CardReader item displays by actual connecting. <<++
    
    CallbackParameter = GetCallbackParameters();
  
    if( CallbackParameter->Action != EFI_BROWSER_ACTION_CHANGING)
        return EFI_UNSUPPORTED;
    
    Status = pBS->AllocatePool(EfiBootServicesData, SelectionBufferSize, &SetupData);
    if(EFI_ERROR(Status)) 
        return Status;
    
  
    Status = HiiLibGetBrowserData(&SelectionBufferSize, SetupData, &SetupGuid, L"Setup");  
    if(EFI_ERROR(Status))  
        return Status;
    

    //EIP569649 [USI][Lenovo-AIO][M90a-2] CardReader item displays by actual connecting. >>++
    Status = pBS->AllocatePool(EfiBootServicesData, PchSetupSize, &PchSetup);
    if(EFI_ERROR(Status)) 
        return Status;
      
    Status = HiiLibGetBrowserData(&PchSetupSize, PchSetup, &gPchSetupVariableGuid, L"PchSetup");
    if(EFI_ERROR(Status))  
        return Status;
    //EIP569649 [USI][Lenovo-AIO][M90a-2] CardReader item displays by actual connecting. <<++
    
    switch(Key){
//EIP575225 [USI][Lenovo-AIO][M90a-2] In BIOS Setup, USB Port Access set disable and function fail. >>/*
        case OEM_USB_PORT_SUPPORT:
        {
            PchSetup->PchUsbPortDisable = 1;
            if (CallbackParameter->Value->u8 == 0) {
                PchSetup->PchUsbHsPort[0] = 0;
                PchSetup->PchUsbHsPort[1] = 0;
                PchSetup->PchUsbHsPort[2] = 0;
                PchSetup->PchUsbHsPort[3] = 0;
                PchSetup->PchUsbHsPort[4] = 0;
                PchSetup->PchUsbHsPort[5] = 0;
                PchSetup->PchUsbHsPort[6] = 0;
                PchSetup->PchUsbSsPort[0] = 0;
                PchSetup->PchUsbSsPort[1] = 0;
                PchSetup->PchUsbSsPort[2] = 0;
                PchSetup->PchUsbSsPort[3] = 0;
                PchSetup->PchUsbSsPort[4] = 0;
                PchSetup->PchUsbSsPort[5] = 0;
                PchSetup->PchUsbSsPort[6] = 0;
            } else {
                //EIP604426 [USI][Lenovo-AIO][M90a-2]"WMI command to disable the camera" test fail. >>*
                PchSetup->PchUsbHsPort[0] = (SetupData->UsbSidePort == 0) ? 0 : SetupData->UsbPort[0];
                PchSetup->PchUsbHsPort[1] = (SetupData->UsbSidePort == 0) ? 0 : SetupData->UsbPort[1];
                PchSetup->PchUsbHsPort[2] = (SetupData->UsbSidePort == 0) ? 0 : SetupData->UsbPort[2];
                PchSetup->PchUsbSsPort[0] = (SetupData->UsbSidePort == 0) ? 0 : SetupData->UsbPort[0];
                PchSetup->PchUsbSsPort[1] = (SetupData->UsbSidePort == 0) ? 0 : SetupData->UsbPort[1];
                PchSetup->PchUsbSsPort[2] = (SetupData->UsbSidePort == 0) ? 0 : SetupData->UsbPort[2];
                //EIP604426 [USI][Lenovo-AIO][M90a-2]"WMI command to disable the camera" test fail. <<*
                //USB Rear Port
                PchSetup->PchUsbHsPort[3] = (SetupData->UsbRearPort == 0) ? 0 : SetupData->UsbPort[3];
                PchSetup->PchUsbHsPort[4] = (SetupData->UsbRearPort == 0) ? 0 : SetupData->UsbPort[4];
                PchSetup->PchUsbHsPort[5] = (SetupData->UsbRearPort == 0) ? 0 : SetupData->UsbPort[5];
                PchSetup->PchUsbHsPort[6] = (SetupData->UsbRearPort == 0) ? 0 : SetupData->UsbPort[6];
                PchSetup->PchUsbSsPort[3] = (SetupData->UsbRearPort == 0) ? 0 : SetupData->UsbPort[3];
                PchSetup->PchUsbSsPort[4] = (SetupData->UsbRearPort == 0) ? 0 : SetupData->UsbPort[4];
                PchSetup->PchUsbSsPort[5] = (SetupData->UsbRearPort == 0) ? 0 : SetupData->UsbPort[5];
                PchSetup->PchUsbSsPort[6] = (SetupData->UsbRearPort == 0) ? 0 : SetupData->UsbPort[6];
            }
            break;
        }
        
        case USB_FRONT_KEY:
        {
        }break;

        case USB_SIDE_KEY:
        {
            PchSetup->PchUsbPortDisable = 1;
            if (CallbackParameter->Value->u8 == 0) {
                PchSetup->PchUsbHsPort[0] = 0;
                PchSetup->PchUsbHsPort[1] = 0;
                PchSetup->PchUsbHsPort[2] = 0;
                PchSetup->PchUsbSsPort[0] = 0;
                PchSetup->PchUsbSsPort[1] = 0;
                PchSetup->PchUsbSsPort[2] = 0;
            } else {
				//EIP604231 [Lenovo][USI][M90a-2] BIOS setup USB Port list is not the same Mechanic list >>*
                //EIP604426 [USI][Lenovo-AIO][M90a-2]"WMI command to disable the camera" test fail. >>*
                PchSetup->PchUsbHsPort[2] = SetupData->UsbPort[0];
                PchSetup->PchUsbHsPort[1] = SetupData->UsbPort[1];
                PchSetup->PchUsbHsPort[0] = SetupData->UsbPort[2];
                PchSetup->PchUsbSsPort[2] = SetupData->UsbPort[0];
                PchSetup->PchUsbSsPort[1] = SetupData->UsbPort[1];
                PchSetup->PchUsbSsPort[0] = SetupData->UsbPort[2];
                //EIP604426 [USI][Lenovo-AIO][M90a-2]"WMI command to disable the camera" test fail. <<*
				//EIP604231 [Lenovo][USI][M90a-2] BIOS setup USB Port list is not the same Mechanic list <<*
            }
        }break;  

        case USB_REAR_KEY:
        {
            PchSetup->PchUsbPortDisable = 1;
            if (CallbackParameter->Value->u8 == 0) {
                PchSetup->PchUsbHsPort[3] = 0;
                PchSetup->PchUsbHsPort[4] = 0;
                PchSetup->PchUsbHsPort[5] = 0;
                PchSetup->PchUsbHsPort[6] = 0;
                PchSetup->PchUsbSsPort[3] = 0;
                PchSetup->PchUsbSsPort[4] = 0;
                PchSetup->PchUsbSsPort[5] = 0;
                PchSetup->PchUsbSsPort[6] = 0;
            } else {
                //EIP604426 [USI][Lenovo-AIO][M90a-2]"WMI command to disable the camera" test fail. >>*
                PchSetup->PchUsbHsPort[3] = SetupData->UsbPort[3];
                PchSetup->PchUsbHsPort[4] = SetupData->UsbPort[4];
                PchSetup->PchUsbHsPort[5] = SetupData->UsbPort[5];
                PchSetup->PchUsbHsPort[6] = SetupData->UsbPort[6];
                PchSetup->PchUsbSsPort[3] = SetupData->UsbPort[3];
                PchSetup->PchUsbSsPort[4] = SetupData->UsbPort[4];
                PchSetup->PchUsbSsPort[5] = SetupData->UsbPort[5];
                PchSetup->PchUsbSsPort[6] = SetupData->UsbPort[6];
                //EIP604426 [USI][Lenovo-AIO][M90a-2]"WMI command to disable the camera" test fail. <<*
            }
        }break;

        case USB_PORT0_KEY:
        {
            PchSetup->PchUsbPortDisable = 1;
			//EIP604231 [Lenovo][USI][M90a-2] BIOS setup USB Port list is not the same Mechanic list >>*
            PchSetup->PchUsbHsPort[2] = CallbackParameter->Value->u8;
            PchSetup->PchUsbSsPort[2] = CallbackParameter->Value->u8;
			//EIP604231 [Lenovo][USI][M90a-2] BIOS setup USB Port list is not the same Mechanic list <<*
        }break;
        
        case USB_PORT1_KEY:
        {
            PchSetup->PchUsbPortDisable = 1;
            PchSetup->PchUsbHsPort[1] = CallbackParameter->Value->u8;
            PchSetup->PchUsbSsPort[1] = CallbackParameter->Value->u8;
        }break;
       
        case USB_PORT2_KEY:
        {
            PchSetup->PchUsbPortDisable = 1;
			//EIP604231 [Lenovo][USI][M90a-2] BIOS setup USB Port list is not the same Mechanic list >>*
            PchSetup->PchUsbHsPort[0] = CallbackParameter->Value->u8;
            PchSetup->PchUsbSsPort[0] = CallbackParameter->Value->u8;
			//EIP604231 [Lenovo][USI][M90a-2] BIOS setup USB Port list is not the same Mechanic list <<*
        }break;
        
        case USB_PORT3_KEY:
        {
            PchSetup->PchUsbPortDisable = 1;
            PchSetup->PchUsbHsPort[3] = CallbackParameter->Value->u8;
            PchSetup->PchUsbSsPort[3] = CallbackParameter->Value->u8;
        }break;
        
        case USB_PORT4_KEY:
        {
            PchSetup->PchUsbPortDisable = 1;
            PchSetup->PchUsbHsPort[4] = CallbackParameter->Value->u8;
            PchSetup->PchUsbSsPort[4] = CallbackParameter->Value->u8;
        }break;
        
        case USB_PORT5_KEY:
        {
            PchSetup->PchUsbPortDisable = 1;
            PchSetup->PchUsbHsPort[5] = CallbackParameter->Value->u8;
            PchSetup->PchUsbSsPort[5] = CallbackParameter->Value->u8;
        }break;

        case USB_PORT6_KEY:
        {
            PchSetup->PchUsbPortDisable = 1;
//EIP583528 [Lenovo][USI] M838z2 doesn't have USB Port 7 >>/*
            if((SetupData->OemBoardID == 3)||(SetupData->OemBoardID == 1)||(SetupData->OemBoardID == 0)){
                PchSetup->PchUsbHsPort[6] = CallbackParameter->Value->u8;
                PchSetup->PchUsbSsPort[6] = CallbackParameter->Value->u8;
            }else{
                PchSetup->PchUsbHsPort[6] = 0;
                PchSetup->PchUsbSsPort[6] = 0;
            }
//EIP583528 [Lenovo][USI] M838z2 doesn't have USB Port 7 >>*/
        }break;
//EIP575225 [USI][Lenovo-AIO][M90a-2] In BIOS Setup, USB Port Access set disable and function fail. >>*/

//EIP578983 [USI][Lenovo-AIO][M90a-2] BIOS Item "Integrated Camera" set Disabled and test fail >>++
        case CAMERA_DETECT_KEY:
        {
            PchSetup->PchUsbPortDisable = 1 ;
            PchSetup->PchUsbHsPort[7] = CallbackParameter->Value->u8;
        }break;
//EIP578983 [USI][Lenovo-AIO][M90a-2] BIOS Item "Integrated Camera" set Disabled and test fail <<++
        
        case BLUETOOTH_DETECT_KEY:
        {
//EIP574824 [USI][Lenovo-AIO][M90a-2]bIos setup Bluetooth]Enabled/Disabled)fail >>++
            PchSetup->PchUsbPortDisable = 1;
            PchSetup->PchUsbHsPort[13] = CallbackParameter->Value->u8;
//EIP574824 [USI][Lenovo-AIO][M90a-2]bIos setup Bluetooth]Enabled/Disabled)fail <<++
        }break;                  
        //EIP569649 [USI][Lenovo-AIO][M90a-2] CardReader item displays by actual connecting. >>++
        case CARDREADER_DETECT_KEY:
        {
            PchSetup->PchUsbPortDisable = 1;
            PchSetup->PchUsbHsPort[9] = CallbackParameter->Value->u8;
        }break;
        //EIP569649 [USI][Lenovo-AIO][M90a-2] CardReader item displays by actual connecting. <<++
        //EIP575421 [USI][Lenovo-AIO][M90a-2] The touch screen cannot be disabled from the BIOS >>++
        case TOUCH_SCREEN_KEY:
        {
            PchSetup->PchUsbPortDisable = 1;
            PchSetup->PchUsbHsPort[8] = CallbackParameter->Value->u8;
        }break;
        //EIP575421 [USI][Lenovo-AIO][M90a-2] The touch screen cannot be disabled from the BIOS <<++
        
        default :
        {
            
        }break;
    }
    Status = HiiLibSetBrowserData(SelectionBufferSize, SetupData, &SetupGuid, L"Setup");
    pBS->FreePool(SetupData);
    
    //EIP569649 [USI][Lenovo-AIO][M90a-2] CardReader item displays by actual connecting. >>++
    Status = HiiLibSetBrowserData(PchSetupSize, PchSetup, &gPchSetupVariableGuid, L"PchSetup");
    pBS->FreePool(PchSetup);
    //EIP569649 [USI][Lenovo-AIO][M90a-2] CardReader item displays by actual connecting.. <<++
    
    return EFI_SUCCESS;
}

//<AMI_PHDR_START>
//------------------------------------------------------------------------------
//
// Procedure:         SataModeCallback
//
// Description:       This function is SataModeCallback
//
// Input:             EFI_HII_HANDLE     HiiHandle
//                    UINT16             Class
//                    UINT16             SubClass
//                    UINT16             Key
//
// Output:            EFI_STATUS    
//
//------------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS
SataModeCallback( 
    IN EFI_HII_HANDLE HiiHandle, 
    IN UINT16         Class, 
    IN UINT16         SubClass, 
    IN UINT16         Key
)
{
    SETUP_DATA                  *SetupData = NULL;
    EFI_STATUS                  Status;
    CALLBACK_PARAMETERS         *CallbackParameter = NULL;
    UINTN                       SelectionBufferSize = sizeof(SETUP_DATA);
    UINT8                       Sel=1;
    AMI_POST_MGR_KEY            OutKey;         
    UINT8                       MsgBoxSel = MSGBOX_NO; //Set default = No
    
    CallbackParameter = GetCallbackParameters();
  
    if( CallbackParameter->Action != EFI_BROWSER_ACTION_CHANGING)
        return EFI_UNSUPPORTED;
            
    Status = pBS->AllocatePool(EfiBootServicesData, SelectionBufferSize, &SetupData);
    if(EFI_ERROR(Status)) 
        return Status;

    Status = HiiLibGetBrowserData(&SelectionBufferSize, SetupData, &SetupGuid, L"Setup");  
    if(EFI_ERROR(Status))  
        return Status;
    
    if(Key == SATA_CONFIG_MODE_KEY) {
        switch (CallbackParameter->Value->u8){
        case 0:  //AHCI
            if (mPostMgr == NULL) {
                Status = pBS->LocateProtocol(&gAmiPostManagerProtocolGuid, NULL,
                        &mPostMgr);
                if (EFI_ERROR(Status) || !mPostMgr) {
                    pBS->FreePool(SetupData);
                    return EFI_SUCCESS;
                }
            }

            Status = mPostMgr->DisplayMsgBoxEx(
                    HiiGetString( gHiiHandle, STRING_TOKEN(STR_RST_CONTENT_TITLE)),
                    HiiGetString( gHiiHandle, STRING_TOKEN(STR_RST_CONTENT)),
                    NULL, MSGBOX_EX_CATAGORY_ERROR, MSGBOX_TYPE_YESNO,
                    NULL, 0, NULL, 0, &MsgBoxSel, &OutKey
                );
            if(!EFI_ERROR(Status)){
                if(MsgBoxSel == MSGBOX_NO || MsgBoxSel == MSGBOX_CANCEL) return EFI_NOT_FOUND;
            }
            break;
        case 1:  //OPTANE
            break;
   
      }
    }
    
    Status = HiiLibSetBrowserData(SelectionBufferSize, SetupData, &SetupGuid, L"Setup");
    pBS->FreePool(SetupData);
    
    return EFI_SUCCESS;
}

//<AMI_PHDR_START>
//------------------------------------------------------------------------------
//
// Procedure:         OemPowerEnhancedSaveModeCallback
//
// Description:       This function is OemPowerEnhancedSaveModeCallback
//
// Input:             EFI_HII_HANDLE     HiiHandle
//                    UINT16             Class
//                    UINT16             SubClass
//                    UINT16             Key
//
// Output:            EFI_STATUS    
//
//------------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS OemPowerEnhancedSaveModeCallback(
    IN EFI_HII_HANDLE HiiHandle, 
    IN UINT16 Class, 
    IN UINT16 SubClass, 
    IN UINT16 Key
)
{
    EFI_STATUS                      Status                      = EFI_SUCCESS ;
    CALLBACK_PARAMETERS             *Callback;
    SETUP_ITEM_LINKAGE_PROTOCOL     *SetupItemLinkageProtocol   = NULL ;
    EFI_GUID                        SetupGuid                   = SETUP_GUID ;
    UINT32                          SetupAttributes             = 0 ;
    SETUP_DATA                      SetupData ;
    UINTN                           SetupVarSize                = sizeof(SETUP_DATA);
	//EIP567554 [USI][Lenovo-AIO][M90a-2]After "Enhanced Power Saving Mode" set "Enable", system doesn't into deep sleep mode. >>++
    PCH_SETUP                       PchSetupData; 
    UINTN                           PchVariableSize             = sizeof(PCH_SETUP);
	//EIP567554 [USI][Lenovo-AIO][M90a-2]After "Enhanced Power Saving Mode" set "Enable", system doesn't into deep sleep mode. <<++    
    
    Callback = GetCallbackParameters();
    if( !Callback )  return EFI_UNSUPPORTED;
    if( Callback->Action != EFI_BROWSER_ACTION_CHANGED ) return EFI_UNSUPPORTED;

    Status = HiiLibGetBrowserData(&SetupVarSize, &SetupData, &SetupGuid, L"Setup");
	//EIP567554 [USI][Lenovo-AIO][M90a-2]After "Enhanced Power Saving Mode" set "Enable", system doesn't into deep sleep mode. >>++
    Status = HiiLibGetBrowserData(&PchVariableSize, &PchSetupData, &gPchSetupVariableGuid, L"PchSetup");
	//EIP567554 [USI][Lenovo-AIO][M90a-2]After "Enhanced Power Saving Mode" set "Enable", system doesn't into deep sleep mode. <<++
    if ( !EFI_ERROR(Status) ) 
    {   
        //EIP567554 [USI][Lenovo-AIO][M90a-2]After "Enhanced Power Saving Mode" set "Enable", system doesn't into deep sleep mode. >>++
        if( Callback->Value->u8 == VALUE_POWER_ENHANCED_SAVE_MODE_ON) 
        {
            SetupData.LEMWakeOnLanS5 = 2;
        }
        if ( Callback->Value->u8 == VALUE_POWER_ENHANCED_SAVE_MODE_ON )
        {
            PchSetupData.DeepSxMode = VALUE_POWER_ENHANCED_SAVE_MODE_ON;
        }
        if ( Callback->Value->u8 == VALUE_POWER_ENHANCED_SAVE_MODE_OFF )
        {
            PchSetupData.DeepSxMode = VALUE_POWER_ENHANCED_SAVE_MODE_OFF;
        }
        //EIP567554 [USI][Lenovo-AIO][M90a-2]After "Enhanced Power Saving Mode" set "Enable", system doesn't into deep sleep mode. <<++
    }

    Status = HiiLibSetBrowserData(SetupVarSize, &SetupData, &SetupGuid, L"Setup");
	//EIP567554 [USI][Lenovo-AIO][M90a-2]After "Enhanced Power Saving Mode" set "Enable", system doesn't into deep sleep mode. >>++
    Status = HiiLibSetBrowserData(PchVariableSize, &PchSetupData, &gPchSetupVariableGuid, L"PchSetup");
	//EIP567554 [USI][Lenovo-AIO][M90a-2]After "Enhanced Power Saving Mode" set "Enable", system doesn't into deep sleep mode. <<++

    return Status;  
}

//<AMI_PHDR_START>
//------------------------------------------------------------------------------
//
// Procedure:         OemStartupCsmLinkage
//
// Description:       This function is OemStartupCsmLinkage
//
// Input:             EFI_HII_HANDLE     HiiHandle
//                    UINT16             Class
//                    UINT16             SubClass
//                    UINT16             Key
//
// Output:            EFI_STATUS    
//
//------------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS OemStartupCsmLinkage(
    IN EFI_HII_HANDLE HiiHandle, 
    IN UINT16 Class, 
    IN UINT16 SubClass, 
    IN UINT16 Key
)
{
    EFI_STATUS                      Status;
    CALLBACK_PARAMETERS             *Callback = NULL;
    static EFI_GUID AmiPostManagerProtocolGuid = AMI_POST_MANAGER_PROTOCOL_GUID;
    AMI_POST_MANAGER_PROTOCOL       *gAmiPostManagerProtocol = NULL;
    UINT8                           MsgBoxSel = 0;
    AMI_POST_MGR_KEY                OutKey;
    UINTN                           StringSize;
    SETUP_ITEM_LINKAGE_PROTOCOL     *SetupItemLinkageProtocol = NULL;
    UINTN                           SelectionBufferSize = sizeof(SETUP_DATA);
    SETUP_DATA                      *SetupData = NULL;
    EFI_BROWSER_ACTION_REQUEST      *rq;
    
    Callback = GetCallbackParameters();
    if(!Callback || Callback->Action != EFI_BROWSER_ACTION_CHANGING)
        return EFI_UNSUPPORTED; 
    
    Status = pBS->AllocatePool(EfiBootServicesData, SelectionBufferSize, &SetupData);
    if(EFI_ERROR(Status)) 
        return Status;
    
    Status = HiiLibGetBrowserData(&SelectionBufferSize, SetupData, &SetupGuid, L"Setup"); 
    
    /* 
    * When the LowPowerS0Idle was enabled, then pop-up the warning message to the user
    * And do nothing about the other setup items
    * 
    * But when the LowPowerS0Idle is disable, then the CSM callback should keep the normal
    * callback function.
    */
    if (SetupData->LowPowerS0Idle == 1) {
        
        pBS->SetMem(StrTitle, sizeof(StrTitle), L'\0');
        pBS->SetMem(StrMessage, sizeof(StrMessage), L'\0');
        
        rq = Callback->ActionRequest;
        *rq = EFI_BROWSER_ACTION_REQUEST_FORM_DISCARD;
        
        Status = pBS->LocateProtocol(&AmiPostManagerProtocolGuid, NULL, &gAmiPostManagerProtocol);
        
        if(!EFI_ERROR(Status)){
            
            StringSize = sizeof(StrTitle);
            Status = HiiLibGetString(HiiHandle, STRING_TOKEN(STR_CSM_LOW_POWER_S0_IDLE_WARNING), &StringSize, StrTitle);
            StringSize = sizeof(StrMessage);
            Status = HiiLibGetString(HiiHandle, STRING_TOKEN(STR_CSM_LOW_POWER_S0_IDLE_CONTINUE), &StringSize, StrMessage);
            
            Status = gAmiPostManagerProtocol->DisplayMsgBoxEx(
                StrTitle,
                StrMessage,
                NULL, MSGBOX_EX_CATAGORY_ERROR, MSGBOX_TYPE_CONTINUE,
                NULL, 0, NULL, 0, &MsgBoxSel, &OutKey
            );
            return EFI_NOT_FOUND;
        }
    }
    else {
        
        Status = pBS->LocateProtocol (&gSetupItemLinkageTseProtocolGuid, NULL, (VOID **) &SetupItemLinkageProtocol) ;
        ASSERT_EFI_ERROR (Status) ;
        if ( EFI_ERROR(Status) ) return Status ;  
        SetupItemLinkageProtocol->CSMSupportLinkage ( Callback->Value->u8 ) ;          
        ASSERT_EFI_ERROR (Status) ;
        if ( EFI_ERROR(Status) ) return Status ;      
    }
    
    pBS->FreePool(SetupData);
    return EFI_SUCCESS;
}

//<AMI_PHDR_START>
//------------------------------------------------------------------------------
//
// Procedure:         LowPowerS0IdleCallback
//
// Description:       This function is LowPowerS0IdleCallback
//
// Input:             EFI_HII_HANDLE     HiiHandle
//                    UINT16             Class
//                    UINT16             SubClass
//                    UINT16             Key
//
// Output:            EFI_STATUS    
//
//------------------------------------------------------------------------------
//<AMI_PHDR_END>

//EIP577632 [USI][Lenovo-AIO][M90a-2] Modify "Windows Modern Standby" BIOS item, no WARNING message. >>*
#if defined CSM_SUPPORT && CSM_SUPPORT == 1 //EIP575587 [USI][Lenovo-AIO][M90a-2] BIOS Item "CSM" default set "Disable" and Hiden ++
EFI_STATUS LowPowerS0IdleCallback(
    IN EFI_HII_HANDLE HiiHandle, 
    IN UINT16 Class, 
    IN UINT16 SubClass, 
    IN UINT16 Key
)
{
    EFI_STATUS                      Status;
    CALLBACK_PARAMETERS         *CallbackParameter = NULL;
    UINT8                       Sel=1;
    AMI_POST_MGR_KEY            OutKey;         
    UINT8                       MsgBoxSel = MSGBOX_NO; 
    AMI_POST_MANAGER_PROTOCOL   *mPostMgr = NULL;
    SETUP_DATA  *SetupData = NULL;
    UINTN       SetupVarSize = sizeof(SETUP_DATA);
    EFI_GUID    SetupGuid = SETUP_GUID;

    
    CallbackParameter = GetCallbackParameters();
  
    if( CallbackParameter->Action != EFI_BROWSER_ACTION_CHANGING)
        return EFI_UNSUPPORTED;
            
    Status = pBS->AllocatePool(EfiBootServicesData, SetupVarSize, &SetupData);
    if(EFI_ERROR(Status)) goto Exit;
    Status = HiiLibGetBrowserData(&SetupVarSize, SetupData, &SetupGuid, L"Setup");  
    if(EFI_ERROR(Status)) goto Exit;
    if(Key == LOW_POWER_S0_IDLE_KEY) {
        switch (CallbackParameter->Value->u8){
        case 0:  //Enable to Disable
            if (mPostMgr == NULL) {
                Status = pBS->LocateProtocol(&gAmiPostManagerProtocolGuid, NULL, &mPostMgr);
                if (EFI_ERROR(Status) || !mPostMgr) {
                    pBS->FreePool(SetupData);
                    return EFI_SUCCESS;
                }
            }

            Status = mPostMgr->DisplayMsgBoxEx(
                    HiiGetString( gHiiHandle, STRING_TOKEN(STR_LOW_POWER_S0_IDLE_WARNING)),
                    HiiGetString( gHiiHandle, STRING_TOKEN(STR_LOW_POWER_S0_IDLE_EXIT)),
                    NULL, MSGBOX_EX_CATAGORY_ERROR, MSGBOX_TYPE_YESNO,
                    NULL, 0, NULL, 0, &MsgBoxSel, &OutKey
                );
            if(!EFI_ERROR(Status)){
                if(MsgBoxSel == MSGBOX_NO || MsgBoxSel == MSGBOX_CANCEL) return EFI_NOT_FOUND;
            }
            SetupData->LowPowerS0Idle=0;
        case 1:  //Disable to enable
            if (mPostMgr == NULL) {
                Status = pBS->LocateProtocol(&gAmiPostManagerProtocolGuid, NULL, &mPostMgr);
                if (EFI_ERROR(Status) || !mPostMgr) {
                    pBS->FreePool(SetupData);
                    return EFI_SUCCESS;
                }
            }

            Status = mPostMgr->DisplayMsgBoxEx(
                                HiiGetString( gHiiHandle, STRING_TOKEN(STR_LOW_POWER_S0_IDLE_WARNING)),
                                HiiGetString( gHiiHandle, STRING_TOKEN(STR_LOW_POWER_S0_IDLE_ENTER)),
                                NULL, MSGBOX_EX_CATAGORY_ERROR, MSGBOX_TYPE_YESNO,
                                NULL, 0, NULL, 0, &MsgBoxSel, &OutKey
            );
            if(!EFI_ERROR(Status)){
                if(MsgBoxSel == MSGBOX_NO || MsgBoxSel == MSGBOX_CANCEL) return EFI_NOT_FOUND;
            }
            SetupData->LowPowerS0Idle=1;

            break;
   
        }
    }
    
    Status = HiiLibSetBrowserData(SetupVarSize, SetupData, &SetupGuid, L"Setup");
    if(EFI_ERROR(Status)) goto Exit;
Exit:      
    if(SetupData)
        pBS->FreePool(SetupData);
    
    return EFI_SUCCESS;    
}
//    static EFI_GUID AmiPostManagerProtocolGuid = AMI_POST_MANAGER_PROTOCOL_GUID;
//    AMI_POST_MANAGER_PROTOCOL       *gAmiPostManagerProtocol = NULL;
//    UINT8                           MsgBoxSel = 0;
//    AMI_POST_MGR_KEY                OutKey;
//    UINTN                           StringSize;
//    SETUP_ITEM_LINKAGE_PROTOCOL     *SetupItemLinkageProtocol = NULL;
//    UINTN                           SelectionBufferSize = sizeof(SETUP_DATA);
//    SETUP_DATA                      *SetupData = NULL;
//    EFI_BROWSER_ACTION_REQUEST      *rq;
//    
//    Callback = GetCallbackParameters();
//    if(!Callback || Callback->Action != EFI_BROWSER_ACTION_CHANGING)
//        return EFI_UNSUPPORTED; 
//    
//    Status = pBS->AllocatePool(EfiBootServicesData, SelectionBufferSize, &SetupData);
//    if(EFI_ERROR(Status)) 
//        return Status;
//    
//    Status = HiiLibGetBrowserData(&SelectionBufferSize, SetupData, &SetupGuid, L"Setup"); 
//    
//    if(Callback->Value->u8 == 1 /*Enabled*/){
//        
//        /* 
//        * When the CSM was enabled, the "Low Power S0 Idle Capability" shouldn't change to enable,
//        * and keep the disable value, unless the CSM was disabled.
//        */
//        
//        if (SetupData->CsmSupport == 1 /*Enabled*/) {
//            
//            pBS->SetMem(StrTitle, sizeof(StrTitle), L'\0');
//            pBS->SetMem(StrMessage, sizeof(StrMessage), L'\0');
//            
//            rq = Callback->ActionRequest;
//            *rq = EFI_BROWSER_ACTION_REQUEST_FORM_DISCARD;
//            
//            Status = pBS->LocateProtocol(&AmiPostManagerProtocolGuid, NULL, &gAmiPostManagerProtocol);
//            
//            if(!EFI_ERROR(Status)){
//                
//                StringSize = sizeof(StrTitle);
//                Status = HiiLibGetString(HiiHandle, STRING_TOKEN(STR_LOW_POWER_S0_IDLE_WARNING), &StringSize, StrTitle);
//                StringSize = sizeof(StrMessage);
//                Status = HiiLibGetString(HiiHandle, STRING_TOKEN(STR_LOW_POWER_S0_IDLE_CONTINUE), &StringSize, StrMessage);
//                
//                Status = gAmiPostManagerProtocol->DisplayMsgBoxEx(
//                    StrTitle,
//                    StrMessage,
//                    NULL, MSGBOX_EX_CATAGORY_ERROR, MSGBOX_TYPE_CONTINUE,
//                    NULL, 0, NULL, 0, &MsgBoxSel, &OutKey
//                );
//                
//                //STrace("DisplayMsgBoxEx Status =%r;MsgBoxSel =%x \n",Status,MsgBoxSel);
//                return EFI_NOT_FOUND;
//            }
//        }  
//    }
//    
//    pBS->FreePool(SetupData);
//    return EFI_SUCCESS;
//}
#endif //EIP575587 [USI][Lenovo-AIO][M90a-2] BIOS Item "CSM" default set "Disable" and Hiden ++
//EIP577632 [USI][Lenovo-AIO][M90a-2] Modify "Windows Modern Standby" BIOS item, no WARNING message. <<*

//<AMI_PHDR_START>
//------------------------------------------------------------------------------
//
// Procedure:         OemAdvancedCpuCallback
//
// Description:       This function is OemAdvancedCpuCallback
//
// Input:             EFI_HII_HANDLE     HiiHandle
//                    UINT16             Class
//                    UINT16             SubClass
//                    UINT16             Key
//
// Output:            EFI_STATUS    
//
//------------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS OemAdvancedCpuCallback(
    IN EFI_HII_HANDLE HiiHandle, 
    IN UINT16 Class, 
    IN UINT16 SubClass, 
    IN UINT16 Key
)
{
    EFI_STATUS                      Status                      = EFI_SUCCESS ;
    CALLBACK_PARAMETERS             *Callback;
    SETUP_ITEM_LINKAGE_PROTOCOL     *SetupItemLinkageProtocol   = NULL ;
    EFI_GUID                        SetupGuid                   = SETUP_GUID ;
    UINT32                          SetupAttributes             = 0 ;
    SETUP_DATA                      SetupData ;
    UINTN                           SetupVarSize                = sizeof(SETUP_DATA);
//EIP570576 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Advanced 01. >>
    CPU_SETUP                       CpuSetup;
    UINTN                           VariableSize= sizeof (CPU_SETUP);
	
    SA_SETUP                        SaSetup;
    UINTN                           SaSetupSize = sizeof (SA_SETUP);
//EIP570576 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Advanced 01. <<
    
    Callback = GetCallbackParameters();
    if( !Callback )  return EFI_UNSUPPORTED;
    
    if ( Callback->Action != EFI_BROWSER_ACTION_CHANGED )
    {
        return EFI_UNSUPPORTED;
    }

//EIP570576 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Advanced 01. >>    
    Status = HiiLibGetBrowserData(&SetupVarSize, &SetupData, &SetupGuid, L"Setup");
    if(EFI_ERROR(Status)) return Status;
    
    Status = HiiLibGetBrowserData(&VariableSize, &CpuSetup, &gCpuSetupVariableGuid, L"CpuSetup");
    if(EFI_ERROR(Status)) return Status;
    
    Status = HiiLibGetBrowserData(&SaSetupSize, &SaSetup, &gSaSetupVariableGuid, L"SaSetup");
    if(EFI_ERROR(Status)) return Status;
    
    switch(Key)
    {
        case EIST_SUPPORT_KEY:
            if ( Callback->Value->u8 == VALUE_EIST_DISABLED )
            {		
                CpuSetup.TurboMode = VALUE_TURBO_MODE_DISABLED ;
            }
            break;
            //EIP578283 [Lenovo][USI][M90a-2] TXT - system reboot when doing SENTER >>--
            /*    
        case INTEL_TXT_KEY:
            if(Callback->Value->u8 == VALUE_INTEL_TXT_ENABLED)
            {
                SetupData.TpmSupport = 1;
            }
            break;
        */    
            //EIP578283 [Lenovo][USI][M90a-2] TXT - system reboot when doing SENTER <<--
        case VIRTUALIZATION_TECHNOLOGY_SUPPORT_KEY:
            if(Callback->Value->u8 == VALUE_INTEL_VT_DISABLED)
            {
                SaSetup.EnableVtd = VALUE_INTEL_VTD_DISABLED;
                CpuSetup.Txt = VALUE_INTEL_TXT_DISABLED;
            }
            break;
            
        case INTEL_VTD_KEY:
            if(Callback->Value->u8 == VALUE_INTEL_VTD_DISABLED)
            {
                CpuSetup.Txt = VALUE_INTEL_TXT_DISABLED;
            }
            break;
    }
    
    Status = HiiLibSetBrowserData(SetupVarSize, &SetupData, &SetupGuid, L"Setup");
    if(EFI_ERROR(Status)) return Status;
    
    Status = HiiLibSetBrowserData(VariableSize, &CpuSetup, &gCpuSetupVariableGuid, L"CpuSetup");
    if(EFI_ERROR(Status)) return Status;
    
    Status = HiiLibSetBrowserData(SaSetupSize, &SaSetup, &gSaSetupVariableGuid, L"SaSetup");
//EIP570576 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Advanced 01. <<    
    return Status;  
}

//EIP573593 [USI][Lenovo-AIO][M90a-2][Internal] Integrate CloudBootMenu module >>++
//<AMI_PHDR_START>
//----------------------------------------------------------------------------
//
// Procedure:   OemHttpsBootCallback
//
// Description:  The function is network setup callback function
//
// Input:       NONE
//
// Output:      STATUS
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS
OemHttpsBootCallback(
    IN EFI_HII_HANDLE HiiHandle,
    IN UINT16         Class,
    IN UINT16         SubClass,
    IN UINT16         Key
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    CALLBACK_PARAMETERS     *Callback = NULL;
    NETWORK_STACK           mNetworkStackData;
    UINTN                   NetworkStackSize = sizeof(NETWORK_STACK);
    //Lenovo_Innovation >>>
    UINTN                   SetupVarSize = sizeof(SETUP_DATA);
    EFI_GUID                SetupGuid = SETUP_GUID;
    SETUP_DATA              SetupData;
    //Lenovo_Innovation <<<
    Callback = GetCallbackParameters();
    if(!Callback) return EFI_UNSUPPORTED;
    if(Callback->Action != EFI_BROWSER_ACTION_CHANGED) return EFI_UNSUPPORTED;

    if(Key == NETWORK_HTTPS_BOOT_KEY)
    {
        Status = HiiLibGetBrowserData(&NetworkStackSize, &mNetworkStackData, &gEfiNetworkStackSetupGuid, L"NetworkStackVar");
        if(EFI_ERROR(Status)) return Status;

        if(Callback->Value->u8 == 1)
        {
            mNetworkStackData.Ipv4Http = 1;
            mNetworkStackData.Ipv6Http = 1;
        }
        else if(Callback->Value->u8 == 0)
        {
            mNetworkStackData.Ipv4Http = 0;
            mNetworkStackData.Ipv6Http = 0;
            //Lenovo_Innovation >>>           
            Status = HiiLibGetBrowserData(&SetupVarSize, &SetupData, &SetupGuid, L"Setup");
            if(!EFI_ERROR(Status)){
                //Lenovo Cloud Services disabled if HTTPs Support disabled
                SetupData.CLOUD_BOOT_SUPPORT = 0;
                //Custom HTTPs Boot disabled if HTTPs Support disabled
                SetupData.CustomHttpsBoot = 0;
                SetupData.WinVdiHttpsBoot = 0;
                Status = HiiLibSetBrowserData(SetupVarSize, &SetupData, &SetupGuid, L"Setup");
            }  
            //Lenovo_Innovation <<<
        }
        Status = HiiLibSetBrowserData(NetworkStackSize, &mNetworkStackData, &gEfiNetworkStackSetupGuid, L"NetworkStackVar");
    }

    return Status;
}
//EIP573593 [USI][Lenovo-AIO][M90a-2][Internal] Integrate CloudBootMenu module <<++

//EIP576893 [USI][Lenovo-AIO][M90a-2] BIOS Setup-Device NO SEE Wireless LAN ITEM >>++
EFI_STATUS WirelessLanItemsCallback( 
    IN EFI_HII_HANDLE HiiHandle,
    IN UINT16 Class, 
    IN UINT16 SubClass, 
    IN UINT16 Key)
{
    EFI_STATUS                  Status;
    CALLBACK_PARAMETERS         *CallbackParameter = NULL;
    SETUP_DATA                  *SetupData = NULL;
    UINTN                       SelectionBufferSize = sizeof(SETUP_DATA);
    EFI_GUID                    SetupGuid = SETUP_GUID; 
    PCH_SETUP                   *PchSetup; 
    UINTN                       PchSetupSize= sizeof(PCH_SETUP);
    
    CallbackParameter = GetCallbackParameters();

    if( CallbackParameter->Action != EFI_BROWSER_ACTION_CHANGING)
        return EFI_UNSUPPORTED;
    
    Status = pBS->AllocatePool(EfiBootServicesData, SelectionBufferSize, &SetupData);
    if(EFI_ERROR(Status)) goto Exit;
    Status = HiiLibGetBrowserData(&SelectionBufferSize, SetupData, &SetupGuid, L"Setup");
    if(EFI_ERROR(Status)) goto Exit;

    Status = pBS->AllocatePool(EfiBootServicesData, PchSetupSize, &PchSetup);
    if(EFI_ERROR(Status)) goto Exit;
    Status = HiiLibGetBrowserData(&PchSetupSize, PchSetup, &gPchSetupVariableGuid, L"PchSetup");
    if(EFI_ERROR(Status)) goto Exit;
       
    if (Key == NETWORK_WIRELESS_LAN_KEY) {
        SetupData->NetworkWirelessLan = CallbackParameter->Value->u8;
        if (SetupData->NetworkWirelessLan == 1) {
            PchSetup->PcieRootPortEn[6] = 1;
//EIP612152    [Lenovo][USI][M90a-2] After Load F9 Key, "Wireless LAN PXE boot" still enabled with rebooting >>-           
//            SetupData->WirelessLanPxeBoot = 1; 
//EIP612152    [Lenovo][USI][M90a-2] After Load F9 Key, "Wireless LAN PXE boot" still enabled with rebooting <<-          
            PchSetup->CnviMode = 1;         
        } else {
            PchSetup->PcieRootPortEn[6] = 0;
            SetupData->WirelessLanPxeBoot = 0;
            PchSetup->CnviMode = 0;         
        }
    }
    
    Status = HiiLibSetBrowserData(SelectionBufferSize, SetupData, &SetupGuid, L"Setup");
    if(EFI_ERROR(Status)) goto Exit;
        
    Status = HiiLibSetBrowserData(PchSetupSize, PchSetup, &gPchSetupVariableGuid, L"PchSetup");
    if(EFI_ERROR(Status)) goto Exit;
  
    
 Exit:      
     if(SetupData) pBS->FreePool(SetupData);
     if(PchSetup) pBS->FreePool(PchSetup);
     
     return EFI_SUCCESS;
}
//EIP576893 [USI][Lenovo-AIO][M90a-2] BIOS Setup-Device NO SEE Wireless LAN ITEM <<++
//EIP577639  [USI][Lenovo-AIO][M90a-2] Modify "Allow the Jumper to Clear SVP" BIOS item, no WARNING message. >>+ 
EFI_STATUS AllowPPResetSVPCallback(
    IN EFI_HII_HANDLE HiiHandle, 
    IN UINT16 Class, 
    IN UINT16 SubClass, 
    IN UINT16 Key
)
{
    EFI_STATUS                      Status;
    CALLBACK_PARAMETERS         *CallbackParameter = NULL;
    UINT8                       Sel=1;
    AMI_POST_MGR_KEY            OutKey;         
    UINT8                       MsgBoxSel = MSGBOX_NO; 
    AMI_POST_MANAGER_PROTOCOL   *mPostMgr = NULL;
    SETUP_DATA  *SetupData = NULL;
    UINTN       SetupVarSize = sizeof(SETUP_DATA);
    EFI_GUID    SetupGuid = SETUP_GUID;

    
    CallbackParameter = GetCallbackParameters();
  
    if( CallbackParameter->Action != EFI_BROWSER_ACTION_CHANGING)
        return EFI_UNSUPPORTED;
            
    Status = pBS->AllocatePool(EfiBootServicesData, SetupVarSize, &SetupData);
    if(EFI_ERROR(Status)) goto Exit;
    Status = HiiLibGetBrowserData(&SetupVarSize, SetupData, &SetupGuid, L"Setup");  
    if(EFI_ERROR(Status)) goto Exit;
    
    if(Key == ALLOW_PHYSICAL_PRESENCE_RESET_SVP_KEY) {
        switch (CallbackParameter->Value->u8){
        case 0:  //Enable to Disable
            if (mPostMgr == NULL) {
                Status = pBS->LocateProtocol(&gAmiPostManagerProtocolGuid, NULL, &mPostMgr);
                if (EFI_ERROR(Status) || !mPostMgr) {
                    pBS->FreePool(SetupData);
                    return EFI_SUCCESS;
                }
            }

            Status = mPostMgr->DisplayMsgBoxEx(
                    HiiGetString( gHiiHandle, STRING_TOKEN(STR_ALLOW_PHYSICAL_PRESENCE_RESET_SVP_WARNING)),
                    HiiGetString( gHiiHandle, STRING_TOKEN(STR_ALLOW_PHYSICAL_PRESENCE_RESET_SVP_EXIT)),
                    NULL, MSGBOX_EX_CATAGORY_ERROR, MSGBOX_TYPE_YESNO,
                    NULL, 0, NULL, 0, &MsgBoxSel, &OutKey
                );
            if(!EFI_ERROR(Status)){
                if(MsgBoxSel == MSGBOX_NO || MsgBoxSel == MSGBOX_CANCEL) return EFI_NOT_FOUND;
            }
            SetupData->AllowPPResetSVP=0;
        case 1:  //Disable to enable
            SetupData->AllowPPResetSVP=1;
            break;
   
        }
    }
    
    Status = HiiLibSetBrowserData(SetupVarSize, SetupData, &SetupGuid, L"Setup");
    if(EFI_ERROR(Status)) goto Exit;
    
Exit:      
    if(SetupData)
        pBS->FreePool(SetupData);
    
    return EFI_SUCCESS;   
}
//EIP577639  [USI][Lenovo-AIO][M90a-2] Modify "Allow the Jumper to Clear SVP" BIOS item, no WARNING message. <<+ 

//EIP582152 [Lenovo][USI][M90a-2] The DPTF option is Disabled after doing Load Default. >>
EFI_STATUS 
OemDptfEnableCallback (
   IN EFI_HII_HANDLE   HiiHandle,
   IN UINT16           Class,
   IN UINT16           SubClass,
   IN UINT16           Key
   )
{
    EFI_STATUS                  Status                      = EFI_SUCCESS;
    CALLBACK_PARAMETERS         *Callback;
    CHAR16                      StrTitle[30] = {0};
    CHAR16                      StrMessage[300] = {0};
    EFI_GUID                    AmiPostManagerProtocolGuid  = AMI_POST_MANAGER_PROTOCOL_GUID;
    AMI_POST_MANAGER_PROTOCOL   *gAmiPostManagerProtocol    = NULL;
    UINT8                       MsgBoxSel                   = MSGBOX_NO;
    AMI_POST_MGR_KEY            OutKey;
    UINTN                       Size;
    SETUP_DATA                  BrowserSetup;
    UINTN                       SetupSize                   = sizeof (SETUP_DATA);
    
    Callback = GetCallbackParameters();
    if (!Callback)
    {
        return EFI_UNSUPPORTED;
    }
    
    if (Callback->Action != EFI_BROWSER_ACTION_CHANGING)
    {
        return EFI_UNSUPPORTED;
    }
    
    if (Key == OEM_KEY_DPTF_SUPPORT)
    {
        Status = HiiLibGetBrowserData (&SetupSize, &BrowserSetup, &SetupGuid, L"Setup");
        if ( EFI_ERROR (Status) )
        {
            return Status;
        }
        
        if (BrowserSetup.EnableDptf == 0 && Callback->Value->u8 == 1)
        {
            Status = pBS->LocateProtocol (&AmiPostManagerProtocolGuid, NULL, &gAmiPostManagerProtocol);
            if ( EFI_ERROR(Status) )
            {
                return Status;
            }
            
            Size = sizeof (StrTitle);
            Status = HiiLibGetString (HiiHandle, STRING_TOKEN(STR_LEM_DPTF_SUPPORT_MSGBOX_TITLE), &Size, StrTitle);
            
            Size = sizeof (StrMessage);
            Status = HiiLibGetString (HiiHandle, STRING_TOKEN(STR_LEM_DPTF_SUPPORT_MSGBOX_CONTENT), &Size, StrMessage);
            
            Status = gAmiPostManagerProtocol->DisplayMsgBoxEx (StrTitle, StrMessage, NULL, MSGBOX_EX_CATAGORY_ERROR, MSGBOX_TYPE_YESNO, NULL, 0, NULL, 0, &MsgBoxSel, &OutKey);
            
            if (MsgBoxSel == MSGBOX_NO || MsgBoxSel == MSGBOX_CANCEL)
            {
                BrowserSetup.EnableDptf = 0;
            }
            else
            {
                BrowserSetup.EnableDptf = 1;
            }
        }
        else
        {
            BrowserSetup.EnableDptf = Callback->Value->u8;
        }
        
        Status = HiiLibSetBrowserData (SetupSize, &BrowserSetup, &SetupGuid, L"Setup");
    }
    
    return Status;
}
//EIP582152 [Lenovo][USI][M90a-2] The DPTF option is Disabled after doing Load Default. <<
