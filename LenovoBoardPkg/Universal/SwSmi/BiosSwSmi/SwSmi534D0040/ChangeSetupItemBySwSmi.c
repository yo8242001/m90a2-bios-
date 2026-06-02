//******************************************************************************
//******************************************************************************
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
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
#include <EFI.h>
#include <token.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
//EIP573531 [USI][Lenovo-AIO][M90a-2][Internal] Sr tool SMI porting. >>
#include <Setup/MeSetup.h>
#include <SetupVariable.h>
//EIP573531 [USI][Lenovo-AIO][M90a-2][Internal] Sr tool SMI porting. <<
#include <Protocol\OemSwSmiDispatchProtocol.h>
//EIP568882 [USI][Lenovo-AIO][M90a-2] BIOS Item "After Power loss" test fail >>++
#include <Setup.h> 
#include <AmiSetupVariable.h>
//EIP568882 [USI][Lenovo-AIO][M90a-2] BIOS Item "After Power loss" test fail <<+

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    LEMChangePreAllocatedMemSizeItemValue
        Change the value of setup item "Pre-Allocated Memory Size"

    EAX : 0x534D0040
    BL  : 0x05
    ECX =   0 - Set the value to "32MB"
            1 - Set the value to "64MB"
            2 - Set the value to "128MB"
            3 - Set the value to "256MB"
            4 - Set the value to "512MB"
            5 - Set the value to "1024MB"
 
    @param EFI_OEM_SWSMI_CPU_STATE       *OemSwSmiCpuState
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
LEMChangePreAllocatedMemSizeItemValue(
    IN EFI_OEM_SWSMI_CPU_STATE *OemSwSmiCpuState
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINT32                      RegECX = OemSwSmiCpuState->RegECX;
    
    
    //NEED OEM+ODM Porting!!!
    //"OEM need to update them according to different platform."
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo Need Oem Porting]  change setup item Pre-Allocated Memory Size \n"));

//EIP573531 [USI][Lenovo-AIO][M90a-2][Internal] Sr tool SMI porting. >>
    SA_SETUP            SaSetup;
    UINTN               SetupSize = sizeof(SA_SETUP);
    UINT32              SetupAttr;
    EFI_GUID            SetupGuid = SA_SETUP_GUID;

    Status = pRS->GetVariable(L"SaSetup", &SetupGuid, &SetupAttr, &SetupSize, &SaSetup);
    if (EFI_ERROR(Status)) {
        OemSwSmiCpuState->RegEAX = 0x80000000;
        return Status;
    }

    switch (RegECX) {
    case 0:  //32MB
        SaSetup.IgdDvmt50PreAlloc = 1;
        break;
    case 1:  //64MB
        SaSetup.IgdDvmt50PreAlloc = 2;
        break;
    case 2:  //128MB
        SaSetup.IgdDvmt50PreAlloc = 3;
        break;
    case 3:  //256MB
        SaSetup.IgdDvmt50PreAlloc = 4;
        break;
    case 4:  //512MB
        SaSetup.IgdDvmt50PreAlloc = 5;
        break;
//EIP575668 [USI][Lenovo-AIO][M90a-2] Pre-Allocated Memory Size item value has error. >>
//    case 5:  //1024MB
//        SaSetup.IgdDvmt50PreAlloc = 6;
//        break;
//EIP575668 [USI][Lenovo-AIO][M90a-2] Pre-Allocated Memory Size item value has error. <<
    default:
        Status = EFI_INVALID_PARAMETER;
        OemSwSmiCpuState->RegEAX |= (BIT2 | BIT30);
        return Status;
        break;
    }

    Status = pRS->SetVariable(L"SaSetup", &SetupGuid,  SetupAttr,  SetupSize, &SaSetup);
    if (EFI_ERROR(Status)) {
        OemSwSmiCpuState->RegEAX = 0x80000000;
        return Status;
    }
//EIP573531 [USI][Lenovo-AIO][M90a-2][Internal] Sr tool SMI porting. <<

    return Status;
}

