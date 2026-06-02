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

//******************************************************************************
// $Header:LenovoPkg\Universal\LEMBBRecovery\LEMBeforReFlash.c   2013/9/5 09:44:27    CliffZhu $
//
// $Revision: 1 $
//
// $Date: 2013/9/5 09:44:27 $
//******************************************************************************
// Revision History
// ----------------
// $Log:LenovoPkg\Universal\LEMBBRecovery\LEMBeforReFlash.c $
//
// 1. 2013/9/5 09:44:27	CliffZhu
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: LEMBeforReFlash.c
//
// Description: 
//		
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <AmiDxeLib.h>
#include <Token.h>
#include <FFS.h>
//EIP585832 [USI][Lenovo-AIO][M90a-2] Add Top Swap function >>++
#if defined (LenovoSelfHealing_SUPPORT) && (LenovoSelfHealing_SUPPORT == 1)
#include <AmiCspLib.h> //Lenovo_Innovation_Selfhealing+
#endif
//EIP585832 [USI][Lenovo-AIO][M90a-2] Add Top Swap function <<++
#include <Protocol/AmiPostMgr.h>
#include <GenericVar.h>
#include <Protocol/ConsoleControl.h>
//EIP563088 [USI][Lenovo-AIO][M90a-2]Clear CMOS jump does not have funtion. >>
#include <AmiCspLib.h>  
//EIP563088 [USI][Lenovo-AIO][M90a-2]Clear CMOS jump does not have funtion. <<
//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
//EIP585832 [USI][Lenovo-AIO][M90a-2] Add Top Swap function >>++
#if defined (LenovoSelfHealing_SUPPORT) && (LenovoSelfHealing_SUPPORT == 1)
UINT8 AcSupport = 1; //Default = Power Off //Lenovo_Innovation_Selfhealing+
#endif
//EIP585832 [USI][Lenovo-AIO][M90a-2] Add Top Swap function <<++
//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
//EIP585832 [USI][Lenovo-AIO][M90a-2] Add Top Swap function >>++
//Lenovo_Innovation_Selfhealing >>>
#if defined (LenovoSelfHealing_SUPPORT) && (LenovoSelfHealing_SUPPORT == 1)
//Get Status from from LEMCheckRecovery() of LenovoBoardPkg\MiscFunction\CheckRecovery.C
BOOLEAN IsJumpRecovery(){
    UINT8 IfBBRJumper;
    
    IoWrite8(0x72, CMOS_LOAD_DEFAULT_FLAG);
    IfBBRJumper = IoRead8(0x73);
    if(IfBBRJumper == CMOS_LOAD_DEFAULT_FLAG){ //BBR jumper is presented
        return TRUE; 
    }
	
	return FALSE;							   //BBR jumper isn't presented
}
#endif
//Lenovo_Innovation_Selfhealing <<<
//EIP585832 [USI][Lenovo-AIO][M90a-2] Add Top Swap function <<++

//Only for 2 digit BCD.
UINT8 DecToBCD(UINT8 Dec)
{
    UINT8 FirstDigit = Dec % 10;
    UINT8 SecondDigit = Dec / 10;

    return (SecondDigit << 4) + FirstDigit;
}

//Only for 2 digit BCD.
UINT8 BCDToDec(UINT8 BCD)
{
    UINT8 FirstDigit = BCD & 0xf;
    UINT8 SecondDigit = BCD >> 4;

    return SecondDigit * 10  + FirstDigit;
}
 
/**
    Procedure:   ReadRtcIndex
    Description: Read the RTC value at the given Index.
    
    @param [IN] EFI_HANDLE ImageHandle,
    @param [IN] EFI_SYSTEM_TABLE *SystemTable
    
    @retval RTC Value read from the provided Index
    Notes:  Here is the control flow of this function:
            1. Read port 0x70 (RTC Index Register) to get bit 7.
            Bit 7 is the NMI bit-it should not be changed.
            2. Output 0x70 with the Index and NMI bit setting.
            3. Read 0x71 for Data. Getting Dec when appropriate.
            4. Return the Data.
**/
UINT8 ReadRtcIndex(IN UINT8 Index)
{
    UINT8 NMI = IoRead8(0x70) & 0x80;   //Read bit 7 (NMI setting).
    UINT8 Value;

    IoWrite8(0x70, Index | NMI);
    Value = IoRead8(0x71);               //Read register.

    if (Index <= 9 || Index == ACPI_CENTURY_CMOS) Value = BCDToDec(Value);

    return Value;
}
 
/**
    Procedure:   ClearRtcWakeUpStatus
    Description:  
    
    @param  
    
    @retval  
**/
VOID ClearRtcWakeUpStatus()
{
    UINT8                           Value = 0;
    
    
// Clear Alarm Flag
    ReadRtcIndex(0xc);
    
    Value = IoRead8(PM_BASE_ADDRESS + 0x01);
    Value &= 0x04;
    IoWrite8(PM_BASE_ADDRESS + 0x01, Value);
    
    return;
}

