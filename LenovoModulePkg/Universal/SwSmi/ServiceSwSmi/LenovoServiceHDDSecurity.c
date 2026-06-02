//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2012, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
// Revision History
// ----------------
//
// 1. Create component, Chali Gu
//
//**********************************************************************
#include "Efi.h"
#include "token.h"
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Protocol\PciIo.h>
#include <protocol\BlockIo.h>
//#include <Protocol\PDiskInfo.h>
//#include <Protocol\PIDEController.h>
#include <Protocol\LEMDiskRelatedProtocol.h>
#include <Setup.h>
#include <Protocol/OemSmiDispatchProtocol.h>
#include "LenovoServiceSwSmi.h"

#ifndef DMA_ATAPI_COMMAND_COMPLETE_TIMEOUT
#define     DMA_ATAPI_COMMAND_COMPLETE_TIMEOUT  16000           // 16Sec
#endif

#ifndef S3_BUSY_CLEAR_TIMEOUT
#define     S3_BUSY_CLEAR_TIMEOUT               10000           // 10Sec
#endif

#define		BUSY_CLEAR_TIMEOUT			        1000			// 1Sec
#define		DRDY_TIMEOUT				        1000			// 1Sec
#define		DRQ_TIMEOUT					        10				// 10msec

//-#if (x64_BUILD)
#ifdef EFIx64
static UINT64
DivU64x32_L (
  IN UINT64   Dividend,
  IN UINTN    Divisor,
  OUT UINTN   *Remainder OPTIONAL
  )
{
  	UINT64 	Result = Dividend/Divisor;
	if (Remainder) *Remainder=Dividend%Divisor;
  	return Result;
}

#else

static UINT64 
DivU64x32_L (
	IN UINT64	Dividend,
	IN UINTN	Divisor,	//Can only be 31 bits.
  	OUT UINTN	*Remainder OPTIONAL
  	)
{
	UINT64	Result;
  	UINT32	Rem;
 	_asm
	{
		mov		eax, dword ptr Dividend[0]
		mov		edx, dword ptr Dividend[4]
		mov		esi, Divisor
		xor		edi, edi					; Remainder
		mov		ecx, 64						; 64 bits
Div64_loop:		
      	shl     eax, 1						;Shift dividend left. This clears bit 0.
      	rcl     edx, 1    
      	rcl     edi, 1						;Shift remainder left. Bit 0 = previous dividend bit 63.

      	cmp     edi, esi					; If Rem >= Divisor, don't adjust
      	cmc                                 ; else adjust dividend and subtract divisor.
      	sbb     ebx, ebx                    ; if Rem >= Divisor, ebx = 0, else ebx = -1.
		sub		eax, ebx					; if adjust, bit 0 of dividend = 1
      	and     ebx, esi					; if adjust, ebx = Divisor, else ebx = 0. 
      	sub     edi, ebx					; if adjust, subtract divisor from remainder.
		loop	Div64_loop    	

		mov		dword ptr Result[0], eax
		mov		dword ptr Result[4], edx
		mov		Rem, edi
	}

 	if (Remainder) *Remainder = Rem;

  	return Result;
}

#endif


/**
    Procedure:   Stall
    Description: Stalls for the Required Amount of MicroSeconds
    
    @param UINTN   Usec    // Number of microseconds to delay
    
    @retval None
    
**/
VOID 
Stall (
    UINTN			Usec                           
 )
{
   UINTN   Counter, i;
   UINT32  Data32, PrevData;
  UINTN   Remainder;

  Counter = (UINTN)DivU64x32_L ((Usec * 10), 3, &Remainder);

  if (Remainder != 0) {
    Counter++;
  }

  //
  // Call WaitForTick for Counter + 1 ticks to try to guarantee Counter tick
  // periods, thus attempting to ensure Microseconds of stall time.
  //
  if (Counter != 0) {

    PrevData = IoRead32(PM_BASE_ADDRESS + 8);
    for (i=0; i < Counter; ) {
       Data32 = IoRead32(PM_BASE_ADDRESS + 8);    
        if (Data32 < PrevData) {        // Reset if there is a overlap
            PrevData=Data32;
            continue;
        }
        i += (Data32 - PrevData);        
		PrevData = Data32;
    }
  }
}


