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
// $Header:\AmiModulePkg\TCG2\LEMTCGSupport\LENTCGLib\Lentcglib.c   2012/8/31 10:00:15    Updator $
//
// $Revision: X $
//
// $Date:2012/8/31 10:03:37  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\AmiModulePkg\TCG2\LEMTCGSupport\LENTCGLib\Lentcglib.c $
// 
// 1. 2012/8/31 10:04:58    Creator
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: Lentcglib.c
//
// Description: 
//      simple description of this file
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "Efi.h"
#include <Setup.h>
#include "token.h"
#include <FFS.h>
#include "Lentcglib.h"
#include "AmiTcg\TcgPc.h"
#if (OA2RomHole_SUPPORT)
#include <OA2RomHoleData.h>
#include <Protocol\RomHoleReplacementProtocol.h>
#endif
#include "GenericVar.h"
#include <Library/IoLib.h>
#include <AmiTcg\TcgCommon12.h>
#include <industrystandard\Acpi30.h>
#include <Acpi.h>
#include<Library/UefiRuntimeServicesTableLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/DevicePathLib.h>
#include <Library/DebugLib.h>
#include<Library/BaseLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/BaseMemoryLib.h>
#include <Protocol/AcpiSystemDescriptionTable.h>
#include <Protocol/AcpiSupport.h>
#include <ACPI20.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern AMI_TCG_ACPI_TABLE  mTcgAcpiTableTemplate;
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
VOID* FindAslObjectName(UINT8 *Start, UINT8 *ObjName, UINTN Len);
EFI_STATUS TcgUpdateAslNameObject(ACPI_HDR *PDsdt, UINT8 *ObjName, UINT64 Value);
EFI_STATUS TcgLibGetDsdt(EFI_PHYSICAL_ADDRESS *DsdtAddr, EFI_ACPI_TABLE_VERSION Version);
//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
UINT8 ChsumTbl(UINT8* TblStart, UINT32 BytesCount)
{
    UINTN       i;
    UINT8       res=*TblStart;
    
    for (i=1; i<BytesCount; i++) res+=TblStart[i];
    
    res=0-res;
    return(res);
} //checksum_table

VOID * LenGetEfiConfigurationTable(
    IN EFI_SYSTEM_TABLE *SystemTable,
    IN EFI_GUID         *Guid
    )
{
    EFI_CONFIGURATION_TABLE *Table = SystemTable->ConfigurationTable;
    UINTN i = SystemTable->NumberOfTableEntries;

    for (;i;--i,++Table)
    {
        if (CompareGuid(&Table->VendorGuid,Guid)) return Table->VendorTable;
    }
    return 0;
}

EFI_STATUS
GetFFSDataAddress(
 IN EFI_GUID    Guid,
 IN UINTN       FvAddress,
 OUT UINTN     *DateAddress,
 OUT UINTN      *DateSize
)
{
    EFI_FIRMWARE_VOLUME_HEADER *FvHdr = (EFI_FIRMWARE_VOLUME_HEADER*)FvAddress;
    UINT8 *FvPtr = (UINT8*)FvHdr + FvHdr->HeaderLength;
    UINT8 *EndOfFv = (UINT8*)FvHdr + FvHdr->FvLength - 1;

    if(FvHdr->Signature != FV_SIGNATURE) return EFI_NOT_FOUND;      //LEM_D20150605_IH_CapsuleCan'tKeepPAP&POP
    
    //Search the FV_MAIN firmware volume for the file.
    while (FvPtr < EndOfFv && *FvPtr != -1) {
        if (CompareGuid(&Guid, &((EFI_FFS_FILE_HEADER*)FvPtr)->Name))
            goto exit;

        FvPtr += *(UINT32*)&((EFI_FFS_FILE_HEADER*)FvPtr)->Size & 0xffffff;
        FvPtr = (UINT8*)(((UINTN)FvPtr + 7) & ~7);   //8 byte alignment
    }
    return EFI_NOT_FOUND;

exit:
    {
        UINT32 FFSDateSize;

        *DateAddress = 0;
        (UINT8*)(*DateAddress) = FvPtr + sizeof(EFI_FFS_FILE_HEADER);
        FFSDateSize = ((*(UINT32*)((EFI_FFS_FILE_HEADER*)FvPtr)->Size) & 0xffffff);

        *DateSize = 0;
        *(UINTN*)DateSize = (UINTN)(FFSDateSize - sizeof(EFI_FFS_FILE_HEADER));
    }
    
    return  EFI_SUCCESS;
}

