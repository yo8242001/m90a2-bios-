//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2010, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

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
#include "Include\Protocol\AMIPostMgr.h"
#include <Protocol\PciIo.h>
#include <Protocol\PciRootBridgeIo.h>
#include <protocol\BlockIo.h>
#include <Protocol\LEMSataPortOverrideProtocol.h>
#include <Protocol\LEMDiskRelatedProtocol.h>
//LEM_D20140715_CZ_DisableKBM Start
#include <Protocol\SimplePointer.h>
#include <Protocol\SimpleTextIn.h>
#include <Pci.h>
//LEM_D20140715_CZ_DisableKBM End
#include <LEMHddSecurity.h>
#include <Library\LEMPOSTErrorLib.h>

//#include "AmiModulePkg\Nvme\NvmeController.h"
//#include <Protocol\AmiNvmeController.h>
#include <LenovoModulePkg\Universal\LEMNvmeSecurity\NVMePasswordCheck\NVMePasswordCheck.h>
#include <LenovoModulePkg\Universal\LEMNvmeSecurity\NvmeSecuritySetup\NvmeSecuritySetup.h>
#include <Protocol\AmiHddSecurity.h>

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
UINT16                  NVMeControl = 1;//Only master the master Password
UINT16                  NVMeEraseTimeout = 0;
UINT8                   ProgressBox,Count;
static UINTN   	        Percent          = 0;
AMI_POST_MGR_KEY        OutKey;
CHAR16                  *WarningTitle = NULL;//support multiLang   = L"WARNING";
CHAR16                  *WarningMessage = NULL;//support multiLang = L"Security erase is in progress, please don't turn off the computer!";
static CHAR16           Legend[]         = L"";
VOID                    *ProgressHandle  = NULL;
static  EFI_EVENT       gKeyTimer        = NULL;
static  AMI_POST_MANAGER_PROTOCOL *mPostMgr = NULL;
//LEM_D20140715_CZ_DisableKBM Start
extern EFI_GUID         gEfiPciIoProtocolGuid;
static EFI_HANDLE       LpcHandle        = NULL;
static EFI_DEVICE_PATH_PROTOCOL *LpcDevicePath = NULL;
//LEM_D20140715_CZ_DisableKBM End
#if defined L_AMD_Platform && L_AMD_Platform==1
static UINT8            gLNVPowerState;
#endif
EFI_GUID                gLEMNvmeSecurityConfigVariableGuid = LEM_NVME_SECURITY_CONFIG_VAR_GUID;

static LEM_SATA_PORT_OVERRIDE2_PROTOCOL     *sLEMSataPortOverride2Protocol = NULL;
static LEM_DISK_RELATED2_PROTOCOL       *sLEMDiskRelated2Portocol = NULL;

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

static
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
        while(TRUE)
        {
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
            if (EFI_ERROR(pBS->ConnectController(Handle,NULL,pPath,FALSE))) 
                break;
       }
            while (!isEndNode(pPath))
            pPath = NEXT_NODE(pPath);
    }
}