/**
    Procedure:   ZeromemorySmm
    Description: Clears the buffer
    
    @param void                         *Buffer,
    @param UINTN                            Size
    
    @retval None
    
**/
void
ZeroMemorySmm (
	void	                        *Buffer,
	UINTN	                        Size
 )
{
	UINT8	*Ptr;
	Ptr = Buffer;
	while (Size--) {
		*(Ptr++) = 0;
	}
}


/**
    Procedure:   SMMWaitforBitClear
    Description: Waits for the given bit to be clear
    
    @param HDD_SEC_INFO         *pHddPassword,
    @param UINT8                    BitClear,
    @param UINT32                   Timeout
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
SMMWaitforBitClear (
	HDD_SEC_INFO					*HddSecurityInfo,
	UINT8							BitClear,
	UINT32							Timeout
 )
{
	UINT8			Delay;
	UINT8			Data8;

	for ( ; Timeout > 0; Timeout--) {
		for ( Delay = 100; Delay > 0; Delay--) {
			Data8 = IoRead8(HddSecurityInfo->DeviceControlReg);
			if (!(Data8 & BitClear)) return EFI_SUCCESS;
            Stall(10);                      // 10 Usec
		}
	}
	return EFI_TIMEOUT;
}



/**
    Procedure:   SMMWaitforBitSet
    Description: Checks for a particular Bit to be set for a given amount of time
    
    @param HDD_SEC_INFO         *HddSecurityInfo,
    @param UINT8                    BitSet,
    @param UINT32                   Timeout
    
    @retval EFI_STATUS
    
**/

EFI_STATUS
SMMWaitforBitSet (
	HDD_SEC_INFO					*HddSecurityInfo,
	UINT8							BitSet,
	UINT32							TimeOut
 )
{
	UINT8			Delay;
	UINT8			Data8;	

	for ( ; TimeOut > 0; TimeOut--) {
		for ( Delay = 100; Delay > 0; Delay--) {
			Data8 = IoRead8(HddSecurityInfo->DeviceControlReg);
			if (Data8 & BitSet) return EFI_SUCCESS;
            Stall(10);                      // 10 Usec
		}
	}
	return EFI_TIMEOUT;
}


