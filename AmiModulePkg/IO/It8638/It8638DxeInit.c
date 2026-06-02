//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
/** @file It8638DxeInit.c

  1. Port SIO DXE initial table and routine for GenericSio.c
  2. Define SIO BootScripTable table
**/
//----------------------------------------------------------------------
//Include Files
//----------------------------------------------------------------------
#include <Token.h>
#include <AmiDxeLib.h>
#include <AmiGenericSio.h>
#include <Library/AmiSioDxeLib.h>
#include <It8638InitLib.h>

/**
  This function will clear SIO resource.

  @param  Dev                   Pointer to SIO device private data structure.
**/
VOID It8638ClearDevResource(
    IN  SIO_DEV2    *Dev
)
{
    //Enter Configuration Mode
    IoWrite8(0x2E, 0x87);
    IoWrite8(0x2E, 0x01);
    IoWrite8(0x2E, 0x55);
#if (IT8638_CONFIG_INDEX == 0x2E)
    IoWrite8(0x2E, 0x55);
#else
    IoWrite8(0x2E, 0xAA);
#endif    
    //Select device
    IoWrite8(IT8638_CONFIG_INDEX, IT8638_LDN_SEL_REGISTER);
    IoWrite8(IT8638_CONFIG_DATA, Dev->DeviceInfo->Ldn);

    //Clear Base Address
    IoWrite8(IT8638_CONFIG_INDEX, IT8638_BASE1_HI_REGISTER);
    IoWrite8(IT8638_CONFIG_DATA, 0);
    IoWrite8(IT8638_CONFIG_INDEX, IT8638_BASE1_LO_REGISTER);
    IoWrite8(IT8638_CONFIG_DATA, 0);
    //Clear Interrupt
    IoWrite8(IT8638_CONFIG_INDEX, IT8638_IRQ1_REGISTER);
    IoWrite8(IT8638_CONFIG_DATA, 0);
    //Exit Configuration Mode
    IoWrite8(IT8638_CONFIG_INDEX, 0x02);
    IoWrite8(IT8638_CONFIG_DATA,  0x02);
    
    return;
}

/**
  This function will save registers into BootScript table when more than one Device or Bank in a table.

  @param  IndexReg              Register of LPC index port.
  @param  DataReg               Register of LPC data port.
  @param  SelectReg             Register to select LDN of SIO or bank of HW Monitor.
  @param  Table                 Pointer to initialize SIO_DEVICE_INIT_DATA table.
  @param  Count                 Count of SIO_DEVICE_INIT_DATA table.
  @param  SaveState             Pointer to EFI_S3_SAVE_STATE_PROTOCOL.
**/
static VOID SioLib_BootScriptSioS3SaveTableEx(
    UINT16         IndexReg,
    UINT16         DataReg,
    UINT8         SelectReg,
    SIO_DEVICE_INIT_DATA  *Table,
    UINT8         Count,
    EFI_S3_SAVE_STATE_PROTOCOL *SaveState
)
{
    UINT8       Index;
    UINT8       Value;
    UINT8       Reg;
    
    for (Index = 0;Index < Count;Index ++) {
        Reg = (UINT8)(Table[Index].Reg16 & 0xFF);
        //Select the Bank or LDN first,if it is Select register.
        if(Reg == SelectReg){
            //Select LDN/Bank number Register.
            IoWrite8(IndexReg, SelectReg);
            Value = (IoRead8(DataReg) & Table[Index].AndData8) | Table[Index].OrData8;
            //Write LDN/Bank number.
            IoWrite8(DataReg, Value); 
        }else{
            //Select register.
            IoWrite8(IndexReg, Reg);
            //Read actual data.
            Value = IoRead8(DataReg);
        }
        //Save register into boot script.
        SaveState->Write(SaveState, 0x00, EfiBootScriptWidthUint8, (UINT64)IndexReg, (UINTN)1, &Reg);
        SaveState->Write(SaveState, 0x00, EfiBootScriptWidthUint8, (UINT64)DataReg,  (UINTN)1, &Value);
    }
}

/**
  This function will call back in ready to boot phase to save registers into BootScript table.

  @param  Event                 Event whose notification function is being invoked.
  @param  Context               Pointer to the notification function's context.
**/
static VOID It8638GpioCallbackReadyToBoot(
    IN EFI_EVENT    Event,
    IN VOID         *Context
    
)
{
    EFI_STATUS         Status;

    EFI_S3_SAVE_STATE_PROTOCOL *BootScriptProtocol = NULL;
    EFI_GUID gSioEfiS3SaveStateProtocolGuid = EFI_S3_SAVE_STATE_PROTOCOL_GUID;
    SIO_DEVICE_INIT_DATA *SmmBootScriptInitTable;    
    UINT8                TableSize;
    
    Status = pBS->LocateProtocol(&gSioEfiS3SaveStateProtocolGuid, NULL, &BootScriptProtocol);
    if (EFI_ERROR(Status)) {
        return;
    }
    //1,AMI_TODO:enter configuration mode    
    SioLib_BootScriptIO(0x2E, 0x87, BootScriptProtocol);
    SioLib_BootScriptIO(0x2E, 0x01, BootScriptProtocol);
    SioLib_BootScriptIO(0x2E, 0x55, BootScriptProtocol);
#if (IT8638_CONFIG_INDEX == 0x2E)
    SioLib_BootScriptIO(0x2E, 0x55, BootScriptProtocol);
#else
    SioLib_BootScriptIO(0x2E, 0xAA, BootScriptProtocol);
#endif
    
    //2,AMI_TODO:select GPIO device
    SioLib_BootscriptLdnSel(IT8638_CONFIG_INDEX, IT8638_CONFIG_DATA, \
                            IT8638_LDN_SEL_REGISTER, IT8638_LDN_GPIO, BootScriptProtocol);

    //3,save table value
    GetSioInitData(&SmmBootScriptInitTable, &TableSize, SioDxeGpioInitAfterActivate);  
    //If only one device in DXE_GPIO_Init_Table_After_Active table.
    SioLib_BootScriptSioS3SaveTable(IT8638_CONFIG_INDEX, IT8638_CONFIG_DATA, \
                                    SmmBootScriptInitTable, TableSize, BootScriptProtocol);
/* 
    //If more than one device in DXE_GPIO_Init_Table_After_Active table.
    SioLib_BootScriptSioS3SaveTableEx(IT8638_CONFIG_INDEX, IT8638_CONFIG_DATA, IT8638_LDN_SEL_REGISTER, \
                                        SmmBootScriptInitTable,TableSize, BootScriptProtocol);
*/
    //4,AMI_TODO:exit configuration mode        
    SioLib_BootScriptIO(IT8638_CONFIG_INDEX, 0x02, BootScriptProtocol);
    SioLib_BootScriptIO(IT8638_CONFIG_DATA, 0x02, BootScriptProtocol);
    
    //
    //Kill the Event
    //
    pBS->CloseEvent(Event);
}

