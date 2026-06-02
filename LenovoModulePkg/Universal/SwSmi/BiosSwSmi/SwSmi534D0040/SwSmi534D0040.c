//*****************************************************************************
//*****************************************************************************
//**                                                                         **
//**  (C)Copyright 1985-2019, American Megatrends Software(KunShan) Co.,Ltd  **
//**                                                                         **
//**                           All Rights Reserved.                          **
//**                                                                         **
//**  Room 2101, Building 1, No. 198, Changjiang Middle Road, Kunshan City,  **
//**                          Jiangsu, China 215301                          **
//**                                                                         **
//**                         Phone (86)-512-57360204                         **
//**                                                                         **
//*****************************************************************************
//*****************************************************************************

/** @file
  Software SMI for LENOVO.

  The file implement the <b>Lenovo Desktop OEM BIOS Services Specification</b>.

  @copyright
  Copyright(c) 1985-2019 American Megatrends Software(KunShan) Co.,Ltd.

  The terminology AMI(KunShan) mean American Megatrends Software(KunShan) Co.,Ltd.
  It will be used in following copyright statement.

  <em>
  The source code contained or described herein and all documents related to
  the source code ("Material") are owned by AMI(KunShan) or its suppliers or
  licensors. Title to the Material remains with AMI(KunShan) or its suppliers
  and licensors. The Material may contain trade secrets and proprietary and
  confidential information of AMI(KunShan) and its suppliers and licensors,
  and is protected by worldwide copyright and trade secret laws and treaty
  provisions. No part of the Material may be used, copied, reproduced, modified,
  published, uploaded, posted, transmitted, distributed, or disclosed in any way
  without AMI(KunShan)'s prior express written permission.

  No license under any patent, copyright, trade secret or other intellectual
  property right is granted to or conferred upon you by disclosure or delivery
  of the Materials, either expressly, by implication, inducement, estoppel or
  otherwise. Any license under such intellectual property rights must be
  express and approved by AMI(KunShan) in writing.

  Unless otherwise agreed by AMI(KunShan) in writing, you may not remove or
  alter this notice or any other notice embedded in Materials by AMI(KunShan)
  or AMI(KunShan)'s suppliers or licensors in any way.
  </em>

  @par Reference Specification:
  [Lenovo Desktop OEM BIOS Services Specification, Version 2.7](https://console.box.lenovo.com/Enterprise Space/BIOS Team/BIOS Spec/20 Latest Version/Lenovo Desktop OEM BIOS Services Specification 2.7.doc)

**/

#include <Efi.h>
#include <Token.h>
#include <AmiDxeLib.h>
#include <SwSmi534D0040.h>
#include <Protocol\SmmSwDispatch2.h>
#include <Protocol\OemSwSmiDispatchProtocol.h>
#include <Library\LnvOemSwSmiLib.h>