EFI_STATUS RemoveASLCode()
{
    PACPI_HDR                       DsdtTable=NULL,NewDsdtTable=NULL,NewDsdtTable2=NULL;
    EFI_GUID                        gTcgAcpiSupportGuid = EFI_ACPI_SUPPORT_GUID;
    UINT32                              Length,Length2;
    UINT8                               *ptr,*pn,*DataStart;
    EFI_STATUS                      Status = EFI_SUCCESS;    
    UINTN                           Handle = 0;

    EFI_GUID        gAcpi20TableGuid = ACPI_20_TABLE_GUID;
    RSDT_PTR_20     *RSDP;
    UINT8           AcpiRevision;
    ACPI_HDR        *Facp = NULL, *FacpX = NULL, *Dsdt = NULL, *DsdtX = NULL,*TCPA=NULL;
    RSDT32          *Rsdt = NULL;
    XSDT_20         *Xsdt = NULL; 
    UINT32          i,NumPtrs;

    RSDP = LenGetEfiConfigurationTable(gST,&gAcpi20TableGuid);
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
            if (((ACPI_HDR*)Rsdt->Ptrs[i])->Signature == 'PCAF') 
            {
                Facp = (ACPI_HDR*)Rsdt->Ptrs[i];
                if(Facp) 
                {
                    //update DSDT1
                    Dsdt = (ACPI_HDR*)((FACP_20*)Facp)->DSDT;
                    if(Dsdt) {
                        ((ACPI_HDR*)Dsdt)->Checksum = 0;  
                        ((ACPI_HDR*)Dsdt)->Checksum = ChsumTbl((UINT8*)Dsdt,((ACPI_HDR*)Dsdt)->Length);
                    }
                }
                ((ACPI_HDR*)Facp)->Checksum = 0;  
                ((ACPI_HDR*)Facp)->Checksum = ChsumTbl((UINT8*)Facp,((ACPI_HDR*)Facp)->Length);
            }
        }
        ((ACPI_HDR*)Rsdt)->Checksum = 0;  
        ((ACPI_HDR*)Rsdt)->Checksum = ChsumTbl((UINT8*)Rsdt,((ACPI_HDR*)Rsdt)->Length);
    };

   if (Xsdt) 
    {
        NumPtrs = (Xsdt->Header.Length - sizeof(ACPI_HDR)) / sizeof(UINT64);
        for(i = 0; i < NumPtrs; ++i) 
        {
            if (((ACPI_HDR*)Xsdt->Ptrs[i])->Signature == 'PCAF') 
            {
                FacpX = (ACPI_HDR*)Xsdt->Ptrs[i];
                if(FacpX) 
                {
                    //update DSDT1
                    Dsdt = (ACPI_HDR*)((FACP_20*)FacpX)->DSDT;
                    if(Dsdt) {
                        ((ACPI_HDR*)Dsdt)->Checksum = 0;  
                        ((ACPI_HDR*)Dsdt)->Checksum = ChsumTbl((UINT8*)Dsdt,((ACPI_HDR*)Dsdt)->Length);
                    }
                    //update DSDT2
                    DsdtX = (ACPI_HDR*)((FACP_20*)FacpX)->X_DSDT;
                    if(DsdtX) {
                        ((ACPI_HDR*)DsdtX)->Checksum = 0;  
                        ((ACPI_HDR*)DsdtX)->Checksum = ChsumTbl((UINT8*)DsdtX,((ACPI_HDR*)DsdtX)->Length);
                    }
                }
                ((ACPI_HDR*)FacpX)->Checksum = 0;  
                ((ACPI_HDR*)FacpX)->Checksum = ChsumTbl((UINT8*)FacpX,((ACPI_HDR*)FacpX)->Length);
            }
                             
        }
        ((ACPI_HDR*)Xsdt)->Checksum = 0;  
        ((ACPI_HDR*)Xsdt)->Checksum = ChsumTbl((UINT8*)Xsdt,((ACPI_HDR*)Xsdt)->Length);
    } 
              
       
    if(DsdtX) {
        DsdtTable = DsdtX;
    } else if (Dsdt){
        DsdtTable = Dsdt;
    } else {
        return EFI_DEVICE_ERROR;
    }

    // Allocate memory for ATA Identify data.
    NewDsdtTable = NULL;
    Status = gBS->AllocatePool (EfiRuntimeServicesData, \
                                    DsdtTable->Length, \
                                    (void **)&NewDsdtTable  );
    //ASSERT_EFI_ERROR (Status);
    DEBUG((-1,"....NewDsdtTable :%x ....\n"));
    CopyMem(NewDsdtTable,DsdtTable,DsdtTable->Length);

    Length = NewDsdtTable->Length - sizeof(ACPI_HDR);
    ptr = (UINT8*)NewDsdtTable + sizeof(ACPI_HDR);

    //Find the end of \SB.PCI0.SBRG.TPM
    pn=FindAslObjectName(ptr,"TPM_",Length);
    
    if(!pn) return EFI_NOT_FOUND;

