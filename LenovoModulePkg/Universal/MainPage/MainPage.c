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
  Instances for LENOVO Setup.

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

**/
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Protocol/HiiString.h>
#include <Protocol/HiiDatabase.h>
#include <Setup.h>
#include <SetupStrDefs.h>
#include <Protocol\AmiCpuInfo.h>
#include <Protocol\LegacyBios.h>
#include <Protocol\DevicePath.h>
#include <Protocol\PciIo.h>
#include <protocol\BlockIo.h>
#include <Library\LEMCSPLib.h>
#include <AMIVfr.h>
#include <Protocol/HiiConfigAccess.h>
#include "Protocol\LEMSataPortOverrideProtocol.h"
#include "Protocol\LEMDiskRelatedProtocol.h"
#include "Library\LEMBSPLib.h"
#include "Library\LEMBoardLib.h"
#include "GenericVar.h"
#include <Protocol\CollectBootInfoProtocol.h>
#include <CollectBootInfo.h>
#include <Protocol\LEMPostFlagProtocol.h>
#include "MainPage.h"
#include <Protocol\LEMDeviceInfoProtocol.h>
#include <Protocol\MiscFunctionPortingProtocol.h>
#include <LEMVideoLibSample.h>
#include <Protocol\NvmExpressPassthru.h>
#include <Protocol/AmiNvmeController.h>

///
/// Define the length of string which used to save the summary information
///
#define LENOVO_SUMM_STRING_LENGTH   100

///
/// Global handle for HII, so you can use it in this module
///
GLOBAL_REMOVE_IF_UNREFERENCED   EFI_HII_HANDLE      gHiiHandle ;

static EFI_HII_STRING_PROTOCOL *gHiiString=NULL;
static EFI_HII_DATABASE_PROTOCOL *gHiiDatabase=NULL;
CHAR8 LanguageL[] = "en-US";
extern EFI_GUID     guidHII;
extern EFI_GUID  gEfiGlobalVariableGuid;

///
/// This table is fan mapping, the specific fan type will map to specific
/// fan value string
///
GLOBAL_REMOVE_IF_UNREFERENCED
STRING_REF FanTypeMapping[] = {
    STRING_TOKEN(STR_CPU_FAN_1_VALUE)       , // LEM_CPU_FAN_1
    STRING_TOKEN(STR_CPU_FAN_2_VALUE)       , // LEM_CPU_FAN_2
    STRING_TOKEN(STR_SYSTEM_FAN_1_VALUE)    , // LEM_SYSTEM_FAN_1
    STRING_TOKEN(STR_SYSTEM_FAN_2_VALUE)    , // LEM_SYSTEM_FAN_2
    STRING_TOKEN(STR_AUX_FAN_1_VALUE)       , // LEM_AUX_FAN_1
    STRING_TOKEN(STR_AUX_FAN_2_VALUE)       , // LEM_AUX_FAN_2
    STRING_TOKEN(STR_FRONT_FAN_1_VALUE)     , // LEM_FRONT_FAN_1
    STRING_TOKEN(STR_FRONT_FAN_2_VALUE)     , // LEM_FRONT_FAN_2
    STRING_TOKEN(STR_REAR_FAN_1_VALUE)      , // LEM_REAR_FAN_1
    STRING_TOKEN(STR_REAR_FAN_2_VALUE)      , // LEM_REAR_FAN_2
    STRING_TOKEN(STR_ODD_FAN_1_VALUE)       , // LEM_ODD_FAN_1
    STRING_TOKEN(STR_ODD_FAN_2_VALUE)       , // LEM_ODD_FAN_2
    STRING_TOKEN(STR_DIMM_FAN_1_VALUE)      , // LEM_DIMM_FAN_1
    STRING_TOKEN(STR_DIMM_FAN_2_VALUE)        // LEM_DIMM_FAN_2
} ;

/**
  Update SATA status by protocol

  @param HiiHandle Handle for HII.
**/
VOID
UpdateSataStatusByProtocol (
    EFI_HII_HANDLE  HiiHandle
)
{
    EFI_STATUS                      Status = EFI_SUCCESS ;
    UINT8                           PortNumber , MaxSataPortNum = 0 ;
    STRING_REF                      SataStr[] = {
                                          STRING_TOKEN(STR_SATA_PORT_0_VALUE) ,
                                          STRING_TOKEN(STR_SATA_PORT_1_VALUE) ,
                                          STRING_TOKEN(STR_SATA_PORT_2_VALUE) ,
                                          STRING_TOKEN(STR_SATA_PORT_3_VALUE) ,
                                          STRING_TOKEN(STR_SATA_PORT_4_VALUE) ,
                                          STRING_TOKEN(STR_SATA_PORT_5_VALUE) ,
                                          STRING_TOKEN(STR_SATA_PORT_6_VALUE) ,
                                          STRING_TOKEN(STR_SATA_PORT_7_VALUE) ,
                                          STRING_TOKEN(STR_SATA_PORT_8_VALUE) ,
                                          STRING_TOKEN(STR_SATA_PORT_9_VALUE) ,
                                          STRING_TOKEN(STR_SATA_PORT_10_VALUE) ,
                                          STRING_TOKEN(STR_SATA_PORT_11_VALUE) ,
                                          STRING_TOKEN(STR_SATA_PORT_12_VALUE)
                                                                            } ;
    PORT_PRESENT_VAR                PortPresent ;
    EFI_GUID                        gEfiLEMSataPortOverrideProtocolGuid =
                                      EFI_LEM_SATAPORT_OVERRIDE_PROTOCOL_GUID ;
    LEM_SATA_PORT_OVERRIDE_PROTOCOL *LemHddPortOverrideProtocol = NULL ;
    COLLECT_BOOT_INFO_PROTOCOL      *gCollectBootInfoProtocol = NULL ;
    LEM_BOOT_DEVICE_INFO_STRUCT     *pNode = NULL ;
    UINTN                           Size ;

    Status = pBS->LocateProtocol ( &gCollectBootInfoProtocolGuid , NULL ,
                            &gCollectBootInfoProtocol ) ;
    if ( EFI_ERROR(Status) )
    {
        LEM_DEBUG (( DEBUG_ERROR , "Error: [LSUMMP] Locate CollectBootInfo %r\n" ,
                    Status )) ;
        return ;
    }

    Status = pBS->LocateProtocol ( &gEfiLEMSataPortOverrideProtocolGuid , NULL ,
                            &LemHddPortOverrideProtocol ) ;
    if ( EFI_ERROR(Status) )
    {
        LEM_DEBUG (( DEBUG_ERROR , "Error: [LSUMMP] Locate LemHddPortOverride %r\n" ,
                    Status )) ;
        MaxSataPortNum = SETUP_MAX_HDD_NUMBER ;
    }

    Status = LemHddPortOverrideProtocol->ReadMaxSataPortNum ( &MaxSataPortNum ) ;
    if ( EFI_ERROR(Status) )
    {
        LEM_DEBUG (( DEBUG_ERROR , "Error: [LSUMMP] Execute ReadMaxSataPortNum %r\n" ,
                    Status )) ;
        MaxSataPortNum = SETUP_MAX_HDD_NUMBER ;
    }
    if ( MaxSataPortNum == 0 ) return ;

    Size = sizeof(PORT_PRESENT_VAR) ;
    Status = pRS->GetVariable( sPortPresentVarName ,
                               &gLenovoGlobalVariableGuid ,
                               NULL ,
                               &Size ,
                               &PortPresent
                               ) ;
    if ( EFI_ERROR(Status) )
    {
        LEM_DEBUG (( DEBUG_ERROR , "Error: [LSUMMP] Get 'PortPresentVarName' variable %r\n" ,
                    Status )) ;
        return ;
    }

    for( PortNumber=0 ; PortNumber<MaxSataPortNum ; PortNumber++ )
    {
        if ( PortPresent.Present[PortNumber] == 0 ) continue ;

        Status = gCollectBootInfoProtocol->GetBootInfoByType ( LEM_Sata ,
                                                    PortNumber , &pNode ) ;
        if( ((CHAR16*)pNode->DeviceName == NULL) || EFI_ERROR(Status) )
        {
            LEM_DEBUG (( DEBUG_WARN ,
                    "Warning: [LSUMMP] Port[%d] is invalid, check next\n" ,
                    PortNumber )) ;
            continue ;
        }

        InitString ( HiiHandle , SataStr[PortNumber] , L"%s%s" , pNode->ExtendInfo , pNode->DeviceName ) ;
    }

    return ;
}

