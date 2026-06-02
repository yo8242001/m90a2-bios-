//***********************************************************************
//*                                                                     *
//*                  Copyright (c) 1985-2020, AMI.                      *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

#include <EFI.h>
#include <AmiLib.h>
#include <Token.h>
#include <Setup.h>
#include <AmiDxeLib.h>
#include <Library/PcdLib.h>
#include <Protocol/AMIPostMgr.h>
#include <Include/LEMTseEsa.h>
#include <Protocol/SMBios.h>
#include <Protocol/AmiSmbios.h>
#include <LemProductType.h>
#include <Protocol/LEMPostFlagProtocol.h>
#include <Library/HiiLib.h>
#include <Protocol/TseInterfacesUsedOnLEMProtocol.h>
#include <Library/LnvSmbiosLib.h>
#include <Library/PcdLib.h>

//#if defined Intel_TrustedDeviceSetup_SUPPORT
#include <Features/TrustedDeviceSetup/TrustedDeviceSetupExtensionProtocol.h>
//#endif

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
// Handle for string resources that are part of the module
EFI_HII_HANDLE gHiiHandle = 0;

#define LnvTdsStrMaxSize  500

static  CHAR16  *StrTitle = NULL;
static  CHAR16  *StrMessage = NULL;
static  UINT8   gTDSIntrusion = 0xFF;

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    Procedure:   CopyStringWithoutBlank
    Description:  Copy String to new string buffer after removing blanks from SrcBase buffer. 
                  User needs to allocate NewString buffer before using it
 
    @param[in]VOID        *SrcBase
    @param[in]UINT8       FieldSize
    @param[in]UINT8       *NewString
    
    @retval Newstring buffer   
    
**/
VOID
CopyStringWithoutBlank(
  IN      VOID        *SrcBase,
  IN      UINT8       FieldSize, 
  IN OUT  UINT8       *NewString
)
{ 
    UINT8       i = 0;
    UINT8       *BufferPtr = (UINT8*)SrcBase;
    UINT8       *TempBuffer = (UINT8*)SrcBase;

    TempBuffer += (FieldSize-2);
    FieldSize --;
    while(FieldSize != 0)
    {
        if(*TempBuffer == 0x20)
        {
            TempBuffer --;
            FieldSize --;
        }
        else break; 
    }
    for (i=0;i<FieldSize;i++)
    {
        *(NewString +i) = *(BufferPtr ++);
    }
    *(NewString +i) = 0;
}

/**
    Procedure:   GetStringFieldFromType
    Description: Get string size and base address in smibios memory
    
    @param[in]VOID        *SrcBase
    @param[in]UINT16       SrcSize
    @param[in]UINT16      SearchType,
    @param[in]UINT16      FiledOffset,
    @param[out]VOID        **FieldBase,
    @param[out]UINT8       *FieldSize
    
    @retval VOID         **FieldBase
            UINT8        *FieldSize
    
**/
EFI_STATUS
GetStringFieldFromType(
    IN      VOID        *SrcBase,
    IN      UINT16      SrcSize,
    IN      UINT16      SearchType,
    IN      UINT16      FiledOffset,
    OUT     VOID        **FieldBase,
    OUT     UINT8       *FieldSize
)
{
    UINT8     *BufferPtr = (UINT8*)SrcBase;
    UINT8     StringSize,i;

    if(FiledOffset<1)  return EFI_NOT_FOUND;
    
    BufferPtr += ((SMBIOS_STRUCTURE_HEADER *)BufferPtr)->Length;
    
    for (i = 1; i < FiledOffset; i++) {
        StringSize = (UINT8)(Strlen(BufferPtr) + 1);       // Size including string NULL terminator
                
        BufferPtr += StringSize;
    }

    StringSize = (UINT8)(Strlen(BufferPtr) + 1);

    pBS->AllocatePool(EfiBootServicesData, StringSize, FieldBase);
    MemCpy((UINT8*)*FieldBase,(UINT8*)BufferPtr,StringSize);
    *FieldSize = StringSize;
    
    return EFI_SUCCESS;
}

/**
  This function checks the status of the Intel Trusted Device Setup (TDS)  

  @retval TdsDetected     The status of intrusion 
                          0 : intrusion has not been detected
                          1 : intrusion has been detected
                          
  @retval TdsDisabled     0xFF : Intel TDS feature is unsupported 
**/
UINT8 
TdsIntrusionDetector(VOID)
{
    EFI_STATUS                              Status = EFI_SUCCESS;
    BOOLEAN                                 TdsEnabled = 0, TdsDetected = 0;
    UINT8                                   TdsDisabled = 0xFF;
//#if defined Intel_TrustedDeviceSetup_SUPPORT
    TRUSTED_DEVICE_SETUP_EXTENSION_PROTOCOL *TdsExProtocol = NULL;
    
    Status = pBS->LocateProtocol(&gTrustedDeviceSetupExtensionProtocolGuid, NULL, &TdsExProtocol);
    LEM_DEBUG (( DEBUG_VERBOSE,"[LEM] locate TdsExProtocol %r\n",Status));
    if(EFI_ERROR(Status)) return TdsDisabled;
    
    TdsEnabled = TdsExProtocol->ChassisIntrusionEnabled();
    if(TdsEnabled){
        TdsDetected = TdsExProtocol->ChassisIntrusionDetected();
        LEM_DEBUG (( DEBUG_VERBOSE,"[LEM] TdsDetected is %x \n",TdsDetected )) ;
        return TdsDetected;
    }
//#endif
    
    return TdsDisabled;
}


