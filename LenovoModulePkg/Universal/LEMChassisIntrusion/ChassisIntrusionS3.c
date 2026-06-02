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
// $Header:LenovoPkg\Universal\LEMChassisIntrusion\ChassisIntrusionS3.c   2013/11/05 15:14:11 Cliff $
//
// $Revision: 1 $
//
// $Date:2012/12/4 11:00:17  $
//******************************************************************************
// Revision History
// ----------------
// $Log:LenovoPkg\Universal\LEMChassisIntrusion\ChassisIntrusionS3.c $
//
// 1. 2013/11/05 15:14:11 Cliff $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: ChassisIntrusionS3.c
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <EFI.h>
#include <PEI.h> 
#include <AmiPeiLib.h>
#include <Token.h>
#include <AmiLib.h>
#include <ppi\CpuIo.h>
#include <Include/PPI/PciCfg.h>
#include <ppi\CspLibPpi.h>
#include <Ppi\EndOfPeiPhase.h>
#include <PPI\ReadOnlyVariable.h>       
#include <Setup.h>
#include <Library\LEMCSPLib.h>
#include <Library\LEMBoardLib.h>
#include <LEMChassisIntrusionLibSample.h>


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern  EFI_GUID                gPeiReadOnlyVariablePpiGuid ;
//extern  void SBLib_ResetSystem (IN EFI_RESET_TYPE        ResetType);

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
#define BIT_WAK_STS       0x8000
#define BIT_SLP_TYP_MASK  0x1C00

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
EFI_GUID gEfiEndOfPeiSignalPpiGuid = EFI_PEI_END_OF_PEI_PHASE_PPI_GUID ;

EFI_STATUS ChassisIntrusionS3Function(
    IN EFI_PEI_SERVICES  **PeiServices,
    IN EFI_PEI_NOTIFY_DESCRIPTOR *NotifyDescriptor,
    IN VOID    *NullPpi);

static EFI_PEI_NOTIFY_DESCRIPTOR ChassisIntrusionS3Notify[] =
{
    {
        EFI_PEI_PPI_DESCRIPTOR_NOTIFY_CALLBACK | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST,
        &gEfiEndOfPeiSignalPpiGuid,
        ChassisIntrusionS3Function
    }
};
//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
 
/**
    Procedure:   ClearS3
    Description: ClearS3
    
    @param EFI_PEI_SERVICES    **PeiServices
    
    @retval 
**/
VOID ClearS3(
EFI_PEI_SERVICES          **PeiServices
)
{
    // Clear WAK_STS bit
    IoWrite16((PM_BASE_ADDRESS + 0) , BIT_WAK_STS);

    // Set sleep type to S0
    IoWrite16(PM1A_CNT_BLK_ADDRESS, (IoRead16(PM1A_CNT_BLK_ADDRESS) & (~(BIT10+BIT11+BIT12))));
    return ;
}
 
/**
    Procedure:   ChassisIntrusionS3Function
    Description: Clear S3 then cold reset. 
    
    @param EFI_PEI_SERVICES    **PeiServices
    
    @retval 
**/
EFI_STATUS ChassisIntrusionS3Function(
    IN EFI_PEI_SERVICES  **PeiServices,
    IN EFI_PEI_NOTIFY_DESCRIPTOR *NotifyDescriptor,
    IN VOID    *NullPpi
)
{
    EFI_STATUS   Status = EFI_SUCCESS;

    //clear S3 state
    ClearS3(PeiServices);
    // do Hard reset        
//    SBLib_ResetSystem(EfiResetCold);
//    (*PeiServices)->ResetSystem(PeiServices);
    IoWrite8(0xcf9,0x0e);

    return  Status;
}
 
/**
    Procedure:   CheckS3
    Description: Check whether it is boot from s3 resume. 
    
    @param EFI_PEI_SERVICES    **PeiServices
    
    @retval 
**/
BOOLEAN CheckS3(
EFI_PEI_SERVICES          **PeiServices
)
{

    EFI_STATUS          Status;
    EFI_BOOT_MODE       BootMode;

    Status = (*PeiServices)->GetBootMode (
                                PeiServices,
                                &BootMode
                                );
    ASSERT_PEI_ERROR (PeiServices, Status);

    if(!EFI_ERROR(Status) && (BootMode == BOOT_ON_S3_RESUME))
        return TRUE;

  return FALSE;
}
 
/**
    Procedure:   ChassisIntrusionS3_Init
    Description: Module entry point,notify ppi callback
    
    @param EFI_FFS_FILE_HEADER    *FfsHeader
    @param EFI_PEI_SERVICES       **PeiServices
    
    @retval 
**/
EFI_STATUS
ChassisIntrusionS3_Init(
  IN EFI_FFS_FILE_HEADER       *FfsHeader,
  IN EFI_PEI_SERVICES          **PeiServices
  )
{
    EFI_STATUS              Status = EFI_SUCCESS;
    UINTN                   VariableSize;
    SETUP_DATA              gSetupData;
    EFI_GUID                mEfiSetupGuid = SETUP_GUID;
    EFI_PEI_READ_ONLY_VARIABLE_PPI        *ReadOnlyVariable;
    BOOLEAN                 ChassisIntrusionFlag = FALSE;   
    EFI_GUID                gAmiPeiHeciPpiGuid = \
                            {0xc46a5134, 0xa64e, 0x4fcf, 0xb5, 0x74, 0x4, 0x7e, 0xd5, 0x53, 0x33, 0xff};
   
    if (!CheckS3(PeiServices)) return Status;

    Status = (*PeiServices)->LocatePpi(
            PeiServices,
            &gPeiReadOnlyVariablePpiGuid,
            0,
            NULL,
            &ReadOnlyVariable		
            );
    ASSERT_PEI_ERROR(PeiServices, Status);

    VariableSize = sizeof(SETUP_DATA);
    Status = ReadOnlyVariable->PeiGetVariable(
            PeiServices,
            L"Setup",
            &mEfiSetupGuid,
            NULL,
            &VariableSize,
            &gSetupData
            );
    if (EFI_ERROR(Status) || gSetupData.Chassis_Intrusion_Enable == 0) return Status;

    //OEMCSPLib ....
#if defined LEM_OEM_PORTING_STYLE && LEM_OEM_PORTING_STYLE == 1
    Status = LEMCheckChassisIntrusionRoutine(&ChassisIntrusionFlag);
#else
    Status = CheckChassisIntrusionRoutine(&ChassisIntrusionFlag);
#endif
#if LENOVO_ASSERT_EFI_ERROR
    ASSERT_EFI_ERROR(Status);
#endif

    if(EFI_ERROR(Status)) ChassisIntrusionFlag = FALSE;

    if (ChassisIntrusionFlag) {
        Status = (*PeiServices)->NotifyPpi(PeiServices, ChassisIntrusionS3Notify);
        LEM_DEBUG (( DEBUG_VERBOSE, "Notify PPI:ChassisIntrusionS3Notify Status:%r...\n",Status));
    }

    return Status;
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
