//***********************************************************************
//*                                                                     *
//*                  Copyright (c) 1985-2020, AMI.                      *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

//----------------------------------------------------------------------------
// Include(s)
//----------------------------------------------------------------------------
#include <Efi.h>
#include <Token.h>
#include <AmiCspLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/EcrotOemPortingLib.h>
//EIP588437 [Lenovo][USI][M90a-2] EC Rot - Backup after BIOS capsule update >>++
#include <Library/DebugLib.h>
#include <Library/TimerLib.h>
//EIP588437 [Lenovo][USI][M90a-2] EC Rot - Backup after BIOS capsule update <<++

//----------------------------------------------------------------------------
// Constant, Macro and Type Definition(s)
//----------------------------------------------------------------------------
// Constant Definition(s)

// Macro Definition(s)
#if defined(ECROT_SAMPLE_CODE_SWITCH) && (ECROT_SAMPLE_CODE_SWITCH == 1)
#if defined(SELECT_EC_VENDOR) && (SELECT_EC_VENDOR == 0x0001)
#define SIO_CONFIG_INDEX        NCT6692D_CONFIG_INDEX
#define SIO_CONFIG_DATA         NCT6692D_CONFIG_DATA
#else
#define SIO_CONFIG_INDEX        0
#define SIO_CONFIG_DATA         0
#endif
#endif

#ifndef SELECT_EC_VENDOR
#define SELECT_EC_VENDOR 0x0000
#endif

#ifndef EC_SUPPORT_ECROT
#define EC_SUPPORT_ECROT 0x0
#endif

// Type Definition(s)

// Function Prototype(s)

//----------------------------------------------------------------------------
// Variable and External Declaration(s)
//----------------------------------------------------------------------------
// Variable Declaration(s)

// GUID Definition(s)

// PPI Definition(s)

// Function Definition(s)


/**
  Check EC chipset vendor
 
  @retval UINT16 Return EC Vendor.
**/ 
UINT16 CheckEcVendorId(VOID) {
    //Please modify SELECT_EC_VENDOR token in LenovoSelfhealingEcRoT.sdl
    return SELECT_EC_VENDOR;
}

/**
  Check if EC supports EC ROT function

  @param VOID
  
  @retval TRUE  Supported
  @retval FALSE Not Supported
**/
BOOLEAN CheckSupportEcModel (VOID) {
    //Please modify EC_SUPPORT_ECROT token in LenovoSelfhealingEcRoT.sdl
    return EC_SUPPORT_ECROT;
}

#if defined(ECROT_SAMPLE_CODE_SWITCH) && (ECROT_SAMPLE_CODE_SWITCH==1)

/**
  Enter and Exit the Numuton SIO config mode.

  @param  ENTERCFG            TRUE is enter, FALSE is exit
**/
static void SioConfigMode(BOOLEAN ENTERCFG)
{
    if(ENTERCFG)
    {
        IoWrite8(SIO_CONFIG_INDEX, 0x87);
        IoWrite8(SIO_CONFIG_INDEX, 0x87);
    }
    else
    {
        IoWrite8(SIO_CONFIG_INDEX, 0xAA);
    }
}

/**
  Get the Message Channel Base Address.

**/
//EIP587583 [Lenovo][USI][M90a-2] EC Rot - BIOS issue recovery command to EC >>++
UINT32
NuvEcWindow2Address()
{
    UINT8   SHAW0Address  = 0x00;
    UINT8   SHAW1Address  = 0x00;
    UINT8   SHAW2Address  = 0x0b;
    UINT8   SHAW3Address  = 0xfe;
    UINT32  TempSHM1Address   = 0;
    
    SioConfigMode(TRUE);
    IoWrite8(0x2e, 0x07);
    IoWrite8(0x2f, 0x0f);
    //Shared Access Window 2 BaseAddress:

    IoWrite8(SIO_CONFIG_INDEX, 0xf8);
    SHAW0Address=IoRead8(SIO_CONFIG_DATA);
    IoWrite8(SIO_CONFIG_INDEX, 0xf9);
    SHAW1Address=IoRead8(SIO_CONFIG_DATA);
    IoWrite8(SIO_CONFIG_INDEX, 0xfa);
    SHAW2Address=IoRead8(SIO_CONFIG_DATA);
    IoWrite8(SIO_CONFIG_INDEX, 0xfb);
    SHAW3Address=IoRead8(SIO_CONFIG_DATA);

    SioConfigMode(FALSE);

    //calculate the ReportChannel Baseaddress
    TempSHM1Address = SHAW0Address| (SHAW1Address<<8)| (SHAW2Address<<16)| (SHAW3Address<<24);
    return TempSHM1Address;
    
}
//EIP587583 [Lenovo][USI][M90a-2] EC Rot - BIOS issue recovery command to EC <<++