///
/// Provided to access NVRAM by utilities, for example, SR, WMI and so on.
///
BIOS_SWSMI_CONTEXT NvramRelatedSubSmiFunc[] = {
//    BL  , PswRetry   ,PswRetryMaxCnt, Report0199Error ,      SubFunction
    {0,  0x00,         0x00,         FALSE,    ComputeandUpdateNvRamCheckSumInSwSmi},
    {1,  0x00,         0x03,         FALSE,    ChangePrimaryBootSequenceSwSmi},  //EIP148382_SRWIN&SRDOS_Problem Ken change
    {2,  0x00,         0x03,         FALSE,    ChangeErrorBootSequenceSwSmi},    //EIP148382_SRWIN&SRDOS_Problem Ken change
    {3,  0x00,         0x03,         FALSE,    ChangeAutoMaticBootSequenceSwSmi},  //EIP148382_SRWIN&SRDOS_Problem Ken change
#if (LEN_TCG_SUPPORT && LENTCPA_SUPPORT)
    //Change the value of setup item "TCG Security Feature"
    {4,  0x00,         0x03,         FALSE,    ChangeTCGSetupItemVaule},
#endif
    //Change the value of setup item "Pre-Allocated Memory Size"
    {5,  0x00,         0x03,         FALSE,    LnvOemSwsmiLibSubFunction},
    {6,  0x00,         0x03,         FALSE,    LEMChangeKeyboardLessOperationItemValueSwSmi},    //EIP148382_SRWIN&SRDOS_Problem Ken change
    {8,  0x00,         0x03,         FALSE,    LEMChangeFloppyDriveAItemValueSwSmi},
    {9,  0x00,         0x03,         FALSE,    LEMSrdosF9LoadSetupDefault},
    {10,  0x00,         0x03,         TRUE,     lenovoStoreSetupFunction},
    {11,  0x00,         0x03,         TRUE,     lenovoReStoreSetupFunction},
    //Change the value of setup item "Configure SATA as"
    {12,  0x00,         0x03,         FALSE,    LnvOemSwsmiLibSubFunction},
    {13,  0x00,         0x03,         FALSE,    ChangeEndOfPostFlagSwSmi},  //EIP148382_SRWIN&SRDOS_Problem Ken change
#if defined (UpdateSerial_NUM_SUPPORT) && UpdateSerial_NUM_SUPPORT
    {14,  0x00,         0x00,         FALSE,    ChangeDisplayStyleofSystemSerialNum},
#endif
    //Sub-15: Permanently Disable PC-Doctor InRom
    
    //Sub-16: Intel manageability <Reset>
    //change the setting of BIOS setup ->advanced->Intel manageability->Intel manageability Reset
    {16,  0x00,         0x03,         FALSE,    LnvOemSwsmiLibSubFunction},
#if defined CSM_SUPPORT && CSM_SUPPORT == 1      
    {17,  0x00,         0x03,         FALSE,    ChangeLaunchCSMSetupItemValue},
#endif
#if ( (defined SecureBoot_SUPPORT) && SecureBoot_SUPPORT ==1)
    {18,  0x00,         0x03,         FALSE,    ChangeSecureBootSetupItemValue},
#endif
#if ( defined (LEMSecureFlash_SUPPORT) && LEMSecureFlash_SUPPORT) //LEM_SK_D20150414_ImproveForPurley ++
    {19,  0x00,         0x03,         FALSE,    ChangeSecureFlashRollBackItemValue},
#endif
    {20,  0x00,         0x03,         FALSE,    ChangeOSDefaultSetupItemValue},
    {21,  0x00,         0x00,         FALSE,    ReadOSDefaultSetupItemValue},
    //Change the value of item "Boot Agent"
    {22,  0x00,         0x03,         FALSE,    ChangeBootAgentItemValue},
#if (LEN_TCG_SUPPORT && LENTCPA_SUPPORT)
    //Change the value of setup item "Clear TCG Security Feature"
    {23,  0x00,         0x03,         FALSE,    ChangeClearTCGItemVaule},
    //Change the value of setup item "Physical Presence for Clear"
    {24,  0x00,         0x03,         FALSE,    ChangePPForClearItemVaule},
#endif
    {25,  0x00,         0x03,         FALSE,    ChangePXEIPV4ItemValue},
    {26,  0x00,         0x03,         FALSE,    ChangePXEIPV6ItemValue},
#if defined CSM_SUPPORT && CSM_SUPPORT == 1
    {27,  0x00,         0x03,         FALSE,    ChangeBootModeValue},
#endif  //#if defined CSM_SUPPORT && CSM_SUPPORT == 1
    {28,  0x00,         0x03,         FALSE,    ChangeBootPriorityValue},
    {29,  0x00,         0x03,         FALSE,    ChangeManufactureBootSequenceSwSmi},
//#if defined Computrace_SUPPORT && Computrace_SUPPORT == 1   
#if defined Computrace_Version && Computrace_Version == 2 
    {30,  0x00,         0x03,         FALSE,    ChangeComputraceModeItem},
#endif 
    //Sub-31: Change item "Intel(R) Manageability Control"
    
    //Sub-32: Get the status of SVP mode
    {32,  0x00,         0x03,         FALSE,    GetCustomPSWMode},
    {33,  0x00,         0x03,         FALSE,    ChangeCustomPSWMode},
    {34,  0x00,         0x03,         FALSE,    ChangeMaxPSWAttempts},
    {35,  0x00,         0x03,         FALSE,    ChangeChangePasswordTime},
    //change item "Windows Modern Standby"
    {36,  0x00,         0x03,         FALSE,    LnvOemSwsmiLibSubFunction},
#if defined ExBootSequence_SUPPORT && ExBootSequence_SUPPORT == 1
    {37,  0x00,         0x03,         FALSE,    ChangeFirstBootDeviceSwSmi},
#endif
    {38,  0x00,         0x03,         FALSE,     ChangeBlockSIDAuthenticationitem},     //EIP602718 [Lenovo][M90a-2] Add Block SID & MS L3 patch code +
    {39,  0x00,         0x03,         FALSE,     ChangeSecureCorePCLevel3item},         //EIP602718 [Lenovo][M90a-2] Add Block SID & MS L3 patch code +
    {127,  0x00,         0x00,         FALSE,    EnterSetup},
    {128,  0x00,         0x00,         FALSE,    ReadRequireAdminPassSetupItemValue},
    {129,  0x00,         0x00,         FALSE,    CheckHdpEraseFeatureSupport},
#if (LEN_TCG_SUPPORT && LENTCPA_SUPPORT)
    {130,  0x00,         0x03,         FALSE,    ChangePHRandomizationSetupItemValue}, 
#endif   
    {162,  0x00,         0x03,         FALSE,    ChangeAbove4gDecode},
    //Change "Configure sSATA as" setting
    {163,  0x00,         0x03,         FALSE,    LnvOemSwsmiLibSubFunction},
    {164,  0x00,         0x03,         FALSE,    ChangeEHCIHandOff},
    //Change "After Power Loss" setting
    {165,  0x00,         0x03,         FALSE,    LnvOemSwsmiLibSubFunction},
    //Change "Card Reader" setting
    {166,  0x00,         0x03,         FALSE,    LnvOemSwsmiLibSubFunction},
    {167,  0x00,         0x03,         FALSE,    ChangeStorageOpromLaunchmode},
    //Change HDD "Hot Plug" setting
    {169,  0x00,         0x03,         FALSE,    LnvOemSwsmiLibSubFunction},
//#if defined LEMDeviceGuard_SUPPORT && LEMDeviceGuard_SUPPORT == 1
    {170,  0x00,         0x03,         FALSE,    SetBIOSSetupSettingWindowsGuard},
//#endif
    //Change ThunderBolt "Card Location" setting
    {171,  0x00,         0x03,         FALSE,    LnvOemSwsmiLibSubFunction},
    //Change "xHCI Mode" setting
    {172,  0x00,         0x03,         FALSE,    LnvOemSwsmiLibSubFunction},
    //Change "MMIOHBase" setting
    {173,  0x00,         0x03,         FALSE,    LnvOemSwsmiLibSubFunction},
    //Change "PCIESlotX" setting
    {174,  0x00,         0x03,         FALSE,    LnvOemSwsmiLibSubFunction},
    
    //Sub-175: Set BIOS setup setting - "Surround View"
    {175,  0x00,         0x03,         FALSE,    LnvOemSwsmiLibSubFunction},
    
    //Sub-179: Set Secure Boot Mode
    {179,  0x00,         0x03,         FALSE,    LenovoSetSecureBootMode},
    
    {178,  0x00,         0x03,         FALSE,    LnvSetBIOSSetupSettingLanguage},
    {253,  0x00,         0x03,         FALSE,    LnvOemSwsmiLibSubFunction},   //Misc0 function
    {254,  0x00,         0x03,         FALSE,    LnvOemSwsmiLibSubFunction},   //Misc1 function
    {255,  0x00,         0x03,         FALSE,    LnvOemSwsmiLibSubFunction}    //Misc2 function
 
};

