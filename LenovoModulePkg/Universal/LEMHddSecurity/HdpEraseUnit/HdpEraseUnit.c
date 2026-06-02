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
#include <efi.h>
#include <AutoId.h>
#include <AmiLib.h>
#include "minisetup.h"
#include "MessageBox.h"
#include "LEMTseEsa.h"
#include "GenericVar.h"
#include "Protocol\LEMDiskRelatedProtocol.h"
#include "Include\Protocol\AMIPostMgr.h"
#include <Protocol\PciIo.h>
#include <Protocol\PciRootBridgeIo.h>
#include <protocol\BlockIo.h>
#include <Protocol\LEMDiskRelatedProtocol.h>
#include <Protocol\SimplePointer.h>
#include <Protocol\SimpleTextIn.h>
#include <Pci.h>
#include <LEMHddSecurity.h>
#include <Library\LEMPOSTErrorLib.h>

//support multiLang >>
#include "AMITSEStrTokens.h"
#include "LenovoModulePkg\Universal\MultiLanguageSupport\MultiLanguageSupport.h"
//support multiLang <<
//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
static LEM_DISK_RELATED_PROTOCOL * LemDiskRelatedPortocol = NULL;
static IDENTIFY_DATA  IdentifyData={0} ;
static UINT32  EraseCommandTimeout =0;
UINT8   ProgressBox,Count;
UINTN   Percent = 0;
UINT16  Control = 1;
AMI_POST_MGR_KEY    OutKey;
//support multiLang >>
CHAR16  *Title = NULL;//[] = L"WARNING";
CHAR16  *Message = NULL;//[] = L"Security erase is in progress, please don't turn off the computer!";
//support multiLang <<
CHAR16  Legend[] = L"";
VOID    *ProgerssHandle = NULL;
UINT32  EraseCommandTimeout;
//UINT16    gIDESecurityCount;
static  EFI_EVENT gKeyTimer = NULL;
static  AMI_POST_MANAGER_PROTOCOL *mPostMgr = NULL;
//LEM_D20140715_CZ_DisableKBM Start
extern EFI_GUID gEfiPciIoProtocolGuid;
EFI_HANDLE LpcHandle = NULL;
EFI_DEVICE_PATH_PROTOCOL *LpcDevicePath = NULL;
//LEM_D20140715_CZ_DisableKBM End
#if defined L_AMD_Platform && L_AMD_Platform==1
static UINT8   gLNVPowerState;
#endif
//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

//LEM_D20140715_CZ_DisableKBM Start

/**
    Procedure:  DisConnectConsoleIn
    Description: 
        
    @param[in] 
    
    @retval   
    
**/
static VOID DisConnectConsoleIn()
{
    EFI_STATUS  Status;
    UINTN       HandleCount;
    EFI_HANDLE  *HandleBuffer = NULL;
    UINTN       Index;
    EFI_GUID    gSimplePointerGuid = EFI_SIMPLE_POINTER_PROTOCOL_GUID;
    EFI_GUID    gEfiSimpleTextInProtocolGuid = EFI_SIMPLE_TEXT_INPUT_PROTOCOL_GUID;
    
    
    //disconnect all SimpleTextIn controller ...
    Status = pBS->LocateHandleBuffer (
                  ByProtocol,
                  &gEfiSimpleTextInProtocolGuid,
                  NULL,
                  &HandleCount,
                  &HandleBuffer
                  );
    if (!EFI_ERROR (Status)) {
        for (Index = 0; Index < HandleCount; Index++) {
            Status = pBS->DisconnectController (HandleBuffer[Index], NULL, NULL);
        }
        pBS->FreePool (HandleBuffer);
    }

    return ;
}
 
/**
    Procedure:  ConnectConsoleIn
    Description: 
        
    @param[in] 
    
    @retval   
    
**/
static VOID ConnectConsoleIn()
{
    EFI_STATUS  Status;
    UINTN       HandleCount;
    EFI_HANDLE  *HandleBuffer = NULL;
    UINTN       Index;
    EFI_GUID    gSimplePointerGuid = EFI_SIMPLE_POINTER_PROTOCOL_GUID;
    EFI_GUID    gEfiSimpleTextInProtocolGuid = EFI_SIMPLE_TEXT_INPUT_PROTOCOL_GUID;
    
    
    //connect all SimpleTextIn controller ...
    Status = pBS->LocateHandleBuffer (
                  ByProtocol,
                  &gEfiSimpleTextInProtocolGuid,
                  NULL,
                  &HandleCount,
                  &HandleBuffer
                  );
    if (!EFI_ERROR (Status)) {
        for (Index = 0; Index < HandleCount; Index++) {
            Status = pBS->ConnectController (HandleBuffer[Index], NULL, NULL,TRUE);
        }
        pBS->FreePool (HandleBuffer);
    }

    return ;
}

