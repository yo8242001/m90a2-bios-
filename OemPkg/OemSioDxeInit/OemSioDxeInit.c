//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
/** @file OemSioDxeInit.c

  OEM Lib which links with SioDxeInit driver for replacing SIO InitRoutine
  to OEM customization(Setup, devices cable detection etc.,)
  
**/
//----------------------------------------------------------------------
//Include Files
//----------------------------------------------------------------------
#include <Token.h>
#include <AmiDxeLib.h>
#include <AmiGenericSio.h>
#include <Library/AmiSioDxeLib.h>
#include <Setup.h> 

extern EFI_STATUS It8638ComInit(
    IN AMI_BOARD_INIT_PROTOCOL      *This,
    IN UINTN                        *Function,
    IN OUT VOID                     *ParameterBlock
);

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
EFI_STATUS OemSioComInit(
    IN AMI_BOARD_INIT_PROTOCOL      *This,
    IN UINTN                        *Function,
    IN OUT VOID                     *ParameterBlock
)
{
    //Update Standard parameter block
    AMI_BOARD_INIT_PARAMETER_BLOCK  *Args = (AMI_BOARD_INIT_PARAMETER_BLOCK*)ParameterBlock;
    SIO_INIT_STEP                   InitStep = (SIO_INIT_STEP)Args->InitStep;
    AMI_SIO_PROTOCOL                *AmiSio = (AMI_SIO_PROTOCOL*)Args->Param1;
//    EFI_PCI_IO_PROTOCOL             *PciIo = (EFI_PCI_IO_PROTOCOL*)Args->Param2;
    EFI_STATUS                      Status = EFI_SUCCESS;
    SIO_DEV2                        *Dev = (SIO_DEV2*)AmiSio;
//    UINT8                           RegValue; //ComMode Register
//    SIO_DEVICE_INIT_DATA            *It8638DxeComModeInitTable;
//    UINT8                           TableSize;

    SETUP_DATA  SetupData;
    EFI_GUID    gSetupGuid = SETUP_GUID;
    UINTN       SetupSize = sizeof(SETUP_DATA);
    
    //Check if parameters passed are VALID and
    if(Args->Signature != AMI_SIO_PARAM_SIG) return EFI_INVALID_PARAMETER;
		
    if(InitStep == isGetSetupData) //Only handle isGetSetupData
    {                   
        Status = pRS->GetVariable( L"Setup", &gSetupGuid, NULL, &SetupSize, &SetupData );       
        if(Dev->DeviceInfo->Uid == 0x0) 
        {  //COMA,in UART1.ASL UID==0;                   
            if(SetupData.SerialPort[0] == 6 || SetupData.SeriaPortDetection[0] == 0){   //Disable or cable not connected
                Dev->NvData.DevEnable = 0;
            } else {                  //Enable in setup
                Dev->NvData.DevEnable = 1;
                Dev->NvData.DevPrsId = SetupData.SerialPort[0];
                Dev->NvData.DevMode = 0;
            }
        }
    }
    else
    {
		Status = It8638ComInit(This, Function, ParameterBlock);
    }
    

    return Status;
}

