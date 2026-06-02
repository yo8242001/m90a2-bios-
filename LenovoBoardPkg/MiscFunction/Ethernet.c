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

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <AmiLib.h>
//EIP567015 [USI][Lenovo-AIO][M90a-2][Internal]LEM OEM porting - PART2. >>
#include <Library\AmiChipsetIoLib.h>
#include <Sb.h>
//EIP567015 [USI][Lenovo-AIO][M90a-2][Internal]LEM OEM porting - PART2. <<
//EIP594887 [USI][Lenovo-AIO][M90a2]System summary fail >>++
#if Project_Type != 0 // M838z, M930z
#include <AmiDxeLib.h>
#include <SetupVariable.h>
#endif
//EIP594887 [USI][Lenovo-AIO][M90a2]System summary fail <<++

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
  This function will check OnboardEthernetStatus .
  Setup\Main\System Summary\Onboard Ethernet
  
  @param[in] OnboardEthernetStatus   The status of OnboardEthernet should be put in.
                                     TRUE  : "Enabled"
                                     FALSE : "Disabled"

  @retval    EFI_STATUS
**/
EFI_STATUS 
GetOnboardEthernetValueRoutine(
  IN OUT BOOLEAN     *OnboardEthernetStatus
)
{
    EFI_STATUS      Status = EFI_SUCCESS;

//NEED OEM+ODM Porting!!!
//"OEM need to update them according to different platform."
    
    LEM_DEBUG (( DEBUG_VERBOSE ,
            "[!!!NEED OEM ODM PORTING!!!] you must porting the %a function according your project, if you have done it, please remove this \n" ,
            __FUNCTION__ )) ;
    
/*    
    SETUP_DATA      gSetupData;
    UINTN           VariableSize;
    EFI_GUID        gEfiSetupGuid = SETUP_GUID;
 
    VariableSize = sizeof(SETUP_DATA);
    Status = pRS->GetVariable(
            L"Setup",
            &gEfiSetupGuid,
            NULL,
            &VariableSize,
            &gSetupData
            ); 
    if(!EFI_ERROR(Status) && gSetupData.SBGbELan)
        *OnboardEthernetStatus = TRUE;
    
//After Porting Done, return EFI_SUCCESS; !!!
    return EFI_SUCCESS;
*/
//EIP594887 [USI][Lenovo-AIO][M90a2]System summary fail >>++
#if Project_Type != 0 // M838z, M930z    
    PCH_SETUP      	PchSetup;
    UINTN           VariableSize;
    EFI_GUID        PchSetupGuid = PCH_SETUP_GUID;	
 
//    InitAmiLib(ImageHandle, SystemTable);    
    VariableSize = sizeof(PCH_SETUP);
    Status = pRS->GetVariable( L"PchSetup", 
                               &PchSetupGuid, 
                               NULL, 
                               &VariableSize, 
                               &PchSetup);
    if(!EFI_ERROR(Status) && PchSetup.PchLan)      
        *OnboardEthernetStatus = TRUE;
#else
//EIP594887 [USI][Lenovo-AIO][M90a2]System summary fail <<++    
//EIP567015 [USI][Lenovo-AIO][M90a-2][Internal]LEM OEM porting - PART2. >>
    #if defined NetworkDeviceSelect && NetworkDeviceSelect == 1  
        if ((READ_PCI32(0x1, 0x0, 0x0, 0) == 0x816810EC) || (READ_PCI32(0x2, 0x0, 0x0, 0) == 0x816810EC) || (READ_PCI32(0x3, 0x0, 0x0, 0) == 0x816810EC))  //EIP510308 [USI][Lenovo-AIO][M90a] BIOS 11A has some lat out error with Layout spec V0.5 *
            *OnboardEthernetStatus = TRUE; 
    #else
        if (READ_PCI32(SB_LAN_BUS, SB_LAN_DEV, SB_LAN_FUN, 0) != 0xffffffff)
            *OnboardEthernetStatus = TRUE;
    #endif   
 
#endif //#if Project_Type != 0 // M838z, M930z //EIP594887 [USI][Lenovo-AIO][M90a2]System summary fail++
    return Status;
    
//    return EFI_NOT_READY;
//EIP567015 [USI][Lenovo-AIO][M90a-2][Internal]LEM OEM porting - PART2. <<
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