VOID ConnectDevicePath(IN EFI_DEVICE_PATH_PROTOCOL *pPath)
{
    EFI_HANDLE Handle;
    EFI_STATUS Status;

    if (pPath == NULL) return;
    while (TRUE)
    {
        EFI_DEVICE_PATH_PROTOCOL *pLastPath=NULL, *pFirstNode = pPath;
        if (isEndNode(pPath))
        {
            if (pPath->SubType == END_ENTIRE_SUBTYPE) break;
            pPath++;
            continue;
        }
            while(TRUE){
                EFI_DEVICE_PATH_PROTOCOL *Dp;
                UINT8 SubType;

	        pPath = pFirstNode;

            //LocateDevicePath can not work with multi-instance device paths.
            //Prepare single instance device path and call LocateDevicePath
                Dp = DPGetEndNode(pPath);
	        SubType = Dp->SubType;
	        Dp->SubType=END_ENTIRE_SUBTYPE;
                Status = pBS->LocateDevicePath(&gEfiDevicePathProtocolGuid, &pPath, &Handle);
                Dp->SubType=SubType;
                if (EFI_ERROR(Status)) break;

                if (isEndNode(pPath))
                {
 		    //Last time let's do it recursively	
                    pBS->ConnectController(Handle,NULL,NULL,TRUE);	
		    break;
		}
		if (pPath==pLastPath) break;
		    pLastPath = pPath;
		    if (EFI_ERROR(pBS->ConnectController(Handle,NULL,pPath,FALSE))) break;
            }
            while (!isEndNode(pPath))
            pPath = NEXT_NODE(pPath);
	}
}

EFI_STATUS GetPciHandlesByClass(
    UINT8 Class, UINT8 SubClass, UINTN *NumberOfHandles, EFI_HANDLE **HandleBuffer
){
	EFI_STATUS Status;
	EFI_HANDLE *Handle;
	UINTN Number,i;

    if (!NumberOfHandles || !HandleBuffer) return EFI_INVALID_PARAMETER;
	//Get a list of all PCI devices
	Status = pBS->LocateHandleBuffer(
        ByProtocol,&gEfiPciIoProtocolGuid, NULL, &Number, &Handle
    );
    if (EFI_ERROR(Status)) return Status;
    *NumberOfHandles = 0;
    for(i=0; i<Number; i++)
    {
        EFI_PCI_IO_PROTOCOL *PciIo;
        UINT8 PciClass[4];
        Status=pBS->HandleProtocol(Handle[i],&gEfiPciIoProtocolGuid,&PciIo);
        if (EFI_ERROR(Status)) continue;
        Status=PciIo->Pci.Read(PciIo, EfiPciIoWidthUint32, PCI_REV_ID_OFFSET, 1, &PciClass);
        if( PciClass[3]==Class && PciClass[2]==SubClass)
            Handle[(*NumberOfHandles)++] = Handle[i];
	}
    if (*NumberOfHandles == 0){
        pBS->FreePool(Handle);
        return EFI_NOT_FOUND;
    }
    *HandleBuffer = Handle;
    return EFI_SUCCESS;
}