/**
    Procedure:   SMMWaitForCmdCompletion
    Description: Waits for BSY bit to get clear
    Notes:  Wait for BSY bit to get clear. Check for any errors.
    
    @param HDD_PASSWORD *HddSecurityInfo 
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
SMMWaitForCmdCompletion (
	HDD_SEC_INFO    *HddSecurityInfo
 )
{
	UINT8			Data8;
	EFI_STATUS		Status;

//	Read ATL_STATUS and ignore the result. Just a delay
	Data8 = IoRead8(HddSecurityInfo->DeviceControlReg);
	
//	Check for BSY bit to be clear
	Status = SMMWaitforBitClear (   HddSecurityInfo, 
                                    BSY, 
                                    DMA_ATAPI_COMMAND_COMPLETE_TIMEOUT);

	if (EFI_ERROR(Status)) return EFI_DEVICE_ERROR;  				

//	Check for errors. 
	Data8 = IoRead8(HddSecurityInfo->BaseAddress + 7);

	if (Data8 & (ERR | DF)) return EFI_DEVICE_ERROR;  
		
	return EFI_SUCCESS;
}



/**
    Procedure:   SMMIdeNonDataCommand
    Description: Issues Set Feature command (Non Data)
    
    @param[in]HDD_SEC_INFO                  *HddSecurityInfo,
    @param IN UINT8                            Features,
    @param IN UINT8                            SectorCount,
    @param IN UINT8                            LBALow,
    @param IN UINT8                            LBAMid,
    @param IN UINT8                            LBAHigh,
    @param IN UINT8                            Command
    
    @retval EFI_STATUS
    
**/
EFI_STATUS 
SMMIdeNonDataCommand (
	HDD_SEC_INFO					*HddSecurityInfo,
    IN UINT8					        Features,
	IN UINT8					        SectorCount,
	IN UINT8					        LBALow,
	IN UINT8					        LBAMid,
	IN UINT8					        LBAHigh,
	IN UINT8					        Command
) 
{

	EFI_STATUS				        Status;
	UINT8					        Data8;

//	Select the drive
	IoWrite8(HddSecurityInfo->BaseAddress + 6, HddSecurityInfo->Device << 4);

//	Check for Controller presence
	Data8 = IoRead8(HddSecurityInfo->DeviceControlReg);
	if (Data8 == 0xFF) {
		ASSERT(Data8 == 0xFF);
		return EFI_DEVICE_ERROR;
	}

//	Before Writing to Sector Count Reg, BSY and DRQ bit should be zero
	Status = SMMWaitforBitClear(HddSecurityInfo, BSY, S3_BUSY_CLEAR_TIMEOUT);		
	if (EFI_ERROR(Status)) return EFI_DEVICE_ERROR;

//	Check for DRDY
	Status = SMMWaitforBitSet(HddSecurityInfo, DRDY, DRDY_TIMEOUT);		
	if (EFI_ERROR(Status)) return EFI_TIMEOUT;

//	Issue command

    IoWrite8 ( HddSecurityInfo->BaseAddress + 1, Features);	
	IoWrite8 ( HddSecurityInfo->BaseAddress + 2, SectorCount);		
	IoWrite8 ( HddSecurityInfo->BaseAddress + 3, LBALow);		
	IoWrite8 ( HddSecurityInfo->BaseAddress + 4, LBAMid);		
	IoWrite8 ( HddSecurityInfo->BaseAddress + 5, LBAHigh);		
	IoWrite8 ( HddSecurityInfo->BaseAddress + 7, Command);		

	return EFI_SUCCESS;

}


/**
    Procedure:   UnlockHDDPassword
    Description: This Function unlocks HDD password during S3 resume.
    
    @param HDD_SEC_INFO  HddInfoBuffer,
    @param EFI_OEM_SWSMI_CPU_STATE *pOemSwSmiCpuState
    
    @retval EFI_STATUS
    
**/