Removeasl:       
                
    for (i=1;i<31;i++){
    //If name is 
        if((*(pn-i))== TCGAML_MULTI_NAME_PREFIX){
            if (*(pn-i-2) & 0x40){
            //If length >0xff
                Length2 =((*(pn-i-1)<<4)+ (*(pn-i-2)&0x0f));  
            }else{
            //If length <0xff
                Length2 = *(pn-i-1);
            }
            //If type is (ExtOpPrefix + *) eg,DeviceOp = 0x5B 0x82
            if (*(pn-i-2-2)== TCGAML_PR_EXTOP){
                DataStart=pn-i-4; 
                Length2 += 2;
            }else{
            //If type is (*)eg.ScopeOp = 0x10
                DataStart=pn-i-3; 
                Length2 +=1;
            }                
            break;   
        }
    }

    CopyMem(DataStart,(DataStart + Length2 ), ((UINTN)NewDsdtTable + NewDsdtTable->Length - ( (UINTN)DataStart + Length2  )));

    NewDsdtTable->Length -= (UINT32) (Length2);
    //Check if other tpm present
    pn=FindAslObjectName(ptr,"TPM_",NewDsdtTable->Length);     
    if (pn) goto Removeasl;   

    NewDsdtTable2 = NULL;
    Status = gBS->AllocatePool (EfiACPIMemoryNVS, \
                                NewDsdtTable->Length, \
                                (void **)&NewDsdtTable2  );