static
EFI_STATUS GetPciHandlesByClass(
    UINT8 Class, 
    UINT8 SubClass, 
    UINTN *NumberOfHandles, 
    EFI_HANDLE **HandleBuffer
)
{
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

static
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

static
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
    Description:  Timer Event CallBack Function To Update Progress Bar 
    
    @param[in]  
    
    @retval  
**/
static
VOID UpdateProgressBarTo100Percent()
{
    mPostMgr->DisplayProgress(
            AMI_PROGRESS_BOX_UPDATE,
            WarningTitle,
            WarningMessage,
            Legend,
            100,
            (VOID**)&ProgressHandle,
            &OutKey
            );
}  
 
/**
    Procedure:  DisableInput
    Description:  Disable PowerButton SMI and Keyboard function before Flash Boot Block
    
    @param[in]  
    
    @retval  
**/
static
VOID
DisableInput()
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
    Description:  Enable PowerButton SMI and Keyboard function 
    
    @param[in]  
    
    @retval  
**/
static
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
    Procedure:  CalculateNVMeEraseTimeout
    Description:  This routine will Calculate NVMe erase timeout.
    
    @param[in]  UINT16                  Index
    
    @retval  EFI_STATUS
**/
EFI_STATUS
CalculateNVMeEraseTimeout(
        IN  UINT16                  Index
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    AMI_HDD_SECURITY_PROTOCOL       *HddSecurityProtocol = NULL;
    AMI_HDD_SECURITY_FLAGS          SecurityStatus;
    UINT32  Signature = 0;
    VOID    *SecReceiveBuffer = NULL;
    NVME_SECURITY_RECEIVE_BUFFER    *NVMeSecurityReceiveBuffer = NULL;
#if defined NvmeRstPassword_SUPPORT && NvmeRstPassword_SUPPORT
    NVME_RST_SECURITY_RECEIVE_BUFFER *NVMeRstSecurityReceiveBuffer = NULL;
#endif
    
    Status = sLEMDiskRelated2Portocol->GetNvmeSecurityProtocol((UINT8)Index, &HddSecurityProtocol);
    if(EFI_ERROR(Status)) return Status;
    Status = HddSecurityProtocol->ReturnSecurityStatus(HddSecurityProtocol, &SecurityStatus);
    if(EFI_ERROR(Status)) return Status;
    Status = sLEMDiskRelated2Portocol->GetNvmeSecReceiveBuffer((UINT8)Index, &Signature, &SecReceiveBuffer);
    LEM_DEBUG (( DEBUG_VERBOSE , "  GetNvmeSecReceiveBuffer %r Signature %x \n",Status,Signature));
    if(EFI_ERROR(Status)) return Status;
    
    //Bit 5 of SecurityStatus is a copy of Enhanced security erase supported
    if(SecurityStatus & BIT5 ) {
#if defined NvmeRstPassword_SUPPORT && NvmeRstPassword_SUPPORT
        if(Signature == RST_PWD_SIGNATURE)
        {
            LEM_DEBUG (( DEBUG_VERBOSE , "  NVMeErase Rst \n"));
            
            NVMeRstSecurityReceiveBuffer = SecReceiveBuffer;
            NVMeEraseTimeout = (UINT16)((NVMeRstSecurityReceiveBuffer->EnhancedSecEraseT >> 8) | \
                    (NVMeRstSecurityReceiveBuffer->EnhancedSecEraseT << 8));
        }
        else
#endif
        {
            LEM_DEBUG (( DEBUG_VERBOSE , "  NVMeErase \n"));
            NVMeSecurityReceiveBuffer = SecReceiveBuffer;
            NVMeEraseTimeout = (UINT16)((NVMeSecurityReceiveBuffer->EnhancedSecEraseT >> 8) | \
                    (NVMeSecurityReceiveBuffer->EnhancedSecEraseT << 8));
        }
        NVMeControl |= BIT1;
        LEM_DEBUG (( DEBUG_VERBOSE , "NVMeEraseTimeout enhanced = %x \n",NVMeEraseTimeout));
    } else {
#if defined NvmeRstPassword_SUPPORT && NvmeRstPassword_SUPPORT
        if(Signature == RST_PWD_SIGNATURE)
        {
            LEM_DEBUG (( DEBUG_VERBOSE , "  NVMeErase Rst \n"));
            
            NVMeRstSecurityReceiveBuffer = SecReceiveBuffer;
            NVMeEraseTimeout = (UINT16)((NVMeRstSecurityReceiveBuffer->SecEraseTime >> 8) | \
                    (NVMeRstSecurityReceiveBuffer->SecEraseTime << 8));
        }
        else
#endif
        {
            LEM_DEBUG (( DEBUG_VERBOSE , "  NVMeErase \n"));
            
            NVMeSecurityReceiveBuffer = SecReceiveBuffer;
            NVMeEraseTimeout = (UINT16)((NVMeSecurityReceiveBuffer->SecEraseTime >> 8) | \
                    (NVMeSecurityReceiveBuffer->SecEraseTime << 8));
        }
    }
    
    if(NVMeEraseTimeout <= 254) {
        NVMeEraseTimeout = NVMeEraseTimeout * 2 * 60; //Value * 2 Minutes. Time out values are 1s unit
        NVMeEraseTimeout = ((NVMeEraseTimeout/100)+1)*100;
    } else {
        NVMeEraseTimeout = 0;
    }
    
    ERASE_COMMAND_TIMEOUT_MULTIPLY(NVMeEraseTimeout)
    
    LEM_DEBUG (( DEBUG_VERBOSE , "NVMeEraseTimeout999 = %x \n",NVMeEraseTimeout));
    return  Status;
}
 
/**
    Procedure:  UpdateProgressBar
    Description:  Timer Event CallBack Function To Update Progress Bar
    
    @param[in]  EFI_EVENT Event, 
    @param[in]  VOID *Context
    
    @retval  EFI_STATUS
**/
static
VOID UpdateProgressBar(
    IN EFI_EVENT Event, 
    IN VOID *Context
)
{
    Percent += 1;

    if(Percent >= 100) return;

    mPostMgr->DisplayProgress(
            AMI_PROGRESS_BOX_UPDATE,
            WarningTitle,
            WarningMessage,
            Legend,
            Percent,
            (VOID**)&ProgressHandle,
            &OutKey
            );
//LEM_D20140715_CZ_DisableKBM Start
#if defined(LNV_DISCONNECT_CONSOLE_IN) && (LNV_DISCONNECT_CONSOLE_IN == 1)
    DisConnectConsoleIn();
#endif
//LEM_D20140715_CZ_DisableKBM End
}
 
/**
    Procedure:  StartProgressBar
    Description: This Routine will start a progress Bar.
    
    @param[in]UINT16   NVMeEraseTimeout
    
    @retval  EFI_STATUS
**/
static
EFI_STATUS
StartProgressBar(
        IN UINT16   NVMeEraseTimeout
)
{
    EFI_STATUS  Status = EFI_SUCCESS;

    Status = gBS->LocateProtocol(&gAmiPostManagerProtocolGuid, NULL, &mPostMgr);
    if(EFI_ERROR(Status))   return  Status;
    
    Percent = 0;
    
    ProgressBox = AMI_PROGRESS_BOX_INIT;
    Status = mPostMgr->DisplayProgress (
            ProgressBox,
            WarningTitle,
            WarningMessage,
            Legend,
            Percent,
            &ProgressHandle,
            (AMI_POST_MGR_KEY*)&OutKey
            );
    LEM_DEBUG (( DEBUG_VERBOSE , "(NVMeEraseTimeout/100)= %x \n",(NVMeEraseTimeout/100)));
    
    Status = TimerCreateTimer(
            &gKeyTimer, 
            UpdateProgressBar, 
            NULL, 
            TimerPeriodic, 
            (NVMeEraseTimeout/100)*TIMER_ONE_SECOND, 
            EFI_TPL_CALLBACK 
            );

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
    
    @retval  
**/
static
VOID
DestroyProgressBar(
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    
    if(mPostMgr == NULL) return;
    
    TimerStopTimer(gKeyTimer);
//LEM_D20140715_CZ_DisableKBM Start
#if defined(LNV_DISCONNECT_CONSOLE_IN) && (LNV_DISCONNECT_CONSOLE_IN == 1)
    ConnectConsoleIn();
#endif
    ConnectPs2ConIn();
    ConnectUsbConIn();
//LEM_D20140715_CZ_DisableKBM End
    ProgressBox = AMI_PROGRESS_BOX_CLOSE;
    Status = mPostMgr->DisplayProgress(
            ProgressBox,
            WarningTitle,
            WarningMessage,
            Legend,
            Percent,
            &ProgressHandle,
            (AMI_POST_MGR_KEY*)&OutKey
            );
   
    return;
}
 
/**
    Procedure:  SendEraseUnitCommand
    Description: This routine will send the erase command to HDD.
    
    @param[in]UINT16   Index,
    @param[in]CHAR16   * Text
    
    @retval  EFI_STATUS
**/
static
EFI_STATUS
SendEraseUnitCommand(
	IN UINT16       Index,
	IN CHAR16       *Text,
	IN CHAR16       NVMeControl
)
{
	EFI_STATUS  Status = EFI_SUCCESS;
	UINT8       Buffer[33]={0};
	UINT8       HddSerialNumber[HDD_SERIAL_NUMBER_LENGTH];
	VOID        *DataPtr = NULL;
	AMI_HDD_SECURITY_PROTOCOL       *HddSecurityProtocol = NULL;
	IDENTIFY_CONTROLLER_DATA        *IdentifyData = NULL;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "  SendEraseUnitCommand entry \n" ));
    
    Status = sLEMDiskRelated2Portocol->GetNvmeSecurityProtocol((UINT8)Index, &HddSecurityProtocol);
    LEM_DEBUG (( DEBUG_VERBOSE , "  GetNvmeSecurityProtocol %r \n",Status ));
    if(EFI_ERROR(Status)) return Status;
    Status = sLEMDiskRelated2Portocol->GetNvmeIdentifyData((UINT8)Index, &IdentifyData);
    LEM_DEBUG (( DEBUG_VERBOSE , "  GetNvmeIdentifyData %r \n",Status ));
    if(EFI_ERROR(Status)) return Status;
    
	//Get NVMe Serial number
	MemSet(HddSerialNumber , HDD_SERIAL_NUMBER_LENGTH, 0x00);	
	MemCpy(HddSerialNumber,(UINT8*)IdentifyData->SerialNumber,HDD_SERIAL_NUMBER_LENGTH);
	LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] NVMeSerialNumber = %s \n",HddSerialNumber));

	//Unlock NVMe password
	Status = _LenovoTseHdpEncode (Text, HDD_SETUP_PASSWORD_LENGTH * sizeof(CHAR16), HddSerialNumber);

	MemCpy(Buffer,(UINT8*)Text,32);

	//Disable Power Button
	DisableInput();

	LEM_DEBUG (( DEBUG_VERBOSE , "  proceed SecurityEraseUnit \n" ));
	// First try user password to unlock the Hdd password
	Status = HddSecurityProtocol->SecurityEraseUnit(
                                (AMI_HDD_SECURITY_PROTOCOL *)HddSecurityProtocol,
                                NVMeControl,
                                Buffer
                                );
	LEM_DEBUG (( DEBUG_VERBOSE , "  SecurityEraseUnit %r \n",Status));
	
	//Enable Power Button