VOID ConnectPs2ConIn()
{
    EFI_STATUS Status;
    EFI_HANDLE *Handle;
    UINTN Number,i;

	//Get a list of all PCI to ISA Bridges
    Status = GetPciHandlesByClass(
        PCI_CL_BRIDGE, PCI_CL_BRIDGE_SCL_ISA, &Number, &Handle
    );
    if (EFI_ERROR(Status)) return;
    for(i=0; i<Number; i++)
    {
        EFI_DEVICE_PATH_PROTOCOL *Dp, *ChildDp;
        ACPI_HID_DEVICE_PATH Ps2Kbd = {
                {ACPI_DEVICE_PATH,ACPI_DP,sizeof(ACPI_HID_DEVICE_PATH)},
	         EISA_PNP_ID(0x303),0
		};
        ACPI_HID_DEVICE_PATH Ps2Mouse = {
                {ACPI_DEVICE_PATH,ACPI_DP,sizeof(ACPI_HID_DEVICE_PATH)},
                 EISA_PNP_ID(0xF03),0
        };
        Status=pBS->HandleProtocol(Handle[i],&gEfiDevicePathProtocolGuid,&Dp);
        if (EFI_ERROR(Status)) continue;
        pBS->ConnectController(Handle[i],NULL,NULL,FALSE);
        ChildDp=DPAddNode(Dp, &Ps2Kbd.Header);
        ConnectDevicePath(ChildDp);
        pBS->FreePool(ChildDp);
        ChildDp=DPAddNode(Dp, &Ps2Mouse.Header);
        ConnectDevicePath(ChildDp);
        pBS->FreePool(ChildDp);
        LpcHandle = Handle[i];
        LpcDevicePath = Dp;
	}
    pBS->FreePool(Handle);

}

VOID ConnectUsbConIn()
{
    EFI_STATUS Status;
    EFI_HANDLE *Handle;
    UINTN Number,i;
	//Get a list of all USB Controllers
    Status = GetPciHandlesByClass(
        PCI_CL_SER_BUS, PCI_CL_SER_BUS_SCL_USB, &Number, &Handle
    );
    if (EFI_ERROR(Status)) return;
    for(i=0; i<Number; i++)
    {
        pBS->ConnectController(Handle[i],NULL,NULL,TRUE);
    }
    pBS->FreePool(Handle);
}
//LEM_D20140715_CZ_DisableKBM End
 
/**
    Procedure:  UpdateProgressBarTo100Percent
    Description: Timer Event CallBack Function To Update Progress Bar
        
    @param[in] 
    
    @retval   
    
**/
VOID UpdateProgressBarTo100Percent()
{
    mPostMgr->DisplayProgress(AMI_PROGRESS_BOX_UPDATE,Title,Message,Legend,100,(VOID**)&ProgerssHandle,&OutKey);
}  
 
/**
    Procedure:  DisableInput
    Description: Disable PowerButton SMI and Keyboard function before Flash Boot Block
        
    @param[in] 
    
    @retval   
    
**/
VOID
DisableInput(
)
{
    UINT8   Data = 0;
    // Disable PWR Button SMI
    IoWrite16(PM_BASE_ADDRESS + 0x02, IoRead16(PM_BASE_ADDRESS + 0x02) & 0xFEDF);

    #if defined L_AMD_Platform && L_AMD_Platform==1
    // Disable PWR Button SMI
     Data = ReadSbSmiIo8(0xac);
     gLNVPowerState = Data & (BIT6+BIT7);
     Data &= ~(BIT06+BIT7); // Disable PBtn
     WriteSbSmiIo8 (0xac,Data); 
    #endif

//    OldTpl = pBS->RaiseTPL(TPL_HIGH_LEVEL);
}
 
/**
    Procedure:  EnableInput
    Description: Enable PowerButton SMI and Keyboard function 
        
    @param[in] 
    
    @retval   
    
**/
VOID
EnableInput(
)
{
    UINT8 Data=0;

    //Clear All PM  Statuses
    IoWrite16(PM_BASE_ADDRESS,IoRead16(PM_BASE_ADDRESS));
    // Re-ensable PWR Button SMI
    IoWrite16(PM_BASE_ADDRESS + 0x02, BIT05 + BIT08);

    #if defined L_AMD_Platform && L_AMD_Platform==1
    // Enable PWR Button SMI
     Data = ReadSbSmiIo8(0xac);
//     gPowerState = Data & (BIT6+BIT7);
     Data |= gLNVPowerState; // Enable PBtn
     WriteSbSmiIo8 (0xac,Data); 
    #endif


 //   pBS->RestoreTPL(OldTpl);
}
 
/**
    Procedure:  UpdateProgressBar
    Description: Timer Event CallBack Function To Update Progress Bar
        
    @param[in] EFI_EVENT Event, 
    @param[in] VOID *Context
    
    @retval   EFI_STATUS
    
**/
VOID UpdateProgressBar(
    IN EFI_EVENT Event, 
    IN VOID *Context
)
{
    Percent += 1;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "%d \n",Percent));

    if(Percent >= 100) return;
    
    mPostMgr->DisplayProgress(AMI_PROGRESS_BOX_UPDATE,Title,Message,Legend,Percent,(VOID**)&ProgerssHandle,&OutKey);
