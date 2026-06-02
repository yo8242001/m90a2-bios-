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
// $Header:LenovoPkg\Universal\LmSmbios\SmbiosType1\SmbiosType1.c   2013/11/07 15:22:11 Cliff $
//
// $Revision: 1 $
//
// $Date:2013/11/07 15:22:11  $
//******************************************************************************
// Revision History
// ----------------
// $Log:LenovoPkg\Universal\LmSmbios\SmbiosType3\SmbiosType3.c $
//
// 1. 2013/11/07 15:22:11 Cliff $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: SmbiosType1.c
//
// Description: 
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
#include "SmbiosType1.h"
#include <LemProductType.h>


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
    Procedure:   CopyStringWithOutBlank
    Description:  Copy String to new string buffer after removing blanks
                  from SrcBase buffer. 
                  User needs to allocate NewString buffer before using it
 
    @param[in]VOID        *SrcBase
    @param[in]UINT8       FieldSize
    @param[in]UINT8       *NewString
    
    @retval Newstring buffer   
    
**/
VOID
CopyStringWithOutBlank(
  IN      VOID        *SrcBase,
  IN      UINT8       FieldSize, 
  IN OUT  UINT8       *NewString
)
{ 
    UINT8       i = 0;
//    UINT8       Size = FieldSize;
    UINT8       *BufferPtr = (UINT8*)SrcBase;
    UINT8       *TempBuffer = (UINT8*)SrcBase;

    TempBuffer += (FieldSize-2);
    FieldSize --;
    while(FieldSize != 0)
    {
        if(*TempBuffer == 0x20)
        {
            TempBuffer --;
            FieldSize --;
        }
        else break; 
    }
    for (i=0;i<FieldSize;i++)
    {
        *(NewString +i) = *(BufferPtr ++);
    }
    *(NewString +i) = 0;
}

/**
    Procedure:   GetStringFieldFromType
    Description: Get string size and base address in smibios memory
    
    @param[in]VOID        *SrcBase
    @param[in]UINT16       SrcSize
    @param[in]UINT16      SearchType,
    @param[in]UINT16      FiledOffset,
    @param[out]VOID        **FieldBase,
    @param[out]UINT8       *FieldSize
    
    @retval VOID         **FieldBase
            UINT8        *FieldSize
    
**/
EFI_STATUS
GetStringFieldFromType(
    IN      VOID        *SrcBase,
    IN      UINT16      SrcSize,
    IN      UINT16      SearchType,
    IN      UINT16      FiledOffset,
    OUT     VOID        **FieldBase,
    OUT     UINT8       *FieldSize
)
{
    UINT8     *BufferPtr = (UINT8*)SrcBase;
    UINT8     StringSize,i;

    if(FiledOffset<1)  return EFI_NOT_FOUND;
    
    BufferPtr += ((SMBIOS_STRUCTURE_HEADER *)BufferPtr)->Length;
    
    for (i = 1; i < FiledOffset; i++) {
        StringSize = (UINT8)(Strlen(BufferPtr) + 1);       // Size including string NULL terminator
                
        BufferPtr += StringSize;
    }

    StringSize = (UINT8)(Strlen(BufferPtr) + 1);

    pBS->AllocatePool(EfiBootServicesData, StringSize, FieldBase);
    MemCpy((UINT8*)*FieldBase,(UINT8*)BufferPtr,StringSize);
    *FieldSize=StringSize;
    return EFI_SUCCESS;
}

/**
    Procedure:   BrandNameString
    Description: Brand Name String
        
    @param CHAR8* SystemVersion                          
    
    @retval CHAR8*
    
**/
CHAR8*
BrandNameString(CHAR8* SystemVersion
)
{ 
    CHAR8       StrBuff[100];
    CHAR8       *Think = "THINK";
    
    pBS->SetMem(StrBuff, sizeof(StrBuff) , 0);
    
    MemCpy(StrBuff,SystemVersion,Strlen(SystemVersion));
    Strupr(StrBuff);

    if(!MemCmp(StrBuff, Think, Strlen(Think))){
         return "Think";
    }
       
    return "Lenovo";
}

