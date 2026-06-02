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
// $Header:LenovoPkg\Universal\LmSmbios\SmbiosType0\SmbiosType0.c   2013/9/15 09:44:27    CliffZhu $
//
// $Revision: 1 $
//
// $Date:  2013/9/15 09:44:27  $
//******************************************************************************
// Revision History
// ----------------
// $Log:LenovoPkg\Universal\LmSmbios\SmbiosType0\SmbiosType0.c $
//
// 1. 2013/9/15 09:44:27    CliffZhu
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: SmbiosType0.c
//
// Description: 
//		
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Token.h>
#include <Efi.h>
#include <Token.h>
#include <Protocol\SMBios.h>
#include <Protocol\AmiSmbios.h>
#include <TimeStamp.h>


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
    Procedure:   SmbiosType0Main
    Description: SmbiosType0 Main
        
    @param void                          
    
    @retval EFI_STATUS
    
**/
EFI_STATUS SmbiosType0Main()
{
    EFI_STATUS                   Status = EFI_SUCCESS;
    AMI_SMBIOS_PROTOCOL          *AmiSmbiosProtocol = NULL;
    UINT8                        *SrcBuffer = NULL, *StructureFoundPtr0 = NULL, *DataPtr = NULL;
    UINT16                       StructureSize = 0;
    UINT8                        EnclosureType = Lenovo_Enclosure_type_Value;
    UINT8                        BrandType = Lenovo_Brand_Type_Value;
    CHAR8                        *Vendor = "LENOVO";
    UINT8                        ProductName[] = CONVERT_TO_STRING(BB_NAME);
    UINT8                        BIOSVersion[] = CONVERT_TO_STRING(Lenovo_VERSION);
    UINT8                        BIOSMajor[] = CONVERT_TO_STRING(Lenovo_MAJOR);
    CHAR8                        *Date = TODAY;
    CHAR8                        *US = "US";
    UINT16                       BufferSize = 0;
    UINT16                       Handle;
    UINT8                        *Type0DataBuffer = NULL;
    UINTN                        VarSize;
    UINT8                        EcMajorVersion = 'A', EcMinorVersion = 0;
    
    
    LEM_DEBUG((DEBUG_VERBOSE,"[LEM] SmbiosType0Main entry \n" ));
    
    Status = pBS->LocateProtocol (&gAmiSmbiosProtocolGuid, NULL, &AmiSmbiosProtocol);
    if(EFI_ERROR(Status)) return Status;
    
    Status = AmiSmbiosProtocol->SmbiosUpdateHeader();
    if(EFI_ERROR(Status)) return Status;
    
    if (!EFI_ERROR(AmiSmbiosProtocol->SmbiosReadStrucByType(0, 1, &StructureFoundPtr0, &StructureSize))) {
        Status = pBS->AllocatePool(EfiBootServicesData, 200, &Type0DataBuffer);
        if(EFI_ERROR(Status)) return Status;
        
        pBS->SetMem((void *)Type0DataBuffer, 200, 0);
        MemCpy(Type0DataBuffer, StructureFoundPtr0, ((SMBIOS_STRUCTURE_HEADER *)StructureFoundPtr0)->Length);
        
        //OffSet 0AH Bit48~55
        Handle = ((SMBIOS_STRUCTURE_HEADER *)Type0DataBuffer)->Handle;
        SrcBuffer = Type0DataBuffer + 0x10;
        *SrcBuffer = ( (BrandType << 3) + EnclosureType);
        
        //OffSet 0AH Bit56~63
        SrcBuffer = Type0DataBuffer + 0x11;
        //Bit56:58 : If Bits 48:50 not equal 02h, this field must be initialized to 0h
        if(EnclosureType != 0x02)
            *SrcBuffer = *SrcBuffer & (~(BIT00 + BIT01 + BIT02));
        
        //System BIOS Major
        SrcBuffer = Type0DataBuffer + 0x14;
        *SrcBuffer = Lenovo_MAJOR ;
        
        // BIOS Version
        // Offset 15h (System BIOS Minor Release), Same as 'nn' (BIOS release number) in BIOS Version
        // nn = the numeric level of the BIOS binary image. Numeric levels start at 00 and increment when a new level of BIOS is released. The format shall be hexadecimal and uppercase.
        SrcBuffer = Type0DataBuffer + 0x15;
        *SrcBuffer = Lenovo_VERSION_DIGITAL;    //TYPE0_Lenovo_VERSION
        
        VarSize = sizeof(EcMajorVersion);
        // Get EC version from ECRev1 & ECRev2 variables
        Status = pRS->GetVariable( L"ECRev1",   //'A' ~ 'Z'
                                   &gLenovoGlobalVariableGuid,
                                   NULL,
                                   &VarSize,
                                   &EcMajorVersion );
        LEM_DEBUG((DEBUG_VERBOSE,"  GetVariable ECRev1 %r, EcMajorVersion %x \n",Status, EcMajorVersion ));
        
        VarSize = sizeof(EcMinorVersion);
        Status = pRS->GetVariable( L"ECRev2",   //00 ~ 99
                                   &gLenovoGlobalVariableGuid,
                                   NULL,
                                   &VarSize,
                                   &EcMinorVersion );
        LEM_DEBUG((DEBUG_VERBOSE,"  GetVariable ECRev2 %r, EcMinorVersion %x \n",Status, EcMinorVersion ));
        
        //offset 16h (Embedded Controller Firmware Major Release)
            //Always 0 prior to shipping the product
            //Always "1" after a products ships unless a major change occurs which then development can increment this number
#if SHIP_SUPPORT == 0
        *(Type0DataBuffer + 0x16)= 0;
#else
        *(Type0DataBuffer + 0x16)= 1;
#endif
        
        //offset 17h (Embedded Controller Firmware Minor Release)
            //Same as "nn" (EC Firmware release number)
        *(Type0DataBuffer + 0x17) = EcMinorVersion;
        
        //Vendor & ProductName 
        DataPtr = Type0DataBuffer + ((SMBIOS_STRUCTURE_HEADER *)Type0DataBuffer)->Length;
        Strcpy(DataPtr,Vendor);
        DataPtr = DataPtr + 1 + Strlen(Vendor);// +1 for zero terminator
        MemCpy(DataPtr,ProductName,sizeof(ProductName));
        DataPtr = DataPtr + sizeof(ProductName) - 1;
        //Strcpy(DataPtr,US);
        
        //BIOS Build Date
        DataPtr = DataPtr /*+ Strlen(US)*/ +1;
        Strcpy(DataPtr,Date);
        DataPtr = DataPtr+Strlen(Date);
        
        //End of Type0
        *DataPtr = 0;
        *(DataPtr + 1) = 0;
        BufferSize = (UINT16)(DataPtr - Type0DataBuffer + 2);
        
        AmiSmbiosProtocol->SmbiosWriteStructure(Handle, (void *)Type0DataBuffer, BufferSize);
        if(Type0DataBuffer) pBS->FreePool(Type0DataBuffer); 
    }
    
    if(StructureFoundPtr0) pBS->FreePool(StructureFoundPtr0);
    
    return Status;
}

/**
    Procedure:   SmbiosType0_EntryPoint
    Description: SmbiosType0 driver entry point
        
    @param[in]    EFI_HANDLE          ImageHandle         
    @param[in]    EFI_SYSTEM_TABLE    *SystemTable         
    
    @retval EFI_STATUS
    
**/
EFI_STATUS SmbiosType0_EntryPoint(
    IN EFI_HANDLE           ImageHandle,
    IN EFI_SYSTEM_TABLE     *SystemTable
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    
    
    InitAmiLib(ImageHandle, SystemTable);
    
    Status = SmbiosType0Main();
    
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