EFI_STATUS 
SetHddPassword(
	HDD_SEC_INFO  HddInfoBuffer,
	EFI_OEM_SWSMI_CPU_STATE	*pOemSwSmiCpuState
)
{

    EFI_STATUS  Status = EFI_SUCCESS;
    UINT8       Buffer[32];
	UINT16	    Control = 0x0;   //Default is Unlock User password
	UINT8	    i,Data8;
	UINT16	    Reg;
    UINT32      CpuEs, CpuEsi,CpuEbx;
    UINT8       PasswordType,*InputPassword = NULL;
    UINT16      TempBuffer[256]={0};
    UINT16      RevisionCode = 0x0fffe;

    CpuEsi = pOemSwSmiCpuState->RegESI;
    CpuEs = pOemSwSmiCpuState->RegES;
    CpuEbx = pOemSwSmiCpuState->RegEBX;

    PasswordType = (UINT8)(CpuEbx >>8);
    Control = PasswordType;

    InputPassword = (UINT8*)((CpuEs<<4)+CpuEsi); 
    MemCpy(Buffer,InputPassword,32);

//	Disable Interrupt
	IoWrite8(HddInfoBuffer.DeviceControlReg, 2);

//	Select the drive
	IoWrite8(HddInfoBuffer.BaseAddress + 6, HddInfoBuffer.Device << 4);

//	Wait for BSY to go low
	Status = SMMWaitforBitClear (&HddInfoBuffer, BSY, S3_BUSY_CLEAR_TIMEOUT);
	if (EFI_ERROR(Status)) return EFI_DEVICE_ERROR;  				

	TempBuffer[0] = HddInfoBuffer.Control & 1;
    //MemCpy(TempBuffer,Buffer,32);

    if(TempBuffer[0]) {
	    for (i = 0; i < 32; i++) {
		    ((UINT8 *)TempBuffer)[i + 2] = Buffer[i];
	    }
    } else {
        for (i = 0; i < 32; i++) {
    		((UINT8 *)TempBuffer)[i + 2] = Buffer[i];
	    }
    }
//  if Security Set password command is for Master, then update the revision code
//	if ((SecurityCommand == SECURITY_SET_PASSWORD) & (Control & 1)) {
	if ((Control & 1)) {
		if (RevisionCode == 0 || RevisionCode == 0xFFFF) return EFI_INVALID_PARAMETER;
		TempBuffer[17] = RevisionCode;
	}


	Status = SMMIdeNonDataCommand (&HddInfoBuffer, 
                                    0,
                                    0,
                                    0,
                                    0,
                                    0, 
                                    SECURITY_SET_PASSWORD); 
	if (EFI_ERROR(Status)) return EFI_DEVICE_ERROR;
//	Wait for Command completion
	Status = SMMWaitForCmdCompletion (&HddInfoBuffer);
	if (EFI_ERROR(Status)) return EFI_DEVICE_ERROR;
//	Check for DRQ
	Status = SMMWaitforBitSet(&HddInfoBuffer, DRQ, DRQ_TIMEOUT);		
	if (EFI_ERROR(Status)) return EFI_DEVICE_ERROR;  

	Reg = HddInfoBuffer.BaseAddress;
    IoWrite(
	    CpuIoWidthFifoUint16,
    	Reg,
	    256,
    	TempBuffer
	);
//	Check for errors
	Status = SMMWaitForCmdCompletion (&HddInfoBuffer);
	if (EFI_ERROR(Status)) return EFI_DEVICE_ERROR;

//	Check for errors. 
	Data8 = IoRead8 ( HddInfoBuffer.BaseAddress + 7);
	if(Data8 & 0x21) {			// ERR OR DF bit set ?
		return EFI_DEVICE_ERROR;  
	}
	return Status; 
}