//----------------------------------------------------------------------
// global function declare ; these functions are used for other files.
//----------------------------------------------------------------------

/**
  This function provide COMs initial routine in GenericSio.c

  @param  This                      AMI board initial protocol.
  @param  Function                  AMI sdl SIO initial routine.
  @param  ParameterBlock            SIO component initial routine parameters block...

  @retval  EFI_SUCCESS              Initial step successfully.
  @retval  EFI_INVALID_PARAMETER    Not find the initial step.
**/
EFI_STATUS It8638ComInit(
    IN AMI_BOARD_INIT_PROTOCOL      *This,
    IN UINTN                        *Function,
    IN OUT VOID                     *ParameterBlock
)
{
    //Update Standard parameter block
    AMI_BOARD_INIT_PARAMETER_BLOCK  *Args = (AMI_BOARD_INIT_PARAMETER_BLOCK*)ParameterBlock;
    SIO_INIT_STEP                   InitStep = (SIO_INIT_STEP)Args->InitStep;
    AMI_SIO_PROTOCOL                *AmiSio = (AMI_SIO_PROTOCOL*)Args->Param1;
    EFI_PCI_IO_PROTOCOL             *PciIo = (EFI_PCI_IO_PROTOCOL*)Args->Param2;
    EFI_STATUS                      Status = EFI_SUCCESS;
    SIO_DEV2                        *Dev = (SIO_DEV2*)AmiSio;
    UINT8                           RegValue; //ComMode Register
    SIO_DEVICE_INIT_DATA            *It8638DxeComModeInitTable;
    UINT8                           TableSize;
    
    //Check if parameters passed are VALID and
    if(Args->Signature != AMI_SIO_PARAM_SIG) return EFI_INVALID_PARAMETER;

    switch (InitStep) {
    case isGetSetupData:
        //Clear Device Resource?
        if((!Dev->DeviceInfo->Implemented) || (!Dev->NvData.DevEnable)) {
            It8638ClearDevResource(Dev);
        }        
        break;

    case isPrsSelect:
        break;

    case isBeforeActivate:
        //Only decode UART1/UART2. More others UART port is decode in PEI
        //Attention! Remove the more COM ports to PEI decode.
        if(Dev->DeviceInfo->Uid < 0x02) {
            //Decode?
            if(Dev->DeviceInfo->Implemented && Dev->NvData.DevEnable) {
                AmiSioLibSetLpcDeviceDecoding(PciIo, Dev->VlData.DevBase1, Dev->DeviceInfo->Uid, Dev->DeviceInfo->Type);
            } else {
                AmiSioLibSetLpcDeviceDecoding(PciIo, 0, Dev->DeviceInfo->Uid, Dev->DeviceInfo->Type);
            }
        }
        
        GetSioInitData(&It8638DxeComModeInitTable, &TableSize, SioDxeComInitBeforeActivate);    
        //Program COM Clock Source Registers.
        if(It8638DxeComModeInitTable[Dev->DeviceInfo->Uid].AndData8 == 0xFF) {
            RegValue = It8638DxeComModeInitTable[Dev->DeviceInfo->Uid].OrData8;
            Status = EFI_SUCCESS;
        } else {
            Status = AmiSio->Access(AmiSio, FALSE, FALSE, (UINT8)It8638DxeComModeInitTable[Dev->DeviceInfo->Uid].Reg16, &RegValue);
            if(!EFI_ERROR(Status)) {
                RegValue &= It8638DxeComModeInitTable[Dev->DeviceInfo->Uid].AndData8;
                RegValue |= It8638DxeComModeInitTable[Dev->DeviceInfo->Uid].OrData8;
            }
        }
        if(!EFI_ERROR(Status))
            AmiSio->Access(AmiSio, TRUE, FALSE, (UINT8)It8638DxeComModeInitTable[Dev->DeviceInfo->Uid].Reg16, &RegValue);
        
        //Program Device to PCI IRQ share mode
        if((Dev->DeviceInfo->Flags & SIO_SHR_IRQ1) && Dev->ResOwner) {
            //Program ResOwner
            Status = AmiSio->Access((AMI_SIO_PROTOCOL *)Dev->ResOwner, FALSE, FALSE, 0xF0, &RegValue);
            if(!EFI_ERROR(Status)) {
                RegValue &= 0xFE;
                RegValue |= 0x01; //Bit0: 1: IRQ is sharing with other device                        
                AmiSio->Access((AMI_SIO_PROTOCOL *)Dev->ResOwner, TRUE, FALSE, 0xF0, &RegValue);
            }
            //Program Device
            Status = AmiSio->Access(AmiSio, FALSE, FALSE, 0xF0, &RegValue);
            if(!EFI_ERROR(Status)) {
                RegValue &= 0xFE;
                RegValue |= 0x01; //Bit0: 1: IRQ is sharing with other device
                AmiSio->Access(AmiSio, TRUE, FALSE, 0xF0, &RegValue);
            }

        }
        break;

    case isGetModeData:
        break;

    case isAfterActivate:
        break;

    case isAfterBootScript:
        break;

#if  AMI_SIO_MINOR_VERSION >= 6
    case isAfterSmmBootScript:
        break;
#endif
#if  AMI_SIO_MINOR_VERSION >= 10        
    case isNonStdLogicalDev:
        Dev->StdLogicDev = TRUE;
        break;
#endif          
    default:
        Status = EFI_INVALID_PARAMETER;
    }//switch
    return Status;
}