//LEM_D20140715_CZ_DisableKBM Start
#if defined(LNV_DISCONNECT_CONSOLE_IN) && (LNV_DISCONNECT_CONSOLE_IN == 1)
    DisConnectConsoleIn();
#endif
//LEM_D20140715_CZ_DisableKBM End
}
 
/**
    Procedure:  StartProgressBar
    Description: This Routine will start a progress Bar.
        
    @param[in][out]UINT32  EraseCommandTimeout
    
    @retval   EFI_STATUS
    
**/
EFI_STATUS
StartProgressBar(
	IN OUT UINT32  EraseCommandTimeout
)
{
    EFI_STATUS  Status = EFI_SUCCESS;

    Status = gBS->LocateProtocol(&gAmiPostManagerProtocolGuid, NULL, &mPostMgr);
    if(EFI_ERROR(Status))   return  Status;

    Percent = 0;

    ProgressBox = AMI_PROGRESS_BOX_INIT;
    Status = mPostMgr->DisplayProgress (ProgressBox,Title,Message,Legend,Percent,&ProgerssHandle,(AMI_POST_MGR_KEY*)&OutKey);

    Status = TimerCreateTimer( &gKeyTimer, UpdateProgressBar, NULL, TimerPeriodic, (EraseCommandTimeout/100)*TIMER_ONE_SECOND, EFI_TPL_CALLBACK );

//LEM_D20140715_CZ_DisableKBM Start
#if defined(LNV_DISCONNECT_CONSOLE_IN) && (LNV_DISCONNECT_CONSOLE_IN == 1)
    DisConnectConsoleIn();
#endif
//LEM_D20140715_CZ_DisableKBM End  
    return  Status;
}
 
/**
    Procedure:  DestroyProgressBar
    Description: This routine will destroy a progress bar.
        
    @param[in]
    
    @retval   EFI_STATUS
    
**/
VOID
DestroyProgressBar(
)
{
    EFI_STATUS  Status = EFI_SUCCESS;

    if(mPostMgr == NULL)    return  ;

    TimerStopTimer(gKeyTimer);
//LEM_D20140715_CZ_DisableKBM Start
#if defined(LNV_DISCONNECT_CONSOLE_IN) && (LNV_DISCONNECT_CONSOLE_IN == 1)
    ConnectConsoleIn();
#endif
    ConnectPs2ConIn();
    ConnectUsbConIn();
//LEM_D20140715_CZ_DisableKBM End
    ProgressBox = AMI_PROGRESS_BOX_CLOSE;
    Status = mPostMgr->DisplayProgress (ProgressBox,Title,Message,Legend,Percent,&ProgerssHandle,(AMI_POST_MGR_KEY*)&OutKey);
   
    return;
}
 
/**
    Procedure:  SendEraseUnitCommand
    Description: This routine will send the erase command to HDD.
        
    @param[in]UINT16    Index,
    @param[in]CHAR16    * Text,
    @param[in]UINT16    Control
    
    @retval   EFI_STATUS
    
**/
EFI_STATUS
SendEraseUnitCommand(
    IN UINT16    Index,
    IN CHAR16    * Text,
    IN UINT16    Control
)
{
	EFI_STATUS	Status = EFI_SUCCESS;
	UINT8       Buffer[32] = {0};
	UINT8		HddSerialNumber[HDD_SERIAL_NUMBER_LENGTH];
	VOID		*DataPtr = NULL;
	LEM_HDD_SECURITY_PROTOCOL *IDEPasswordSecurity = NULL;


	//Get HDD Serial number
	MemSet(HddSerialNumber , HDD_SERIAL_NUMBER_LENGTH, 0x00);	
	MemCpy(HddSerialNumber,(UINT8*)IdentifyData.Serial_Number_10,HDD_SERIAL_NUMBER_LENGTH);

	//unlock HDD password
    Status = _LenovoTseHdpEncode (Text, HDD_SETUP_PASSWORD_LENGTH * sizeof(CHAR16), HddSerialNumber);

    MemCpy(Buffer,(UINT8*)Text,32);
	
    Status = LemDiskRelatedPortocol->GetLemSecurityProtocolInterface((UINT8)Index, &IDEPasswordSecurity);
    if(EFI_ERROR(Status))   return  Status;

	//
	//Disable Power Button
	//
	DisableInput();

    // First try user password to unlock the Hdd password
    Status = IDEPasswordSecurity->SecurityEraseUnit(
                                (LEM_HDD_IDE_SECURITY_PROTOCOL *)IDEPasswordSecurity,
                                Control,
                                Buffer
                                );
    LEM_DEBUG (( DEBUG_VERBOSE , "  SecurityEraseUnit %r \n",Status));
    
	//
	//Enable Power Button
	//
//	EnableInput();
	
	return	Status;
}