//	EnableInput();
	
	return	Status;
}

//support multiLang >>
 
/**
    Procedure:  GetHiiString
    Description: This function Reads a String from HII
    
    @param[in]EFI_HII_HANDLE   HiiHandle - Efi Hii Handle
    @param[in]STRING_REF       Token     - String Token
    @param[in][out]UINTN        *pDataSize - Length of the StringBuffer
    @param [out]EFI_STRING      *ppData - The buffer to receive the characters in the string.
    
    @retval  EFI_STATUS - Depending on result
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
    Procedure:  NVMeEraseFormCallBack
    Description: Function to Override the Hdp EraseUnit Item CallBack Action
    
    @param VOID *pControlData,
    @param UINT16 Key,
    @param UINT8 Flags
    
    @retval  EFI_STATUS - Depending on result
**/
EFI_STATUS NVMeEraseFormCallBack(VOID *pControlData,UINT16 Key,UINT8 Flags)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    UINTN                   offset = 0;
    POPUP_PASSWORD_DATA     *PasswordData = NULL;
    CHAR16                  *Text1 = NULL,*Text2 = NULL;
    UINT16                  RevisionCode = 0;
    UINT8                   ReturnValue = 0,SysPwdInvalidError = 1;
    UINT8                   Temp8 = 0;
    BOOLEAN                 BreakHdpEraseForm = TRUE;