/**
  This function provide LPT initial routine in GenericSio.c

  @param  This                      AMI board initial protocol.
  @param  Function                  AMI sdl SIO initial routine.
  @param  ParameterBlock            SIO component initial routine parameters block...

  @retval  EFI_SUCCESS              Initial step successfully.
  @retval  EFI_INVALID_PARAMETER    Not find the initial step.
**/
#if IT8638_PARALLEL_PORT_PRESENT
EFI_STATUS It8638LptInit(
    IN AMI_BOARD_INIT_PROTOCOL      *This,
    IN UINTN                        *Function,
    IN OUT VOID                     *ParameterBlock
)
{
    //Update Standard parameter block
    AMI_BOARD_INIT_PARAMETER_BLOCK  *Args = (AMI_BOARD_INIT_PARAMETER_BLOCK*)ParameterBlock;
    SIO_INIT_STEP                   InitStep = (SIO_INIT_STEP)Args->InitStep;
    AMI_SIO_PROTOCOL                *AmiSio = (AMI_SIO_PROTOCOL*)Args->Param1;
    EFI_PCI_IO_PROTOCOL             *PciIo = (EFI_PCI_IO_PROTOCOL*)Args->Param2;
    EFI_STATUS                      Status = EFI_SUCCESS;
    SIO_DEV2                        *Dev = (SIO_DEV2*)AmiSio;
    UINT8                           RegValue; //LptMode Register
    
    //Check if parameters passed are VALID and
    if(Args->Signature != AMI_SIO_PARAM_SIG) return EFI_INVALID_PARAMETER;

    switch (InitStep) {
    case isGetSetupData:
        //Clear Device Resource?
        if((!Dev->DeviceInfo->Implemented) || (!Dev->NvData.DevEnable)) {
            It8638ClearDevResource(Dev);
        }
        break;

    case isPrsSelect:
        //depend on LPT Mode it may or may not use a DMA channel    
        if(Dev->NvData.DevMode & 0x02) { //4 mode
            if(ACPI_SUPPORT) {
                //if ACPI is Supported get _PRS for Extended Parallel Port from DSDT
                //last parameter is 0-based index in IT8638_DevLst[] table.
                Status = SioDxeLibGetPrsFromAml(Dev,"EPPR", 1);
            } else {
                //if ACPI is not supported use corresponded Function setting
                //"UseDma" parameter to TRUE for Extended Parallel Port
                Status = SioDxeLibSetLptPrs(Dev, TRUE);
            }
            //Change HID value in DXE phase for correct device path.
            Dev->EisaId.HID = 0x40141D0;
        } else {
            if(ACPI_SUPPORT) {
                //if ACPI is Supported get _PRS for Standard Parallel Port from DSDT
                //last parameter is 0-based index in IT8638_DevLst[] table.
                Status = SioDxeLibGetPrsFromAml(Dev,"LPPR", 1);
            } else {
                //if ACPI is not supported use corresponded Function setting
                //"UseDma" parameter to FALSE for Standard Parallel Port
                Status = SioDxeLibSetLptPrs(Dev, FALSE);
            }
        }
        ASSERT_EFI_ERROR(Status);
        break;

    case isBeforeActivate:
        //Decode?
        if(Dev->DeviceInfo->Implemented && Dev->NvData.DevEnable) {
            AmiSioLibSetLpcDeviceDecoding(PciIo, Dev->VlData.DevBase1, Dev->DeviceInfo->Uid, Dev->DeviceInfo->Type);
        } else {
            AmiSioLibSetLpcDeviceDecoding(PciIo, 0, Dev->DeviceInfo->Uid, Dev->DeviceInfo->Type);
        }
        //Program Device Mode register here(if NEEDED)use AmiSioProtocol
        //AMI_TODO: You can program device mode as follow:
        Status = AmiSio->Access(AmiSio, FALSE, FALSE, 0xF0, &RegValue);    //LPT Configuration Register, Read the Register value
        if(EFI_ERROR(Status))return Status;
        //Program LPT Mode register following SIO Specification instructions.
        //Set mode:Bit1-0 set = LPT mode
        //clear lowest 3 bits where LPT mode is:
        RegValue &= 0xFC;
        switch (Dev->NvData.DevMode) {
                case 0:    RegValue |= 0; //Standard Parallel Port mode(SPP)
                    break;
                case 1:    RegValue |= 1; //EPP Mode
                    break;
                case 2:    RegValue |= 2; //ECP Mode
                    break;
                case 3:    RegValue |= 3; //EPP mode & ECP mode
                    break;
            default: return EFI_INVALID_PARAMETER;
        }
        
        //Program back Device Mode register
        AmiSio->Access(AmiSio, TRUE, FALSE, 0xF0, &RegValue);
        break;

    case isGetModeData:        
        {
            //LPT Has 4 possible modes
            //Make sure Device Mode Strings are Static VAR!
            //Otherwise The string will gone after control flow leave this function
            static CHAR16 LptModeStr1[] = L"Standard Parallel Port mode(SPP)";
            static CHAR16 LptModeStr2[] = L"EPP Mode";
            static CHAR16 LptModeStr3[] = L"ECP Mode";
            static CHAR16 LptModeStr4[] = L"EPP mode & ECP mode";
            static CHAR16 LptModeHelp[] = L"Change Parallel Port mode. Some of the Modes required a DMA resource. After Mode changing, Reset the System to reflect actual device settings.";
        //---------------------------------------------------
            Dev->DevModeCnt = 4;
            //Make room for 4 LPT modes + Help String...
            Dev->DevModeStr = MallocZ(sizeof(CHAR16*) * (Dev->DevModeCnt + 1));
            if(Dev->DevModeStr == NULL) {
                Status = EFI_OUT_OF_RESOURCES;
                ASSERT_EFI_ERROR(Status);
                return Status;
            }

            Dev->DevModeStr[0] = &LptModeStr1[0];
            Dev->DevModeStr[1] = &LptModeStr2[0];
            Dev->DevModeStr[2] = &LptModeStr3[0];
            Dev->DevModeStr[3] = &LptModeStr4[0];
            Dev->DevModeStr[4] = &LptModeHelp[0];
        }
        
    break;

    case isAfterActivate:
        break;

    case isAfterBootScript:
        break;

#if  AMI_SIO_MINOR_VERSION >= 6
    case isAfterSmmBootScript:
        break;
#endif
#if  AMI_SIO_MINOR_VERSION >= 10        
    case isNonStdLogicalDev:
        Dev->StdLogicDev = TRUE;
        break;
#endif          
    default:
        Status=EFI_INVALID_PARAMETER;
    } //switch

    return Status;
}
#endif