EFI_STATUS
CalculateEraseTimeout(VOID)
{
	EFI_STATUS	Status = EFI_SUCCESS;
	UINT32  	EraseCommandTimeoutMax = 0;
	UINT16  	IdentifyDataEraseModeTimeoutValue = 0;
	//UINT16		Control =1;//Only master the master Password 
		
	if(IdentifyData.Major_Revision_80 & BIT10){// If supports ACS-3
	    
	    //Bit 5 of word 128 is a copy of Enhanced security erase supported
	    if(IdentifyData.Security_Status_128 & BIT5 ) {
		    IdentifyDataEraseModeTimeoutValue = (UINT32)IdentifyData.Time_Esecurity_Earse_90;
		    Control |= BIT1;
		    LEM_DEBUG (( DEBUG_VERBOSE , "  Enhanced \n"));
	    } else {
		    IdentifyDataEraseModeTimeoutValue = (UINT32)IdentifyData.Time_security_Earse_89;
		    LEM_DEBUG (( DEBUG_VERBOSE , "  Normal \n"));
	    }	    
	    
        // The definition of Identify Data Word 90 and Word 89 in ACS-3
        // Bit 15 is 1=Extended Time is reported in bits 14:0
        //        is 0=Time is reported in bits 7:0
        
        // ACS-3 Table A.40 & Table A.41
        // Table A.40 - Short format ENHANCED SECURITY ERASE TIME field
        // Value    Time
        // 0        Value not specified
        // 1..254   (Value*2) minutes
        // 255      >508 minutes
        //
        // Table A.41 - Extended format ENHANCED SECURITY ERASE TIME field
        // Value    Time
        // 0        Value not specified
        // 1..32766 (Value*2) minutes
        // 32767    >65532 minutes			    
        if(IdentifyDataEraseModeTimeoutValue & BIT15){
            EraseCommandTimeout = (UINT32)(IdentifyDataEraseModeTimeoutValue & 0x7FFF);
            EraseCommandTimeoutMax = 32766;
        } else {
            EraseCommandTimeout = (UINT32)(IdentifyDataEraseModeTimeoutValue & 0xFF);
            EraseCommandTimeoutMax = 254;
        }  
	}else{// Older ATA/ATAPI Spec
	    //Bit 5 of word 128 is a copy of Enhanced security erase supported
	    if(IdentifyData.Security_Status_128 & BIT5 ) {
		    EraseCommandTimeout = (UINT32)IdentifyData.Time_Esecurity_Earse_90;
		    Control |= BIT1;
		    LEM_DEBUG (( DEBUG_VERBOSE , "  Enhanced001 \n"));
	    } else {
		    EraseCommandTimeout = (UINT32)IdentifyData.Time_security_Earse_89;
		    LEM_DEBUG (( DEBUG_VERBOSE , "  Normal001 \n"));
	    }	  
	    EraseCommandTimeoutMax = 254;
	}

	if(EraseCommandTimeout == 0) return EFI_UNSUPPORTED;
	
	if(EraseCommandTimeout <= EraseCommandTimeoutMax) {
		EraseCommandTimeout = EraseCommandTimeout * 2 * 60; //in 1 second unit
		LEM_DEBUG (( DEBUG_VERBOSE , "[HDD] EraseCommandTimeout000:%lx \n",EraseCommandTimeout));
		EraseCommandTimeout = ((EraseCommandTimeout/100)+1)*100;
		LEM_DEBUG (( DEBUG_VERBOSE , "[HDD] EraseCommandTimeout:%lx \n",EraseCommandTimeout));
	}
	
	ERASE_COMMAND_TIMEOUT_MULTIPLY(EraseCommandTimeout)
	
	return	Status;
}