/**
  Update PCIE device string

  @param HiiHandle Handle for HII.
**/
VOID
UpdatePcieDeviceStr (
    EFI_HII_HANDLE  HiiHandle
)
{
    EFI_STATUS                          Status = EFI_SUCCESS ;
    LEM_SATA_PORT_OVERRIDE2_PROTOCOL    *sLEMSataPortOverride2Protocol = NULL ;
    UINT8                               MaxPcieNvmeNum = 0, i = 0, j = 0, k = 0, NvmeTypeNameIndex = 0 ;
    UINT8                               *PcieSlotBuff = NULL ;
    UINT8                               PcieSlotSize = 0 ;
    LEM_DISK_RELATED2_PROTOCOL          *sLEMDiskRelated2Protocol = NULL ;
    IDENTIFY_CONTROLLER_DATA            *IdentifyData ;
    CHAR16                              ModelNumber[41] ;    //size of ModelNumber + null terminate
    CHAR16                              *SystemSummaryStr ;
    UINTN                               SystemSummaryStrSize = 41 * sizeof(CHAR16); //size of ModelNumber + null terminate
    CHAR16                              PcieSlotStr[40] = L""; //L"PCIE SLOT 0"
    UINTN                               StrSize ;
    CHAR16                              PcieNvmeStr[40] = L""; //L"PCIE SLOT 0"
    STRING_REF                          StrName;
//-    COLLECT_BOOT_INFO_PROTOCOL          *gCollectBootInfoProtocol = NULL;
//-    LSPO_PCIE_SLOT_NVME                 *PcieSlotNvme = NULL;
//-    LEM_BOOT_DEVICE_INFO_STRUCT         *TempNode = NULL;
    
    STRING_REF                          NvmeTypeName[] = {
                                            STRING_TOKEN(STR_NVME_0_STRING) ,
                                            STRING_TOKEN(STR_NVME_1_STRING) ,
                                            STRING_TOKEN(STR_NVME_2_STRING) ,
                                            STRING_TOKEN(STR_NVME_3_STRING) ,
                                            STRING_TOKEN(STR_NVME_4_STRING) ,
                                            STRING_TOKEN(STR_NVME_5_STRING) ,
                                            STRING_TOKEN(STR_NVME_6_STRING) ,
                                            STRING_TOKEN(STR_NVME_7_STRING) ,
                                            STRING_TOKEN(STR_NVME_8_STRING) ,
                                            STRING_TOKEN(STR_NVME_9_STRING) ,
                                            STRING_TOKEN(STR_NVME_10_STRING) ,
                                            STRING_TOKEN(STR_NVME_11_STRING) ,
                                            STRING_TOKEN(STR_NVME_12_STRING)
                                                                            } ;

    STRING_REF                          NvmeDriverName[] = {
                                            STRING_TOKEN(STR_NVME_0_VALUE) ,
                                            STRING_TOKEN(STR_NVME_1_VALUE) ,
                                            STRING_TOKEN(STR_NVME_2_VALUE) ,
                                            STRING_TOKEN(STR_NVME_3_VALUE) ,
                                            STRING_TOKEN(STR_NVME_4_VALUE) ,
                                            STRING_TOKEN(STR_NVME_5_VALUE) ,
                                            STRING_TOKEN(STR_NVME_6_VALUE) ,
                                            STRING_TOKEN(STR_NVME_7_VALUE) ,
                                            STRING_TOKEN(STR_NVME_8_VALUE) ,
                                            STRING_TOKEN(STR_NVME_9_VALUE) ,
                                            STRING_TOKEN(STR_NVME_10_VALUE) ,
                                            STRING_TOKEN(STR_NVME_11_VALUE) ,
                                            STRING_TOKEN(STR_NVME_12_VALUE)
                                                                            } ;

    
    LEM_DEBUG (( DEBUG_INFO, "[LSPO] UpdatePcieDeviceStr start \n"));
    
//-    Status = pBS->LocateProtocol(&gCollectBootInfoProtocolGuid, NULL, &gCollectBootInfoProtocol);
//-    if ( EFI_ERROR(Status) )
//-    {
//-        LEM_DEBUG (( DEBUG_ERROR , "Error: [LSUMMP] Locate CollectBootInfo %r\n" ,
//-                    Status )) ;
//-        return ;
//-    }
    
    Status = pBS->LocateProtocol ( &gEfiLEMSataPortOverride2ProtocolGuid ,
                                    NULL ,
                                    &sLEMSataPortOverride2Protocol ) ;
    if ( EFI_ERROR(Status) )
    {
        LEM_DEBUG (( DEBUG_ERROR , "Error: [LSUMMP] Locate LemSataPortOverride2 %r\n" ,
                    Status )) ;
        return ;
    }
    Status = pBS->LocateProtocol ( &gEfiLEMDiskRelated2ProtocolGuid , NULL ,
                                    &sLEMDiskRelated2Protocol ) ;
    if ( EFI_ERROR(Status) )
    {
        LEM_DEBUG (( DEBUG_ERROR , "Error: [LSUMMP] Locate LemDiskRelated2 %r\n" ,
                    Status )) ;
        return ;
    }
    Status = sLEMSataPortOverride2Protocol->ReadPcieSlotPrintedBuffer (
                                             sLEMSataPortOverride2Protocol ,
                                             &PcieSlotBuff , &PcieSlotSize ) ;
    LEM_DEBUG (( DEBUG_INFO , "[LSPO] ReadPcieSlotPrintedBuffer %r PcieSlotSize %x\n" ,
                Status , PcieSlotSize )) ;
    if( !EFI_ERROR(Status) )
    {
        for ( i=0 ; i<PcieSlotSize ; i++ )
        {
            Status = sLEMSataPortOverride2Protocol->ReadPcieSlotStringRef (
                                            sLEMSataPortOverride2Protocol ,
                                            PcieSlotBuff[i] , &StrName ) ;
            if ( !EFI_ERROR(Status) )
            {
                StrSize = sizeof(PcieSlotStr) ;
                pBS->SetMem ( PcieSlotStr, sizeof(PcieSlotStr), 0) ;
                Status = HiiLibGetString (
                            sLEMSataPortOverride2Protocol->HiiHandle ,
                            StrName , &StrSize , PcieSlotStr ) ;
                if ( !EFI_ERROR(Status) )
                {
                    Status = sLEMSataPortOverride2Protocol->ReadMaxPcieNvmeNum (
                                                sLEMSataPortOverride2Protocol ,
                                                PcieSlotBuff[i] ,
                                                &MaxPcieNvmeNum ) ;
                    //no pcie nvme present
                    if ( MaxPcieNvmeNum == 0 )
                    {
                        Status = pBS->AllocatePool ( EfiBootServicesData ,
                                                    SystemSummaryStrSize ,
                                                    &SystemSummaryStr ) ;
                        if ( EFI_ERROR(Status) ) continue ;
                        pBS->SetMem ( SystemSummaryStr , SystemSummaryStrSize ,
                                    0 ) ;
                        Swprintf ( SystemSummaryStr , L"%s" , PcieSlotStr ) ;

                        HiiLibSetString ( HiiHandle ,
                                        NvmeTypeName[NvmeTypeNameIndex] ,
                                        SystemSummaryStr ) ;
                        NvmeTypeNameIndex = NvmeTypeNameIndex + 1 ;
                        continue ;
                    }

                    //show pcie nvme ModelNumber
                    for ( j=0 ; j<MaxPcieNvmeNum ; j++ )
                    {
                        Status = sLEMDiskRelated2Protocol->GetPcieNvmeIdentifyData (
                                        PcieSlotBuff[i] , j , &IdentifyData ) ;
                        if ( EFI_ERROR(Status) ) continue ;

                        Status = sLEMSataPortOverride2Protocol->ReadPcieNvmeStringRef (
                                                sLEMSataPortOverride2Protocol ,
                                                PcieSlotBuff[i] , j , &StrName ) ;
                        StrSize = sizeof(PcieNvmeStr) ;
                        pBS->SetMem ( PcieNvmeStr , sizeof(PcieNvmeStr) , 0 ) ;
                        Status = HiiLibGetString (
                                    sLEMSataPortOverride2Protocol->HiiHandle ,
                                    StrName , &StrSize , PcieNvmeStr ) ;

                        MemSet ( ModelNumber , sizeof(ModelNumber) , 0 ) ;
                        for ( k = 0 ; k < 40 ; k++ )
                        {
                            ModelNumber[k] = (CHAR16)IdentifyData->ModelNumber[k] ;
                        }

                        Status = pBS->AllocatePool ( EfiBootServicesData ,
                                                    SystemSummaryStrSize ,
                                                    &SystemSummaryStr ) ;
                        if ( EFI_ERROR(Status) ) continue ;
                        pBS->SetMem ( SystemSummaryStr , SystemSummaryStrSize ,
                                        0 ) ;

                        Swprintf ( SystemSummaryStr , L"%s" , PcieNvmeStr ) ;
                        HiiLibSetString ( HiiHandle ,
                                NvmeTypeName[NvmeTypeNameIndex] , SystemSummaryStr ) ;

//-                        Status = sLEMSataPortOverride2Protocol->ReadPcieNvme(sLEMSataPortOverride2Protocol, PcieSlotBuff[i], j, &PcieSlotNvme);
//-                        if(!EFI_ERROR(Status))
//-                        {
//-                            Status = gCollectBootInfoProtocol->GetBootInfoByType(LEM_PCIESlot0 + PcieSlotBuff[i], PcieSlotNvme->PsdIndex, &TempNode);
//-                            if(!EFI_ERROR(Status) && TempNode)
//-                            {
//-                                while(TRUE){
//-                                    if(TempNode->BootOptionAttribute.INTEL_OPTANE_DEVICE) break;
                                    
//-                                    if(TempNode->Next == NULL) break;
//-                                    TempNode = TempNode->Next;
//-                                }
                                
//-                                if(TempNode->BootOptionAttribute.INTEL_OPTANE_DEVICE)
//-                                {
//-                                    LEM_DEBUG (( DEBUG_INFO, "[LSPO] Intel Optane Device \n" ));
//-                                    continue;
//-                                }
//-                            }
//-                        }
                        
                        Status = pBS->AllocatePool ( EfiBootServicesData ,
                                                    SystemSummaryStrSize ,
                                                    &SystemSummaryStr ) ;
                        if ( EFI_ERROR(Status) ) continue ;
                        pBS->SetMem ( SystemSummaryStr , SystemSummaryStrSize , 0 ) ;

                        Swprintf ( SystemSummaryStr , L"%s" , ModelNumber ) ;
                        HiiLibSetString ( HiiHandle ,
                                NvmeDriverName[NvmeTypeNameIndex] ,
                                SystemSummaryStr ) ;
                        NvmeTypeNameIndex = NvmeTypeNameIndex + 1 ;
                    }
                }
            }
        }
    }

    LEM_DEBUG (( DEBUG_INFO, "[LSPO] UpdatePcieDeviceStr end \n"));
    
    return ;
}