/**
    LEMChangeSataConfigurationModeItemValue
        Change the value of setup item "Configure SATA as"

    EAX : 0x534D0040
    BL  : 0x0C
    ECX =   0 - Set the value to "IDE"
            1 - Set the value to "AHCI"
            2 - Set the value to "RAID"
            
    @param EFI_OEM_SWSMI_CPU_STATE       *OemSwSmiCpuState
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
LEMChangeSataConfigurationModeItemValue(
    IN EFI_OEM_SWSMI_CPU_STATE *OemSwSmiCpuState
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINT32                      RegECX = OemSwSmiCpuState->RegECX;
    
//EIP573531 [USI][Lenovo-AIO][M90a-2][Internal] Sr tool SMI porting. >>
    PCH_SETUP                   PchSetup;
    UINT32                      Attribute;  
    UINTN                       PchSetupSize = sizeof(PCH_SETUP) ;
    //0 is Set the value to IDE
    //1 is Set the value to AHCI
    //2 is Set the value to RAID
    //3 is Set the Value to Intel(R) RST with Intel(R) Optane
    Status = pRS->GetVariable(L"PchSetup", &gPchSetupVariableGuid, &Attribute, &PchSetupSize, &PchSetup);
    if (EFI_ERROR(Status)) goto _LenovoSetupPreAllocatedMemExit;
    
    if (RegECX != 0 && RegECX != 1 && RegECX != 2 && RegECX != 3) 
    {
        Status = EFI_INVALID_PARAMETER;
        OemSwSmiCpuState->RegEAX |= (BIT2 | BIT30);
        return Status;
    }
    switch (RegECX) 
    {
        case 0:
            break;
        case 1:
            PchSetup.SataInterfaceMode = 0;
            break;
        case 2:
            PchSetup.SataInterfaceMode = 1;
            break;
        case 3:
            PchSetup.SataInterfaceMode = 1;
            break;
        default:
            break;
    }    
    //NEED OEM+ODM Porting!!!
    //"OEM need to update them according to different platform."
/*
    SETUP_DATA  *pSetupData;
    
    //Get variable
    ...
    
    //Modify variable
    switch (RegECX) 
    {
        case 0:
            pSetupData->SataMode = 1;
            break;
        case 1:
            pSetupData->SataMode = 2;
            break;
        case 2:
            pSetupData->SataMode = 3;
            break;
        default:
            break;
    }
   
    //Set variable
    ...
*/  
    Status = pRS->SetVariable(L"PchSetup", &gPchSetupVariableGuid, Attribute, PchSetupSize, &PchSetup);
    LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo Need Oem Porting]  change setup item Configure SATA as \n"));
    
_LenovoSetupPreAllocatedMemExit:
    if (EFI_ERROR(Status))
    {
        OemSwSmiCpuState->RegEAX |= (BIT3 | BIT30);
    }
//EIP573531 [USI][Lenovo-AIO][M90a-2][Internal] Sr tool SMI porting. <<

    return Status;
}