/**
    Procedure:   UnlockHddPassword
    Description: This Function unlocks HDD password during S3 resume.
    
    @param HDD_SEC_INFO  HddInfoBuffer,
    @param EFI_OEM_SWSMI_CPU_STATE *pOemSwSmiCpuState
    
    @retval EFI_STATUS
    
**/
EFI_STATUS 
UnlockHddPassword(
	HDD_SEC_INFO  HddInfoBuffer,
	EFI_OEM_SWSMI_CPU_STATE	*pOemSwSmiCpuState
)
{

    EFI_STATUS  Status = EFI_SUCCESS;
    UINT8       Buffer[32];
	UINT16	    Control = 0x0;   //Default is Unlock User password
	UINT8	    i,Data8;
	UINT16	    Reg;
    UINT32      CpuEs, CpuEsi,CpuEbx;
    UINT8       PasswordType,*InputPassword = NULL;
    UINT16      TempBuffer[256]={0};

    CpuEsi = pOemSwSmiCpuState->RegESI;
    CpuEs = pOemSwSmiCpuState->RegES;
    CpuEbx = pOemSwSmiCpuState->RegEBX;

    PasswordType = (UINT8)(CpuEbx >>8);
    Control = PasswordType;


    InputPassword = (UINT8*)((CpuEs<<4)+CpuEsi); 
    MemCpy(Buffer,InputPassword,32);


//	Disable Interrupt
	IoWrite8(HddInfoBuffer.DeviceControlReg, 2);

//	Select the drive
	IoWrite8(HddInfoBuffer.BaseAddress + 6, HddInfoBuffer.Device << 4);

//	Wait for BSY to go low
	Status = SMMWaitforBitClear (&HddInfoBuffer, BSY, S3_BUSY_CLEAR_TIMEOUT);
	if (EFI_ERROR(Status)) return EFI_DEVICE_ERROR;  				

	TempBuffer[0] = HddInfoBuffer.Control & 1;
    //MemCpy(TempBuffer,Buffer,32);

    if(TempBuffer[0]) {
	    for (i = 0; i < 32; i++) {
		    ((UINT8 *)TempBuffer)[i + 2] = Buffer[i];
	    }
    } else {
        for (i = 0; i < 32; i++) {
    		((UINT8 *)TempBuffer)[i + 2] = Buffer[i];
	    }
    }

	Status = SMMIdeNonDataCommand (&HddInfoBuffer, 
                                    0,
                                    0,
                                    0,
                                    0,
                                    0, 
                                    SECURITY_UNLOCK); 
	if (EFI_ERROR(Status)) return EFI_DEVICE_ERROR;
//	Wait for Command completion
	Status = SMMWaitForCmdCompletion (&HddInfoBuffer);
	if (EFI_ERROR(Status)) return EFI_DEVICE_ERROR;
//	Check for DRQ
	Status = SMMWaitforBitSet(&HddInfoBuffer, DRQ, DRQ_TIMEOUT);		
	if (EFI_ERROR(Status)) return EFI_DEVICE_ERROR;  

	Reg = HddInfoBuffer.BaseAddress;
    IoWrite(
	    CpuIoWidthFifoUint16,
    	Reg,
	    256,
    	TempBuffer
	);
//	Check for errors
	Status = SMMWaitForCmdCompletion (&HddInfoBuffer);
	if (EFI_ERROR(Status)) return EFI_DEVICE_ERROR;

//	Check for errors. 
	Data8 = IoRead8 ( HddInfoBuffer.BaseAddress + 7);
	if(Data8 & 0x21) {			// ERR OR DF bit set ?
		return EFI_DEVICE_ERROR;  
	}
	return Status; 
}