#if defined LEM_VMDRaid_SUPPORT && LEM_VMDRaid_SUPPORT == 1
/**
  Update VMD Device status by protocol

  @param HiiHandle Handle for HII.
**/
VOID
UpdateVMDDeviceStr (
    EFI_HII_HANDLE  HiiHandle
)
{
    EFI_STATUS                      Status = EFI_SUCCESS ;
    STRING_REF                      VMDNVMeStr[] = {
                                          STRING_TOKEN(STR_VMDNVME_1_VALUE) ,
                                          STRING_TOKEN(STR_VMDNVME_2_VALUE) ,
                                          STRING_TOKEN(STR_VMDNVME_3_VALUE) ,
                                          STRING_TOKEN(STR_VMDNVME_4_VALUE) ,
                                          STRING_TOKEN(STR_VMDNVME_5_VALUE) ,
                                          STRING_TOKEN(STR_VMDNVME_6_VALUE) ,
                                          STRING_TOKEN(STR_VMDNVME_7_VALUE) ,
                                          STRING_TOKEN(STR_VMDNVME_8_VALUE) 
                                                                            } ;
    COLLECT_BOOT_INFO_PROTOCOL      *gCollectBootInfoProtocol = NULL ;
    UINT8                           index = 0;
    CHAR16                          *Temp = NULL;

    Status = pBS->LocateProtocol ( &gCollectBootInfoProtocolGuid , NULL ,
                            &gCollectBootInfoProtocol ) ;
    if ( EFI_ERROR(Status) )
    {
        LEM_DEBUG (( DEBUG_ERROR , "Error: [LSUMMP] Locate CollectBootInfo %r\n" ,
                    Status )) ;
        return ;
    }
    
    for(index=0; index < 8; index++)
    {
        Status = gCollectBootInfoProtocol->GetBootInfoByType(LEM_VMDNVMeName,index,&Temp);     
        if(EFI_ERROR(Status)) return;
        
        InitString ( HiiHandle , VMDNVMeStr[index] , L"%s" , Temp ) ;
    }

    return ;
}
#endif
/**
  Update the information about storage, include HDD, NVME, and so on.
  The information is mainly about device friendly name.

  @param[in] HiiHandle Handle for HII.
**/
VOID
UpdateStoragesInfoValue (
    EFI_HII_HANDLE  HiiHandle
)
{
    UpdateSataStatusByProtocol ( HiiHandle ) ;
    UpdatePcieDeviceStr        ( HiiHandle ) ;
#if defined LEM_VMDRaid_SUPPORT && LEM_VMDRaid_SUPPORT == 1
    UpdateVMDDeviceStr         ( HiiHandle ) ;
#endif
}