/**
    Procedure:   LnvGetProductName
    Description: Get Product Name From SMBIOS Type 1, default product name is 'INVALID'
    
    @param 
    @retval CHAR8 *SysProductName
    
**/
CHAR8 
*LnvGetProductName(VOID)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    VOID        *FieldBase = NULL;
    UINT8       FieldSize = 0;
    UINT8       *StructureFoundPtr = NULL;
    UINT16      StructureSize = 0;
    CHAR8       *SysProductName = NULL;
    AMI_SMBIOS_PROTOCOL         *AmiSmbiosProtocol = NULL;
    
    Status = pBS->LocateProtocol (&gAmiSmbiosProtocolGuid, NULL, &AmiSmbiosProtocol);
    if (EFI_ERROR(Status)) return NULL;
    
    Status = AmiSmbiosProtocol->SmbiosUpdateHeader();
    if(EFI_ERROR(Status)) return NULL;
    
    Status = AmiSmbiosProtocol->SmbiosReadStrucByType(1, 1, &StructureFoundPtr, &StructureSize);
    if(EFI_ERROR(Status)) return NULL;
    
    //get Product Name from SMBIOS type 1,product name is second string
    GetStringFieldFromType(StructureFoundPtr,StructureSize,1,2,&FieldBase,&FieldSize);
    if(FieldBase==NULL) return NULL;

    //get the Product Name from the FieldBase(remove blank char 0x20)
    pBS->AllocatePool(EfiBootServicesData, FieldSize, &SysProductName);
    pBS->SetMem(SysProductName, FieldSize , 0);
    
    CopyStringWithoutBlank(FieldBase,FieldSize, SysProductName);
    
    // string is copied to ProductName ,so free it
    if(FieldBase) pBS->FreePool(FieldBase);
    LEM_DEBUG (( DEBUG_VERBOSE,"[LEM] LnvGetProductName: ProductName is '%a'\n",SysProductName));
    
    return SysProductName;
}

/**
    Procedure:   ReplaceProductNameMsg
    Description: 'Intrusion Detected' pop-up interface need to show brand name
    
    @param 
    @retval 
    
**/
EFI_STATUS
ReplaceProductNameMsg()
{
    EFI_STATUS             Status = EFI_SUCCESS;
    CHAR8                  *ProductName;
    CHAR16                 *TempStrMessage = NULL;
    EFI_STRING_ID          StringId = 0;
    
    ProductName = LnvGetProductName();
    LEM_DEBUG (( DEBUG_VERBOSE,"[LEM] ReplaceProductNameMsg: ProductName is '%a' \n",ProductName));
    if(!ProductName) return EFI_NOT_FOUND;
    
    pBS->AllocatePool(EfiBootServicesData, LnvTdsStrMaxSize, &TempStrMessage);
    pBS->SetMem(TempStrMessage, LnvTdsStrMaxSize , 0);
	
    Swprintf(TempStrMessage,L"Your <%a> may be at risk.\nContact your IT admin for help",ProductName);    
    StringId = HiiSetString(gHiiHandle,STRING_TOKEN(STR_TDS_INTRUSION_HELP),TempStrMessage,NULL);
	
    if(StringId == 0){
        return EFI_UNSUPPORTED;
    }else{
        return EFI_SUCCESS;
    }
}