/**
    Procedure:   DisalbeHddPassword
    Description: This Function unlocks HDD password during S3 resume.
    
    @param HDD_SEC_INFO  HddInfoBuffer,
    @param EFI_OEM_SWSMI_CPU_STATE *pOemSwSmiCpuState
    
    @retval EFI_STATUS
    
**/
EFI_STATUS 
DisalbeHddPassword(
	HDD_SEC_INFO  HddInfoBuffer,
	EFI_OEM_SWSMI_CPU_STATE	*pOemSwSmiCpuState
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    UINT8       Buffer[32];
	UINT16	    Control = 0x0;   //Default is Unlock User password
	UINT8	    i,Data8;
	UINT16	    Reg;
    UINT32      CpuEs, CpuEsi,CpuEbx;
    UINT8       PasswordType,*InputPassword = NULL;
    UINT16      TempBuffer[256]={0};
    UINT16      RevisionCode = 0x0fffe;

    CpuEsi = pOemSwSmiCpuState->RegESI;
    CpuEs = pOemSwSmiCpuState->RegES;
    CpuEbx = pOemSwSmiCpuState->RegEBX;

    PasswordType = (UINT8)(CpuEbx >>8);
    Control = PasswordType;

    InputPassword = (UINT8*)((CpuEs<<4)+CpuEsi); 
    MemCpy(Buffer,InputPassword,32);

//	Disable Interrupt
	IoWrite8(HddInfoBuffer.DeviceControlReg, 2);

//	Select the drive
	IoWrite8(HddInfoBuffer.BaseAddress + 6, HddInfoBuffer.Device << 4);

//	Wait for BSY to go low
	Status = SMMWaitforBitClear (&HddInfoBuffer, BSY, S3_BUSY_CLEAR_TIMEOUT);
	if (EFI_ERROR(Status)) return EFI_DEVICE_ERROR;  				

	TempBuffer[0] = HddInfoBuffer.Control & 1;

    if(TempBuffer[0]) {
	    for (i = 0; i < 32; i++) {
		    ((UINT8 *)TempBuffer)[i + 2] = Buffer[i];
	    }
    } else {
        for (i = 0; i < 32; i++) {
    		((UINT8 *)TempBuffer)[i + 2] = Buffer[i];
	    }
    }

	Status = SMMIdeNonDataCommand (&HddInfoBuffer, 
                                    0,
                                    0,
                                    0,
                                    0,
                                    0, 
                                    SECURITY_DISABLE_PASSWORD); 
	if (EFI_ERROR(Status)) return EFI_DEVICE_ERROR;
//	Wait for Command completion
	Status = SMMWaitForCmdCompletion (&HddInfoBuffer);
	if (EFI_ERROR(Status)) return EFI_DEVICE_ERROR;
//	Check for DRQ
	Status = SMMWaitforBitSet(&HddInfoBuffer, DRQ, DRQ_TIMEOUT);		
	if (EFI_ERROR(Status)) return EFI_DEVICE_ERROR;  

	Reg = HddInfoBuffer.BaseAddress;
    IoWrite(
	    CpuIoWidthFifoUint16,
    	Reg,
	    256,
    	TempBuffer
	);
//	Check for errors
	Status = SMMWaitForCmdCompletion (&HddInfoBuffer);
	if (EFI_ERROR(Status)) return EFI_DEVICE_ERROR;

//	Check for errors. 
	Data8 = IoRead8 ( HddInfoBuffer.BaseAddress + 7);
	if(Data8 & 0x21) {			// ERR OR DF bit set ?
		return EFI_DEVICE_ERROR;  
	}
	return Status; 
}


/**
    Procedure:   FreezeHddPassword
    Description: 
    
    @param HDD_SEC_INFO  HddInfoBuffer,
    @param EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
    
    @retval EFI_STATUS
    
**/
EFI_STATUS 
FreezeHddPassword(
	HDD_SEC_INFO  HddInfoBuffer,
	EFI_OEM_SWSMI_CPU_STATE	*pOemSwSmiCpuState
)
{
    EFI_STATUS  Status = EFI_SUCCESS;

	Status = SMMIdeNonDataCommand (&HddInfoBuffer, 
                                    0,
                                    0,
                                    0,
                                    0,
                                    0, 
                                    SECURITY_FREEZE_LOCK); 
	if (EFI_ERROR(Status)) return EFI_DEVICE_ERROR;
//	Check for errors
	Status = SMMWaitForCmdCompletion (&HddInfoBuffer);
	if (EFI_ERROR(Status)) return EFI_DEVICE_ERROR;

	return Status;
}