/**
  Get CpuInfo protocol

  Use global variable pBS.

  The CpuInfo protocol should be keep in setup and will not be uninstalled.

  @param[in, out] CpuInfo Pointer to point which the CPU information will be
                          stored.

  @return EFI_STATUS The subroutine will return it.
**/
EFI_STATUS
GetCpuInfo (
    IN OUT  AMI_CPU_INFO    **CpuInfo
)
{
    static  AMI_CPU_INFO_PROTOCOL   *Cpu = NULL ;
    EFI_GUID                        AmiCpuInfoProtocolGuid = AMI_CPU_INFO_PROTOCOL_GUID ;
    EFI_STATUS                      Status ;

    if ( Cpu == NULL )
    {
        Status = pBS->LocateProtocol ( &AmiCpuInfoProtocolGuid , NULL , &Cpu ) ;
        if ( EFI_ERROR(Status) )
        {
            LEM_DEBUG (( DEBUG_ERROR , "Error: [LSUMMP] Locate CpuInfo %r, return without get information\n" ,
                    Status )) ;
            Cpu = NULL ;
            return Status ;
        }
    }

    return Cpu->GetCpuInfo ( Cpu , 0 , CpuInfo ) ;
}

/**
  Can't get the CPU type value, invoke the routine to get the CPU type value.
  The routine should be provided by project, and if it is unsupported, CPU type
  will be the default value.
  I only provide the interface.

  Project should use pBS->AllocatePool to allocate pool, the caller
  is responsible for freeing it.

  @param[in, out] CpuTypeString Pointer to Point which save the string buffer
  address.

  @retval EFI_UNSUPPORTED Project haven't porting it and need to do it.
**/
EFI_STATUS
OemGetCpuType (
    IN OUT CHAR8 **CpuTypeString
)
{
    LEM_DEBUG (( DEBUG_VERBOSE ,
            "[!!!NEED OEM ODM PORTING!!!] you must porting the %a function according your project, if you have done it, please remove this\n" ,
            __FUNCTION__ )) ;
    return EFI_UNSUPPORTED ;
}

/**
  Update the CPU type value

  @param[in] HiiHandle Handle for HII.
**/
VOID
UpdateCpuTypeValue (
    IN  EFI_HII_HANDLE  HiiHandle
)
{
    EFI_STATUS              Status = EFI_SUCCESS ;
    AMI_CPU_INFO            *CpuInfo = NULL ;
    CHAR8                   *CpuTypeString = NULL ;

    if ( EFI_ERROR( GetCpuInfo(&CpuInfo) ) || (CpuInfo->BrandString == NULL) )
    {
        LEM_DEBUG (( DEBUG_WARN ,
                "Warning: [LSUMMP] Execute GetCpuInfo %r,  CPU brand pointer=%p\n" ,
                Status , CpuInfo->BrandString )) ;

        /// \todo OEM should porting according the project because the AMI_CPU_INFO is not suitable for the project.
        Status = OemGetCpuType ( &CpuTypeString ) ;
        if ( (CpuTypeString == NULL) && EFI_ERROR(Status) )
        {
            LEM_DEBUG (( DEBUG_WARN ,
                    "Warning: [LSUMMP] Project haven't provide valid CPU type, set default string\n" )) ;
            return ;
        }
        InitString ( HiiHandle , STRING_TOKEN(STR_CPU_TYPE_VALUE) , L"%a" , CpuTypeString ) ;
        pBS->FreePool ( CpuTypeString ) ;
        return ;
    }
    else
    {
        InitString ( HiiHandle , STRING_TOKEN(STR_CPU_TYPE_VALUE) , L"%a" , CpuInfo->BrandString ) ;
        return ;
    }
}

/**
  Can't get the CPU type value, invoke the routine to get the CPU type value.
  The routine should be provided by project, and if it is unsupported, CPU type
  will be the default value.
  I only provide the interface.

  Project should provide the speed to the buffer pointed by input.

  @param[out] CpuSpeedValue Pointer to the location in which the CPU speed is
  be placed.

  @retval EFI_UNSUPPORTED Project haven't porting it and need to do it.
**/
EFI_STATUS
OemGetCpuSpeed (
    OUT UINT32 *CpuSpeedValue
)
{
    LEM_DEBUG (( DEBUG_VERBOSE ,
            "[!!!NEED OEM ODM PORTING!!!] you must porting the %a function according your project, if you have done it, please remove this\n" ,
            __FUNCTION__ )) ;
    return EFI_UNSUPPORTED ;
}