VOID
LRecveryCpCodeDXE(UINT8 Code)
{
    IoWrite8(0x80, Code); 
};
//----------------------------------------------------------------------------
// Procedure:   BeepInDXE
//----------------------------------------------------------------------------
static VOID BeepInDXE(EFI_BOOT_SERVICES *pBS, UINT8 bFreq, UINT32 wDuration){
    UINT8   bValue;
    
    IoWrite8((UINT8)0x43, (UINT8)0xB6);
    IoWrite8((UINT8)0x42, (UINT8)bFreq);
    IoWrite8((UINT8)0x42, (UINT8)bFreq);
    bValue = IoRead8((UINT8)0x61);
    IoWrite8((UINT8)0x61, (UINT8)(bValue | 03));
    pBS->Stall((UINTN)wDuration);
    IoWrite8((UINT8)0x61, (UINT8)(bValue));
}
//WFU_20161230 >>
static
BOOLEAN CheckWFUFlag()
{
    EFI_STATUS   	Status;
    UINTN        	VariableSize = 0;
    UINT8        	WFUFlag =0;
    extern EFI_GUID gAmiGlobalVariableGuid;
                                              
    VariableSize = sizeof(UINT8);
    Status = pRS->GetVariable( L"WinFWUpdate",
                        &gAmiGlobalVariableGuid,
                        NULL,
                        &VariableSize,
                        &WFUFlag
                        );  

    if ((!EFI_ERROR(Status)) && (WFUFlag == 1)) return TRUE;
	return FALSE;
}
//WFU_20161230 <<
//----------------------------------------------------------------------------
// Procedure:   LRecoveryBeepTwiceInDXE
//----------------------------------------------------------------------------
static VOID LRecoveryBeepTwiceInDXE(EFI_BOOT_SERVICES *pBS)
{
    BeepInDXE(pBS,4,40000);
    pBS->Stall(400000);
    BeepInDXE(pBS,4,40000);
}
 
/**
    Procedure:   LEMApplySecureFlashUpdateProgress
    Description:  
    
    @param  
    
    @retval  
**/
VOID LEMApplySecureFlashUpdateProgress()
{   
//EIP585832 [USI][Lenovo-AIO][M90a-2] Add Top Swap function >>++
//Lenovo_Innovation_Selfhealing >>>
#if defined (LenovoSelfHealing_SUPPORT) && (LenovoSelfHealing_SUPPORT == 1)
    EFI_STATUS                  Status = EFI_SUCCESS ;
    EFI_GUID                    gSetupGuid = SETUP_GUID;
    SETUP_DATA                  SetupData;
    UINTN                       VariableSize = sizeof(SETUP_DATA);
    UINT32                      VarAttributes = 0;
    
    Status = pRS->GetVariable ( L"Setup", 
                                &gSetupGuid, 
                                &VarAttributes,
                                &VariableSize, 
                                &SetupData );
    

    if (!EFI_ERROR(Status)){
        AcSupport = SetupData.AC_Support;
    }
#endif
//Lenovo_Innovation_Selfhealing <<<
//EIP585832 [USI][Lenovo-AIO][M90a-2] Add Top Swap function <<++
//WFU_20161230 >>
	//Note: there is no Beep during BIOS or ME FW WU update according to Lenovo Desktop Win10 BIOS Design Guide V2.1
	if(CheckWFUFlag()) return;//Lenovo Albert Gao Required 2016/12/29
//WFU_20161230 <<
	
    LRecoveryBeepTwiceInDXE(pBS);   
}

/**
    Procedure:   ClearLastCheckSumVar
    Description:  
    
    @param  
    
    @retval  
**/
VOID ClearLastCheckSumVar()
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    UINT16                          SetupChecksum = 0;
    UINTN                           VariableSize = sizeof(UINT16);
    
    
    Status = pRS->GetVariable( LemSetupCheckSum,
            &gLenovoGlobalVariableGuid,
            NULL,
            &VariableSize,
            &SetupChecksum);
    if(!EFI_ERROR(Status)){
        Status = pRS->SetVariable(
                LemSetupCheckSum,
                &gLenovoGlobalVariableGuid,
                VARATTRIBUTES_NV_BS_RS,
                0,
                NULL
                );
    }
    
    return;
}
 
/**
    Procedure:   SetSetupDataChecksumErrorVar
    Description:  
    
    @param  
    
    @retval  
**/
VOID SetSetupDataChecksumErrorVar()
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    UINT8                           SetupDataChecksumErrorFlag = 1;
    UINTN                           VarSize = 0;
    
    
    VarSize = sizeof(UINT8);
    Status = pRS->SetVariable(
            LemSetupCheckSumErrorFlagVarName,
            &gLenovoGlobalVariableGuid,
            VARATTRIBUTES_NV_BS,
            VarSize,
            &SetupDataChecksumErrorFlag
            );
    
    return;
}