/**
  Get the Message Channel Base Address.

**/
UINT32
NuvEcWindow1Address()
{
//EIP587583 [Lenovo][USI][M90a-2] EC Rot - BIOS issue recovery command to EC >>++
    UINT8   SHAW0Address  = 0x00;
    UINT8   SHAW1Address  = 0x00;
    UINT8   SHAW2Address  = 0x0b;
    UINT8   SHAW3Address  = 0xfe;
    UINT32  TempSHM1Address   = 0;
//EIP587583 [Lenovo][USI][M90a-2] EC Rot - BIOS issue recovery command to EC <<++
    
    SioConfigMode(TRUE);
    IoWrite8(0x2e, 0x07);
    IoWrite8(0x2f, 0x0f);
    //Shared Access Window 1 BaseAddress:0xf4-0xf7
    IoWrite8(SIO_CONFIG_INDEX, 0xf4);
    SHAW0Address=IoRead8(SIO_CONFIG_DATA);
    IoWrite8(SIO_CONFIG_INDEX, 0xf5);
    SHAW1Address=IoRead8(SIO_CONFIG_DATA);
    IoWrite8(SIO_CONFIG_INDEX, 0xf6);
    SHAW2Address=IoRead8(SIO_CONFIG_DATA);
    IoWrite8(SIO_CONFIG_INDEX, 0xf7);
    SHAW3Address=IoRead8(SIO_CONFIG_DATA);
    SioConfigMode(FALSE);

    //calculate the ReportChannel Baseaddress
    TempSHM1Address = SHAW0Address| (SHAW1Address<<8)| (SHAW2Address<<16)| (SHAW3Address<<24);
    return TempSHM1Address;
    
}

UINT8
IteGetEcValue8 (
    UINT8 Offset
)
{
    IoWrite8(0x66,0x50);
    IoWrite8(0x62,Offset);
    return IoRead8(0x62);
}

VOID
IteSetEcValue8 (
    UINT8 Offset,
    UINT8 Value
) 
{
    IoWrite8(0x66,0x51);
    IoWrite8(0x62,Offset);
    IoWrite8(0x62,Value);
    return;
}

UINT8
IteSendCommandToEc(
    UINT8       CmdType,
    UINT8       CmdOpration,
    BOOLEAN     LoadSave
) 
{
    IteSetEcValue8(0x00,CmdOpration);
    IteSetEcValue8(0xEC,0x11);
    IteSetEcValue8(0xED,CmdType);
    
    IteSetEcValue8(0xEF,(LoadSave)?0x80:0x40);
    
    return IteGetEcValue8(0xF1);
}

UINT8
IteEcCommunicationChl (
    IN OUT EC_WIN1_MESSAGE_REQUEST_ZONE  *RequestData
)
{
    UINT8       Index = 0;
    UINT8       *p = NULL;
    UINT8       ErrorCode = 0;
    
    p = (UINT8 *)RequestData;
    for(Index = 0; Index < 0xF0; Index++) {
        IteSetEcValue8(Index,*p++);
    }
    ErrorCode = IteGetEcValue8(0xF1);
    if(ErrorCode == 0x0) {
        for(Index = 0; Index < 0xF0; Index++) {
            *p++ = IteGetEcValue8(Index);
        }
    }
    return ErrorCode;
}