/**
    Description: Prompt additional lenovo UI in TDS flow 

    @param 
    @retval 
    
**/
EFI_STATUS
PromptLenovoTdsUI()
{
    EFI_STATUS                           Status = EFI_SUCCESS;
    AMI_POST_MANAGER_PROTOCOL            *gAmiPostManagerProtocol = NULL;
    UINT8                                MsgBoxSel = 0;
    AMI_POST_MGR_KEY                     OutKey;
    UINT8                                MsgBoxType;
    TSE_INTERFACES_USED_ON_LEM_PROTOCOL  *pTseInterfacesUsedOnLEM = NULL;
                             
    LEM_DEBUG (( DEBUG_VERBOSE,"[LEM] PromptLenovoTdsUI Entry\n"));
    
    Status = pBS->LocateProtocol(&gAmiPostManagerProtocolGuid, NULL, &gAmiPostManagerProtocol);
    if(EFI_ERROR(Status)) return Status;
    
    //avoid hot key skip message box interface
    Status = pBS->LocateProtocol(&gTseInterfacesUsedOnLEMProtocolGuid, NULL, (VOID **)&pTseInterfacesUsedOnLEM);
    if(EFI_ERROR(Status)) pTseInterfacesUsedOnLEM = NULL;
    if(pTseInterfacesUsedOnLEM) pTseInterfacesUsedOnLEM->StopTseKeyTimer();
    
    //There is a unknown reason issue will cause lenovo UI deadloop in TSE mode
    //just for a workaround 
    if (!PcdGetBool(IsLnvTdsInterface)) PcdSetBool(IsLnvTdsInterface, 1);
    
    // Init 
    pBS->SetMem(StrTitle, LnvTdsStrMaxSize, 0);
    pBS->SetMem(StrMessage, LnvTdsStrMaxSize, 0);
    
    switch(gTDSIntrusion)
    {
        case 0:
            StrTitle = HiiGetString(gHiiHandle, STRING_TOKEN(STR_TDS_NO_INTRUSION), NULL);
            StrMessage = HiiGetString(gHiiHandle, STRING_TOKEN(STR_TDS_NO_INTRUSION_HELP), NULL);
            MsgBoxType = MSGBOX_TYPE_CONTINUE;
            break;
            
        case 1:
            StrTitle = HiiGetString(gHiiHandle, STRING_TOKEN(STR_TDS_INTRUSION), NULL);
            StrMessage = HiiGetString(gHiiHandle, STRING_TOKEN(STR_TDS_INTRUSION_HELP), NULL);
            MsgBoxType = MSGBOX_TYPE_TDS_CONTINUESHUTDOWN;
            //LEM_DEBUG (( DEBUG_INFO, "[LEM] STR_TDS_INTRUSION_HELP is '%s' \n",StrMessage));
            break;
        
        default : 
            return EFI_UNSUPPORTED;     
    }
    
    Status = gAmiPostManagerProtocol->DisplayMsgBoxEx(
             StrTitle, StrMessage,
             NULL, MSGBOX_EX_CATAGORY_NORMAL, MsgBoxType,
             NULL, 0, NULL, 0, &MsgBoxSel, &OutKey
             );
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] DisplayMsgBoxEx Status is %r\n",Status));
    if (EFI_ERROR(Status)) return Status;

    if(pTseInterfacesUsedOnLEM) pTseInterfacesUsedOnLEM->StartTseKeyTimer();
    if (PcdGetBool(IsLnvTdsInterface)) PcdSetBool(IsLnvTdsInterface, 0);
    
    //Intrusion detected and user press shutdown
    if(MsgBoxSel == 0 && gTDSIntrusion){
        LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] Intrusion detected and user press shutdown\n"));
        pRS->ResetSystem (EfiResetShutdown, EFI_SUCCESS, 0, NULL);
    }
    
    return Status;
}

/**
    Procedure: LenovoTdsUIReadyToBoot
    Description: This function is invoked when READY_TO_BOOT event is signaled.

    @param     IN EFI_EVENT  Event,
               IN VOID       *Context
    @retval  
     
**/
VOID
LenovoTdsUIReadyToBoot(
  IN EFI_EVENT  Event,
  IN VOID       *Context
)
{ 
    if(Event) pBS->CloseEvent (Event);

    gTDSIntrusion = TdsIntrusionDetector();
    LEM_DEBUG (( DEBUG_VERBOSE,"[LEM] gTDSIntrusion is %x\n",gTDSIntrusion));
    if (gTDSIntrusion == 0xFF) return;

    //Get and update product name (ex. "ThinkPad X1 carbon 7th"), default name is 'INVALID'
    ReplaceProductNameMsg();
    
    //Prompt additional Lenovo TDS UI
    PromptLenovoTdsUI();
    
    return;
}
/**
    LenovoTdsUIEntryPoint

    @param ImageHandle     Image handle
    @param SystemTable     Pointer to the UEFI System Table.
    
    @retval EFI_STATUS
    
**/
EFI_STATUS LenovoTdsUIEntryPoint(
    IN EFI_HANDLE ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    EFI_EVENT   ReadyToBootEvent;
    
    InitAmiLib(ImageHandle,SystemTable);
    
    // Load the Language strings for using when creating the strings into the Hii database
    Status = LoadStrings(ImageHandle, &gHiiHandle);
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] LenovoTdsUIEntryPoint LoadStrings %r\n",Status));
    if (EFI_ERROR(Status)) return Status;
 
    // create ready to boot event
    Status = CreateReadyToBootEvent(
                TPL_CALLBACK,
                LenovoTdsUIReadyToBoot,
                NULL,
                &ReadyToBootEvent
                );
    
    return Status;
}