/**
  Update CPU speed value

  @param[in] HiiHandle Handle for HII.
**/
VOID
UpdateCpuSpeedValue (
    IN  EFI_HII_HANDLE   HiiHandle
)
{
//EPI575099 [USI][Lenovo-AIO][M90a-2] The CPU frequency displayed AND CPU TYPE in the BIOS is inconsistent. >>
    EFI_STATUS              Status = EFI_SUCCESS ;
    UINT32                  CpuSpeedValue = 0 ;

    CpuSpeedValue = (10000 * (((UINT32) AsmReadMsr64 (0xCE) >> 8) & 0xFF)) / 100;
        
    if (CpuSpeedValue / 1000 == 0)
        InitString (HiiHandle, STRING_TOKEN(STR_CPU_SPEED_VALUE), L"%d MHz", CpuSpeedValue);
    else
        InitString (HiiHandle, STRING_TOKEN(STR_CPU_SPEED_VALUE), L"%d.%2d GHz" , CpuSpeedValue / 1000 , (CpuSpeedValue % 1000) / 10);
//EPI575099 [USI][Lenovo-AIO][M90a-2] The CPU frequency displayed AND CPU TYPE in the BIOS is inconsistent. <<
    return ;
}

/**
  Can't get the CPU front side bus value, invoke the routine to get the CPU
  front side bus  value.
  The routine should be provided by project, and if it is unsupported, CPU
  front side bus will be the default value.
  I only provide the interface.

  Project should provide the speed to the buffer pointed by input.

  @param[out] CpuSpeedValue Pointer to the location in which the CPU speed is
  be placed.

  @retval EFI_UNSUPPORTED Project haven't porting it and need to do it.
**/
EFI_STATUS
OemGetCpuFsbSpeed (
    OUT UINT32 *CpuFsbSpeedValue
)
{
    LEM_DEBUG (( DEBUG_VERBOSE ,
            "[!!!NEED OEM ODM PORTING!!!] you must porting the %a function according your project, if you have done it, please remove this\n" ,
            __FUNCTION__ )) ;
    return EFI_UNSUPPORTED ;
}

/**
  Update front side bus speed

  @param[in] HiiHandle Handle for HII.
**/
VOID
UpdateFrontSideBusSpeedValue (
    IN  EFI_HII_HANDLE   HiiHandle
)
{
    EFI_STATUS              Status = EFI_SUCCESS ;
    AMI_CPU_INFO            *CpuInfo = NULL ;
    UINT32                  CpuFsbSpeedValue = 0 ;

    Status = GetCpuInfo ( &CpuInfo ) ;
    CpuFsbSpeedValue = CpuInfo->FSBFreq ;

    if ( EFI_ERROR(Status) )
    {
        LEM_DEBUG (( DEBUG_WARN ,
                "Warning: [LSUMMP] Execute GetCpuInfo %r\n" ,
                Status )) ;

        /// \todo OEM should porting according the project because the AMI_CPU_INFO is not suitable for the project.
        Status = OemGetCpuFsbSpeed ( &CpuFsbSpeedValue ) ;
        if ( EFI_ERROR(Status) )
        {
            LEM_DEBUG (( DEBUG_WARN ,
                    "Warning: [LSUMMP] Project haven't provide valid CPU front side bus speed, set default string\n" )) ;
            return ;
        }
    }
    InitString ( HiiHandle , STRING_TOKEN(STR_CPU_FSB_SPEED_VALUE) ,
                L"%d MHz" , CpuFsbSpeedValue ) ;

    return ;
}

/**
  Can't get the CPU core number value, invoke the routine to get the CPU
  core number value.
  The routine should be provided by project, and if it is unsupported, CPU
  front side bus will be the default value.
  I only provide the interface.

  Project should provide the speed to the buffer pointed by input.

  @param[out] CpuNumCores Pointer to the location in which the CPU speed is
  be placed.

  @retval EFI_UNSUPPORTED Project haven't porting it and need to do it.
**/
EFI_STATUS
OemGetCpuCoreCount (
    OUT UINT8 *CpuNumCores
)
{
    LEM_DEBUG (( DEBUG_VERBOSE ,
            "[!!!NEED OEM ODM PORTING!!!] you must porting the %a function according your project, if you have done it, please remove this\n" ,
            __FUNCTION__ )) ;
    return EFI_UNSUPPORTED ;
}

/**
  Update CPU core count value

  @param[in] HiiHandle Handle for HII.
**/
VOID
UpdateCpuCoreCountValue (
    IN  EFI_HII_HANDLE   HiiHandle
)
{
    EFI_STATUS       Status = EFI_SUCCESS ;
    AMI_CPU_INFO     *CpuInfo = NULL ;
    UINT8            CpuNumCores = 0 ;

    Status = GetCpuInfo ( &CpuInfo ) ;
    CpuNumCores = CpuInfo->NumCores ;

    if ( EFI_ERROR(Status) )
    {
        LEM_DEBUG (( DEBUG_WARN ,
                "Warning: [LSUMMP] Execute GetCpuInfo %r\n" ,
                Status )) ;

        /// \todo OEM should porting according the project because the AMI_CPU_INFO is not suitable for the project.
        Status = OemGetCpuCoreCount ( &CpuNumCores ) ;
        if ( EFI_ERROR(Status) )
        {
            LEM_DEBUG (( DEBUG_WARN ,
                    "Warning: [LSUMMP] Project haven't provide valid CPU cores number, set default string\n" )) ;
            return ;
        }
    }
    InitString ( HiiHandle , STRING_TOKEN(STR_CPU_CORE_COUNT_VALUE) ,
                L"%d" , CpuNumCores ) ;

    return ;
}

/**
  Update installed memory value

  @param[in] HiiHandle Handle for HII.
**/
VOID
UpdateInstalledMemoryValue (
    IN  EFI_HII_HANDLE   HiiHandle
)
{
    EFI_STATUS  Status = EFI_SUCCESS ;
    UINTN       MemroySize = 0 ;
    EFI_MISC_FUNCTION_PORTING_PROTOCOL *pMiscFunctionPortingProtocol ;

    Status = pBS->LocateProtocol ( &gMiscFunctionPortingProtocolGuid ,
                                    NULL,
                                    (VOID **)&pMiscFunctionPortingProtocol ) ;
    if ( !EFI_ERROR(Status) )
        Status = pMiscFunctionPortingProtocol->GetMemorySizeValue (
                                                            &MemroySize ) ;
    if ( EFI_ERROR(Status) )
    {
        LEM_DEBUG (( DEBUG_WARN , "Warning: [LSUMMP] Execute GetMemorySizeValue %r, skip update memory size and use default string\n" ,
                Status )) ;
    }
    InitString ( HiiHandle , STRING_TOKEN(STR_INSTALLED_MEMORY_VALUE) ,
                    L"%d MB" , MemroySize ) ;
}