/**
  This function provide KBC initial routine in GenericSio.c

  @param  This                      AMI board initial protocol.
  @param  Function                  AMI sdl SIO initial routine.
  @param  ParameterBlock            SIO component initial routine parameters block...

  @retval  EFI_SUCCESS              Initial step successfully.
  @retval  EFI_INVALID_PARAMETER    Not find the initial step.
**/
#if IT8638_KEYBOARD_PRESENT
EFI_STATUS It8638KbcInit(
    IN AMI_BOARD_INIT_PROTOCOL      *This,
    IN UINTN                        *Function,
    IN OUT VOID                     *ParameterBlock
)
{
    //Update Standard parameter block
    AMI_BOARD_INIT_PARAMETER_BLOCK  *Args = (AMI_BOARD_INIT_PARAMETER_BLOCK*)ParameterBlock;
    SIO_INIT_STEP                   InitStep = (SIO_INIT_STEP)Args->InitStep;
    AMI_SIO_PROTOCOL                *AmiSio = (AMI_SIO_PROTOCOL*)Args->Param1;
    EFI_PCI_IO_PROTOCOL             *PciIo = (EFI_PCI_IO_PROTOCOL*)Args->Param2;
    SIO_DEV2                        *Dev = (SIO_DEV2*)AmiSio;
    EFI_STATUS                      Status = EFI_SUCCESS;
    
    //Check if parameters passed are VALID and
    if(Args->Signature != AMI_SIO_PARAM_SIG) return EFI_INVALID_PARAMETER;

    switch (InitStep) {
    case isGetSetupData:
    case isPrsSelect:
    case isAfterActivate:
    case isAfterBootScript:
    case isGetModeData:
#if  AMI_SIO_MINOR_VERSION >= 6
    case isAfterSmmBootScript:
#endif
        break;
    case isBeforeActivate:
        //Decode
        AmiSioLibSetLpcDeviceDecoding(PciIo,Dev->VlData.DevBase1, Dev->DeviceInfo->Uid, Dev->DeviceInfo->Type);
        break;
#if  AMI_SIO_MINOR_VERSION >= 10        
    case isNonStdLogicalDev:
        Dev->StdLogicDev = TRUE;
        break;
#endif  
    default:
        Status = EFI_INVALID_PARAMETER;
    } //switch

    return Status;
}
#endif