/**
    NvRamRelatedSwSmiHandler
        Nvram related 0040 Smm Function

    @param EFI_OEM_SWSMI_CPU_STATE       *OemSwSmiCpuState
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
NvRamRelatedSwSmiHandler(
    IN OUT EFI_OEM_SWSMI_CPU_STATE    *pOemSwSmiCpuState
)
{
    EFI_STATUS     Status = EFI_SUCCESS;
    UINT8    RegBL = (UINT8)(pOemSwSmiCpuState->RegEBX & 0x000000FF);
    UINTN    BiosSwSmiCnt = sizeof(NvramRelatedSubSmiFunc)/sizeof(BIOS_SWSMI_CONTEXT);
    UINTN    Index = 0;
    BIOS_SWSMI_CONTEXT  *pNvramRelatedSubSmiFunc = NvramRelatedSubSmiFunc;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] NvRamRelatedSwSmiHandler \n"));
    
    pOemSwSmiCpuState->RegEAX = 0;
    
    for(Index=0; Index<BiosSwSmiCnt; Index++, pNvramRelatedSubSmiFunc++)
    {
        if(RegBL == pNvramRelatedSubSmiFunc->SubFuncInBL)
        {
            //Check system password firstly if needed.
            if(pNvramRelatedSubSmiFunc->PswRetryMaxCnt != 0)
            {
                Status = HandleInputPassword(\
                        pOemSwSmiCpuState, \
                        pNvramRelatedSubSmiFunc->Report0199Error, \
                        &(pNvramRelatedSubSmiFunc->PswRetryCnt) ,\
                        &(pNvramRelatedSubSmiFunc->PswRetryMaxCnt)\
                        );
            }
            if(!EFI_ERROR(Status)){
                LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] RegBL=%x \n" , pNvramRelatedSubSmiFunc->SubFuncInBL));
                Status = pNvramRelatedSubSmiFunc->SubFunction(pOemSwSmiCpuState);
            }
            break;
        }
    }
    
    if(EFI_ERROR(Status)) pOemSwSmiCpuState->RegEAX |= BIT30;   //BIT30 = 1 if SMI failed
    if(Index >= BiosSwSmiCnt)
    {
        Status = EFI_UNSUPPORTED;
        pOemSwSmiCpuState->RegEAX |= (BIT2 | BIT30);
    }
    
    return Status;
}

/**
    InSmmFunction
        Smm Function

    @param IN EFI_HANDLE       ImageHandle,
    @param IN EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS InSmmFunction(EFI_HANDLE ImageHandle, EFI_SYSTEM_TABLE *SystemTable)
{
    EFI_STATUS    Status;
    EFI_HANDLE    Handle = NULL;
    EFI_OEM_SWSMI_DISPATCH_PROTOCOL  *pOemSwSmiDispatchProtocol = NULL;
    EFI_OEM_SWSMI_DISPATCH_CONTEXT   BiosSwSmiContext = { \
                                         NVRAM_RELATED_SW_SMI_VALUE,
                                         OemSwSmiValueWidthDword ,
                                         NvRamRelatedSwSmiHandler};
    
    
    InitAmiSmmLib( ImageHandle, SystemTable );

    Status = pSmst->SmmLocateProtocol( \
                        &gEfiOemSwSmiDispatchProtocolGuid, NULL, &pOemSwSmiDispatchProtocol);
    if(EFI_ERROR(Status))  return    Status;
    
    //register Swsmi
    Status = pOemSwSmiDispatchProtocol->Register(
            pOemSwSmiDispatchProtocol,
            &BiosSwSmiContext,
            &Handle
    );
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] OemSwSmi Register SMI(0x%x) = %r \n" , BiosSwSmiContext.OemSwSmiValue ,Status));
    
    return Status;
}

/**
    BiosSwSmi534D0040EntryPoint
        The Entry point of SW SMI 534D0040

    @param IN EFI_HANDLE       ImageHandle,
    @param IN EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS BiosSwSmi534D0040EntryPoint(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
    )
{
    InitAmiLib(ImageHandle,SystemTable);
    
    
    return InitSmmHandler(ImageHandle, SystemTable, InSmmFunction, NULL);
}

//*****************************************************************************
//*****************************************************************************
//**                                                                         **
//**  (C)Copyright 1985-2019, American Megatrends Software(KunShan) Co.,Ltd  **
//**                                                                         **
//**                           All Rights Reserved.                          **
//**                                                                         **
//**  Room 2101, Building 1, No. 198, Changjiang Middle Road, Kunshan City,  **
//**                          Jiangsu, China 215301                          **
//**                                                                         **
//**                         Phone (86)-512-57360204                         **
//**                                                                         **
//*****************************************************************************
//*****************************************************************************