/**
  Update memory speed value

  @param[in] HiiHandle Handle for HII.
**/
VOID
UpdateMemorySpeedValue (
    IN  EFI_HII_HANDLE   HiiHandle
)
{
    EFI_STATUS  Status = EFI_SUCCESS ;
    UINT32      MemoryBusSpeed = 0 ;
    EFI_MISC_FUNCTION_PORTING_PROTOCOL *pMiscFunctionPortingProtocol ;

    Status = pBS->LocateProtocol ( &gMiscFunctionPortingProtocolGuid ,
                                     NULL ,
                                     (VOID**)&pMiscFunctionPortingProtocol ) ;
    if ( !EFI_ERROR(Status) )
        Status = pMiscFunctionPortingProtocol->GetMemorySpeedValue (
                                                        &MemoryBusSpeed ) ;
    if ( EFI_ERROR(Status) )
    {
        LEM_DEBUG (( DEBUG_WARN , "Warning: [LSUMMP] Execute GetMemorySpeedValue %r, skip update memory speed and use default string\n" ,
                    Status )) ;
    }
    InitString ( HiiHandle , STRING_TOKEN(STR_MEMORY_BUS_SPEED_VALUE) ,
                    L"%d MHz" , MemoryBusSpeed ) ;
}

/**
  Update memory bus speed value

  @param[in] HiiHandle Handle for HII.
**/
VOID
UpdateMemoryBusSpeedValue (
    IN  EFI_HII_HANDLE   HiiHandle
)
{
    EFI_STATUS  Status ;
    UINT32      MemoryBusSpeed = 0 ;
    EFI_MISC_FUNCTION_PORTING_PROTOCOL *pMiscFunctionPortingProtocol ;

    Status = pBS->LocateProtocol ( &gMiscFunctionPortingProtocolGuid , NULL ,
                                    (VOID**)&pMiscFunctionPortingProtocol ) ;
    if ( !EFI_ERROR(Status) )
        Status = pMiscFunctionPortingProtocol->GetMemorySpeedValue (
                                                        &MemoryBusSpeed ) ;
    if ( EFI_ERROR(Status) )
    {
        LEM_DEBUG (( DEBUG_WARN , "Warning: [LSUMMP] Execute GetMemorySpeedValue %r, skip update memory bus speed and use default string\n" ,
                    Status )) ;
        return ;
    }
    InitString ( HiiHandle , STRING_TOKEN(STR_MEMORY_BUS_SPEED_VALUE) , L"%d MHz" , MemoryBusSpeed ) ;
}

//EIP589303 [USI][Lenovo-AIO][M90a-2] BIOS Item "Active Video" has error. >>*
/**
  Update active video value

  @param[in] HiiHandle Handle for HII.
**/
VOID
UpdateActiveVideoValue (
    IN  EFI_HII_HANDLE   HiiHandle
)
{
    EFI_STATUS  Status = EFI_SUCCESS ;
    UINTN       ActiveVideoItem = 0 ;
    STRING_REF  ActiveVideoStrRef ;
    UINTN       StringSize ;
    CHAR16      String[LENOVO_SUMM_STRING_LENGTH] ;

#if defined LEM_OEM_PORTING_STYLE && LEM_OEM_PORTING_STYLE == 1
    Status = LEMGetActiveVideoValueRoutine ( &ActiveVideoItem );
#else
    Status = GetActiveVideoValueRoutine ( &ActiveVideoItem ) ;
#endif
    LEM_DEBUG (( DEBUG_VERBOSE , "[LSUMMP] Execute GetActiveVideoValueRotine %r\n" ,
            Status )) ;
    if ( EFI_ERROR(Status) ) return ;

    switch ( ActiveVideoItem )
    {
    case 0 :
        ActiveVideoStrRef = STRING_TOKEN(STR_VGA_IGD) ;
        break ;
    case 1 :
        ActiveVideoStrRef = STRING_TOKEN(STR_VGA_IGD_PLUS_PEG) ;
        break ;
    case 2 :
    default :
        ActiveVideoStrRef = STRING_TOKEN(STR_VGA_IGD) ;
        break ;
    }

    StringSize = LENOVO_SUMM_STRING_LENGTH ;
    Status = HiiLibGetString ( HiiHandle , ActiveVideoStrRef , &StringSize , String ) ;
    if ( !EFI_ERROR(Status) )
    {
        Status = HiiLibSetString ( HiiHandle , STRING_TOKEN(STR_ACTIVE_VIDEO_VALUE) , String ) ;
        if ( EFI_ERROR(Status) )
            LEM_DEBUG (( DEBUG_WARN , "[LSUMMP] Can't set vga mode, fail with %r\n" ,
                            Status )) ;
    }
    else
        LEM_DEBUG (( DEBUG_WARN , "Warning: [LSUMMP] Can't get vga mode, fail with %r\n" , Status )) ;
}
//EIP589303 [USI][Lenovo-AIO][M90a-2] BIOS Item "Active Video" has error. <<*

/**
  Update onboard audio value

  @param[in] HiiHandle Handle for HII.
**/
VOID
UpdateOnboardAudioValue (
    IN  EFI_HII_HANDLE   HiiHandle
)
{
    EFI_STATUS          Status = EFI_SUCCESS ;
    BOOLEAN             OnboardAudioStatus = FALSE ;
    CHAR16              String[LENOVO_SUMM_STRING_LENGTH] = {0} ;
    UINTN               StringSize ;
    STRING_REF          OnboardAudioStsStrRef ;
    EFI_MISC_FUNCTION_PORTING_PROTOCOL *pMiscFunctionPortingProtocol ;
    
    Status = pBS->LocateProtocol ( &gMiscFunctionPortingProtocolGuid ,
                                     NULL  ,
                                     (VOID**)&pMiscFunctionPortingProtocol ) ;
    if ( !EFI_ERROR(Status) )
        Status = pMiscFunctionPortingProtocol->CheckAudioState (
                                                    &OnboardAudioStatus ) ;
    if ( EFI_ERROR(Status) )
    {
        LEM_DEBUG (( DEBUG_ERROR , "Error: [LSUMMP] Execute CheckAudioState %r\n" ,
                    Status )) ;
        return ;
    }

    OnboardAudioStsStrRef = OnboardAudioStatus ?
                    STRING_TOKEN(STR_ENABLED) : STRING_TOKEN(STR_DISABLED) ;

    StringSize = LENOVO_SUMM_STRING_LENGTH ;
    Status = HiiLibGetString ( HiiHandle , OnboardAudioStsStrRef ,
                            &StringSize , String ) ;
    if ( !EFI_ERROR(Status) )
    {
        Status = HiiLibSetString ( HiiHandle , STRING_TOKEN(STR_ONBOARD_AUDIO_VALUE) , String ) ;
        if ( EFI_ERROR(Status) )
            LEM_DEBUG (( DEBUG_WARN , "[LSUMMP] Can't set audio status, fail with %r\n" ,
                            Status )) ;
    }
    else
        LEM_DEBUG (( DEBUG_WARN , "Warning: [LSUMMP] Can't get audio status, fail with %r\n" , Status )) ;
}