/**
  This function provide HWM initial routine in GenericSio.c

  @param  This                      AMI board initial protocol.
  @param  Function                  AMI sdl SIO initial routine.
  @param  ParameterBlock            SIO component initial routine parameters block...

  @retval  EFI_SUCCESS              Initial step successfully.
  @retval  EFI_INVALID_PARAMETER    Not find the initial step.
**/
#if IT8638_HWM_PRESENT
EFI_STATUS It8638HwmInit(
    IN AMI_BOARD_INIT_PROTOCOL      *This,
    IN UINTN                        *Function,
    IN OUT VOID                     *ParameterBlock
)
{
    //Update Standard parameter block
    AMI_BOARD_INIT_PARAMETER_BLOCK  *Args = (AMI_BOARD_INIT_PARAMETER_BLOCK*)ParameterBlock;
    SIO_INIT_STEP                   InitStep = (SIO_INIT_STEP)Args->InitStep;
    AMI_SIO_PROTOCOL                *AmiSio = (AMI_SIO_PROTOCOL*)Args->Param1;
    EFI_PCI_IO_PROTOCOL             *PciIo = (EFI_PCI_IO_PROTOCOL*)Args->Param2;
    EFI_STATUS                      Status = EFI_SUCCESS;
    SIO_DEV2                        *Dev = (SIO_DEV2*)AmiSio;
    EFI_S3_SAVE_STATE_PROTOCOL      *BootScriptProtocol;
    UINT8                           BankRegister = 0x4E; //Need porting
    SIO_DEVICE_INIT_DATA            *DxeEnvInitTableBeforeActive;
    SIO_DEVICE_INIT_DATA            *DxeHwmInitTableAfterActive;
    UINT8                           TableSize;
    
    //Check if parameters passed are VALID and
    if(Args->Signature != AMI_SIO_PARAM_SIG) return EFI_INVALID_PARAMETER;

    switch (InitStep) {
    case isGetSetupData:
        break;

    case isPrsSelect:
    case isGetModeData:
        break;

    case isBeforeActivate:
        //HWM registers initial if needed.
        //OEM_TODO: You need to fill DXE_ENV_Init_Table_Before_Active[] first.
        GetSioInitData(&DxeEnvInitTableBeforeActive, &TableSize, SioDxeHwmInitBeforeActivate);
        ProgramIsaRegisterTable(IT8638_CONFIG_INDEX, IT8638_CONFIG_DATA,\
                                DxeEnvInitTableBeforeActive, TableSize);
        break;

    case isAfterActivate:
        //HWM registers initial if needed.
        //OEM_TODO: You need to fill DXE_HWM_Init_Table_After_Active[] first.
        GetSioInitData(&DxeHwmInitTableAfterActive, &TableSize, SioDxeHwmInitAfterActivate);
        ProgramIsaRegisterTable(IT8638_HWM_INDEX_PORT, IT8638_HWM_DATA_PORT,\
                                DxeHwmInitTableAfterActive, TableSize);
        break;

    case isAfterBootScript:
        //Restore HWM registers after Sx resume, if needed.
        //Below HWM read/write interface is LPC/ISA interface,
        //if other interface, please re-program it.
        //This, Width, Address, Count, Buffer
        BootScriptProtocol=(EFI_S3_SAVE_STATE_PROTOCOL*)Dev->Owner->SaveState;
        //If No Bank exist in HWM Config register.
        GetSioInitData(&DxeHwmInitTableAfterActive, &TableSize, SioDxeHwmInitAfterActivate);
        SioLib_BootScriptSioS3SaveTable(IT8638_HWM_INDEX_PORT, IT8638_HWM_DATA_PORT, \
                                        DxeHwmInitTableAfterActive, TableSize, BootScriptProtocol);
/*
        //If Bank exist in HWM Config register.
        SioLib_BootScriptSioS3SaveTableEx(IT8638_HWM_INDEX_PORT, IT8638_HWM_DATA_PORT, BankRegister, \
                                                DxeHwmInitTableAfterActive,TableSize, BootScriptProtocol);
*/
        break;
        
#if  AMI_SIO_MINOR_VERSION >= 6        
    case isAfterSmmBootScript:
        //Restore HWM registers after Sx resume, if needed.
        //Below HWM read/write interface is LPC/ISA interface,
        //if other interface, please re-program it.
        //This, Width, Address, Count, Buffer
        BootScriptProtocol=(EFI_S3_SMM_SAVE_STATE_PROTOCOL*)Args->Param3;
        //If No Bank exist in HWM Config register.
        GetSioInitData(&DxeHwmInitTableAfterActive, &TableSize, SioDxeHwmInitAfterActivate);
        SioLib_BootScriptSioS3SaveTable(IT8638_HWM_INDEX_PORT, IT8638_HWM_DATA_PORT, 
                                        DxeHwmInitTableAfterActive, TableSize, BootScriptProtocol);
/*
        //If Bank exist in HWM Config register.
        SioLib_BootScriptSioS3SaveTableEx(IT8638_HWM_INDEX_PORT, IT8638_HWM_DATA_PORT, BankRegister, \
                                                DXE_HWM_Init_Table_After_Active,TableSize, BootScriptProtocol);
*/                                      
        break;
#endif
#if  AMI_SIO_MINOR_VERSION >= 10        
    case isNonStdLogicalDev:
        Dev->StdLogicDev = TRUE;
        break;
#endif          
    default:
        Status = EFI_INVALID_PARAMETER;
    } //switch

    return Status;
}
#endif

/**
  This function provide GPIO initial routine in GenericSio.c

  @param  This                      AMI board initial protocol.
  @param  Function                  AMI sdl SIO initial routine.
  @param  ParameterBlock            SIO component initial routine parameters block...

  @retval  EFI_SUCCESS              Initial step successfully.
  @retval  EFI_INVALID_PARAMETER    Not find the initial step.
**/
EFI_STATUS It8638GpioInit(
    IN AMI_BOARD_INIT_PROTOCOL      *This,
    IN UINTN                        *Function,
    IN OUT VOID                     *ParameterBlock
)
{
    //Update Standard parameter block
    AMI_BOARD_INIT_PARAMETER_BLOCK  *Args = (AMI_BOARD_INIT_PARAMETER_BLOCK*)ParameterBlock;
    SIO_INIT_STEP                   InitStep = (SIO_INIT_STEP)Args->InitStep;
    AMI_SIO_PROTOCOL                *AmiSio = (AMI_SIO_PROTOCOL*)Args->Param1;
    EFI_PCI_IO_PROTOCOL             *PciIo = (EFI_PCI_IO_PROTOCOL*)Args->Param2;
    EFI_STATUS                      Status = EFI_SUCCESS;
#if  AMI_SIO_MINOR_VERSION < 6
    EFI_EVENT                       GpioReadytoBoot;
#else       
    EFI_S3_SAVE_STATE_PROTOCOL      *BootScriptProtocol = NULL;
#endif     
    SIO_DEVICE_INIT_DATA            *DxeGpioInitTableAfterActive;
    SIO_DEVICE_INIT_DATA            *SmmBootScriptInitTable = NULL;
    SIO_DEVICE_INIT_DATA            *DxeGpioInitTableBeforeActive;
    UINT8                           TableSize;
    SIO_DEV2                        *Dev = (SIO_DEV2*)AmiSio;

    //Check if parameters passed are VALID and
    if(Args->Signature != AMI_SIO_PARAM_SIG) return EFI_INVALID_PARAMETER;

    switch (InitStep) {
    case isGetSetupData:
        break;

    case isPrsSelect:
    case isGetModeData:
        break;

    case isBeforeActivate:
        //Initial GPIO register if you need.
        //OEM_TODO: You need to fill DXE_GPIO_Init_Table_Before_Active[] first.
        GetSioInitData(&DxeGpioInitTableBeforeActive, &TableSize, SioDxeGpioInitBeforeActivate);
        ProgramIsaRegisterTable(IT8638_CONFIG_INDEX, IT8638_CONFIG_DATA,\
                                DxeGpioInitTableBeforeActive, TableSize);
        break;

    case isAfterActivate:
        //Initial GPIO register if you need.
        //OEM_TODO: You need to fill DXE_GPIO_Init_Table_After_Active[] first.
        GetSioInitData(&DxeGpioInitTableAfterActive, &TableSize, SioDxeGpioInitAfterActivate);
        ProgramIsaRegisterTable(IT8638_CONFIG_INDEX, IT8638_CONFIG_DATA,\
                                DxeGpioInitTableAfterActive, TableSize);

#if  AMI_SIO_MINOR_VERSION < 6 
        //Create event for boot script
        //Because GPIO is not standard device which have no activate reg0x30,so create event to save registers
        CreateReadyToBootEvent(
                TPL_NOTIFY,
                It8638GpioCallbackReadyToBoot,
                NULL,
                &GpioReadytoBoot
        );        
#endif
        break;

    case isAfterBootScript:
        break;

#if AMI_SIO_MINOR_VERSION >= 6
    case isAfterSmmBootScript: 
        BootScriptProtocol=(EFI_S3_SMM_SAVE_STATE_PROTOCOL*)Args->Param3;
        GetSioInitData(&SmmBootScriptInitTable, &TableSize, SioDxeGpioInitAfterActivate);
        SioLib_BootScriptSioS3SaveTableEx(IT8638_CONFIG_INDEX, IT8638_CONFIG_DATA, IT8638_LDN_SEL_REGISTER, \
                                    SmmBootScriptInitTable, TableSize, BootScriptProtocol);
        //Here can write runtime register value to bootscript.
        break;
#endif
#if  AMI_SIO_MINOR_VERSION >= 10        
    case isNonStdLogicalDev:
        Dev->StdLogicDev = FALSE;
        break;
#endif          
    default:
        Status = EFI_INVALID_PARAMETER;
    } //switch

    return Status;
}