//support multiLang >>
/**
    Procedure:  GetHiiString
    Description:This function Reads a String from HII
        
    @param[in] EFI_HII_HANDLE HiiHandle,
    @param[in] STRING_REF Token,
    @param[in][out]UINTN *pDataSize
    @param[in][out]EFI_STRING *ppData
    
    @retval   EFI_STATUS
    
**/
static
EFI_STATUS GetHiiString(
    IN EFI_HII_HANDLE HiiHandle,
    IN STRING_REF Token,
    IN OUT UINTN *pDataSize, OUT EFI_STRING *ppData
)
{
    EFI_STATUS Status;
    
    if (!*ppData) *pDataSize=0;
    
    Status = HiiLibGetString(HiiHandle, Token, pDataSize, *ppData);
    if (!EFI_ERROR(Status)) return Status;
    //--- If size was too small free pool and try with right size, which was passed
    if (Status==EFI_BUFFER_TOO_SMALL)
    {
        if (*ppData) pBS->FreePool(*ppData);
        
        if (!(*ppData=Malloc(*pDataSize))) return EFI_OUT_OF_RESOURCES;
        
        Status = HiiLibGetString(HiiHandle, Token, pDataSize, *ppData);
    }
    
    return Status;
}
//support multiLang <<
 
/**
    Procedure:  HdpEraseUnitFormCallBack
    Description:Function to Override the Hdp EraseUnit Item CallBack Action
        
    @param[in]VOID *pControlData
    @param[in]UINT16 Key,
    @param[in]UINT8 Flags
    
    @retval   EFI_STATUS
    
**/
EFI_STATUS HdpEraseUnitFormCallBack(VOID *pControlData,UINT16 Key,UINT8 Flags)
{
	EFI_STATUS              Status = EFI_SUCCESS;
	UINTN                   offset;
	POPUP_PASSWORD_DATA     *PasswordData;
	CHAR16	                *Text1 = NULL,*Text2 = NULL;
	UINT16	                RevisionCode = 0;
	UINT8                   ReturnValue = 0;
	LEM_HDD_SECURITY_CONFIG_ALL   LemHddSecurityConfig;
	UINT8                   Temp8 = 0;
	BOOLEAN                 BreakHdpEraseForm = TRUE;
//support multiLang >>    
	EFI_STRING              EraseWarningTitle = NULL;
	EFI_STRING              EraseWarningMessage = NULL;
	UINTN                   StringSize = 0;
//support multiLang << 
	
	offset = (UINTN)&((POPUP_PASSWORD_DATA*)0)->ControlData;
	PasswordData = (POPUP_PASSWORD_DATA*)((UINTN)pControlData-offset);

	LEM_DEBUG (( DEBUG_VERBOSE, "[Derek]HdpEraseUnitFormCallBack key is %x\n",Key));
    if( Key < LENOVO_HDERS_PRINTED_SATA_DYNAMIC_00 || Key >= (LENOVO_HDERS_PRINTED_SATA_DYNAMIC_00 + SETUP_MAX_HDD_NUMBER) ) return EFI_UNSUPPORTED;
    Key = Key - LENOVO_HDERS_PRINTED_SATA_DYNAMIC_00;
    
    //Check if Break HdpEraseForm
    ReadSpecialVariable(&gLEMHddSecurityConfigVariableGuid,LEMHddSecurityConfigVarName, sizeof(LEM_HDD_SECURITY_CONFIG_ALL),&LemHddSecurityConfig);
    for(Temp8=0;Temp8<SETUP_MAX_HDD_NUMBER;Temp8++){
        if(LemHddSecurityConfig.Present[Temp8] == 1 &&
                LemHddSecurityConfig.Frozen[Temp8] == 0 &&
                LemHddSecurityConfig.Enabled[Temp8] == 1 &&
                LemHddSecurityConfig.Supported[Temp8] == 1){
            BreakHdpEraseForm = FALSE;
            break;
        }
    }
    if(BreakHdpEraseForm) return EFI_UNSUPPORTED;
    
//support multiLang >>    
    LEM_DEBUG (( DEBUG_VERBOSE , "  SetupStrID_WarnigTitle = %x\n",SetupStrID_WarnigTitle));
    LEM_DEBUG (( DEBUG_VERBOSE , "  SetupStrID_WarnigMessage =%x \n",SetupStrID_WarnigMessage));
    LEM_DEBUG (( DEBUG_VERBOSE , "  gHiiHandle = %x \n",gHiiHandle));
    
    if(gHiiHandle == NULL)return EFI_UNSUPPORTED;
    Status  = GetHiiString(gHiiHandle, SetupStrID_WarnigTitle , &StringSize, &EraseWarningTitle);
    if(EFI_ERROR(Status)) return Status;
    Title = (CHAR16*)EraseWarningTitle;
    
    StringSize = 0;
    Status  = GetHiiString(gHiiHandle, SetupStrID_WarnigMessage , &StringSize, &EraseWarningMessage);
    if(EFI_ERROR(Status)) return Status;
    Message = (CHAR16*)EraseWarningMessage;
//support multiLang <<
    
    
    //1. Check if is my wanted iteM

	
	//show warning message 
	if(LemPswSetupMessagebox(HDP_ERASE_UNIT_WARNING_MSGBOX) == MSGBOX_NO)   return  EFI_SUCCESS;
	//User want to erase hdd
	
	//
	//get revision code
	//
	if(LemDiskRelatedPortocol == NULL){
	    Status = pBS->LocateProtocol(&gEfiLEMDiskRelatedProtocolGuid,NULL, &LemDiskRelatedPortocol);
        if(EFI_ERROR(Status))  return Status; 
	}

    Status = LemDiskRelatedPortocol->GetLemDiskIdentifyData((UINT8)Key, &IdentifyData);        
    if(EFI_ERROR(Status))   return  Status;
    
    RevisionCode = IdentifyData.Master_Password_Rev_92;

    RevisionCode &= 0x3;  //revision code will record the password mode.
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[Derek]HdpEraseUnitFormCallBack RevisionCode is %x\n",RevisionCode));

    //
    //Get the user password
    //
// Loop_Get_Password:
Loop_Get_Password:

    if(RevisionCode == 0x2)
        Status = LemPswSetupPopupEdit(pControlData, SINGLE_HDP_ERASE_GET_MHDP,0, &Text1, &Text2 );
    if(RevisionCode == 0x1)
        Status = LemPswSetupPopupEdit(pControlData, SINGLE_HDP_ERASE_GET_UHDP,0, &Text1, &Text2 );

    if(EFI_ERROR(Status))   return  EFI_SUCCESS;
 
    //
    //Calculate Erase Timeout
    //
    Status = CalculateEraseTimeout();
    if(EFI_ERROR(Status))   return  EFI_UNSUPPORTED;
    //
    //Start the progress bar
    //
    Status = StartProgressBar(EraseCommandTimeout);
    if(EFI_ERROR(Status))   return  EFI_SUCCESS;
    //
    //Send the erase command ,only support user
    //
    Status = SendEraseUnitCommand(Key, Text1, Control);
    LEM_DEBUG (( DEBUG_VERBOSE , "[HDD] SendEraseUnitCommand:%r \n",Status));
    MemFreePointer( (VOID **)&Text1 );
    
    if(EFI_ERROR(Status)) {
        
        EnableInput();      //Enable the input function when error generated
        
        DestroyProgressBar();
        
        LemPswSetupMessagebox(SECURITY_ERASE_FAIL_MSGBOX);
        
        Count++;

        if(Count >= 3){
				//Record the error.
            LEMLogPswInvalidError();
                //halt system.
                LemErrorMessageHaltSystem(TRUE);
        }
        goto Loop_Get_Password;
    }

    //
    //wait
    //
    while(Percent < 100){};//while(Percent < EraseCommandTimeout){};

    UpdateProgressBarTo100Percent();
    pBS->Stall(1000*1000); //1s
    //
    //Enable PB
    //
    EnableInput();

    //
    //Destroy the progress bar
    //
    DestroyProgressBar();
	//
	//Do full reset
    //sync the ESC and Continue action
    //
	ReturnValue = LemPswSetupMessagebox(HDP_ERASE_UNIT_CONFIRM_MSGBOX);
	//Do clod reset..
	IoWrite8(0xcf9,0x0e);

	return EFI_SUCCESS;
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