/**
  Update onboard ethernet value

  @param[in] HiiHandle Handle for HII.
**/
VOID
UpdateOnboardEthernetValue (
    IN  EFI_HII_HANDLE   HiiHandle
)
{
    EFI_STATUS          Status = EFI_SUCCESS ;
    BOOLEAN             OnboardEthernetStatus = FALSE ;
    CHAR16              String[LENOVO_SUMM_STRING_LENGTH] = {0} ;
    UINTN               StringSize ;
    STRING_REF          OnboardEthernetStrRef ;
    EFI_MISC_FUNCTION_PORTING_PROTOCOL *pMiscFunctionPortingProtocol;

    Status = pBS->LocateProtocol ( &gMiscFunctionPortingProtocolGuid ,
                                     NULL,
                                     (VOID**)&pMiscFunctionPortingProtocol ) ;
    if ( !EFI_ERROR(Status) )
        Status = pMiscFunctionPortingProtocol->CheckEthernetState (
                                                &OnboardEthernetStatus ) ;
    if ( EFI_ERROR(Status) )
    {
        LEM_DEBUG (( DEBUG_WARN , "Warning: [LSUMMP] Execute CheckEthernetState %r, skip update and use default string\n" ,
                    Status )) ;
        return ;
    }

    OnboardEthernetStrRef = OnboardEthernetStatus ?
                    STRING_TOKEN(STR_ENABLED) : STRING_TOKEN(STR_DISABLED) ;

    StringSize = LENOVO_SUMM_STRING_LENGTH ;
    Status = HiiLibGetString ( HiiHandle , OnboardEthernetStrRef ,
                            &StringSize , String ) ;
    if ( !EFI_ERROR(Status) )
    {
        Status = HiiLibSetString ( HiiHandle ,
                        STRING_TOKEN(STR_ONBOARD_ETHERNET_VALUE) , String ) ;
        if ( EFI_ERROR(Status) )
            LEM_DEBUG (( DEBUG_WARN , "[LSUMMP] Can't set ethernet status, fail with %r\n" ,
                            Status )) ;
    }
    else
        LEM_DEBUG (( DEBUG_WARN , "Warning: [LSUMMP] Can't get ethernet status, fail with %r\n" , Status )) ;
}

/**
  Update all fans value, include CPU, SYSTEM, AUX, and so on.

  @param[in] HiiHandle Handle for HII.
**/
VOID
UpdateAllFansValue (
    IN  EFI_HII_HANDLE   HiiHandle
)
{
    EFI_STATUS  Status = EFI_SUCCESS ;
    CHAR16      String[LENOVO_SUMM_STRING_LENGTH] = {0} ;
    UINT8       FanTypeIndex ; // current only max 256 fan type, i think it is enough
    UINTN       StringSize ;
    BOOLEAN     Operating ;
    STRING_REF  FanStatusStrRef ;
    LEM_DEVICE_INFO_PROTOCOL *pLEMDeviceInfoProtocol = NULL ;

    Status = pBS->LocateProtocol ( &gLEMDeviceInfoProtocolGuid ,
                                    NULL , (VOID**)&pLEMDeviceInfoProtocol ) ;
    if ( EFI_ERROR(Status) )
    {
        LEM_DEBUG (( DEBUG_WARN , "Warning: [LSUMMP] Locate LemDeviceInfo %r, skip set fan string and use default\n" )) ;
        return ;
    }

    for ( FanTypeIndex = LEM_CPU_FAN_1 ; FanTypeIndex < LEM_MAX_FAN_NUM ; FanTypeIndex++ )
    {   // Fan type index is continuous, must keep it
        Status = pLEMDeviceInfoProtocol->GetFanOperatingStatus ( FanTypeIndex , &Operating ) ;
        if ( EFI_ERROR(Status) )
        {
            LEM_DEBUG (( DEBUG_ERROR , "Error: [LSUMMP] FanType[%d] status can't be get, fail with %r, check next\n" ,
                        FanTypeIndex , Status )) ;
            continue ;
        }
        FanStatusStrRef = Operating ?
                        STRING_TOKEN(STR_FAN_OPERATING) : STRING_TOKEN(STR_FAN_NOT_OPERATING) ;

        StringSize = LENOVO_SUMM_STRING_LENGTH ;
        Status = HiiLibGetString ( HiiHandle , FanStatusStrRef ,
                                    &StringSize , String ) ;
        if ( !EFI_ERROR(Status) )
        {
            Status = HiiLibSetString ( HiiHandle ,
                                        FanTypeMapping[FanTypeIndex] , String ) ;
            if ( EFI_ERROR(Status) )
                LEM_DEBUG (( DEBUG_WARN , "[LSUMMP] Can't set FanType[%d] status, fail with %r\n" ,
                                FanTypeIndex , Status )) ;
        }
        else
            LEM_DEBUG (( DEBUG_WARN , "Warning: [LSUMMP] Can't get FanType[%d] status, fail with %r\n" ,
                        FanTypeIndex , Status )) ;
    }
}