/**
  This function provide CIR initial routine in GenericSio.c

  @param  This                      AMI board initial protocol.
  @param  Function                  AMI sdl SIO initial routine.
  @param  ParameterBlock            SIO component initial routine parameters block...

  @retval  EFI_SUCCESS              Initial step successfully.
  @retval  EFI_INVALID_PARAMETER    Not find the initial step.
**/
#if IT8638_CIR_PORT_PRESENT
EFI_STATUS It8638CirInit(
    IN AMI_BOARD_INIT_PROTOCOL      *This,
    IN UINTN                        *Function,
    IN OUT VOID                     *ParameterBlock )
{
    //Update Standard parameter block
    AMI_BOARD_INIT_PARAMETER_BLOCK  *Args = (AMI_BOARD_INIT_PARAMETER_BLOCK*)ParameterBlock;
    SIO_INIT_STEP                   InitStep = (SIO_INIT_STEP)Args->InitStep;
    AMI_SIO_PROTOCOL                *AmiSio = (AMI_SIO_PROTOCOL*)Args->Param1;
    EFI_PCI_IO_PROTOCOL             *PciIo = (EFI_PCI_IO_PROTOCOL*)Args->Param2;
    SIO_DEV2                        *Dev = (SIO_DEV2*)AmiSio;
    EFI_STATUS                      Status = EFI_SUCCESS;
    
    //Check if parameters passed are VALID and
    if(Args->Signature != AMI_SIO_PARAM_SIG) return EFI_INVALID_PARAMETER;

    switch (InitStep) {
    case isGetSetupData:
        //Clear Device Resource?
        if((!Dev->DeviceInfo->Implemented) || (!Dev->NvData.DevEnable)) {
            It8638ClearDevResource(Dev);
        }
        break;

    case isPrsSelect:
        break;

    case isBeforeActivate:
        break;
    case isGetModeData:
        break;

    case isAfterActivate:
        break;

    case isAfterBootScript:
        break;

#if  AMI_SIO_MINOR_VERSION >= 6
    case isAfterSmmBootScript:
        break;
#endif 
#if  AMI_SIO_MINOR_VERSION >= 10        
    case isNonStdLogicalDev:
        Dev->StdLogicDev = TRUE;
        break;
#endif  
    default:
        Status = EFI_INVALID_PARAMETER;
    } //switch

    return Status;
}
#endif

/**
  This function provide SMFI initial routine in GenericSio.c

  @param  This                      AMI board initial protocol.
  @param  Function                  AMI sdl SIO initial routine.
  @param  ParameterBlock            SIO component initial routine parameters block...

  @retval  EFI_SUCCESS              Initial step successfully.
  @retval  EFI_INVALID_PARAMETER    Not find the initial step.
**/
#if IT8638_SMFI_PRESENT
EFI_STATUS It8638SmfiInit(
    IN AMI_BOARD_INIT_PROTOCOL      *This,
    IN UINTN                        *Function,
    IN OUT VOID                     *ParameterBlock )
{
    //Update Standard parameter block
    AMI_BOARD_INIT_PARAMETER_BLOCK  *Args = (AMI_BOARD_INIT_PARAMETER_BLOCK*)ParameterBlock;
    SIO_INIT_STEP                   InitStep = (SIO_INIT_STEP)Args->InitStep;
    AMI_SIO_PROTOCOL                *AmiSio = (AMI_SIO_PROTOCOL*)Args->Param1;
    EFI_PCI_IO_PROTOCOL             *PciIo = (EFI_PCI_IO_PROTOCOL*)Args->Param2;
    SIO_DEV2                        *Dev = (SIO_DEV2*)AmiSio;
    EFI_STATUS                      Status = EFI_SUCCESS;
    SIO_DEVICE_INIT_DATA            *DxeSmfiInitTableBeforeActive;
    UINT8                           TableSize;
    
    //Check if parameters passed are VALID and
    if(Args->Signature != AMI_SIO_PARAM_SIG) return EFI_INVALID_PARAMETER;

    switch (InitStep) {
    case isGetSetupData:
        //Clear Device Resource?
        if((!Dev->DeviceInfo->Implemented) || (!Dev->NvData.DevEnable)) {
            It8638ClearDevResource(Dev);
        }
        break;

    case isPrsSelect:
        break;

    case isBeforeActivate:
        //Initial Smfi register if you need.
        //OEM_TODO: You need to fill DXE_SMFI_Init_Table_Before_Active[] first.
        GetSioInitData(&DxeSmfiInitTableBeforeActive, &TableSize, SioDxeSmfiInitBeforeActivate);
        ProgramIsaRegisterTable(IT8638_CONFIG_INDEX, IT8638_CONFIG_DATA,\
                                DxeSmfiInitTableBeforeActive, TableSize);
        break;
    case isGetModeData:
        break;

    case isAfterActivate:
        break;

    case isAfterBootScript:
        break;

#if  AMI_SIO_MINOR_VERSION >= 6
    case isAfterSmmBootScript:
        break;
#endif 
#if  AMI_SIO_MINOR_VERSION >= 10        
    case isNonStdLogicalDev:
        Dev->StdLogicDev = TRUE;
        break;
#endif  
    default:
        Status = EFI_INVALID_PARAMETER;
    } //switch

    return Status;
}
#endif