/**
    Procedure:   LEMEpilogue
    Description:  This function is called after actual flashing takes place
    
    @param  
    
    @retval  (this function is not supposed to return control to caller
              EFI_SUCCESS - flash updated successfully
**/
EFI_STATUS LEMEpilogue(VOID)
{
    EFI_GUID                    guidHob = HOB_LIST_GUID;
    EFI_HOB_HANDOFF_INFO_TABLE  *pHit;
//EIP585832 [USI][Lenovo-AIO][M90a-2] Add Top Swap function >>++
#if defined (LenovoSelfHealing_SUPPORT) && (LenovoSelfHealing_SUPPORT == 1)
    BOOLEAN                     IsJumpFlag = TRUE;
#endif

#if defined (LenovoSelfHealing_SUPPORT) && (LenovoSelfHealing_SUPPORT == 1)    
    IsJumpFlag = IsJumpRecovery();
#endif
//EIP585832 [USI][Lenovo-AIO][M90a-2] Add Top Swap function <<++
    //Clear CMOS_LOAD_DEFAULT_FLAG from SetupLoadDefaultClearFlag() to LEMEpilogue()        
    IoWrite8(0x72, CMOS_LOAD_DEFAULT_FLAG);
    if(IoRead8(0x73) == CMOS_LOAD_DEFAULT_FLAG){
        LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] CMOS clear \n"));
        IoWrite8(0x73, 0x00);
    }
    
    pHit = GetEfiConfigurationTable(pST, &guidHob);
    
    ClearRtcWakeUpStatus();
    
    ClearLastCheckSumVar();
    if( pHit->BootMode == BOOT_IN_RECOVERY_MODE){
        SetSetupDataChecksumErrorVar();
    }
    
#if defined  LEMSecureFlash_SUPPORT && LEMSecureFlash_SUPPORT == 1
    if( pHit->BootMode == BOOT_ON_FLASH_UPDATE)
        pRS->ResetSystem(EfiResetCold, EFI_SUCCESS, 0, NULL);
//EIP585832 [USI][Lenovo-AIO][M90a-2] Add Top Swap function >>++
#if defined (LenovoSelfHealing_SUPPORT) && (LenovoSelfHealing_SUPPORT == 1)
//Lenovo_Innovation_Selfhealing >>>   
// Define Power policy base on SPEC define
// Next power policy after Top-Swap BBR success
// A. When AC Power Loss = Power OFF , power policy = Shutdown 
// B. When AC Power Loss = Power On , power policy = Power On 
// C. When AC Power Loss = Last State , power policy = Power On 

    if( pHit->BootMode == BOOT_IN_RECOVERY_MODE){    
        if ((AcSupport == 0) || IsJumpFlag){                //AcSupport = Power off || Recovery jumper detected  
		//Clear CMOS_LOAD_DEFAULT_FLAG from SetupLoadDefaultClearFlag() to LEMEpilogue()
            IoWrite8(0x72, CMOS_LOAD_DEFAULT_FLAG);
            if(IoRead8(0x73) == CMOS_LOAD_DEFAULT_FLAG){
                LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] Cmos clear \n"));
                IoWrite8(0x73, 0x00);
	        }	        
        //pRS->ResetSystem(EfiResetShutdown, EFI_SUCCESS, 0, NULL); 
            SBLib_Shutdown();
        } else {
		//Clear CMOS_LOAD_DEFAULT_FLAG from SetupLoadDefaultClearFlag() to LEMEpilogue()
            IoWrite8(0x72, CMOS_LOAD_DEFAULT_FLAG);
            if(IoRead8(0x73) == CMOS_LOAD_DEFAULT_FLAG){
                LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] Cmos clear \n"));
                IoWrite8(0x73, 0x00);
            }
		
            pRS->ResetSystem(EfiResetCold, EFI_SUCCESS, 0, NULL);
        }
    } 
//Lenovo_Innovation_Selfhealing <<<
#else
//EIP585832 [USI][Lenovo-AIO][M90a-2] Add Top Swap function <<++
//EIP563088 [USI][Lenovo-AIO][M90a-2]Clear CMOS jump does not have funtion. >>
    if( pHit->BootMode == BOOT_IN_RECOVERY_MODE)
        SBLib_Shutdown();
//EIP563088 [USI][Lenovo-AIO][M90a-2]Clear CMOS jump does not have funtion. <<

    pRS->ResetSystem(EfiResetShutdown, EFI_SUCCESS, 0, NULL);
//EIP585832 [USI][Lenovo-AIO][M90a-2] Add Top Swap function >>++
#endif	//#if defined (LenovoSelfHealing_SUPPORT) && (LenovoSelfHealing_SUPPORT == 1)
//EIP585832 [USI][Lenovo-AIO][M90a-2] Add Top Swap function <<++
#endif

    return EFI_SUCCESS;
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
