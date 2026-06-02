//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

#include <Token.h>
#include <AmiDxeLib.h>
#include "OdometerMetrics.h"
#include <Protocol\LenovoOdometerMetricsProtocol.h>

//EIP592211 [USI][Lenovo-AIO][M90a-2] Check Odometer test fail >>++
#include <Library/TimerLib.h>
#include <Library/ManufactureLib.h>

//
// EC status register definitions
//
#define EC_OBF                          BIT0                    // Output buffer full
#define EC_IBF                          BIT1                    // Input buffer full

//
// EC command definitions
//
#define EC_READ_CMD                     0x80                    // EC read command
#define EC_WRITE_CMD                    0x81                    // EC write command

UINT8 EcObFullRead2()
{
    UINT8 count = 0;//,i;

    while(count < 400) //total 40ms
    {
        if (IoRead8(0x66) & EC_OBF) {
            return IoRead8(0x62);
        }
        count++;
        MicroSecondDelay(100);  //Delay 0.1ms
    }
    return IoRead8(0x62);
}

void EcIbFree2(void)
{
    UINT8 count = 0;//,i;
         
    while(count < 400) //total 40ms
    {
        if (!(IoRead8(0x66)& EC_IBF)){
            break;
        }
        count++;
        MicroSecondDelay(100);  //Delay 0.1ms
    }
}
void WriteEcData62(UINT8 bData)
{
    EcIbFree2();
    IoWrite8(0x62, bData); //0x62
}

void WriteEcCommand66 (IN UINT8 bCmd)
{
    EcIbFree2();
    IoWrite8(0x66, bCmd); //0x66
    EcIbFree2();
}
//EIP592211 [USI][Lenovo-AIO][M90a-2] Check Odometer test fail <<++
/**
    Resets all Odometer metrics that have reset capability
    
    @param This - EFI_LENOVO_ODOMETER_PROTOCOL interface

    @return EFI_STATUS
**/
EFI_STATUS
EFIAPI
OdometerResetMetrics(
    IN  EFI_LENOVO_ODOMETER_PROTOCOL    *This
)
{
    //CHECK08: Need Porting >>>
    //Thinkpad: Send odometer metrics reset command to EC by SMBUS.
    //SMB_PRTCL: Write Block
    //SMB_CMD: 0x20
    //SMB_DATA[0]: 0x4F
    //SMB_DATA[1]: 0x64
    //SMB_DATA[2]: 0x43
    //SMB_DATA[3]: 0x6C
    //SMB_DATA[4..7]: 0x00 = Reset Odometer information
    //CHECK08: Need Porting <<<
	//EIP592211 [USI][Lenovo-AIO][M90a-2] Check Odometer test fail >>++
    if(CheckMfgDone())
    {
        return EFI_NOT_FOUND;
    }
    else
    {
        WriteEcCommand66(0xAD);	//Reset command
        return EFI_SUCCESS;
    }
	//EIP592211 [USI][Lenovo-AIO][M90a-2] Check Odometer test fail <<++
}

EFI_STATUS 
InSmmFunction (
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS                        Status;
    EFI_HANDLE                        Handle = NULL;
    EFI_LENOVO_ODOMETER_PROTOCOL      *SmmOdometerProtocol = NULL;
    EFI_GUID                          SmmOdometerProtocolGuid = SMM_LENOVO_ODOMETER_PROTOCOL_GUID;
    
    InitAmiSmmLib( ImageHandle, SystemTable );
    Status = pSmst->SmmAllocatePool( 
                                    EfiRuntimeServicesData, 
                                    sizeof (EFI_LENOVO_ODOMETER_PROTOCOL),
                                    (VOID**)&SmmOdometerProtocol
                                    );
    if(EFI_ERROR(Status)){
        ASSERT_EFI_ERROR(Status);
        return Status;
    }
    // Install SMM protocol
    SmmOdometerProtocol->ResetMetrics = OdometerResetMetrics;
    
    Status = pSmst->SmmInstallProtocolInterface( &Handle,
                                                 &SmmOdometerProtocolGuid,
                                                 EFI_NATIVE_INTERFACE,
                                                 SmmOdometerProtocol );
    ASSERT_EFI_ERROR(Status);
    if(EFI_ERROR(Status)){
        return Status;
    }
    
    return EFI_SUCCESS;
}
//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:   InstallSmmServiceProtocol
//
// Description: 
//
// Input:
//
// Output:
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS
InstallSmOdometerResetProtocol(
        IN EFI_HANDLE       ImageHandle,
        IN EFI_SYSTEM_TABLE *SystemTable
)
{
    InitAmiLib(ImageHandle, SystemTable);
    return InitSmmHandler(ImageHandle, SystemTable, InSmmFunction, NULL);
}

