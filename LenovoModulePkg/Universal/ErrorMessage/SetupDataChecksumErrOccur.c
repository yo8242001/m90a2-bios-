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

//******************************************************************************
// $Header:\Universal\ErrorMessage\SetupDataChecksumErrOccur.c   2017/11/16 15:42:03   CliffZhu $
//
// $Revision: 1 $
//
// $Date:2013/8/26 15:42:38 $
//******************************************************************************
// Revision History
// ----------------
//
// 1. 2017/11/16 15:42:03   CliffZhu
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: SetupDataChecksumErrOccur.c
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <EFI.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Setup.h>
#include <GenericVar.h>
#include <Library\OEMEMLib.h>
#include <Library\LnvSmbiosLib.h>
#include <Protocol\LEMPostFlagProtocol.h>
#include <Protocol\AmiSmbios.h>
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
    Procedure:    ManufactureMode
    Description:   
        
    @param[in]VOID
    
    @retval BOOLEAN
    
**/
BOOLEAN ManufactureMode()
{
    EFI_STATUS                  Status;
    LEM_POST_FLAG_PROTOCOL  * PostFlagProtocol = NULL;
    AMI_SMBIOS_PROTOCOL     * AmiSmbiosProtocol = NULL; 
    SMBIOS_TABLE_ENTRY_POINT * SmbiosTableEntryPoint = NULL;
    UINT8                       * SmbiosDataTable = NULL;
    UINT8                       * SrcBuffer, *StructureFoundPtr, *DataPtr;
    CHAR16                      str1[100], str2[100], str3[100] = L"INVALID";
    UINT8                       i, MfgFlag;
    UINT8                       strLenLimit = 0;
    
    
    Status = pBS->LocateProtocol (&gAmiSmbiosProtocolGuid, NULL, &AmiSmbiosProtocol);
    if(EFI_ERROR(Status)) return FALSE;
    
    SmbiosTableEntryPoint = AmiSmbiosProtocol->SmbiosGetTableEntryPoint();
    if(SmbiosTableEntryPoint == NULL){
        ASSERT(FALSE);
        return FALSE;
    }
    
    SmbiosDataTable = (UINT8*)SmbiosTableEntryPoint->TableAddress;
    SrcBuffer = SmbiosDataTable;
    if (LnvFindStructureType(&SrcBuffer, &StructureFoundPtr, 1, 1)) { 
        StructureFoundPtr += ((SMBIOS_STRUCTURE_HEADER*)StructureFoundPtr)->Length;
        DataPtr = StructureFoundPtr;
        while(*DataPtr != 0) DataPtr++;
        DataPtr++;
        i = 0;
        strLenLimit = 0;
        while(DataPtr[i] != 0) {
            if(strLenLimit<20) {
                str1[i] = (CHAR16)DataPtr[i];
                strLenLimit++;
            }
            i++;
        }
        str1[strLenLimit] = L'\0';
        
        DataPtr += i+1;
        while(*DataPtr != 0) DataPtr++;
        DataPtr++;
        i = 0;
        strLenLimit = 0;
        while(DataPtr[i] != 0) {
            if(strLenLimit <20) {    
                str2[i] = (CHAR16)DataPtr[i];
                strLenLimit++;
            }
            i++;
        }
        str2[strLenLimit] = L'\0';
    }
    
    if(MemCmp((UINT8*)str1,(UINT8*)str3,sizeof(CHAR16)*7) && MemCmp((UINT8*)str2,(UINT8*)str3,sizeof(CHAR16)*7)) MfgFlag = 0; //false  
    else MfgFlag = 1; //true
    
   
    
    return MfgFlag;
}

/**
    Procedure:    LoadSerialNumStyleDefault
    Description:   
        
    @param[in]VOID
    
    @retval VOID
    
**/
VOID LoadSerialNumStyleDefault()
{
    SETUP_DATA                  SetupData;
    UINT32                      Attribute=0;
    UINTN                       VariableSize = sizeof(SETUP_DATA);
    EFI_GUID                    gSetupGuid = SETUP_GUID;
    EFI_STATUS                  Status;


    Status = pRS->GetVariable (L"Setup",&gSetupGuid,&Attribute,&VariableSize,&SetupData);
    if (!EFI_ERROR(Status)) {
        SetupData.Serial_Num_Style = 0;  //Legacy Style       
        Status = pRS->SetVariable (L"Setup",&gSetupGuid,Attribute,VariableSize,&SetupData);
    }
}

/**
    Procedure:    CheckSetupDataChecksumError
    Description:  
        
    @param[in]EFI_EVENT     Event
    @param[in]VOID          *Context
    
    @retval VOID
    
**/
VOID CheckSetupDataChecksumError(
        IN EFI_EVENT Event,
        IN VOID *Context
)
{
    EFI_STATUS          Status;
    UINTN               VarSize;
    UINT8               SetupDataChecksumErrorFlag = 0, SetupChecksumBad = 0xff;
    LEM_POST_FLAG_PROTOCOL  *PostFlagProtocol = NULL;  
    BOOLEAN             RecoveryFail = FALSE;

    
//    if(ManufactureMode()){
//        pBS->CloseEvent( Event );
//        return;
//    }
    
    IoWrite8(0x72,CMOS_RECOVERY_0162_ERROR); 
    RecoveryFail = (IoRead8(0x73) == CMOS_RECOVERY_0162_ERROR) ? TRUE : FALSE;

    Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid,NULL, &PostFlagProtocol);
    if(!EFI_ERROR(Status)){
//#if defined NVRAMWrapper_SUPPORT && NVRAMWrapper_SUPPORT
//#else
        POST_FLAG_READ_MARCO(PostFlagProtocol, SetupChecksumBad, sizeof(UINT8),&SetupChecksumBad);
//#endif
    }
    
    //Check Error Flag!
    VarSize = sizeof(UINT8);
    Status = pRS->GetVariable( LemSetupCheckSumErrorFlagVarName, \
                               &gLenovoGlobalVariableGuid, \
                               NULL, \
                               &VarSize,\
                               &SetupDataChecksumErrorFlag);
    
    if(
        (!EFI_ERROR(Status) && SetupDataChecksumErrorFlag)
        || (SetupChecksumBad == 0x55)
        || RecoveryFail
        ){
        
/**
Lenovo Desktop BIOS Catenating MTM and SSN Design Note 1.3.doc
*5 Other Request
5. When system have Error 0162: Setup data integrity check failure, the item should been
changed to "Legacy style".
**/
        LoadSerialNumStyleDefault();
    }
    pBS->CloseEvent( Event );
    return;
}

/**
    Procedure:    SetupDataChecksumErrEntryPoint
    Description:  Entry point for function
        
    @param[in]EFI_HANDLE       ImageHandle,
    @param[in]EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
SetupDataChecksumErrEntryPoint(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_EVENT           Event;
    VOID                *pRegistration;
    EFI_STATUS          Status;
    EFI_GUID            gAmiSmbiosProtocolGuid =  AMI_SMBIOS_PROTOCOL_GUID;
    
    
    InitAmiLib(ImageHandle, SystemTable);
    
    Status = pBS->CreateEvent(
                    EVT_NOTIFY_SIGNAL,
                    TPL_CALLBACK, //Need to execute END!!!
                    CheckSetupDataChecksumError, 
                    NULL, 
                    &Event
                    );
    if (!EFI_ERROR(Status)) {
        Status = pBS->RegisterProtocolNotify(
                    &gAmiSmbiosProtocolGuid,
                    Event,
                    &pRegistration
                    );
    }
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