/**
    LEMChangeMEStateSetupItem
        This SMI is used to change the setting of BIOS setup ->advanced->Intel manageability->Intel manageability Reset. 
        After changing to [Enabled], BIOS will un-configuration MEBX. 
        This SMI won't affect the design of Intel manageability Reset that the item will automatically change to [Disabled] after change to [Enabled].

    EAX : 0x534D0040
    BL  : 0x10
    ECX =   0 - Item "Intel manageability Reset" is set to [Disabled]
            1 - Item "Intel manageability Reset" is set to [Enabled]

    @param EFI_OEM_SWSMI_CPU_STATE       *OemSwSmiCpuState
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
LEMChangeMEStateSetupItem(
    IN EFI_OEM_SWSMI_CPU_STATE *OemSwSmiCpuState
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINT32                      RegECX = OemSwSmiCpuState->RegECX;
    
    
    //NEED OEM+ODM Porting!!!
    //"OEM need to update them according to different platform."

//EIP573531 [USI][Lenovo-AIO][M90a-2][Internal] Sr tool SMI porting. >>	
	UINTN                   VariableSize = 0,size = 0;    
	ME_SETUP                MeSetup;
    UINT32                  SetupAttr = 0; 
        
    //Get Setup Variable
    VariableSize = sizeof(ME_SETUP);
    Status = pRS->GetVariable( L"MeSetup", &gMeSetupVariableGuid, &SetupAttr, &VariableSize, &MeSetup);
    if (EFI_ERROR(Status)) return Status;
          
    switch(RegECX)
    {
    //if BootAgentCallback is changed, this function must be modified, too.
        case 0:
            MeSetup.UnConfigureMe = 0;
            break;
                
        case 1:         
            MeSetup.UnConfigureMe = 1;
            break;
                
        default:
            break;
    }

    //Set Setup Variable    
    Status = pRS->SetVariable ( L"MeSetup", &gMeSetupVariableGuid, SetupAttr, VariableSize, &MeSetup);
//EIP573531 [USI][Lenovo-AIO][M90a-2][Internal] Sr tool SMI porting. <<
	
    LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo Need Oem Porting]  change setup item Intel manageability Reset \n"));
    
    return Status;
}

/**
    LEMChangesSataConfigurationModeItemValue
        Set BIOS setup item "Configure sSATA as"

    EAX : 0x534D0040
    BL  : 0xA3
    ECX =   0 - the item is set to IDE
            1- the item is set to AHCI
            2- the item is set to RAID
            
    @param EFI_OEM_SWSMI_CPU_STATE       *OemSwSmiCpuState
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
LEMChangesSataConfigurationModeItemValue(
    IN EFI_OEM_SWSMI_CPU_STATE *OemSwSmiCpuState
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINT32                      RegECX = OemSwSmiCpuState->RegECX;
    
    
    //NEED OEM+ODM Porting!!!
    //"OEM need to update them according to different platform."
/*
    SETUP_DATA  *pSetupData;
    
    //Get variable
    ...
    
    //Modify variable
    switch (RegECX) 
    {
        case 0:
            pSetupData->sSataMode = 1;
            break;
        case 1:
            pSetupData->sSataMode = 2;
            break;
        case 2:
            pSetupData->sSataMode = 3;
            break;
        default:
            break;
    }
   
    //Set variable
    ...
*/  
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo Need Oem Porting]  change setup item Configure sSATA as \n"));
    
    return Status;
}

