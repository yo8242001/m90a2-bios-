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
// $Header:\LenovoPkg\Universal\SwSmi\BiosSwSmi\534D0040\SwSmi534D0040.c   2012/12/4 11:00:11 DerekLun $
//
// $Revision: 1 $
//
// $Date:2012/12/4 11:00:17  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\SwSmi\BiosSwSmi\534D0040\SwSmi534D0040.c $
//
// 1. 2012/12/4 11:00:11 DerekLun $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: SwSmi534D0040.c
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************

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
#include <Protocol\LEMPostFlagProtocol.h>       //LEM_D20150616_FL_EIP220970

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
    Procedure:    UpdataACPITable
    Description:  This function will check ID and Table Id if not lenovo required, then udpate .
        
    @param[in] ACPI_HDR *tbl
    
    @retval VOID
    
**/

static VOID  UpdataACPITable(
              IN ACPI_HDR *tbl
)
{   
    tbl->Checksum = 0;  
    tbl->Checksum = ChsumTbl((UINT8*)tbl,tbl->Length);

}

/**
    Procedure:    ACPIUpdate
    Description:   
        
    @param[in] EFI_EVENT Event,
    @param[in] VOID *Context
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
UpdateResetType(
    IN EFI_EVENT    Event,
    IN VOID         *Context
){
    EFI_STATUS      Status = EFI_SUCCESS;
    EFI_GUID        gAcpi20TableGuid = ACPI_20_TABLE_GUID;
    RSDT_PTR_20     *RSDP;
    UINT8           AcpiRevision;
    ACPI_HDR        *Facp = NULL, *FacpX = NULL, *Dsdt = NULL, *DsdtX = NULL;
    RSDT32          *Rsdt = NULL;
    XSDT_20         *Xsdt = NULL;   
    UINT32          i,NumPtrs;
 
//Update functions according to Lenovo request.
    BOOLEAN         ColdReset = FALSE;
        
//LEM_D20150616_FL_EIP220970 Start
    UINT8                   IsHdpRequired = 0;
    LEM_POST_FLAG_PROTOCOL  *PostFlagProtocol = NULL;
    
    //"Require HDP on System Boot" Auto 1;NO 0
    //do not need trigger ACPI Reset Register
    return Status;
    
    Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid,NULL, &PostFlagProtocol);
    if(!EFI_ERROR(Status)){
        POST_FLAG_READ_MARCO(PostFlagProtocol, IsHdpRequired, sizeof(UINT8), &IsHdpRequired);
        if(!IsHdpRequired || (IsHdpRequired == POST_FLAG_DEFAULT_VALUE)) return Status;
    }
//LEM_D20150616_FL_EIP220970 End
    
//Check Rest Type flag.
    IoWrite8(0x72,CMOS_REST_TYPE_FLAG);
    if(IoRead8(0x73) != CMOS_REST_TYPE_FLAG)  return  Status;
//    if(IoRead8(0x73) == CMOS_REST_TYPE_FLAG) {
//        ColdReset = TRUE;        
//    }
    ColdReset = TRUE; 
    
    RSDP = GetEfiConfigurationTable(pST,&gAcpi20TableGuid);
    if (!RSDP) return EFI_NOT_FOUND;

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
                    if(ColdReset == TRUE) {
                        ((FACP_20*)Facp)->RESET_REG.AddrSpcID = 0x1; //"0=System memory; 1=System I/O; 2=PCI Config Space; 3=Embeded Controller; 4=SMBus; 0x7F=Functional Fixed Hardware; All other values reserved".
                        ((FACP_20*)Facp)->RESET_REG.RegBitWidth = 0xe;
                        ((FACP_20*)Facp)->RESET_REG.RegBitOffs = 0;
                        ((FACP_20*)Facp)->RESET_REG.Address = 0xcf9;
                        ((FACP_20*)Facp)->RESET_VAL = 0xe;
                    } else {
                        ((FACP_20*)Facp)->RESET_REG.AddrSpcID = 0x1; //"0=System memory; 1=System I/O; 2=PCI Config Space; 3=Embeded Controller; 4=SMBus; 0x7F=Functional Fixed Hardware; All other values reserved".
                        ((FACP_20*)Facp)->RESET_REG.RegBitWidth = 0x8;
                        ((FACP_20*)Facp)->RESET_REG.RegBitOffs = 0;
                        ((FACP_20*)Facp)->RESET_REG.Address = 0xcf9;
                        ((FACP_20*)Facp)->RESET_VAL = 0x6;
                    }
                    //update DSDT1
                    Dsdt = (ACPI_HDR*)((FACP_20*)Facp)->DSDT;
                    if(Dsdt) 
                    {
                        UpdataACPITable((ACPI_HDR*)Dsdt);
                    }
                }
                UpdataACPITable((ACPI_HDR*)Rsdt->Ptrs[i]);  
            }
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
                    if(ColdReset == TRUE) {
                        ((FACP_20*)FacpX)->RESET_REG.AddrSpcID = 0x1; //"0=System memory; 1=System I/O; 2=PCI Config Space; 3=Embeded Controller; 4=SMBus; 0x7F=Functional Fixed Hardware; All other values reserved".
                        ((FACP_20*)FacpX)->RESET_REG.RegBitWidth = 0xe;
                        ((FACP_20*)FacpX)->RESET_REG.RegBitOffs = 0;
                        ((FACP_20*)FacpX)->RESET_REG.Address = 0xcf9;
                        ((FACP_20*)FacpX)->RESET_VAL = 0xe;
                    } else {
                        ((FACP_20*)FacpX)->RESET_REG.AddrSpcID = 0x1; //"0=System memory; 1=System I/O; 2=PCI Config Space; 3=Embeded Controller; 4=SMBus; 0x7F=Functional Fixed Hardware; All other values reserved".
                        ((FACP_20*)FacpX)->RESET_REG.RegBitWidth = 0x8;
                        ((FACP_20*)FacpX)->RESET_REG.RegBitOffs = 0;
                        ((FACP_20*)FacpX)->RESET_REG.Address = 0xcf9;
                        ((FACP_20*)FacpX)->RESET_VAL = 0x6;
                    }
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
    RSDP->Checksum = 0;
    RSDP->XtdChecksum = 0;
    RSDP->Checksum = ChsumTbl((UINT8*)RSDP, 20);
    RSDP->XtdChecksum = ChsumTbl((UINT8*)RSDP, sizeof (RSDT_PTR_20));

    return Status;

}