//    ASSERT_EFI_ERROR (Status);
    DEBUG((-1,"....NewDsdtTable2 :%x ....\n"));
    CopyMem(NewDsdtTable2,NewDsdtTable,NewDsdtTable->Length);
    //Clear DsdtTable
    SetMem(DsdtTable,DsdtTable->Length,0xff);
    CopyMem(DsdtTable,NewDsdtTable2,NewDsdtTable2->Length);
    //Update checksum
    ((ACPI_HDR*)DsdtTable)->Checksum = 0;  
    ((ACPI_HDR*)DsdtTable)->Checksum = ChsumTbl((UINT8*)DsdtTable,((ACPI_HDR*)DsdtTable)->Length);

    DEBUG((-1,"....Andy 100....\n"));

    if (Rsdt){
        NumPtrs = (Rsdt->Header.Length - sizeof(ACPI_HDR)) / sizeof(UINT32);
        for(i = 0; i < NumPtrs; ++i) 
        {
            if (((ACPI_HDR*)Rsdt->Ptrs[i])->Signature == 'PCAF') 
            {
                Facp = (ACPI_HDR*)Rsdt->Ptrs[i];
                if(Facp) 
                {
                    //update DSDT1
                    Dsdt = (ACPI_HDR*)((FACP_20*)Facp)->DSDT;
                    if(Dsdt) {
                        ((ACPI_HDR*)Dsdt)->Checksum = 0;  
                        ((ACPI_HDR*)Dsdt)->Checksum = ChsumTbl((UINT8*)Dsdt,((ACPI_HDR*)Dsdt)->Length);
                    }
                }
                ((ACPI_HDR*)Facp)->Checksum = 0;  
                ((ACPI_HDR*)Facp)->Checksum = ChsumTbl((UINT8*)Facp,((ACPI_HDR*)Facp)->Length);
            }
/*
            //Search TCPA Table
            if (((ACPI_HDR*)Rsdt->Ptrs[i])->Signature == EFI_ACPI_3_0_TRUSTED_COMPUTING_PLATFORM_ALLIANCE_CAPABILITIES_TABLE_SIGNATURE) 
            {
                TCPA = (ACPI_HDR*)Rsdt->Ptrs[i];
                if(TCPA){

                    pBS->SetMem (
                            (VOID*)(((TCG_ACPI_TABLE*)TCPA)->LogStart),
                            (UINTN)(((TCG_ACPI_TABLE*)TCPA)->LogMaxLength),
                            0x00 // Clean up this region with this value.
                    );

                    //Remove TCPA Table
                    pBS->FreePool(TCPA);                
                    Rsdt->Ptrs[i]=0;
                }

            }
*/
        }
        ((ACPI_HDR*)Rsdt)->Checksum = 0;  
        ((ACPI_HDR*)Rsdt)->Checksum = ChsumTbl((UINT8*)Rsdt,((ACPI_HDR*)Rsdt)->Length);
    };

    if (Xsdt) 
    {
        NumPtrs = (Xsdt->Header.Length - sizeof(ACPI_HDR)) / sizeof(UINT64);
        for(i = 0; i < NumPtrs; ++i) 
        {
            if (((ACPI_HDR*)Xsdt->Ptrs[i])->Signature == 'PCAF') 
            {
                FacpX = (ACPI_HDR*)Xsdt->Ptrs[i];
                if(FacpX) 
                {
                //update DSDT1
                    Dsdt = (ACPI_HDR*)((FACP_20*)FacpX)->DSDT;
                    if(Dsdt) {
                        ((ACPI_HDR*)Dsdt)->Checksum = 0;  
                        ((ACPI_HDR*)Dsdt)->Checksum = ChsumTbl((UINT8*)Dsdt,((ACPI_HDR*)Dsdt)->Length);
                    }
                    //update DSDT2
                    DsdtX = (ACPI_HDR*)((FACP_20*)FacpX)->X_DSDT;
                    if(DsdtX) {
                        ((ACPI_HDR*)DsdtX)->Checksum = 0;  
                        ((ACPI_HDR*)DsdtX)->Checksum = ChsumTbl((UINT8*)DsdtX,((ACPI_HDR*)DsdtX)->Length);
                    }
                }
                ((ACPI_HDR*)FacpX)->Checksum = 0;  
                ((ACPI_HDR*)FacpX)->Checksum = ChsumTbl((UINT8*)FacpX,((ACPI_HDR*)FacpX)->Length);
            }
/*
            //Search TCPA Table
            if (((ACPI_HDR*)Xsdt->Ptrs[i])->Signature == EFI_ACPI_3_0_TRUSTED_COMPUTING_PLATFORM_ALLIANCE_CAPABILITIES_TABLE_SIGNATURE) 
            {
                TCPA = (ACPI_HDR*)Xsdt->Ptrs[i];

                pBS->SetMem (
                            (VOID*)(((TCG_ACPI_TABLE*)TCPA)->LogStart),
                            (UINTN)(((TCG_ACPI_TABLE*)TCPA)->LogMaxLength),
                            0x00 // Clean up this region with this value.
                );

                if(TCPA){
                    //Remove TCPA Table
                    pBS->FreePool(TCPA);                
                    Rsdt->Ptrs[i]=0;
                }

            }
*/
        }
        ((ACPI_HDR*)Xsdt)->Checksum = 0;  
        ((ACPI_HDR*)Xsdt)->Checksum = ChsumTbl((UINT8*)Xsdt,((ACPI_HDR*)Xsdt)->Length);
    } 

    if(NewDsdtTable2)gBS->FreePool(NewDsdtTable2);  
    if(NewDsdtTable)gBS->FreePool(NewDsdtTable); 

    return Status;
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:   RemoveACPITableForDisableTPMFun 
// Description: DOS applications using Int 1A to communicate with the TPM will not detect the presence of the TPM
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS RemoveACPITableForDisableTPMFun()
{
    EFI_GUID                        gTcgAcpiSupportGuid = EFI_ACPI_SUPPORT_GUID;
    EFI_STATUS                      Status = EFI_SUCCESS;    

    LIFE_TIME_LOCK                  TcgLifeTimeData;
    UINTN                           VariableSize;
    EFI_GUID                        TPMLockGuid = TPM_PP_LIFE_LOCK_VARIABLE_GUID;

    //suppress tcg form in Setup
    VariableSize = sizeof(LIFE_TIME_LOCK);
     Status = gRT->GetVariable(
                L"PPLifeTimelock",
                &TPMLockGuid,
                NULL,
                &VariableSize,
                &TcgLifeTimeData
                ); 
 
    if(TcgLifeTimeData.physicalPresenceLifetimeLock ==1){
      //Remove TPM Device from DSDT Table
        RemoveASLCode();
    }
    
    return Status;
}