UINT8
NuvEcWindows1MesChl (
    IN OUT EC_WIN1_MESSAGE_REQUEST_ZONE  *RequestData
)
{
    UINT32                      SHMAddress  = 0xffffffff;
    UINT32                      Index = 0;
    UINT16                      DelayCount = 0;
    UINT8                       ErrorCodeSet = 0xFF;
    UINT8                       FirstCsemId = 0;
    UINT8                       CsemId = 0;
    UINT8                       *p = NULL;
    
    SHMAddress = NuvEcWindow1Address();
    
    p = (UINT8 *)RequestData;
    FirstCsemId = MmioRead8(SHMAddress+0xF0);
    for(Index = 0; Index < 0xEC; Index++) {
        MmioWrite8(SHMAddress+Index,*p++);
    }
    MmioWrite8(SHMAddress+0XEC,(RequestData)->Control.ModuleNum);
    MmioWrite8(SHMAddress+0XED,(RequestData)->Control.CType);
    MmioWrite8(SHMAddress+0XEF,(RequestData)->Control.LoadOrSave);
    
    FirstCsemId = MmioRead8(SHMAddress+0xF0);
    do {
        CountTime(500, PM_BASE_ADDRESS);
        CsemId = MmioRead8(SHMAddress+0xF0);
        DelayCount++;
    } while((DelayCount<6000)&&(CsemId == FirstCsemId));//max 3s time out
    
    ErrorCodeSet = MmioRead8(SHMAddress+0xF1);
    if(ErrorCodeSet == 0x0) {
        p = (UINT8 *)(RequestData->Data) + 0x8;
        for(Index = 0; Index < MAX_WINDOWS1_RW_SIZE; Index++) {
            *p = MmioRead8(SHMAddress + 0x8 + Index);
            p++;
        }
    }
    
    MmioWrite8(SHMAddress+0xEC,0x0);
    MmioWrite8(SHMAddress+0xED,0x0);
    MmioWrite8(SHMAddress+0xEF,0x0);
    
    return ErrorCodeSet;
}

//EIP587583 [Lenovo][USI][M90a-2] EC Rot - BIOS issue recovery command to EC >>++
UINT8
NuvEcWindows2MesChl (
    IN OUT EC_WIN2_MESSAGE_REQUEST_ZONE  *RequestData,
    IN BOOLEAN                           ReadBackDataFlag
)
{
    UINT8                       ReturnedStatus = 0;
    UINT32                      SHMAddress  = 0xffffffff;
    UINT32                      Index = 0;
    UINT16                      DelayCount = 0;
    UINT8                       ErrorCodeSet = 0x0;
    UINT8                       FirstCsemId = 0;
    UINT8                       CsemId = 0;
    UINT64                      *p = NULL;
    
    SHMAddress = NuvEcWindow2Address();
    p = (UINT64 *)RequestData->Data;
    for(Index = 0; Index < 0x208; Index += sizeof(UINT64)) {
        MmioWrite64(SHMAddress + OFFSET_OF(EC_WIN2_MESSAGE_REQUEST_ZONE, Data) + Index,*p++);
    }
    MmioWrite8(SHMAddress+0x01,(RequestData)->Control.ModuleNum);
    MmioWrite8(SHMAddress+0x02,(RequestData)->Control.CType);
    MmioWrite8(SHMAddress+0x04,(RequestData)->Control.LoadOrSave);
    
    FirstCsemId = MmioRead8(SHMAddress+0x08);
    do {
        CountTime(50, PM_BASE_ADDRESS);
        CsemId = MmioRead8(SHMAddress+0x08);
        DelayCount++;
    } while((DelayCount<60000)&&(CsemId == FirstCsemId));//max 3s time out
    
    ErrorCodeSet = MmioRead8(SHMAddress+0x09);
    if(ErrorCodeSet == 0x0) {
        if(ReadBackDataFlag) {
            p = (UINT64 *)((RequestData->Data) + 0x8);
            for(Index = 0; Index < MAX_WINDOWS2_RW_SIZE; Index += sizeof(UINT64)) {
                *p = MmioRead64(SHMAddress + 8 + OFFSET_OF(EC_WIN2_MESSAGE_REQUEST_ZONE,Data) + Index);
                p++;
            }
        }
    }
    MmioWrite8(SHMAddress+0x01,0x0);
    MmioWrite8(SHMAddress+0x02,0x0);
    MmioWrite8(SHMAddress+0x04,0x0);
    
    return ErrorCodeSet;
}
//EIP587583 [Lenovo][USI][M90a-2] EC Rot - BIOS issue recovery command to EC <<++

#else
//EIP588437 [Lenovo][USI][M90a-2] EC Rot - Backup after BIOS capsule update >>++
UINT8
IteGetEcValue8 (
    UINT8 Offset
)
{
    UINT64                BaseAddress;

    BaseAddress = 0xFE0B0C00;
    return MmioRead8((UINTN) BaseAddress + Offset);
}

VOID
IteSetEcValue8 (
    UINT8 Offset,
    UINT8 Value
) 
{
    UINT64                BaseAddress;

    BaseAddress = 0xFE0B0C00;
    MmioWrite8((UINTN) BaseAddress + Offset, Value);
    return;
}
//EIP588437 [Lenovo][USI][M90a-2] EC Rot - Backup after BIOS capsule update <<++