/**
  Update floppy driver value

  @param[in] HiiHandle Handle for HII.
**/
VOID
UpdateFloppyDriverValue (
    IN  EFI_HII_HANDLE   HiiHandle
)
{
    EFI_STATUS                  Status = EFI_SUCCESS ;
    FDC_NV_DATA                 FdcData ;
    UINTN                       VariableSize ;
    UINT32                      Attributes = 0 ;
    EFI_GUID                    FdcGuid = SIO_VAR_GUID ;
    UINT8                       FloppyDriverAStatus = FALSE ;
    EFI_GUID                    guidLegacyBios = EFI_LEGACY_BIOS_PROTOCOL_GUID ;
    UINT16                      HddCount , BbsCount=0 ;
    HDD_INFO                    *pHddInfo = NULL ;
    BBS_TABLE                   *pBbsTable = NULL ;
    EFI_LEGACY_BIOS_PROTOCOL    *pLegacyBios = NULL ;
    SETUP_FDC_CTRL              SetupFdcCtrl ;
    CHAR16                      String[LENOVO_SUMM_STRING_LENGTH] = {0} ;
    STRING_REF                  FloppyDriverStsStrRef ;
    UINTN                       StringSize ;

    SetupFdcCtrl.FdcCtrl = 1 ;
    Status = pBS->LocateProtocol ( &guidLegacyBios , NULL , &pLegacyBios ) ;
    if ( !EFI_ERROR(Status) )
    {
        pLegacyBios->GetBbsInfo ( pLegacyBios , &HddCount , &pHddInfo ,
                                    &BbsCount , &pBbsTable ) ;
        if ( pBbsTable->BootPriority == BBS_IGNORE_ENTRY )
        {
            //Hid Item!!!
            SetupFdcCtrl.FdcCtrl = 0;

            VariableSize = sizeof(FDC_NV_DATA) ;
            Status = pRS->GetVariable ( L"PNP0604_0_NV" ,
                                        &FdcGuid ,
                                        &Attributes ,
                                        &VariableSize ,
                                        &FdcData
                                        ) ;
            if ( !EFI_ERROR(Status) && (FdcData.FdcEnable == 1) )
            {
                FdcData.FdcEnable = 0 ;
                Status = pRS->SetVariable ( L"PNP0604_0_NV" ,
                                            &FdcGuid ,
                                            Attributes ,
                                            VariableSize ,
                                            &FdcData
                                            ) ;
            }
        }
    }

    //set FDC CTRL!
    VariableSize = sizeof(SETUP_FDC_CTRL) ;
    Status = pRS->SetVariable (
                                L"SetupFdcCtrl" ,
                                &FdcGuid ,
                                EFI_VARIABLE_BOOTSERVICE_ACCESS ,
                                VariableSize ,
                                &SetupFdcCtrl
                                ) ;

    //set FDC status!
    VariableSize = sizeof(FDC_NV_DATA) ;
    Status = pRS->GetVariable (
                                L"PNP0604_0_NV" ,
                                &FdcGuid ,
                                NULL ,
                                &VariableSize ,
                                &FdcData
                                ) ;
    if ( EFI_ERROR(Status) )
    {
        LEM_DEBUG (( DEBUG_ERROR , "Error: [LSUMMP] Get 'PNP0604_0_NV' variable %r, Think no floppy and use default string\n" ,
                    Status )) ;
        return ;
    }

    FloppyDriverStsStrRef = (FdcData.FdcEnable==1) ?
                    STRING_TOKEN(STR_ENABLED) : STRING_TOKEN(STR_DISABLED) ;

    StringSize = LENOVO_SUMM_STRING_LENGTH ;
    Status = HiiLibGetString ( HiiHandle , FloppyDriverStsStrRef ,
                                &StringSize , String ) ;
    if ( !EFI_ERROR(Status) )
    {
        Status = HiiLibSetString ( HiiHandle , STRING_TOKEN(STR_FLOPPY_DRIVER_A_VALUE) , String ) ;
        if ( EFI_ERROR(Status) )
            LEM_DEBUG (( DEBUG_WARN , "[LSUMMP] Can't set floppy status, fail with %r\n" ,
                            Status )) ;
    }
    else
        LEM_DEBUG (( DEBUG_WARN , "Warning: [LSUMMP] Can't get floppy status, fail with %r\n" , Status )) ;
}

/**
  Update the system summary page, no compatible with specification 2.0 or older.

  Input parameter follow the ELink rule, but only use HiiHandle
**/
EFI_STATUS
UpdateSysSummaryStringsITEMCallback (
    IN EFI_HII_HANDLE   HiiHandle ,
    IN UINT16           Class ,
    IN UINT16           SubClass ,
    IN UINT16           Key
)
{
    UpdateCpuTypeValue              ( HiiHandle ) ;
    UpdateCpuSpeedValue             ( HiiHandle ) ;
    UpdateFrontSideBusSpeedValue    ( HiiHandle ) ;
    UpdateCpuCoreCountValue         ( HiiHandle ) ;
    UpdateInstalledMemoryValue      ( HiiHandle ) ;
    UpdateMemorySpeedValue          ( HiiHandle ) ;
    UpdateMemoryBusSpeedValue       ( HiiHandle ) ;
    UpdateActiveVideoValue          ( HiiHandle ) ;
    UpdateOnboardAudioValue         ( HiiHandle ) ;
    UpdateOnboardEthernetValue      ( HiiHandle ) ;
    UpdateAllFansValue              ( HiiHandle ) ;
    UpdateFloppyDriverValue         ( HiiHandle ) ;
    UpdateStoragesInfoValue         ( HiiHandle ) ;

    return EFI_SUCCESS ;
}

/**
  Update STR_LENOVO_MODULE_VERSION_VALUE

  @param HiiHandle Handle for HII.
**/
VOID
UpdateLenovoModuleVersionValue (
    EFI_HII_HANDLE  HiiHandle
)
{
    EFI_STATUS                          Status = EFI_SUCCESS ;
    CHAR16                              *String = CONVERT_TO_WSTRING(LENOVO_MODULE_VERSION);
    
    
    Status = HiiLibSetString ( HiiHandle , STRING_TOKEN(STR_LENOVO_MODULE_VERSION_VALUE) , String ) ;
}

/**
  Initialize system summary string, include CPU, Memory, Video, Fans, and so on.

  @param HiiHandle Caller provide the handle.
  @param Class     The page class
**/
VOID
InitSysSummaryStrings (
    EFI_HII_HANDLE  HiiHandle ,
    UINT16          Class
)
{
    EFI_STATUS  Status = EFI_SUCCESS ;
    EFI_HANDLE  CallbackHandle = NULL ;

    if ( Class != MAIN_FORM_SET_CLASS ) return ;

    gHiiHandle = HiiHandle ;

    Status = pBS->LocateProtocol ( &gEfiHiiStringProtocolGuid , NULL ,
                                &gHiiString ) ;
    if ( EFI_ERROR(Status) )
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "Error: [LSUMMP] Locate HiiString %r, Initialize System summary abort\n" ,
                Status )) ;
        return ;
    }
    Status = pBS->LocateProtocol ( &gEfiHiiDatabaseProtocolGuid , NULL ,
                                &gHiiDatabase ) ;
    if ( EFI_ERROR(Status) )
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "Error: [LSUMMP] Locate HiiDatabase %r, Initialize System summary abort\n" ,
                Status )) ;
        return ;
    }
    
    UpdateLenovoModuleVersionValue( HiiHandle ) ;
    
    return ;
}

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