EFI_STATUS GetSetupData(
    IN OUT SETUP_DATA** ppsd,
    IN UINT32        * pattr,
    IN UINTN         * psz )
{
    EFI_STATUS Status;
    UINTN      sz = 0;
    EFI_GUID   gSetupGuid = SETUP_GUID;
    *ppsd  = NULL;
    
    Status = gRT->GetVariable( L"Setup", &gSetupGuid, pattr, &sz, *ppsd );

    if ( !EFI_ERROR( Status ))
    {
        return Status;
    }

    if ( Status == EFI_BUFFER_TOO_SMALL )
    {
        Status = gBS->AllocatePool( EfiBootServicesData, sz, (void **)ppsd );

        if ( !(*ppsd))
        {
            return EFI_OUT_OF_RESOURCES;
        }
        Status = gRT->GetVariable( L"Setup", &gSetupGuid, pattr, &sz, *ppsd );
    }

    if ( psz != NULL )
    {
        *psz = sz;
    }
    return Status;
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:   DisableInt1aForTPM 
// Description: DOS applications using Int 1A to communicate with the TPM will not detect the presence of the TPM
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID DisableInt1aForTPM(
    IN  EFI_COMPATIBILITY16_TABLE* bfi16
)
{
        
    EFI_STATUS                      Status;
    LIFE_TIME_LOCK                  TcgLifeTimeData;
    UINTN                           VariableSize;
    EFI_GUID                        TPMLockGuid = TPM_PP_LIFE_LOCK_VARIABLE_GUID;

//LEM_D20101227_TokenControl_01 >>>
#if (LEN_TCG_SUPPORT  && OA2RomHole_SUPPORT )
    ROMHOLE_REPLACEMENT_PROTOCOL    *gRomHoleReplacementProtocol = NULL;
    SYSTEM_MANUFACTURER_SETTING     SysManuSetting;
#endif
//LEM_D20101227_TokenControl_01 <<<

    //suppress tcg form in Setup
    VariableSize = sizeof(LIFE_TIME_LOCK);
     Status = gRT->GetVariable(
                L"PPLifeTimelock",
                &TPMLockGuid,
                NULL,
                &VariableSize,
                &TcgLifeTimeData
                ); 

    if(TcgLifeTimeData.physicalPresenceLifetimeLock ==1){
//LEM_D20101227_TokenControl_01 >>>
#if (LEN_TCG_SUPPORT  && OA2RomHole_SUPPORT )
        Status = gBS->LocateProtocol (&gRomHoleReplacementProtocolGuid, NULL, (void **)&gRomHoleReplacementProtocol);
        if(!EFI_ERROR(Status))
        {
            Status = gRomHoleReplacementProtocol->GetSysManuSetting(&SysManuSetting);
            if(!(EFI_ERROR(Status)) && (SysManuSetting.MFGDone == 1)){ 
                //Remove TPM Device from DSDT Table,Remove TCPA Table from ACPI Table
                    bfi16->TpmSegment = 0 ;
                    bfi16->TpmOffset = 0;     
            } 
        }
        
#endif
//LEM_D20101227_TokenControl_01 <<<  
    }
    return;
}

//****************************************************************************************
//<AMI_PHDR_START>
//
// Procedure: readTpmSetup
//
// Description: Read TPM related fields from NVRAM Setup variable
//
//
// Input:       IN   OUT   UINT8* enable_old,
//              IN   OUT   UINT8* enable,
//              IN   OUT   UINT8* operation,
//              IN   OUT   UINT8* support
//
// Output:      EFI_STATUS
//
// Modified:
//
// Referrals:
//
// Notes:
//<AMI_PHDR_END>
//****************************************************************************************
EFI_STATUS readTpmSetup(
    IN OUT UINT8* enable_old,
    IN OUT UINT8* enable,
    IN OUT UINT8* operation,
    IN OUT UINT8* support )
{
    EFI_STATUS Status;
    SETUP_DATA *sd  = NULL;
    UINTN      Size = sizeof(UINT8);

    Status = GetSetupData( &sd, NULL, NULL );

    if ( !EFI_ERROR( Status ))
    {
        Status = gRT->GetVariable(
            L"TpmEnableOld",
            &gLenovoGlobalVariableGuid,
            NULL,
            &Size,
            enable_old
            );

        if ( EFI_ERROR( Status ))
        {
            //
            //Incase of error in getting variable , default set to 0.
            //
            *enable_old = 0;
            Status      = EFI_SUCCESS;
        }
        *enable    = sd->TpmEnable;
        *operation = sd->TpmOperation;
        *support   = sd->TpmSupport;
        gBS->FreePool( sd );
    }
    else {
        DEBUG((-1, "Failed to read TPM Setup: %r", Status));
    }
    return Status;
}
//****************************************************************************************
//<AMI_PHDR_START>
//
// Procedure: UpdateTpmSetup
//
// Description: Write TPM related setup variables
//
//
// Input:       IN   OUT   UINT8* enable_old,
//              IN   OUT   UINT8* enable,
//              IN   OUT   UINT8* operation,
//              IN   OUT   UINT8* support
//
// Output:      EFI_STATUS
//
// Modified:
//
// Referrals:
//
// Notes:
//<AMI_PHDR_END>
//****************************************************************************************
EFI_STATUS UpdateTpmSetup(
    IN UINT8 enabled,
    IN UINT8 op )
{
    EFI_STATUS Status;
    SETUP_DATA *sd  = NULL;
    UINTN      sz   = 0;
    UINT32     attr = 0;
    EFI_GUID   gSetupGuid = SETUP_GUID;
    Status = GetSetupData( &sd, &attr, &sz );
    
    DEBUG((-1, "enabled is %x\n",enabled));
    if ( !EFI_ERROR( Status ))
    {
        Status           = gRT->SetVariable(
                                L"TpmEnableOld",
                                &gLenovoGlobalVariableGuid,
                                EFI_VARIABLE_NON_VOLATILE
                                | EFI_VARIABLE_BOOTSERVICE_ACCESS
                                | EFI_VARIABLE_RUNTIME_ACCESS,
                                sizeof (UINT8),
                                &enabled);
        if((sd->TpmOperation != op)||(sd->TpmEnable != enabled)){
            sd->TpmOperation = op;
            sd->TpmEnable    = enabled;
            Status = gRT->SetVariable( L"Setup", &gSetupGuid, attr, sz, sd );
            gBS->FreePool( sd );
        }
    }
            
    if ( EFI_ERROR( Status ))
    {
        DEBUG((-1, "Failed to update TPM Setup: %r", Status));
    }
    return Status;
}

//****************************************************************************************
//<AMI_PHDR_START>
//
// Procedure: UpdateTpmCapSetup
//
// Description: Updates TPM capability variables for Setup
//
//
// Input:       IN   UINT8 EnaDis,
//              IN   UINT8 ActDeact,
//              IN   UINT8 OwnUnOwned,
//              IN   UINT8 Hardware
//
// Output:      EFI_STATUS
//
// Modified:
//
// Referrals:
//
// Notes:
//<AMI_PHDR_END>
//****************************************************************************************
EFI_STATUS UpdateTpmCapSetup(
    IN UINT8 EnaDis,
    IN UINT8 ActDeact,
    IN UINT8 OwnUnOwned,
    IN UINT8 Hardware,
    IN UINT8 TpmError)
{
    EFI_STATUS Status;
    SETUP_DATA *sd  = NULL;
    UINTN      sz   = 0;
    UINT32     attr = 0;
    EFI_GUID   gSetupGuid = SETUP_GUID;
    Status =GetSetupData( &sd, &attr, &sz );

    if ( !EFI_ERROR( Status ))
    {
        if ( EnaDis < 0x03 )
        {
            sd->TpmEnaDisable   = EnaDis;
            sd->TpmActDeact     = ActDeact;
            sd->TpmOwnedUnowned = OwnUnOwned;
        }
        sd->TpmHrdW = Hardware;
        sd->TpmError = TpmError;
        Status      = gRT->SetVariable( L"Setup", &gSetupGuid, attr, sz, sd );
        gBS->FreePool( sd );
    }

    if ( EFI_ERROR( Status ))
    {
        DEBUG((-1, "Failed to update TPM Setup: %r", Status));
    }    
    return Status;
}
BOOLEAN CheckMFGDone()
{
        
    EFI_STATUS                      Status;
    ROMHOLE_REPLACEMENT_PROTOCOL    *gRomHoleReplacementProtocol = NULL;
    SYSTEM_MANUFACTURER_SETTING     SysManuSetting;

    Status = gBS->LocateProtocol (&gRomHoleReplacementProtocolGuid, NULL, (void **)&gRomHoleReplacementProtocol);
    if(!EFI_ERROR(Status))
    {
        Status = gRomHoleReplacementProtocol->GetSysManuSetting(&SysManuSetting);
        if(!EFI_ERROR(Status)){
            if(SysManuSetting.MFGDone) return TRUE;
        }
    }
    
    return FALSE;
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