/**
  This function provide BRAM initial routine in GenericSio.c

  @param  This                      AMI board initial protocol.
  @param  Function                  AMI sdl SIO initial routine.
  @param  ParameterBlock            SIO component initial routine parameters block...

  @retval  EFI_SUCCESS              Initial step successfully.
  @retval  EFI_INVALID_PARAMETER    Not find the initial step.
**/
#if IT8638_BRAM_PRESENT
EFI_STATUS It8638BramInit(
    IN AMI_BOARD_INIT_PROTOCOL      *This,
    IN UINTN                        *Function,
    IN OUT VOID                     *ParameterBlock )
{
    //Update Standard parameter block
    AMI_BOARD_INIT_PARAMETER_BLOCK  *Args = (AMI_BOARD_INIT_PARAMETER_BLOCK*)ParameterBlock;
    SIO_INIT_STEP                   InitStep = (SIO_INIT_STEP)Args->InitStep;
    AMI_SIO_PROTOCOL                *AmiSio = (AMI_SIO_PROTOCOL*)Args->Param1;
    EFI_PCI_IO_PROTOCOL             *PciIo = (EFI_PCI_IO_PROTOCOL*)Args->Param2;
    SIO_DEV2                        *Dev = (SIO_DEV2*)AmiSio;
    EFI_STATUS                      Status = EFI_SUCCESS;
    SIO_DEVICE_INIT_DATA            *DxeBramInitTableBeforeActive = NULL;
    UINT8                           TableSize;
    
    //Check if parameters passed are VALID and
    if(Args->Signature != AMI_SIO_PARAM_SIG) return EFI_INVALID_PARAMETER;

    switch (InitStep) {
    case isGetSetupData:
        //Clear Device Resource?
        if((!Dev->DeviceInfo->Implemented) || (!Dev->NvData.DevEnable)) {
            It8638ClearDevResource(Dev);
        }
        break;

    case isPrsSelect:
        break;

    case isBeforeActivate:
        //Initial Bram register if you need.
        //OEM_TODO: You need to fill DXE_BRAM_Init_Table_Before_Active[] first.
        GetSioInitData(&DxeBramInitTableBeforeActive, &TableSize, SioDxeBramInitBeforeActivate);
        ProgramIsaRegisterTable(IT8638_CONFIG_INDEX, IT8638_CONFIG_DATA,\
                                DxeBramInitTableBeforeActive, TableSize);
        break;
    case isGetModeData:
        break;

    case isAfterActivate:
        break;

    case isAfterBootScript:
        break;

#if  AMI_SIO_MINOR_VERSION >= 6
    case isAfterSmmBootScript:
        break;
#endif 
#if  AMI_SIO_MINOR_VERSION >= 10        
    case isNonStdLogicalDev:
        Dev->StdLogicDev = TRUE;
        break;
#endif  
    default:
        Status = EFI_INVALID_PARAMETER;
    } //switch

    return Status;
}
#endif

/**
  This function provide PMC1 initial routine in GenericSio.c

  @param  This                      AMI board initial protocol.
  @param  Function                  AMI sdl SIO initial routine.
  @param  ParameterBlock            SIO component initial routine parameters block...

  @retval  EFI_SUCCESS              Initial step successfully.
  @retval  EFI_INVALID_PARAMETER    Not find the initial step.
**/
#if IT8638_PMC1_PRESENT
EFI_STATUS It8638Pmc1Init(
    IN AMI_BOARD_INIT_PROTOCOL      *This,
    IN UINTN                        *Function,
    IN OUT VOID                     *ParameterBlock )
{
    //Update Standard parameter block
    AMI_BOARD_INIT_PARAMETER_BLOCK  *Args = (AMI_BOARD_INIT_PARAMETER_BLOCK*)ParameterBlock;
    SIO_INIT_STEP                   InitStep = (SIO_INIT_STEP)Args->InitStep;
    AMI_SIO_PROTOCOL                *AmiSio = (AMI_SIO_PROTOCOL*)Args->Param1;
    EFI_PCI_IO_PROTOCOL             *PciIo = (EFI_PCI_IO_PROTOCOL*)Args->Param2;
    SIO_DEV2                        *Dev = (SIO_DEV2*)AmiSio;
    EFI_STATUS                      Status = EFI_SUCCESS;
    
    //Check if parameters passed are VALID and
    if(Args->Signature != AMI_SIO_PARAM_SIG) return EFI_INVALID_PARAMETER;

    switch (InitStep) {
    case isGetSetupData:
        //Clear Device Resource?
        if((!Dev->DeviceInfo->Implemented) || (!Dev->NvData.DevEnable)) {
            It8638ClearDevResource(Dev);
        }
        break;

    case isPrsSelect:
        break;

    case isBeforeActivate:
        break;
    case isGetModeData:
        break;

    case isAfterActivate:
        break;

    case isAfterBootScript:
        break;

#if  AMI_SIO_MINOR_VERSION >= 6
    case isAfterSmmBootScript:
        break;
#endif 
#if  AMI_SIO_MINOR_VERSION >= 10        
    case isNonStdLogicalDev:
        Dev->StdLogicDev = TRUE;
        break;
#endif  
    default:
        Status = EFI_INVALID_PARAMETER;
    } //switch

    return Status;
}
#endif