/**
    Procedure:   SmbiosType1Main
    Description: SmbiosType1 Main
        
    @param void                          
    
    @retval EFI_STATUS
    
**/
EFI_STATUS SmbiosType1Main()
{
    EFI_STATUS  Status = EFI_SUCCESS;
    VOID        *FieldBase = NULL;
    UINT8       FieldSize = 0;
    UINT8       i = 0;
    UINT8       Temp[10];
    UINT8       *ProductName = NULL;
    CHAR8       *Invalid = "INVALID";
    CHAR8       SkuSuffix[100];
    CHAR8       *SkuPrefix = "LENOVO";
    UINT8       OemUUIDSeril[] = OEM_UUID_SERIAL;
    UINT8      *UUIDAdd = NULL ,*StructureFoundPtr = NULL;
    UINT16      StructureSize = 0;
    AMI_SMBIOS_PROTOCOL         *AmiSmbiosProtocol = NULL;
    EFI_SMBIOS_PROTOCOL         *gEfiSmbiosProtocol = NULL;
    UINTN                       StringNumber = 0;
    UINT16                      Type1Handle = 0;
    UINT8       *LenovoSystemVersion = NULL;
    CHAR8       Type1Family[31] = {0};      //30 character field; including string NULL terminator
//LEM_D20140609_CZ_UpdateSKUNum -- Start
//    UINT8        ProductType;
//LEM_D20140609_CZ_UpdateSKUNum -- End    
//LEM_D20140609_CZ_UpdateSKUNum -- Start
//    LEM_GET_PRODUCT_TYPE(&ProductType);
//LEM_D20140609_CZ_UpdateSKUNum -- End   
    
    
    Status = pBS->LocateProtocol (&gAmiSmbiosProtocolGuid, NULL, &AmiSmbiosProtocol);
	if (EFI_ERROR(Status)) return Status;
	
    Status = AmiSmbiosProtocol->SmbiosUpdateHeader();
    if(EFI_ERROR(Status)) return Status;

    Status = pBS->LocateProtocol(&gEfiSmbiosProtocolGuid, NULL, &gEfiSmbiosProtocol);
    if(EFI_ERROR(Status)) gEfiSmbiosProtocol = NULL;

    if(!EFI_ERROR(AmiSmbiosProtocol->SmbiosReadStrucByType(1, 1, &StructureFoundPtr, &StructureSize))){
        Type1Handle = ((EFI_SMBIOS_TABLE_HEADER *)(StructureFoundPtr))->Handle;
        UUIDAdd = StructureFoundPtr + 0x08 + sizeof(OemUUIDSeril);
        *UUIDAdd = SYSTEM_WAKEUP_TYPE;
    }
    
    //get Product Name from type 1
    GetStringFieldFromType(StructureFoundPtr,StructureSize,1,2,&FieldBase,&FieldSize);
    if(FieldBase==NULL) return  EFI_NOT_FOUND;
      
    // init Temp array 
    pBS->SetMem(Temp, sizeof(Temp) , 0);

    // init SkuSuffix array 
    pBS->SetMem(SkuSuffix, sizeof(SkuSuffix) , 0);

    //get the Product Name from the FieldBase(remove blank char 0x20)
    pBS->AllocatePool(EfiBootServicesData, FieldSize, &ProductName);
    pBS->SetMem(ProductName, FieldSize , 0);
    CopyStringWithOutBlank(FieldBase,FieldSize, ProductName);

    // string is copied to ProductName ,so free it
    if(FieldBase){ 
        pBS->FreePool(FieldBase);
    }
//LEM_D20140609_CZ_UpdateSKUNum -- Start
//    if(Strcmp(ProductName,Invalid) == 0 ) 
//    {	    
//        Sprintf(SkuSuffix , "%s_MT_ND",SkuPrefix);
//    }
//    else if(ProductType == LNV_PRODUCT_CONSUMER || ProductType == LNV_PRODUCT_YT || ProductType == LNV_PRODUCT_CONSUMER_YT)
//    {   
//        GetStringFieldFromType(SmbiosDataTable,SmbiosDataSize,1,3,&LenovoSystemVersion,&FieldSize);        
//        size = (UINT8)(Strlen(ProductName));
//        if(size <= 5 ){
//            Sprintf(SkuSuffix ,"%s_MT_%s_BU_LENOVO_FM_%s",SkuPrefix,ProductName,LenovoSystemVersion);
//        }
//        else{
//            Sprintf(SkuSuffix ,"%s_PN_%s",SkuPrefix,LenovoSystemVersion);     
//        }
//    }
//    else 
//    {
        //get front four bytes from the productor name
        //If <first 2 characters of MTM> == "1S" or <first 3 characters of MTM> == "11S"  // LI product
        //    SkuSuffix = "MT" + "_" + "<First 4 characters of MTM after skipping 1S or 11S>"
//        if (*ProductName == '1' &&  *(ProductName + 1) == 'S')//"1S"
//        {
//            for(i = 0; i < 4; i++) Temp[i] = *(ProductName + i + 2); // +2 skip "1S"
            //Swprintf(SkuSuffix ,L"_MT_%S", Temp);
//            Sprintf(SkuSuffix ,"%s_MT_%s",SkuPrefix, Temp);
//        }
//        else if(*ProductName == '1' && *(ProductName+1) == '1' && *(ProductName+2) == 'S')//"11S"
//        {
//            for(i = 0; i < 4; i++) Temp[i] = *(ProductName +i + 3 ); // +3 skip "11S"
//            Sprintf(SkuSuffix ,"%s_MT_%s", SkuPrefix, Temp);
//        }
//        else 
//        {
            // If <length of MTM>  < 8	// LI product
            //     SkuSuffix =  "MT" + "_" + "< first 4 characters of MTM>"
            // Else	// LC product
            //     SkuSuffix = "PN" + "_" + "<MTM>"
//            size = (UINT8)(Strlen(ProductName));
//            if(size < 10/*8*/ )
//            {
//                for (i = 0; i < 4; i++)  Temp[i] = *(ProductName+i);
//                Sprintf(SkuSuffix ,"%s_MT_%s", SkuPrefix, Temp);
//            }
//            else 
//            {
//                Sprintf(SkuSuffix ,"%s_PN_%s", SkuPrefix , ProductName);
//            }
//        }

//    }
//LEM_D20140609_CZ_UpdateSKUNum -- End
//LEM_D20140609_CZ_UpdateSKUNum ++ Start  
    
    //LenovoSystemVersion - SMBIOS Type 1 - Version <STRING3>, amideefix64.efi /SV "ThinkCentre M93p"
    GetStringFieldFromType(StructureFoundPtr,StructureSize,1,3,&LenovoSystemVersion,&FieldSize);  
    if(Strcmp(ProductName,Invalid) == 0 ) 
    {   
        Sprintf(SkuSuffix ,"%s_MT_ND_BU_%s_FM_%s",SkuPrefix,BrandNameString(LenovoSystemVersion),LenovoSystemVersion);
    }
    else 
    {
        //get front four bytes from the productor name
        //If <first 2 characters of MTM> == "1S" or <first 3 characters of MTM> == "11S"  // LI product
        //    SkuSuffix = "MT" + "_" + "<First 4 characters of MTM after skipping 1S or 11S>"
        if (*ProductName == '1' &&  *(ProductName + 1) == 'S')//"1S"
        {
            for(i = 0; i < 4; i++) Temp[i] = *(ProductName + i + 2); // +2 skip "1S"
            Sprintf(SkuSuffix ,"%s_MT_%s_BU_%s_FM_%s",SkuPrefix,Temp,BrandNameString(LenovoSystemVersion),LenovoSystemVersion);          
        }
        else if(*ProductName == '1' && *(ProductName+1) == '1' && *(ProductName+2) == 'S')//"11S"
        {
            for(i = 0; i < 4; i++) Temp[i] = *(ProductName +i + 3 ); // +3 skip "11S"
            Sprintf(SkuSuffix ,"%s_MT_%s_BU_%s_FM_%s",SkuPrefix,Temp,BrandNameString(LenovoSystemVersion),LenovoSystemVersion);
        }
        else 
        { 
            for (i = 0; i < 4; i++)  Temp[i] = *(ProductName+i);
            Sprintf(SkuSuffix ,"%s_MT_%s_BU_%s_FM_%s",SkuPrefix,Temp,BrandNameString(LenovoSystemVersion),LenovoSystemVersion);         
        }

    }
//LEM_D20140609_CZ_UpdateSKUNum ++ End      
    // string is filled into SkuSuffix, so free ProductName 
    if(ProductName){
        pBS->FreePool(ProductName);
    }
    
    if(LenovoSystemVersion){
        pBS->FreePool(LenovoSystemVersion);
    }
    
    if(gEfiSmbiosProtocol){
        StringNumber = 5;
        //Lenovo Desktop OEM Activation 3.0 BIOS Specification .docx
        //SMBIOS Type 1 - System SKU Number
        Status = gEfiSmbiosProtocol->UpdateString(gEfiSmbiosProtocol, &Type1Handle, &StringNumber, SkuSuffix);
    }

    //Family
    GetStringFieldFromType(StructureFoundPtr,StructureSize, 1, 6, &FieldBase, &FieldSize);
    if(FieldBase != NULL){
        if(FieldSize > sizeof(Type1Family)){
            MemSet(Type1Family, sizeof(Type1Family), 0x00);
            MemCpy(Type1Family, FieldBase, sizeof(Type1Family) - 1);    // Subtract string NULL terminator
            
            if(gEfiSmbiosProtocol){
                StringNumber = 6;
                Status = gEfiSmbiosProtocol->UpdateString(gEfiSmbiosProtocol, &Type1Handle, &StringNumber, Type1Family);
            }
        }
    }
    if(FieldBase) pBS->FreePool(FieldBase);
    
    if(StructureFoundPtr) pBS->FreePool(StructureFoundPtr);
    
    return Status;
}

/**
    Procedure:   SmbiosType1_EntryPoint
    Description: SmbiosType1  EntryPoint
        
    @param[in]EFI_HANDLE         ImageHandle,
    @param[in]EFI_SYSTEM_TABLE   *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS SmbiosType1_EntryPoint(
    IN EFI_HANDLE           ImageHandle,
    IN EFI_SYSTEM_TABLE     *SystemTable
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    
    
    InitAmiLib(ImageHandle, SystemTable);
    
    Status = SmbiosType1Main();
    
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