UINT8
IteSendCommandToEc(
    UINT8       CmdType,
    UINT8       CmdOpration,
    BOOLEAN     LoadSave
) 
{    
//EIP588437 [Lenovo][USI][M90a-2] EC Rot - Backup after BIOS capsule update >>++
    UINT8       ErrorCode = 0;
    UINT8       FirstCsemId = 0;
    UINT8       CsemId = 0;
    UINT16      DelayCount = 0;
    
    //IoWrite8(0x66,0x54);
    IteSetEcValue8(0x00,CmdOpration);
    IteSetEcValue8(0xEC,0x11);
    IteSetEcValue8(0xED,CmdType);
    
    IteSetEcValue8(0xEF,(LoadSave)?0x80:0x40);
    
    //Read 0xEF for check EC ready
    FirstCsemId = IteGetEcValue8(0xEF);
	//EIP587583 [Lenovo][USI][M90a-2] EC Rot - BIOS issue recovery command to EC >>++
    if (0x03 == CmdType){
        do {
            MicroSecondDelay(500);  //Delay 0.5ms
            CsemId = IteGetEcValue8(0xEF);
            DelayCount++;
        } while((DelayCount<2000*60*5)&&(CsemId == FirstCsemId));//max 5 min time out           
    }else{
        do {
            MicroSecondDelay(500);  //Delay 0.5ms
            CsemId = IteGetEcValue8(0xEF);
            DelayCount++;
        } while((DelayCount<600)&&(CsemId == FirstCsemId));//max 300 ms time out            
    }
	//EIP587583 [Lenovo][USI][M90a-2] EC Rot - BIOS issue recovery command to EC <<++
    
    ErrorCode = IteGetEcValue8(0xF1);
    
    return ErrorCode;
    //return 0;
//EIP588437 [Lenovo][USI][M90a-2] EC Rot - Backup after BIOS capsule update <<++
}

UINT8
IteEcCommunicationChl (
    IN OUT EC_WIN1_MESSAGE_REQUEST_ZONE  *RequestData
)
{
//EIP588437 [Lenovo][USI][M90a-2] EC Rot - Backup after BIOS capsule update >>++
    UINT8       Index = 0;
    UINT8       *p = NULL;
    UINT8       ErrorCode = 0;
    UINT8       CsemId = 0;
    UINT16      DelayCount = 0;
    
    p = (UINT8 *)RequestData;
	//IP587583 [Lenovo][USI][M90a-2] EC Rot - BIOS issue recovery command to EC >>++
    //for(Index = 0; Index < 0xF0; Index++) {
    for(Index = 0; Index < 0x88; Index++) {
        /*if(Index < 0x08 || Index > 0xEB) {
            DebugPrint((UINTN)-1,"ID %x Data %x\t",Index,*p);            
        }*/
        IteSetEcValue8(Index,*p);
        *p++;
    }
    IteSetEcValue8(0XEC,(RequestData)->Control.ModuleNum);
    IteSetEcValue8(0XED,(RequestData)->Control.CType);
    IteSetEcValue8(0XEF,(RequestData)->Control.LoadOrSave);
    //IP587583 [Lenovo][USI][M90a-2] EC Rot - BIOS issue recovery command to EC <<++
	
    //Read 0xEF for check EC ready
    do {
        MicroSecondDelay(500);  //Delay 0.5ms
        CsemId = IteGetEcValue8(0xEF);
        DelayCount++;
    } while((DelayCount<600)&&(CsemId != 0x00));//max 300 ms time out    //EIP587583 [Lenovo][USI][M90a-2] EC Rot - BIOS issue recovery command to EC*
    
    ErrorCode = IteGetEcValue8(0xF1);    

	//IP587583 [Lenovo][USI][M90a-2] EC Rot - BIOS issue recovery command to EC >>++
    if ((RequestData->Data[0] != 1) && (RequestData->Data[0] != 2)){
        if(ErrorCode == 0x0) {
            p = (UINT8 *)(RequestData->Data)+0x08;
            for(Index = 0; Index < MAX_WINDOWS1_DATA_SIZE; Index++) {
                *p = IteGetEcValue8(Index + 0x08);
                p++;
            }
        }
        
        DelayCount = 0;
        do {
            CountTime(500, PM_BASE_ADDRESS);
            DelayCount++;
        } while((DelayCount<10));//5 ms time out    
    }   
	//IP587583 [Lenovo][USI][M90a-2] EC Rot - BIOS issue recovery command to EC <<++

    return ErrorCode;
//EIP588437 [Lenovo][USI][M90a-2] EC Rot - Backup after BIOS capsule update <<++
}

