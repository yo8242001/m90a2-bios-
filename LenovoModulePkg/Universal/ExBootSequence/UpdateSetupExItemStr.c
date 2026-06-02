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
// $Header:\LenovoPkg\Universal\OemExBootOrder\CreatExBootOrderNewUni.c    2015/12/24 17:32:07 ivanhu $
//
// $Revision: 1 $
//
// $Date:2015/12/24 17:32:07   $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\OemExBootOrder\CreatExBootOrderNewUni.c $
//
// 1. 2015/12/24 17:32:07 ivanhu $
//   Initial Version.
// 

/**
     Name: CreatExBootOrderNewUni.c
     
     Description:
**/
//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------

#include "token.h"
#include <EFI.h>
#include <DXE.h>
#include <Setup.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include "Protocol\LEMSataPortOverrideProtocol.h"
#include "GenericVar.h"
#include <Protocol\CollectBootInfoProtocol.h>
#include <CollectBootInfo.h>

//----------------------------------------------------------------------
// External Function/Variable Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Internal Function Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Global Variable Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Function Definitions
//----------------------------------------------------------------------
 
/**
     Procedure:   UpdateSetupExBootItemString
     Description:  
     
     @param  
     
     @retval  
**/
VOID UpdateSetupExBootItemString(EFI_HII_HANDLE HiiHandle, UINT16 Class)
{	
	EFI_STATUS                          Status;
    
	UINT8                               PortNumber , MaxSataPortNum = 0 ;
    PORT_PRESENT_VAR                    PortPresent ;
    EFI_GUID                            gEfiLEMSataPortOverrideProtocolGuid = EFI_LEM_SATAPORT_OVERRIDE_PROTOCOL_GUID ;
    LEM_SATA_PORT_OVERRIDE_PROTOCOL     *LemHddPortOverrideProtocol = NULL ;
    COLLECT_BOOT_INFO_PROTOCOL          *gCollectBootInfoProtocol = NULL ;
    LEM_BOOT_DEVICE_INFO_STRUCT         *pNode = NULL ;
    CHAR16                              SataPortStr[40] = L""; //L"SATA 0"
    CHAR16                              SataDeviceStr[40] = L"";
    UINTN                               Size ;
    STRING_REF                          SataOptionStr[] = {
                                            STRING_TOKEN(STR_SATA_0_OPTIONS) ,
                                            STRING_TOKEN(STR_SATA_1_OPTIONS) ,
                                            STRING_TOKEN(STR_SATA_2_OPTIONS) ,
                                            STRING_TOKEN(STR_SATA_3_OPTIONS) ,
                                            STRING_TOKEN(STR_SATA_4_OPTIONS) ,
                                            STRING_TOKEN(STR_SATA_5_OPTIONS) ,
                                            STRING_TOKEN(STR_SATA_6_OPTIONS) ,
                                            STRING_TOKEN(STR_SATA_7_OPTIONS) ,
                                            STRING_TOKEN(STR_SATA_8_OPTIONS)
                                                                            } ;
    LEM_SATA_PORT_OVERRIDE2_PROTOCOL    *sLEMSataPortOverride2Protocol = NULL ;
    UINT8                               *PcieSlotBuff = NULL ;
    UINT8                               PcieSlotSize = 0 ;
    CHAR16                              PcieSlotStr[40] = L""; //L"PCIE SLOT 0"
    STRING_REF                          StrName;
    STRING_REF                          PCIeOptionStr[] = {
                                            STRING_TOKEN(STR_PCIE_SLOT_00) ,
                                            STRING_TOKEN(STR_PCIE_SLOT_01) ,
                                            STRING_TOKEN(STR_PCIE_SLOT_02) ,
                                            STRING_TOKEN(STR_PCIE_SLOT_03) ,
                                            STRING_TOKEN(STR_PCIE_SLOT_04) ,
                                            STRING_TOKEN(STR_PCIE_SLOT_05) ,
                                            STRING_TOKEN(STR_PCIE_SLOT_06) ,
                                            STRING_TOKEN(STR_PCIE_SLOT_07)
                                                                            } ;
    UINT8                               i = 0;
    UINTN                               StrSize ;
    
    LEM_DEBUG (( DEBUG_INFO, "[EBS] UpdateExBootItemStr start \n"));
    
    Status = pBS->LocateProtocol ( &gCollectBootInfoProtocolGuid , NULL ,
                            &gCollectBootInfoProtocol ) ;
    if ( EFI_ERROR(Status) )
    {
        LEM_DEBUG (( DEBUG_ERROR , "Error: [EBS] Locate CollectBootInfo %r\n" ,
                    Status )) ;
        goto  UpdatePCIeSlot;
    }

    Status = pBS->LocateProtocol ( &gEfiLEMSataPortOverrideProtocolGuid , NULL ,
                            &LemHddPortOverrideProtocol ) ;
    if ( EFI_ERROR(Status) )
    {
        LEM_DEBUG (( DEBUG_ERROR , "Error: [EBS] Locate LemHddPortOverride %r\n" ,
                    Status )) ;
        MaxSataPortNum = SETUP_MAX_HDD_NUMBER ;
    }

    Status = LemHddPortOverrideProtocol->ReadMaxSataPortNum ( &MaxSataPortNum ) ;
    if ( EFI_ERROR(Status) )
    {
        LEM_DEBUG (( DEBUG_ERROR , "Error: [EBS] Execute ReadMaxSataPortNum %r\n" ,
                    Status )) ;
        MaxSataPortNum = SETUP_MAX_HDD_NUMBER ;
    }
    if ( MaxSataPortNum == 0 ) goto  UpdatePCIeSlot;

    Size = sizeof(PORT_PRESENT_VAR) ;
    Status = pRS->GetVariable( sPortPresentVarName ,
                               &gLenovoGlobalVariableGuid ,
                               NULL ,
                               &Size ,
                               &PortPresent
                               ) ;
    if ( EFI_ERROR(Status) )
    {
        LEM_DEBUG (( DEBUG_ERROR , "Error: [EBS] Get 'PortPresentVarName' variable %r\n" ,
                    Status )) ;
        goto  UpdatePCIeSlot;
    }

    for( PortNumber=0 ; PortNumber<MaxSataPortNum ; PortNumber++ )
    {
        if ( PortPresent.Present[PortNumber] == 0 ) continue ;
        
        StrSize = sizeof(SataPortStr) ;
        pBS->SetMem ( SataPortStr, StrSize, 0) ;
        Status = HiiLibGetString (HiiHandle ,SataOptionStr[PortNumber] , &StrSize , SataPortStr ) ;

        Status = gCollectBootInfoProtocol->GetBootInfoByType ( LEM_Sata ,
                                                    PortNumber , &pNode ) ;
        if( ((CHAR16*)pNode->DeviceName == NULL) || EFI_ERROR(Status) )
        {
            InitString ( HiiHandle , SataOptionStr[PortNumber] , L"%s:%s" , SataPortStr , L"None" ) ;
        }
        else
        {
            LEM_DEBUG (( DEBUG_INFO , "[EBS] SataPortStr[%d] =  %s,DeviceName[%d] = %s\n" , PortNumber, SataPortStr,PortNumber ,pNode->DeviceName));
            StrSize = sizeof(SataDeviceStr) ;
            pBS->SetMem ( SataDeviceStr, StrSize, 0) ;
            StrSize = Wcslen(pNode->DeviceName);
            while(pNode->DeviceName[StrSize-1] == 0x20) StrSize--;//Delete redundant blank at the end of string

            pBS->CopyMem((VOID*)SataDeviceStr, (VOID*)pNode->DeviceName, StrSize*sizeof(CHAR16));

            InitString ( HiiHandle , SataOptionStr[PortNumber] , L"%s:%s" , SataPortStr , SataDeviceStr ) ;
        }
    }
    
UpdatePCIeSlot:

    Status = pBS->LocateProtocol ( &gEfiLEMSataPortOverride2ProtocolGuid ,
                                    NULL ,
                                    &sLEMSataPortOverride2Protocol ) ;
    if ( EFI_ERROR(Status) )
    {
        LEM_DEBUG (( DEBUG_ERROR , "Error: [EBS] Locate LemSataPortOverride2 %r\n" ,
                    Status )) ;
        return ;
    }
    
    Status = sLEMSataPortOverride2Protocol->ReadPcieSlotPrintedBuffer (
                                             sLEMSataPortOverride2Protocol ,
                                             &PcieSlotBuff , &PcieSlotSize ) ;
    LEM_DEBUG (( DEBUG_INFO , "[EBS] ReadPcieSlotPrintedBuffer %r PcieSlotSize %x\n" ,
                Status , PcieSlotSize )) ;
    if( !EFI_ERROR(Status) )
    {
        for ( i=0 ; i<PcieSlotSize ; i++ ){
            LEM_DEBUG (( DEBUG_INFO , "[EBS] PcieSlot[%d] = %x\n" , i, PcieSlotBuff[i]));
            Status = sLEMSataPortOverride2Protocol->ReadPcieSlotStringRef (
                                            sLEMSataPortOverride2Protocol ,
                                            PcieSlotBuff[i] , &StrName ) ;
            if ( !EFI_ERROR(Status) )
            {
                StrSize = sizeof(PcieSlotStr) ;
                pBS->SetMem ( PcieSlotStr, StrSize, 0) ;
                Status = HiiLibGetString (
                            sLEMSataPortOverride2Protocol->HiiHandle ,
                            StrName , &StrSize , PcieSlotStr ) ;
                LEM_DEBUG (( DEBUG_INFO , "[EBS] Get String Status =  %r\n" , Status));
                if ( !EFI_ERROR(Status) )
                {
                    LEM_DEBUG (( DEBUG_INFO , "[EBS] PcieSlotStr =  %s\n" , PcieSlotStr));
                    HiiLibSetString ( HiiHandle ,
                            PCIeOptionStr[PcieSlotBuff[i]] , PcieSlotStr ) ;
                }
            }
        }
    }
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