/**
    LEMChangeAfterPowerLossItemValue
        Set BIOS setup setting "AfterPowerLoss"

    EAX : 0x534D0040
    BL  : 0xA5
    ECX = 0, the item is set to Power On
          1, the item is set to Power Off
          2, the item is set to Last State
    
    @param EFI_OEM_SWSMI_CPU_STATE       *OemSwSmiCpuState
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
LEMChangeAfterPowerLossItemValue(
    IN EFI_OEM_SWSMI_CPU_STATE *OemSwSmiCpuState
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINT32                      RegECX = OemSwSmiCpuState->RegECX;
    
    
    //NEED OEM+ODM Porting!!!
    //"OEM need to update them according to different platform."
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo Need Oem Porting]  change setup item After Power Loss \n"));
    
    //EIP568882 [USI][Lenovo-AIO][M90a-2] BIOS Item "After Power loss" test fail >>++
        SETUP_DATA          SetupData;
        UINTN               SetupSize = sizeof(SETUP_DATA);
        UINT32              SetupAttr;
        EFI_GUID            SetupGuid = SETUP_GUID;

        Status = pRS->GetVariable(L"Setup", &SetupGuid, &SetupAttr, &SetupSize, &SetupData);
        if (EFI_ERROR(Status)) {
            OemSwSmiCpuState->RegEAX = 0x80000000;
            return Status;
        }

        switch (RegECX) {
        case 0:  //Power On
            SetupData.AC_Support = 0;
            break;
        case 1:  //Power Off
            SetupData.AC_Support = 1;
            break;
        case 2:  //Last State
            SetupData.AC_Support = 2;
            break;
        default:
            Status = EFI_INVALID_PARAMETER;
            OemSwSmiCpuState->RegEAX |= (BIT2 | BIT30);
            return Status;
            break;
        }

        Status = pRS->SetVariable(L"Setup", &SetupGuid,  SetupAttr,  SetupSize, &SetupData);
        if (EFI_ERROR(Status)) {
            OemSwSmiCpuState->RegEAX = 0x80000000;
            return Status;
        }
    //EIP568882 [USI][Lenovo-AIO][M90a-2] BIOS Item "After Power loss" test fail <<++
    
    return Status;
}

/**
    LEMChangeCardReaderItemValue
        Change "Card Reader" setting

    EAX : 0x534D0040
    BL  : 0xA6
    ECX = 0, the item is et to Disabled
          1, the item is set to Enabled
     
    @param EFI_OEM_SWSMI_CPU_STATE       *OemSwSmiCpuState
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
LEMChangeCardReaderItemValue(
    IN EFI_OEM_SWSMI_CPU_STATE *OemSwSmiCpuState
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINT32                      RegECX = OemSwSmiCpuState->RegECX;
    
    
    //NEED OEM+ODM Porting!!!
    //"OEM need to update them according to different platform."
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo Need Oem Porting]  change setup item Card Reader \n"));

//EIP573531 [USI][Lenovo-AIO][M90a-2][Internal] Sr tool SMI porting. >>
    SETUP_DATA          SetupData;
    UINTN               SetupSize = sizeof(SETUP_DATA);
    UINT32              SetupAttr;
    EFI_GUID            SetupGuid = SETUP_GUID;

    Status = pRS->GetVariable(L"Setup", &SetupGuid, &SetupAttr, &SetupSize, &SetupData);
    if (EFI_ERROR(Status)) {
        OemSwSmiCpuState->RegEAX = 0x80000000;
        return Status;
    }

    switch (RegECX) {
    case 0:  //Disabled
        SetupData.CardReader = 0;
        break;
    case 1:  //Enabled
        SetupData.CardReader = 1;
        break;
    default:
        Status = EFI_INVALID_PARAMETER;
        OemSwSmiCpuState->RegEAX |= (BIT2 | BIT30);
        return Status;
        break;
    }

    Status = pRS->SetVariable(L"Setup", &SetupGuid,  SetupAttr,  SetupSize, &SetupData);
    if (EFI_ERROR(Status)) {
        OemSwSmiCpuState->RegEAX = 0x80000000;
        return Status;
    }
//EIP573531 [USI][Lenovo-AIO][M90a-2][Internal] Sr tool SMI porting. <<
   
    return Status;
}

/**
    LEMChangeHDDHotPlugItemValue
        Set BIOS setup setting - HDD hotplug
        This SMI is used to enable/disable HDD hotplug SMI.
        This SMI be executed before or after MFGDONE is set

    EAX : 0x534D0040
    BL  : 0xA9
    ECX  -Bit[0] for SATA port1 = 0 - Disable  1 - Enable
    ECX  -Bit[1] for SATA port2 = 0 - Disable  1 - Enable
    ECX  -Bit[2] for SATA port3 = 0 - Disable  1 - Enable
    ECX  -Bit[3] for SATA port4 = 0 - Disable  1 - Enable
    ECX  -Bit[4] for SATA port5 = 0 - Disable  1 - Enable
    ECX  -Bit[5] for SATA port6 = 0 - Disable  1 - Enable
    ECX  -Bit[6] for SATA port7 = 0 - Disable  1 - Enable
    ECX  -Bit[7] for SATA port8 = 0 - Disable  1 - Enable
    ECX  -Bit[8] for SATA port9 = 0 - Disable  1 - Enable
    ECX  -Bit[9] for SATA port10 = 0 - Disable  1 - Enable
    
    @param EFI_OEM_SWSMI_CPU_STATE       *OemSwSmiCpuState
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
LEMChangeHDDHotPlugItemValue(
    IN EFI_OEM_SWSMI_CPU_STATE *OemSwSmiCpuState
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINT32                      RegECX = OemSwSmiCpuState->RegECX;
    
    
    //NEED OEM+ODM Porting!!!
    //"OEM need to update them according to different platform."
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo Need Oem Porting]  change setup item Hot Plug \n"));
    
    return Status;
}

/**
    LEMChangeThunderBoltCardLocationItemValue
        Set BIOS setup setting - ThunderBolt "Card Location"

    EAX : 0x534D0040
    BL  : 0xAB
    ECX = 0,the item is set to Slot 1
    ECX = 1,the item is set to Slot 2
    ECX = 2,the item is set to Slot 3
    ECX = 3,the item is set to Slot 4
    ECX = 4,the item is set to Slot 5
    ECX = 5,the item is set to Slot 6
    ECX = 6,the item is set to Slot 7
    ECX = 7,the item is set to Slot 8
    ECX = 8,the item is set to Slot 9
    ECX = 9,the item is set to Slot 10
    
    @param EFI_OEM_SWSMI_CPU_STATE       *OemSwSmiCpuState
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
LEMChangeThunderBoltCardLocationItemValue(
    IN EFI_OEM_SWSMI_CPU_STATE *OemSwSmiCpuState
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINT32                      RegECX = OemSwSmiCpuState->RegECX;
    
    
    //NEED OEM+ODM Porting!!!
    //"OEM need to update them according to different platform."
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo Need Oem Porting]  change setup item Card Location \n"));
    
    return Status;
}

/**
    LEMChangexHCIModeItemValue
        For workstation scenario, change the Settin of "xHCI Mode"

    EAX : 0x534D0040
    BL  : 0xAC
    ECX = 0, the item is set to Smart Auto
    ECX = 1, the item is set to Auto
    ECX = 2, the item is set to Enabled
    ECX = 3, the item is set to Disabled
    ECX = 4, the item is set to Manual
    
    @param EFI_OEM_SWSMI_CPU_STATE       *OemSwSmiCpuState
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
LEMChangexHCIModeItemValue(
    IN EFI_OEM_SWSMI_CPU_STATE *OemSwSmiCpuState
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINT32                      RegECX = OemSwSmiCpuState->RegECX;
    
    
    //NEED OEM+ODM Porting!!!
    //"OEM need to update them according to different platform."
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo Need Oem Porting]  change setup item xHCI Mode \n"));
    
    return Status;
}

/**
    LEMChangeMMIOHBaseItemValue
        Set BIOS setup setting - "MMIOHBase"
        For workstation scenario

    EAX : 0x534D0040
    BL  : 0xAD
    ECX = 0, the item is set to 1T
    ECX = 1, the item is set to 4T
    ECX = 2, the item is set to 16T
    ECX = 3, the item is set to 24T
    ECX = 4, the item is set to 40T
    ECX = 5, the item is set to 56T
    
    @param EFI_OEM_SWSMI_CPU_STATE       *OemSwSmiCpuState
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
LEMChangeMMIOHBaseItemValue(
    IN EFI_OEM_SWSMI_CPU_STATE *OemSwSmiCpuState
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINT32                      RegECX = OemSwSmiCpuState->RegECX;
    
    
    //NEED OEM+ODM Porting!!!
    //"OEM need to update them according to different platform."
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo Need Oem Porting]  change setup item MMIOHBase \n"));
    
    return Status;
}

/**
    LEMChangePCIESlotXItemValue
        Set BIOS setup setting - "PCIESlotX"
        to set PCIe slot PCIe or VMD

    EAX : 0x534D0040
    BL  : 0xAE
    ECX = Bit[0] for PCIESlot1 = 0-PCIE 1-VMD
          Bit[1] for PCIESlot2 = 0-PCIE 1-VMD
          Bit[2] for PCIESlot3 = 0-PCIE 1-VMD
          Bit[3] for PCIESlot4 = 0-PCIE 1-VMD
          Bit[4] for PCIESlot5 = 0-PCIE 1-VMD
          Bit[5] for PCIESlot6 = 0-PCIE 1-VMD
          Bit[6] for PCIESlot7 = 0-PCIE 1-VMD
          Bit[7] for PCIESlot8 = 0-PCIE 1-VMD
          Bit[8] for PCIESlot9 = 0-PCIE 1-VMD
          Bit[9] for PCIESlot10 = 0-PCIE 1-VMD
          Bit[10] for PCIESlot11 = 0-PCIE 1-VMD
          Bit[11] for PCIESlot12 = 0-PCIE 1-VMD
          Bit[12] for M2Slot1 = 0-PCIE 1-VMD
          Bit[13] for M2Slot2 = 0-PCIE 1-VMD
          Bit[14] for M2Slot3 = 0-PCIE 1-VMD
          Bit[15] for M2Slot4 = 0-PCIE 1-VMD
          
    @param EFI_OEM_SWSMI_CPU_STATE       *OemSwSmiCpuState
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
LEMChangePCIESlotXItemValue(
    IN EFI_OEM_SWSMI_CPU_STATE *OemSwSmiCpuState
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINT32                      RegECX = OemSwSmiCpuState->RegECX;
    
    
    //NEED OEM+ODM Porting!!!
    //"OEM need to update them according to different platform."
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo Need Oem Porting]  change setup item PCIESlotX \n"));
    
    return Status;
}

/**
    Set BIOS setup setting - "Surround View"
        to set AMD produict Surround View option

    EAX : 0x534D0040
    BL  : 0xAF
    ECX = 0 Disabled
          1 Enabled
          
    @param EFI_OEM_SWSMI_CPU_STATE       *OemSwSmiCpuState
    
    @retval EFI_STATUS
        EAX - bit 3 = 1 if the item can't be found
    
**/
EFI_STATUS
LEMSetBiosSetupSettingSurroundView(
    IN EFI_OEM_SWSMI_CPU_STATE *OemSwSmiCpuState
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINT32                      RegECX = OemSwSmiCpuState->RegECX;
    
    
    //NEED OEM+ODM Porting!!!
    //"OEM need to update them according to different platform."
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo Need Oem Porting] Set BIOS setup setting - Surround View \n"));
    
    return Status;
}

