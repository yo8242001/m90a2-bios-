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
// $Header:\LenovoPkg\Universal\ACPIUpdate\ACPIUpdateTSE.c   2013/8/12 10:18:03  DerekLun $
//
// $Revision: 1 $
//
// $Date: 2013/8/12 10:18:10  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\ACPIUpdate\ACPIUpdateTSE.c  $
//
// 1. 2013/8/12 10:18:21    DerekLun
// 
/**
    Name: ACPIUpdate.c
    Description: Update the oemid and oemtable id of acpi table .
 
**/
//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <EFI.h>
#include <Dxe.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <ACPI.h>
#include <ACPI11.h>
#include <ACPI20.h>
#include <AcpiRes.h>
#include <Token.h>
#include <Library\OEMEMLib.h>
#include <Library\LEMBoardIdsLib.h>
#if defined LenovoLSE_SUPPORT && LenovoLSE_SUPPORT
#include "..\Computrace\LSE\LSEProtocol.h"
#endif


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
static  UINT8           UP_ACPI_OEM_ID[6];
static  UINT8           UP_ACPI_OEM_TBL_ID[8];

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
 
/**
    Procedure:   UpdataACPITable
    Description: This function will check ID and Table Id if not lenovo required, then udpate .
    
    @param[in] ACPI_HDR *tbl
    
    @retval   

**/
VOID
UpdataACPITable(
    IN ACPI_HDR *tbl
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    UINT32      i;
    BOOLEAN  Update = FALSE;
//LEM_D20140328_CZ_LUFT    start
    UINT32      tbl_sig;

   tbl_sig = tbl->Signature;   
   
   //Lenovo Ultra Function BIOS Spec.docx
   //searc key word "ABT-NT"
    if(tbl_sig == 0x54425057){   //WPBT signature
        return;
    }
//LEM_D20140328_CZ_LUFT   end
//LEM_D20140804_FL_LenovoLSE- start
#if defined LenovoLSE_SUPPORT && LenovoLSE_SUPPORT
    //Skip OEM Revision Update for Lenovo LSE
    if(!(tbl->Signature == WPBT_SIG && tbl->OemRev == EFI_LSE_ACPI_OEM_REVISION && tbl->CreatorRev == EFI_LSE_ACPI_CREATOR_REVISION))
#endif
//LEM_D20140804_FL_LenovoLSE- end
    if(tbl->OemRev!=LENOVO_ACPI_OEM_REV){
        tbl->OemRev=LENOVO_ACPI_OEM_REV;
        Update = TRUE;
    }
        
    if(MemCmp(tbl->OemId,UP_ACPI_OEM_ID,6)){
        for (i=0;i<6;i++) tbl->OemId[i]=UP_ACPI_OEM_ID[i];
        Update = TRUE;
    }

    if(MemCmp(tbl->OemTblId,UP_ACPI_OEM_TBL_ID,8)){
        for (i=0;i<8;i++) tbl->OemTblId[i]=UP_ACPI_OEM_TBL_ID[i];
        Update = TRUE;
    }
     
    if(Update){
        tbl->Checksum = 0;  
        tbl->Checksum = ChsumTbl((UINT8*)tbl,tbl->Length);
    }
    
}
 
