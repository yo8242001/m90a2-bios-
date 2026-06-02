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
// $Header:\Universal\LmSmbios\SmbiosMFG\SmbiosMFG.c   2013/11/5 11:31:30  DerekLun $
//
// $Revision: 1 $
//
// $Date:2013/11/5 11:32:12 $
//******************************************************************************
// Revision History
// ----------------
// $Log:\Universal\LmSmbios\SmbiosMFG\SmbiosMFG.c $
//
// 1. 2013/11/5 11:32:28	DerekLun
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: SmbiosMFG.c
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <AmiDxeLib.h>
#include <Token.h>
#include <Efi.h>
#include "GenericVar.h"
#include <Protocol\AmiSmbios.h>
#include <Protocol\LEMPostFlagProtocol.h>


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
    Procedure:   SmbiosMFGMain
    Description:  
        
    @param void
    
    @retval EFI_STATUS
    
**/
EFI_STATUS SmbiosMFGMain()
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    LEM_POST_FLAG_PROTOCOL      *PostFlagProtocol = NULL;
    AMI_SMBIOS_PROTOCOL         *AmiSmbiosProtocol = NULL;
    UINT8                       *StructureFoundPtr = NULL, *DataPtr = NULL;
    UINT16                      StructureSize = 0;
    CHAR16                      str1[100], str2[100], str3[100] = L"INVALID";
    UINT8                       i = 0, MfgFlag = 0;
    UINT8                       strLenLimit = 0;
    
    
    Status = pBS->LocateProtocol (&gAmiSmbiosProtocolGuid, NULL, &AmiSmbiosProtocol);
    if(EFI_ERROR(Status)) return Status;
    
    Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid,NULL, &PostFlagProtocol);
    if(EFI_ERROR(Status)) return Status;
    
    Status = AmiSmbiosProtocol->SmbiosUpdateHeader();
    if(EFI_ERROR(Status)) return Status;
    
    if (!EFI_ERROR(AmiSmbiosProtocol->SmbiosReadStrucByType(1, 1, &StructureFoundPtr, &StructureSize))){
//        StructureFoundPtr += ((SMBIOS_STRUCTURE_HEADER*)StructureFoundPtr)->Length;
        DataPtr = StructureFoundPtr + ((SMBIOS_STRUCTURE_HEADER *)StructureFoundPtr)->Length;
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
    
    //if Mtm and Sn both set then non MFG 
    //else MFG
    if(MemCmp((UINT8*)str1,(UINT8*)str3,sizeof(CHAR16)*7) && MemCmp((UINT8*)str2,(UINT8*)str3,sizeof(CHAR16)*7)) MfgFlag = 0; //false
    else MfgFlag = 1; //true
    
    //set MGF flag variable
    Status = pRS->SetVariable(ManufactureModeVarName, &gEfiManufactureModeVarGuid, VARATTRIBUTES_BS_RS, sizeof(UINT8), &MfgFlag);
    
    LEM_DEBUG (( DEBUG_VERBOSE, "SmbiosMFG_EntryPoint MfgFlag is %x\n",MfgFlag));
    
    //Write Manufacutre mode in post flag.
    POST_FLAG_WRITE_MARCO(PostFlagProtocol, ManufactureMode, sizeof(UINT8), &MfgFlag);
    
    if(StructureFoundPtr) pBS->FreePool(StructureFoundPtr);
    
    return Status;
}

/**
    Procedure:   SmbiosMFG_EntryPoint
    Description:  This function will create the manufacutre mode variable/flag.
        
    @param[in]EFI_HANDLE         ImageHandle,
    @param[in]EFI_SYSTEM_TABLE   *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
SmbiosMFG_EntryPoint(
    IN EFI_HANDLE         ImageHandle,
    IN EFI_SYSTEM_TABLE   *SystemTable
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    
    
    InitAmiLib(ImageHandle, SystemTable);
    
    Status = SmbiosMFGMain();
    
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