/**
  This function provide PMC2 initial routine in GenericSio.c

  @param  This                      AMI board initial protocol.
  @param  Function                  AMI sdl SIO initial routine.
  @param  ParameterBlock            SIO component initial routine parameters block...

  @retval  EFI_SUCCESS              Initial step successfully.
  @retval  EFI_INVALID_PARAMETER    Not find the initial step.
**/
#if IT8638_PMC2_PRESENT
EFI_STATUS It8638Pmc2Init(
    IN AMI_BOARD_INIT_PROTOCOL      *This,
    IN UINTN                        *Function,
    IN OUT VOID                     *ParameterBlock )
{
    //Update Standard parameter block
    AMI_BOARD_INIT_PARAMETER_BLOCK  *Args = (AMI_BOARD_INIT_PARAMETER_BLOCK*)ParameterBlock;
    SIO_INIT_STEP                   InitStep = (SIO_INIT_STEP)Args->InitStep;
    AMI_SIO_PROTOCOL                *AmiSio = (AMI_SIO_PROTOCOL*)Args->Param1;
    EFI_PCI_IO_PROTOCOL             *PciIo = (EFI_PCI_IO_PROTOCOL*)Args->Param2;
    SIO_DEV2                        *Dev = (SIO_DEV2*)AmiSio;
    EFI_STATUS                      Status = EFI_SUCCESS;
    SIO_DEVICE_INIT_DATA            *DxePmc2InitTableBeforeActive = NULL;
    UINT8                           TableSize;
    
    //Check if parameters passed are VALID and
    if(Args->Signature != AMI_SIO_PARAM_SIG) return EFI_INVALID_PARAMETER;

    switch (InitStep) {
    case isGetSetupData:
        //Clear Device Resource?
        if((!Dev->DeviceInfo->Implemented) || (!Dev->NvData.DevEnable)) {
            It8638ClearDevResource(Dev);
        }
        break;

    case isPrsSelect:
        break;

    case isBeforeActivate:
        //Initial Pmc2 register if you need.
        //OEM_TODO: You need to fill DXE_PMC2_Init_Table_Before_Active[] first.
        GetSioInitData(&DxePmc2InitTableBeforeActive, &TableSize, SioDxePmc2InitBeforeActivate);
        ProgramIsaRegisterTable(IT8638_CONFIG_INDEX, IT8638_CONFIG_DATA,\
                                DxePmc2InitTableBeforeActive, TableSize);
        break;
    case isGetModeData:
        break;

    case isAfterActivate:
        break;

    case isAfterBootScript:
        break;

#if  AMI_SIO_MINOR_VERSION >= 6
    case isAfterSmmBootScript:
        break;
#endif 
#if  AMI_SIO_MINOR_VERSION >= 10        
    case isNonStdLogicalDev:
        Dev->StdLogicDev = TRUE;
        break;
#endif  
    default:
        Status = EFI_INVALID_PARAMETER;
    } //switch

    return Status;
}
#endif

/**
  This function provide SMBUS initial routine in GenericSio.c

  @param  This                      AMI board initial protocol.
  @param  Function                  AMI sdl SIO initial routine.
  @param  ParameterBlock            SIO component initial routine parameters block...

  @retval  EFI_SUCCESS              Initial step successfully.
  @retval  EFI_INVALID_PARAMETER    Not find the initial step.
**/
#if IT8638_SMBUS_PRESENT
EFI_STATUS It8638SmbusInit(
    IN AMI_BOARD_INIT_PROTOCOL      *This,
    IN UINTN                        *Function,
    IN OUT VOID                     *ParameterBlock )
{
    //Update Standard parameter block
    AMI_BOARD_INIT_PARAMETER_BLOCK  *Args = (AMI_BOARD_INIT_PARAMETER_BLOCK*)ParameterBlock;
    SIO_INIT_STEP                   InitStep = (SIO_INIT_STEP)Args->InitStep;
    AMI_SIO_PROTOCOL                *AmiSio = (AMI_SIO_PROTOCOL*)Args->Param1;
    EFI_PCI_IO_PROTOCOL             *PciIo = (EFI_PCI_IO_PROTOCOL*)Args->Param2;
    SIO_DEV2                        *Dev = (SIO_DEV2*)AmiSio;
    EFI_STATUS                      Status = EFI_SUCCESS;
    SIO_DEVICE_INIT_DATA            *DxeSmbusInitTableBeforeActive = NULL;
    UINT8                           TableSize;

    //Check if parameters passed are VALID and
    if(Args->Signature != AMI_SIO_PARAM_SIG) return EFI_INVALID_PARAMETER;

    switch (InitStep) {
    case isGetSetupData:
        //Clear Device Resource?
        if((!Dev->DeviceInfo->Implemented) || (!Dev->NvData.DevEnable)) {
            It8638ClearDevResource(Dev);
        }
        break;

    case isPrsSelect:
        break;

    case isBeforeActivate:
        //Initial Smbus register if you need.
        //OEM_TODO: You need to fill DXE_SMBUS_Init_Table_Before_Active[] first.
        GetSioInitData(&DxeSmbusInitTableBeforeActive, &TableSize, SioDxeSmbusInitBeforeActivate);
        ProgramIsaRegisterTable(IT8638_CONFIG_INDEX, IT8638_CONFIG_DATA,\
                                DxeSmbusInitTableBeforeActive, TableSize);
        break;
    case isGetModeData:
        break;

    case isAfterActivate:
        break;

    case isAfterBootScript:
        break;

#if  AMI_SIO_MINOR_VERSION >= 6
    case isAfterSmmBootScript:
        break;
#endif 
#if  AMI_SIO_MINOR_VERSION >= 10        
    case isNonStdLogicalDev:
        Dev->StdLogicDev = TRUE;
        break;
#endif  
    default:
        Status = EFI_INVALID_PARAMETER;
    } //switch

    return Status;
}
#endif