/**
    Procedure:   LenovoServiceHDDSecurityHandler
    Description: 
    
    @param ES:ESI Password buffer, default length is 128 bytes.
                EBX
                BL: HDD Number
                    0: HDD 0
                    1: HDD 1
                    2: HDD 2
                    3: HDD 3
                    4: HDD 4
                    5: HDD 5
                    6: HDD 6
                    7: HDD 7
                    8: HDD 8
                    9: HDD 9
                    ..(Max than "9" is reserver for the future)
                BH:      Password type (Only for Password Function )
                        0: User Password
                        1: Master HDD Password
                High 16bits:
                     Reserved (Initial to 0 currently)
                ECX       
                CL:      Function
                    0:Set Password
                        (Password is placed in buffer)
                    1:Unlock HDD
                        (Password is placed in buffer)
                    2:Disable Password
                        (Password is placed in buffer)
                    3:Freeze Driver
                    4:Get Serial number
                        (Buffer is used for place the Serial number,please
                          clear the buffer before used it)
                    5:Model number
                        (Buffer is used for place the Serial number,please
                          clear the buffer before used it)
                    6:Get Master Password revision Code (Word92)
                        (Buffer is used for place the Serial number,please
                          clear the buffer before use it)
                    7:Get Security State(Word 128)
                       (Buffer is used for place the Serial number,please
                          clear the buffer before use it)
                CH&High 16bits: Reserved
                EAX 0270
    
    @retval EAX 0: Succeed
                1: Failed 
**/
EFI_STATUS
LenovoServiceHDDSecurityHandler(
	IN OUT EFI_OEM_SWSMI_CPU_STATE	*pOemSwSmiCpuState
)
{
    EFI_STATUS  Status = EFI_UNSUPPORTED;
    UINT32      CpuEsi, CpuEbx, CpuEcx;
    UINT8       *InputBuffer = NULL;
    UINT8       HddNum;
    UINT8       PasswordType;
    UINT8       OemFunction;
    EFI_GUID            gEfiSetupGuid			= SETUP_GUID;
    UINTN               VariableSize;
    UINTN               HddSecInfoAddr;
    HDD_SEC_INFO        HddSecInfoBuffer;

    CpuEsi = pOemSwSmiCpuState->RegESI;
    CpuEbx = pOemSwSmiCpuState->RegEBX;
    CpuEcx = pOemSwSmiCpuState->RegECX;

//LEM_20101102_RegisterSmi_23 >>
    //Get Hdd Security Info buffer address
    VariableSize = sizeof(UINTN);
	Status = pRS->GetVariable(L"HddSecInfoAddr",
        &gEfiSetupGuid,
        NULL,
        &VariableSize,
        &HddSecInfoAddr
    );
    if(EFI_ERROR(Status)) return Status;

    MemCpy(&HddSecInfoBuffer,((HDD_SEC_INFO*)HddSecInfoAddr) + (UINT8)CpuEbx,sizeof(HDD_SEC_INFO));
//LEM_20101102_RegisterSmi_23 <<

    HddNum = (UINT8)CpuEbx;
    PasswordType = (UINT8)(CpuEbx >>8);
    OemFunction = (UINT8)CpuEcx;
    //Cpu_EAX = 0;
    // HDD Number
    if( HddNum > SETUP_MAX_HDD_NUMBER) 
        return EFI_UNSUPPORTED;

    // Password Type
    if( PasswordType > 1) 
        return EFI_UNSUPPORTED; // Only user and master password

    // Sub Function
    if( OemFunction > 7) 
        return EFI_UNSUPPORTED;

    InputBuffer = (UINT8*)(CpuEsi); 


    switch(OemFunction){
    case 0: // SetPassword
        Status = SetHddPassword(HddSecInfoBuffer,pOemSwSmiCpuState);
        break;
    case 1:
        Status = UnlockHddPassword(HddSecInfoBuffer,pOemSwSmiCpuState);
        break;
    case 2:
        Status = DisalbeHddPassword(HddSecInfoBuffer,pOemSwSmiCpuState);
        break;
    case 3:
        Status = FreezeHddPassword(HddSecInfoBuffer,pOemSwSmiCpuState);
        break;
    case 4:         // SerialNumber
        MemCpy(InputBuffer,&(HddSecInfoBuffer.SerialNumber[0]),20);
        Status = EFI_SUCCESS;
        break;
    case 5:         //ModelNumber
        MemCpy(InputBuffer,&(HddSecInfoBuffer.ModelNumber[0]),40);
        Status = EFI_SUCCESS;
        break;
    case 6:         // RevisionCode
        MemCpy(InputBuffer,&(HddSecInfoBuffer.RevisionCode),sizeof(UINT16));
        Status = EFI_SUCCESS;
        break;
    case 7:         // SecurityState
        MemCpy(InputBuffer,&(HddSecInfoBuffer.SecurityState),sizeof(UINT16));
        Status = EFI_SUCCESS;
        break;
    default:    // For extend function
        break;
    }

    return Status;
}

//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2012, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