/**
    LEMChangeMisc0Setting
        Set BIOS Setup setting - Misc0 function
        to change the setting which defined by your project.

    EAX : 0x534D0040
    BL  : 0xFD
    ECX = Bit[0] for option 1
          Bit[1] for option 2
          Bit[2] for option 3
          Bit[3] for option 4
          Bit[4] for option 5
          Bit[5] for option 6
          Bit[6] for option 7
          Bit[7] for option 8
          
    @param EFI_OEM_SWSMI_CPU_STATE       *OemSwSmiCpuState
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
LEMChangeMisc0Setting(
    IN EFI_OEM_SWSMI_CPU_STATE *OemSwSmiCpuState
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINT32                      RegECX = OemSwSmiCpuState->RegECX;
    
    
    //NEED OEM+ODM Porting!!!
    //"OEM need to update them according to different platform."
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo Need Oem Porting]  Misc0 function is working and Enter LemChangeSetting \n"));
    
    if(Status == EFI_NOT_FOUND) OemSwSmiCpuState->RegEAX |= BIT3;
    if (EFI_ERROR(Status)) OemSwSmiCpuState->RegEAX |= BIT30;
    
    return Status;
}

/**
    LEMChangeMisc1Setting
        Set BIOS Setup setting - Misc1 Function
        to change the setting which defined by your project.

    EAX : 0x534D0040
    BL  : 0xFE
    ECX = Bit[0] for option 1
          Bit[1] for option 2
          Bit[2] for option 3
          Bit[3] for option 4
          Bit[4] for option 5
          Bit[5] for option 6
          Bit[6] for option 7
          Bit[7] for option 8
          
    @param EFI_OEM_SWSMI_CPU_STATE       *OemSwSmiCpuState
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
LEMChangeMisc1Setting(
    IN EFI_OEM_SWSMI_CPU_STATE *OemSwSmiCpuState
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINT32                      RegECX = OemSwSmiCpuState->RegECX;
    
    
    //NEED OEM+ODM Porting!!!
     //"OEM need to update them according to different platform."
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo Need Oem Porting]  Misc1 function is working and Enter LemChangeSetting \n"));
    
    if(Status == EFI_NOT_FOUND) OemSwSmiCpuState->RegEAX |= BIT3;
    if (EFI_ERROR(Status)) OemSwSmiCpuState->RegEAX |= BIT30;
    
    return Status;
}

/**
    LEMChangeMisc2Setting
        Set BIOS Setup setting - Misc2 Function
        to change the setting which defined by your project.

    EAX : 0x534D0040
    BL  : 0xFF
    ECX = Bit[0] for option 1
          Bit[1] for option 2
          Bit[2] for option 3
          Bit[3] for option 4
          Bit[4] for option 5
          Bit[5] for option 6
          Bit[6] for option 7
          Bit[7] for option 8
          
    @param EFI_OEM_SWSMI_CPU_STATE       *OemSwSmiCpuState
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
LEMChangeMisc2Setting(
    IN EFI_OEM_SWSMI_CPU_STATE *OemSwSmiCpuState
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINT32                      RegECX = OemSwSmiCpuState->RegECX;
    
    
    //NEED OEM+ODM Porting!!!
    //"OEM need to update them according to different platform."
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo Need Oem Porting]  Misc2 function is working and Enter LemChangeSetting \n"));
    
    if(Status == EFI_NOT_FOUND) OemSwSmiCpuState->RegEAX |= BIT3;
    if (EFI_ERROR(Status)) OemSwSmiCpuState->RegEAX |= BIT30;
    
    return Status;
}


/**
    This SMI is used to change item "Windows Modern Standby"

    EAX : 0x534D0040
    BL  : 0x24
    ECX = 0 - Disable Modern Standby
          1 - Enable Modern Standby
          
    @param EFI_OEM_SWSMI_CPU_STATE       *OemSwSmiCpuState
    
    @retval EFI_STATUS
        EAX - bit 3 = 1 if the item can't be found
    
**/
EFI_STATUS
LEMChangeTheItemWindowsModernStandby(
    IN EFI_OEM_SWSMI_CPU_STATE *OemSwSmiCpuState
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINT32                      RegECX = OemSwSmiCpuState->RegECX;
//EIP573531 [USI][Lenovo-AIO][M90a-2][Internal] Sr tool SMI porting. >>
    SETUP_DATA                  SetupData;
    UINTN                       SetupSize = sizeof(SETUP_DATA);
    UINT32                      SetupAttr;
    EFI_GUID                    SetupGuid = SETUP_GUID;
//EIP573531 [USI][Lenovo-AIO][M90a-2][Internal] Sr tool SMI porting. <<
    
    //NEED OEM+ODM Porting!!!
    //"OEM need to update them according to different platform."
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo Need Oem Porting] change item - Windows Modern Standby \n"));

//EIP573531 [USI][Lenovo-AIO][M90a-2][Internal] Sr tool SMI porting. >>    
    Status = pRS->GetVariable(L"Setup", &SetupGuid, &SetupAttr, &SetupSize, &SetupData);
    if (EFI_ERROR(Status)) {
        OemSwSmiCpuState->RegEAX = 0x80000000;
        return Status;
    }

    switch (RegECX) {
    case 0:  //Disabled
        SetupData.LowPowerS0Idle = 0;
        break;
    case 1:  //Enabled
        SetupData.LowPowerS0Idle = 1;
        break;
    default:
        Status = EFI_INVALID_PARAMETER;
        OemSwSmiCpuState->RegEAX |= (BIT2 | BIT30);
        return Status;
        break;
    }

    Status = pRS->SetVariable(L"Setup", &SetupGuid,  SetupAttr,  SetupSize, &SetupData);
    if (EFI_ERROR(Status)) {
        OemSwSmiCpuState->RegEAX = 0x80000000;
        return Status;
    }
//EIP573531 [USI][Lenovo-AIO][M90a-2][Internal] Sr tool SMI porting. <<
    
    return Status;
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
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