/**
    Procedure:   ACPIUpdate
    Description: Callback function to udpate ACPI ID.
    
    @param[in] 
    
    @retval   EFI_STATUS

**/
EFI_STATUS
LemACPIUpdateFunBeforeBootLaunch(
)
{
    EFI_STATUS      Status = EFI_SUCCESS;
    EFI_GUID        gAcpi20TableGuid = ACPI_20_TABLE_GUID;
    EFI_GUID        gAcpi11TAbleGuid = ACPI_10_TABLE_GUID;
    RSDT_PTR_20     *RSDP;
    UINT8           AcpiRevision;
    ACPI_HDR        *Facp = NULL, *FacpX = NULL, *Dsdt = NULL, *DsdtX = NULL;
    RSDT32          *Rsdt = NULL;
    XSDT_20         *Xsdt = NULL;   
    UINT32          i,NumPtrs;
    UINT8           LenovoACPIOemId[] = CONVERT_TO_STRING(LENOVO_ACPI_OEM_ID);
    UINT8           LenovoACPIOemTableId[] = CONVERT_TO_STRING(LENOVO_ACPI_OEM_TBL_ID);
#if defined(NEC_BOARDID_PRESENT) && NEC_BOARDID_PRESENT == 1 
    UINT8           NECACPIOemId[] = CONVERT_TO_STRING(NEC_ACPI_OEM_ID);
    UINT8           NECACPIOemTableId[] = CONVERT_TO_STRING(NEC_ACPI_OEM_TBL_ID);
    BOOLEAN         BoardIdNEC = FALSE;
#endif


//    InitAmiLib(ImageHandle, SystemTable);
#if defined(NEC_BOARDID_PRESENT) && NEC_BOARDID_PRESENT == 1 
    BoardIdNEC = IsNecBoardId();
    
    if(BoardIdNEC){
        MemSet(UP_ACPI_OEM_ID,6,' ');   //NEC Project
        MemCpy(UP_ACPI_OEM_ID, NECACPIOemId, (sizeof(NECACPIOemId)>6 ? 6:(sizeof(NECACPIOemId)-1)));    
        
        MemSet(UP_ACPI_OEM_TBL_ID,8,' ');
        MemCpy(UP_ACPI_OEM_TBL_ID,NECACPIOemTableId,(sizeof(NECACPIOemTableId)>8 ? 8:(sizeof(NECACPIOemTableId)-1)));
    }else{
#endif
        MemSet(UP_ACPI_OEM_ID,6,' ');
        MemCpy(UP_ACPI_OEM_ID,LenovoACPIOemId,(sizeof(LenovoACPIOemId)>6 ? 6:(sizeof(LenovoACPIOemId)-1)));    

        MemSet(UP_ACPI_OEM_TBL_ID,8,' ');
        MemCpy(UP_ACPI_OEM_TBL_ID,LenovoACPIOemTableId,(sizeof(LenovoACPIOemTableId)>8 ? 8:(sizeof(LenovoACPIOemTableId)-1)));    
#if defined(NEC_BOARDID_PRESENT) && NEC_BOARDID_PRESENT == 1 
    }
#endif
    
    
    RSDP = GetEfiConfigurationTable(pST,&gAcpi20TableGuid);
    if (!RSDP){
        RSDP = GetEfiConfigurationTable(pST,&gAcpi11TAbleGuid);
        if (!RSDP) return EFI_NOT_FOUND;
    }

    //Get ACPI Revision.
    AcpiRevision = RSDP->Revision;

    //Get Rsdt
    Rsdt = (RSDT_20*)RSDP->RsdtAddr;    // 32-bit pointer table

    //Get Xsdt
    Xsdt = (XSDT_20*)RSDP->XsdtAddr;    // 64-bit pointer table.

    // W2K_FIX USE Rsdt first
    // If Xsdt is available, use it.
    // On 32 bit complier, upper 32 bits will be ignored for 64-bit pointers.
    if (Rsdt) 
    {
        NumPtrs = (Rsdt->Header.Length - sizeof(ACPI_HDR)) / sizeof(UINT32);
        for(i = 0; i < NumPtrs; ++i) 
        {
        	if(Rsdt->Ptrs[i] == 0) continue;
            if (((ACPI_HDR*)Rsdt->Ptrs[i])->Signature == 'PCAF') 
            {
                Facp = (ACPI_HDR*)Rsdt->Ptrs[i];
                if(Facp) 
                {
                    //update DSDT1
                    Dsdt = (ACPI_HDR*)((FACP_20*)Facp)->DSDT;
                    if(Dsdt) 
                    {
                        UpdataACPITable((ACPI_HDR*)Dsdt);
                    }
                }
            }            
            UpdataACPITable((ACPI_HDR*)Rsdt->Ptrs[i]);  
        }
        //update RSDT!!!
        UpdataACPITable((ACPI_HDR*)Rsdt);
    }

    if (Xsdt) 
    {
        NumPtrs = (Xsdt->Header.Length - sizeof(ACPI_HDR)) / sizeof(UINT64);
        for(i = 0; i < NumPtrs; ++i) 
        {
        	if(Xsdt->Ptrs[i] == 0) continue;
            if (((ACPI_HDR*)Xsdt->Ptrs[i])->Signature == 'PCAF') 
            {
                FacpX = (ACPI_HDR*)Xsdt->Ptrs[i];
                if(FacpX) 
                {
                    //update DSDT1
                    Dsdt = (ACPI_HDR*)((FACP_20*)FacpX)->DSDT;
                    if(Dsdt) 
                    {
                        UpdataACPITable((ACPI_HDR*)Dsdt);
                    }

                    //update DSDT2
                    DsdtX = (ACPI_HDR*)((FACP_20*)FacpX)->X_DSDT;
                    if(DsdtX) 
                    {
                        UpdataACPITable((ACPI_HDR*)DsdtX);
                    }
                }
            }
            UpdataACPITable((ACPI_HDR*)(Xsdt->Ptrs[i])); 
        }
        //update XSDT!!!
        UpdataACPITable((ACPI_HDR*)Xsdt);
    }
    
    //Update RSDP!!!
    for(i=0;i<6;i++)
        RSDP->OEMID[i] = UP_ACPI_OEM_ID[i];
    
    RSDP->Checksum = 0;
    RSDP->XtdChecksum = 0;
    RSDP->Checksum = ChsumTbl((UINT8*)RSDP, 20);
    RSDP->XtdChecksum = ChsumTbl((UINT8*)RSDP, sizeof (RSDT_PTR_20));
    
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
