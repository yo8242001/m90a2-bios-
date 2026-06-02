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
//**                     (C)Copyright 1984-2009  Lenovo Group                 **
//**                                                                          **
//**                               All Rights Reserved                        **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
//**                                                                          **
//**                            Phone: 86-10-58868888                         **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//******************************************************************************
// $Header:\LenovoPkg\Universal\ErrorMessage\DustFilterAlert\DustFilterAlertLib.c  2014/11/14 11:00:11  $
//
// $Revision: 1 $
//
// $Date:2014/11/14 11:00:11  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\ErrorMessage\DustFilterAlert\DustFilterAlertLib.c $
//
// 1. 2014/11/14 11:00:11 $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: DustFilterAlertLib.c
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Setup.h>
#include <GenericVar.h>
#include <Protocol\LEMPostFlagProtocol.h>
#include <Protocol\LEMErrorMessage.h>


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
    Procedure:    UpdateDustFilterAlertLastTimeVar
    Description:  Clear Current Time Variable
        
    @param EFI_TIME   *CurrentTime
    
    @retval VOID
    
**/
void
UpdateDustFilterAlertLastTimeVar(EFI_TIME   *CurrentTime)
{
    EFI_STATUS          Status = EFI_SUCCESS;
    UINTN               VarSize = 0;
    
    
    VarSize = sizeof(EFI_TIME);
    Status = pRS->SetVariable(
            DustFilterAlertLastTimeVarName,
            &gLenovoGlobalSmiFlashSaveVarGuid,
            VARATTRIBUTES_NV_BS_RS,
            VarSize,
            CurrentTime
          );
    
    return;
}

/**
    Procedure:    UpdateDustFilterAlertTotalTimeVar
    Description:  Clear Total Time Variable
        
    @param EFI_TIME   *CurrentTime
    
    @retval VOID
    
**/
void
UpdateDustFilterAlertTotalTimeVar(EFI_TIME   *CurrentTime)
{
    EFI_STATUS          Status = EFI_SUCCESS;
    UINT32              Attributes = 0;
    UINTN               VarSize = 0;
    EFI_TIME            LastTime;
    UINT64              OrgTotalTime = 0;   //count in Second
    UINT64              ModTotalTime = 0;   //count in Second
    UINT64              CurrentTimeSeconds = 0;
    UINT64              LastTimeSeconds = 0;
    
    
    VarSize = sizeof(UINT64);
    Status = pRS->GetVariable(DustFilterAlertTotalTimeVarName,
                     &gLenovoGlobalSmiFlashSaveVarGuid,
                     &Attributes,
                     &VarSize,
                     &OrgTotalTime
                   );
    if(EFI_ERROR(Status)) OrgTotalTime = 0;
    
    VarSize = sizeof(EFI_TIME);
    Status = pRS->GetVariable(DustFilterAlertLastTimeVarName,
            &gLenovoGlobalSmiFlashSaveVarGuid,
            &Attributes,
            &VarSize,
            &LastTime
          );
    if(EFI_ERROR(Status)){
        UpdateDustFilterAlertLastTimeVar(CurrentTime);
        VarSize = sizeof(EFI_TIME);
        Status = pRS->GetVariable(DustFilterAlertLastTimeVarName,
                &gLenovoGlobalSmiFlashSaveVarGuid,
                &Attributes,
                &VarSize,
                &LastTime
              );
    }
    
    CurrentTimeSeconds = ((((CurrentTime->Year*12+CurrentTime->Month)*30+CurrentTime->Day)*24+CurrentTime->Hour)*60+CurrentTime->Minute)*60+CurrentTime->Second;
    LastTimeSeconds = ((((LastTime.Year*12+LastTime.Month)*30+LastTime.Day)*24+LastTime.Hour)*60+LastTime.Minute)*60+LastTime.Second;
    
    if(CurrentTimeSeconds >= LastTimeSeconds)
        ModTotalTime = OrgTotalTime + (CurrentTimeSeconds - LastTimeSeconds);
    else{
        ModTotalTime = OrgTotalTime;
        UpdateDustFilterAlertLastTimeVar(CurrentTime);  //Sync Last Time 
    }
    
    VarSize = sizeof(UINT64);
    Status = pRS->SetVariable(
            DustFilterAlertTotalTimeVarName,
            &gLenovoGlobalSmiFlashSaveVarGuid,
            VARATTRIBUTES_NV_BS_RS,
            VarSize,
            &ModTotalTime
          );
    
    return;
}

/**
    Procedure:    CountDustFilterAlertTotalTimeIncludeG3
    Description:  Clear Total Time Variable
        
    @param EFI_TIME   *CurrentTime
    
    @retval VOID
    
**/
void
CountDustFilterAlertTotalTimeIncludeG3(EFI_TIME   *CurrentTime)
{
    EFI_STATUS          Status = EFI_SUCCESS;
    UINT32              Attributes = 0;
    UINTN               VarSize = 0;
    EFI_TIME            LastTime;
    UINT64              ModTotalTime = 0;   //count in Second
    UINT64              CurrentTimeSeconds = 0;
    UINT64              LastTimeSeconds = 0;
    
    
    VarSize = sizeof(EFI_TIME);
    Status = pRS->GetVariable(DustFilterAlertLastTimeVarName,
            &gLenovoGlobalSmiFlashSaveVarGuid,
            &Attributes,
            &VarSize,
            &LastTime
          );
    if(EFI_ERROR(Status)) return;
    
    CurrentTimeSeconds = ((((CurrentTime->Year*12+CurrentTime->Month)*30+CurrentTime->Day)*24+CurrentTime->Hour)*60+CurrentTime->Minute)*60+CurrentTime->Second;
    LastTimeSeconds = ((((LastTime.Year*12+LastTime.Month)*30+LastTime.Day)*24+LastTime.Hour)*60+LastTime.Minute)*60+LastTime.Second;
    
    if(CurrentTimeSeconds >= LastTimeSeconds)
        ModTotalTime = CurrentTimeSeconds - LastTimeSeconds;
    
    VarSize = sizeof(UINT64);
    Status = pRS->SetVariable(
            DustFilterAlertTotalTimeVarName,
            &gLenovoGlobalSmiFlashSaveVarGuid,
            VARATTRIBUTES_NV_BS_RS,
            VarSize,
            &ModTotalTime
          );
    
    return;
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