//support multiLang >>    
    EFI_STRING              EraseWarningTitle = NULL;
    EFI_STRING              EraseWarningMessage = NULL;
    UINTN                   StringSize = 0;
//support multiLang <<
    AMI_HDD_SECURITY_PROTOCOL       *HddSecurityProtocol = NULL;
    AMI_HDD_PASSWORD_FLAGS          IdePasswordFlags;
    //NVME_SECURITY_RECEIVE_BUFFER    *SecReceiveBuffer = NULL;
    
    
    offset = (UINTN)&((POPUP_PASSWORD_DATA*)0)->ControlData;
    PasswordData = (POPUP_PASSWORD_DATA*)((UINTN)pControlData-offset);

    //Check if it is my wanted item
    if(Key < LENOVO_NVME_ERASE_DYNAMIC_00 || Key >= (LENOVO_NVME_ERASE_DYNAMIC_00 + MAX_SUPPORTED_NVME_NUMBER))
    {
        return EFI_UNSUPPORTED;
    }
    Key -= LENOVO_NVME_ERASE_DYNAMIC_00;
    
    if(sLEMSataPortOverride2Protocol == NULL){
        Status = pBS->LocateProtocol(&gEfiLEMSataPortOverride2ProtocolGuid, NULL, &sLEMSataPortOverride2Protocol);
        if(EFI_ERROR(Status)) return Status;
    }
    if(sLEMDiskRelated2Portocol == NULL){
        Status = pBS->LocateProtocol(&gEfiLEMDiskRelated2ProtocolGuid, NULL, &sLEMDiskRelated2Portocol);
        if(EFI_ERROR(Status)) return Status;
    }
    
    Status = sLEMDiskRelated2Portocol->GetNvmeSecurityProtocol((UINT8)Key, &HddSecurityProtocol);
    if(EFI_ERROR(Status)) return Status;
    
    //Status = sLEMDiskRelated2Portocol->GetNvmeSecReceiveBuffer((UINT8)Key, &SecReceiveBuffer);
    //if(EFI_ERROR(Status)) return Status;
    
    Status = HddSecurityProtocol->ReturnIdePasswordFlags(HddSecurityProtocol, &IdePasswordFlags);
    if(EFI_ERROR(Status)) return Status;
