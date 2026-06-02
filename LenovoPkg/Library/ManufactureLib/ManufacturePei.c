//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2019, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**   Room 2101, Building 1, No. 198, Changjiang Middle Road, Kunshan City,  **
//**                          Jiangsu, China 215301                           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************

/** @file
  Provide the function that check the manufacture in the file.
  Those function only used in POST phase and can't be used in runtime.

  @copyright
  Copyright(c) 2019 American Megatrends Software(KunShan) Co.,Ltd.

  The AMI(KunShan) is the acronym of American Megatrends Software(KunShan) Co.,Ltd.
  It will be used in following copyright statement.

  The source code contained or described herein and all documents related to the
  source code ("Material") are owned by AMI(KunShan) or its suppliers or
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

  Unless otherwise agreed by AMI(KunShan) in writing, you may not remove or alter
  this notice or any other notice embedded in Materials by AMI(KunShan) or
  AMI(KunShan)'s suppliers or licensors in any way.

  This file contains a ManufactureLib function declaration and is licensed 
  as such under the terms of your license agreement with AMI(KunShan) or your vendor.
  This file may be modified by the user, subject to the additional terms of the
  license agreement.

**/

#include <Token.h>
#include <Pei.h>
#include <Uefi.h>
#include <Library/DebugLib.h>
#include <Library/PeiServicesTablePointerLib.h>
#include <AmiLib.h>
#include <Ppi/ReadOnlyVariable2.h>
#include <OA2RomHoleData.h>
#include <Protocol/RomHoleReplacementProtocol.h>


#ifndef RomHoleReplaceOA2VarName
#define RomHoleReplaceOA2VarName L"RomHoleReplaceOA2Var"
#endif

/**
    GetSysManuSetting
    
    @param SYSTEM_MANUFACTURER_SETTING  *SysManuSetting

    @return EFI_STATUS
    @retval EFI_SUCCESS Function executed successfully
*/
EFI_STATUS
GetSysManuSetting (
  IN SYSTEM_MANUFACTURER_SETTING  *SysManuSetting
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    CONST EFI_PEI_SERVICES      **PeiServices = NULL;
    LE_SLP20_ROMHOLE_DATA       *RomHoleReplaceBuff = NULL;
    UINTN                       RomHoleReplaceSize = 0;
    EFI_PEI_READ_ONLY_VARIABLE2_PPI  *ReadOnlyVar2 = NULL;
    UINTN                       VarSize = 0;
    
    
    *((UINT32 *)SysManuSetting) = 0; //init
    
    PeiServices = GetPeiServicesTablePointer();
    if (PeiServices == NULL){
        LEM_DEBUG (( DEBUG_VERBOSE , "  GetPeiServicesTablePointer fail \n" )) ;
        return EFI_NOT_READY;
    }
    
    Status = (*PeiServices)->AllocatePool(
                                 PeiServices,
                                 sizeof (LE_SLP20_ROMHOLE_DATA),
                                 &RomHoleReplaceBuff );
    if(EFI_ERROR(Status)) return Status;
    
    // Locate Read Only Variable PPI.
    Status = (*PeiServices)->LocatePpi(
                                 PeiServices,
                                 &gEfiPeiReadOnlyVariable2PpiGuid,
                                 0,
                                 NULL,
                                 &ReadOnlyVar2 );
    if(EFI_ERROR(Status)) return Status;
    
    VarSize = sizeof(LE_SLP20_ROMHOLE_DATA);
    Status = ReadOnlyVar2->GetVariable(ReadOnlyVar2, RomHoleReplaceOA2VarName,
                               &gLenovoGlobalVariableGuid,
                               NULL,
                               &VarSize,
                               RomHoleReplaceBuff );
    LEM_DEBUG (( DEBUG_WARN , "  GetVariable RomHoleReplaceOA2Var %r \n" , Status )) ;
    if(!EFI_ERROR(Status)){
        MemCpy( SysManuSetting,
                &RomHoleReplaceBuff->SysManuSettingWord,
                sizeof(SYSTEM_MANUFACTURER_SETTING) );
    }else{
#if defined(RomHole_Replacement_SUPPORT) && RomHole_Replacement_SUPPORT == 1
        //default value
        *(UINT32 *)SysManuSetting = 
                SysManuSetting_TPM_type << 0 |
                SysManuSetting_Dual_Mode_Selection << 1 |
                SysManuSetting_TPM_Permanently_Disable << 2 |
                SysManuSetting_MFGDone << 5 |
                SysManuSetting_LockMTSN  << 11 |
                SysManuSetting_Brand_Type  << 13 |
                SysManuSetting_Disketteless_support << 14 |
                SysManuSetting_EDUcation_Mode << 15;
#else
        return EFI_UNSUPPORTED;
#endif
    }
    
    return EFI_SUCCESS;
}

/**
  Check the manufacture status.
  It is instance used during POST phase.
  It use the global variable gBS, the function should be used in POST phase.

  @return BOOLEAN  TRUE if manufacture process is over, FALSE if manufacture
                   process is running.
**/
BOOLEAN
CheckMfgDone (
    VOID
)
{
    EFI_STATUS                      Status ;
    ROMHOLE_REPLACEMENT_PROTOCOL    *gRomHoleReplacementProtocol = NULL ;
    SYSTEM_MANUFACTURER_SETTING     SysManuSetting ;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "  CheckMfgDone entry \n" )) ;
    
    Status = GetSysManuSetting ( &SysManuSetting ) ;
    LEM_DEBUG (( DEBUG_VERBOSE , "  GetSysManuSetting %r %x \n",Status, *((UINT32 *)(&SysManuSetting)))) ;
    if ( !EFI_ERROR(Status) )
    {
        if ( SysManuSetting.MFGDone ) return TRUE ;
    }
    
    LEM_DEBUG (( DEBUG_WARN ,
            "Get system manufacture setting fail or manufacture done field of the system manufacture setting is not set, the return is %r, the manufacture done is %d\n" ,
            Status , SysManuSetting.MFGDone )) ;
    return FALSE ;
}

/**
  Mtp /checkss:bit:BitNum
  It is instance used during POST phase.
  It use the global variable gBS, the function should be used in POST phase.
  
  @param IN UINT8 BitNum
                    0 ~ 31
  
  @return BOOLEAN  TRUE if bit set,
                   FALSE if bit not set (default).
**/
BOOLEAN
MtpCheckssBit (
    IN UINT8 BitNum
)
{
    EFI_STATUS                      Status ;
    ROMHOLE_REPLACEMENT_PROTOCOL    *gRomHoleReplacementProtocol = NULL ;
    SYSTEM_MANUFACTURER_SETTING     SysManuSetting ;
    UINT32                          dSysManuSetting = 0;
    
    
    if(BitNum >= 32)    //max bit number of SYSTEM_MANUFACTURER_SETTING
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "  Error !!! out of SYSTEM_MANUFACTURER_SETTING \n" )) ;
        return FALSE;
    }
    
    Status = GetSysManuSetting ( &SysManuSetting ) ;
    LEM_DEBUG (( DEBUG_VERBOSE , "  GetSysManuSetting %r %x \n",Status, *((UINT32 *)(&SysManuSetting)))) ;
    if ( !EFI_ERROR(Status) )
    {
        dSysManuSetting = *((UINT32 *)(&SysManuSetting));
        return (BOOLEAN)((dSysManuSetting >> BitNum) & BIT0) ;
    }
    
    LEM_DEBUG (( DEBUG_WARN ,
            "Get system manufacture setting fail, the return is %r \n" ,
            Status )) ;
    return FALSE ;
}