//EIP599413 >>>
//EIP593907 [Lenovo][USI][M90a-2] EC Rot - BIOS Backup update 512 bytes data interface >>++
UINT8
IteEcCommunicationChl2 (
    IN OUT EC_WIN2_MESSAGE_REQUEST_ZONE  *RequestData,
    IN BOOLEAN                           ReadBackDataFlag
)
{
    UINTN       Index = 0;
    UINT64      *p = NULL;
    UINT8       ErrorCode = 0;
    UINT8       CsemId = 0xFF;
    UINT16      DelayCount = 0;
    UINTN      BaseAddress;

    BaseAddress = 0xFE0B0C00;
    
    p = (UINT64 *)RequestData->Data;
    for(Index = 0; Index < 0x08; Index+=sizeof(UINT64)) {        
        MmioWrite64(BaseAddress+Index,*p);
        p++;
    }
    
    if(((RequestData->Data[5] == 0x80) && (RequestData->Data[6] == 0x00)) || (RequestData->Data[0] == 0x3) ){
    //if(((RequestData->Data[5] == 0x80) && (RequestData->Data[6] == 0x00)) ){
        for(Index = 0; Index < 0x80; Index+=sizeof(UINT64)) {
            MmioWrite64(BaseAddress+Index+0x08,*p);
            p++;
        }
    }else{
        for(Index = 0; Index < MAX_WINDOWS2_RW_SIZE; Index+=sizeof(UINT64)) {
            MmioWrite64(BaseAddress+Index+0x100,*p);
            p++;
        }
    }
    
    MmioWrite8(BaseAddress+0x00EC,(RequestData)->Control.ModuleNum);
    MmioWrite8(BaseAddress+0x00ED,(RequestData)->Control.CType);
    MmioWrite8(BaseAddress+0x00EF,(RequestData)->Control.LoadOrSave);
    //IP587583 [Lenovo][USI][M90a-2] EC Rot - BIOS issue recovery command to EC <<++
    
    //Read 0xEF for check EC ready
    do {
        MicroSecondDelay(5000);  //Delay 5ms
        CsemId = MmioRead8(BaseAddress+0xEF);
        DelayCount++;
    //} while((DelayCount<6000)&&(CsemId != 0x00));//max 3s time out    //EIP587583 [Lenovo][USI][M90a-2] EC Rot - BIOS issue recovery command to EC*
    } while((CsemId != 0x00));
        
    ErrorCode = MmioRead8(BaseAddress+0xF1);

    if ( ReadBackDataFlag == 1 ){
        if(ErrorCode == 0x0) {
            (UINT8 *)p = (UINT8 *)(RequestData->Data)+0x08;
            if(((RequestData->Data[5] == 0x80) && (RequestData->Data[6] == 0x00)) || (RequestData->Data[0] == 0x3) ){
            //if(((RequestData->Data[5] == 0x80) && (RequestData->Data[6] == 0x00)) ){
                for(Index = 0; Index < 0x80; Index+=sizeof(UINT64)) {
                    *p = MmioRead64(BaseAddress+0x08+Index);
                    p++;
                }
            }else{
                for(Index = 0; Index < MAX_WINDOWS2_RW_SIZE; Index+=sizeof(UINT64)) {
                    *p = MmioRead64(BaseAddress+0x100+Index);
                    p++;
                }
            }
        }
        
        DelayCount = 0;
        do {
            CountTime(500, PM_BASE_ADDRESS);
            DelayCount++;
        } while((DelayCount<10));//5 ms time out    
    }   

    return ErrorCode;
}
//EIP593907 [Lenovo][USI][M90a-2] EC Rot - BIOS Backup update 512 bytes data interface <<++
//EIP599413 <<<

UINT8
NuvEcWindows1MesChl (
    IN OUT EC_WIN1_MESSAGE_REQUEST_ZONE  *RequestData
)
{
    return 0;
}

//EIP587583 [Lenovo][USI][M90a-2] EC Rot - BIOS issue recovery command to EC >>++
UINT8
NuvEcWindows2MesChl (
    IN OUT EC_WIN2_MESSAGE_REQUEST_ZONE  *RequestData,
    IN BOOLEAN                           ReadBackDataFlag
)
{
    return 0;
}
//EIP587583 [Lenovo][USI][M90a-2] EC Rot - BIOS issue recovery command to EC <<++
#endif