//support multiLang >>
    if(gHiiHandle == NULL)return EFI_UNSUPPORTED;
    Status  = GetHiiString(gHiiHandle, SetupStrID_WarnigTitle , &StringSize, &EraseWarningTitle);
    if(EFI_ERROR(Status)) return Status;
    WarningTitle = (CHAR16*)EraseWarningTitle;
        
    StringSize = 0;
    Status  = GetHiiString(gHiiHandle, SetupStrID_WarnigMessage , &StringSize, &EraseWarningMessage);
    if(EFI_ERROR(Status)) return Status;
    WarningMessage = (CHAR16*)EraseWarningMessage;
//support multiLang <<
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] NVMeEraseFormCallBack key is %x \n",Key));
    //show warning message 
    if(LemPswSetupMessagebox(HDP_ERASE_UNIT_WARNING_MSGBOX) == MSGBOX_NO){
        return  EFI_SUCCESS;
    }
    
    //get revision code
    //RevisionCode will record the password mode
    //RevisionCode = (UINT16)((SecReceiveBuffer->MasterPwdIdentifier >> 8) | \
    //        (SecReceiveBuffer->MasterPwdIdentifier << 8));
    //RevisionCode &= 0x3;
    if(IdePasswordFlags & 0x00010000){
        RevisionCode = Rev92_USER_MASTER;
    }else if(IdePasswordFlags & 0x00020000){
        RevisionCode = Rev92_USER;
    }
    
    if(RevisionCode != 0x01 && RevisionCode != 0x02){
        return EFI_UNSUPPORTED;
    }
    LEM_DEBUG (( DEBUG_VERBOSE , "RevisionCode is %x \n",RevisionCode));
    
    // Get the user password
Loop_Get_Password:

    if(RevisionCode == 0x2)//Get administrator password
        Status = LemPswSetupPopupEdit(pControlData, SINGLE_HDP_ERASE_GET_MHDP,0, &Text1, &Text2 );
    if(RevisionCode == 0x1)//Get user password
        Status = LemPswSetupPopupEdit(pControlData, SINGLE_HDP_ERASE_GET_UHDP,0, &Text1, &Text2 );
    if(EFI_ERROR(Status))   return  EFI_SUCCESS;
    
    Status = CalculateNVMeEraseTimeout(Key);
    if(EFI_ERROR(Status))   return  EFI_UNSUPPORTED;
    //Start the progress bar
    LEM_DEBUG (( DEBUG_VERBOSE , "NVMeEraseTimeout856 = %x \n",NVMeEraseTimeout));
    Status = StartProgressBar(NVMeEraseTimeout);
    if(EFI_ERROR(Status))   return  EFI_SUCCESS;
    //send the erase command ,only support user
    LEM_DEBUG (( DEBUG_VERBOSE , "Control666 = %x \n",NVMeControl));
    Status = SendEraseUnitCommand(Key, Text1, NVMeControl);
    
    MemFreePointer( (VOID **)&Text1 );

    if(EFI_ERROR(Status)){
        EnableInput();      //Enable the input function when error generated
        DestroyProgressBar();
        LemPswSetupMessagebox(SECURITY_ERASE_FAIL_MSGBOX);
        Count++;

        if(Count >= 3){
			//Record the error.
            LEMLogPswInvalidError();
			//Halt system.
			LemErrorMessageHaltSystem(TRUE);
        }
        goto Loop_Get_Password;
        
    }else if(!EFI_ERROR(Status)){	
	    	    Percent = 100;
    	   }
    //wait until 100%
    while(Percent < 100){};

    UpdateProgressBarTo100Percent();
    //Delay 1 second
    pBS->Stall(1000000); 
    //Enable PowerButton SMI and Keyboard function
    EnableInput();
    //Destroy the progress bar
    DestroyProgressBar();
    //Do full reset
    //sync the ESC and Continue action
    ReturnValue = LemPswSetupMessagebox(HDP_ERASE_UNIT_CONFIRM_MSGBOX);
    //Do a clod reset.
    IoWrite8(0xCF9,0x0E);
    
    return EFI_SUCCESS;
}

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2010, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
