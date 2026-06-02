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

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------

#include <token.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Setup.h>
#include <Protocol/ConsoleControl.h>
#include <Protocol/AmiSmbios.h>
#include <Protocol/SmbiosGetFlashDataProtocol.h>
//#include <Protocol/LegacyRegion.h>
#include "UpdateSerial_NUM.h"

//LenovoSupport_CSMOnOff >>>
//extern BOOLEAN  LNVCheckCSMOff();
//LenovoSupport_CSMOnOff <<<

//extern EFI_GUID  gAmiTseSetupVarGuid; 

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
/**
    Procedure:   UpdateSerialNumberStyleMain
    Description:  Update Serial Number Style Main
        
    @param
    
    @retval EFI_STATUS
    
**/
EFI_STATUS UpdateSerialNumberStyleMain()
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    AMI_SMBIOS_PROTOCOL         *SmbiosProtocol;
    SETUP_DATA                  SetupData;
    UINTN                       SetupSize;
    UINT32                      SetupAttr = 0;
    SMBIOS_STRUCTURE_HEADER     *Hdr = NULL;
    UINT16                      Size;
    UINT8                       *StructureFoundPtr, *StringPtr, *DataPtr,*Type1;
    UINT16                      StructureSize = 0;
    UINT8                       *MachineAddress,*SerialAddess;
    UINT8                       Serial_style = 0;
    UINT8                       *StructurePtrTemp = NULL;
    UINT16                      BufferSize = 0;
    UINT8                       str_LEN[6]={0,0,0,0,0,0};
    UINT8                       Defaultdata[7]={0x49,0x4e,0x56,0x41,0x4c,0x49,0x44}; ///invalid
    UINT8                       i;
    UINT16                      TypeHandle = 0;
    
    
    SetupSize = sizeof(SETUP_DATA);
    Status = pRS->GetVariable(L"Setup",
                            &gSetupGuid,
                            &SetupAttr,
                            &SetupSize,
                            &SetupData
                            );
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] UpdateSerial_NUM_EntryPoint GetVariable = %r; Numlock = %x \n",Status,SetupData.Numlock));
    if(!EFI_ERROR(Status)) {
        Serial_style = SetupData.Serial_Num_Style;
    }
    
    Status = pBS->AllocatePool(EfiBootServicesData, 200, &StructurePtrTemp);
    if (EFI_ERROR(Status)) return Status;
    pBS->SetMem((void *)StructurePtrTemp, 200, 0); 

    //get smbios table
    Status = pBS->LocateProtocol (&gAmiSmbiosProtocolGuid, NULL, &SmbiosProtocol);
    if (EFI_ERROR(Status)) return Status;
    
    Status = SmbiosProtocol->SmbiosUpdateHeader();
    if(EFI_ERROR(Status)) return Status;

    //find Type1
    if (!EFI_ERROR(SmbiosProtocol->SmbiosReadStrucByType(1, 1, &StructureFoundPtr, &StructureSize))) { 
        Type1 = StructureFoundPtr;
        StringPtr = StructureFoundPtr + ((LEM_SMBIOS_STRUCTURE *)StructureFoundPtr)->Length;
        DataPtr = StringPtr;
        //get string length
        for(i = 0;i < 6;i++)
        {
            while(*DataPtr != 0){ 
                DataPtr++;
                str_LEN[i]++;
            }
            DataPtr++;
        }
        
        MachineAddress = StringPtr + str_LEN[0] + 1;
        SerialAddess = MachineAddress + str_LEN[1] + str_LEN[2] + 2;
      
        if((!MemCmp(MachineAddress,Defaultdata,7)) || (!MemCmp(SerialAddess,Defaultdata,7))) {
            Serial_style = 0;
            //Serial_NUM_backup.Flag = 0;    
        }
        
        BufferSize += ((LEM_SMBIOS_STRUCTURE*)Type1)->Length+str_LEN[0] + str_LEN[1] + str_LEN[2] + 3; 
//LEM_D20150724_CZ_SerialNumSize Start
        if(Serial_style == 0){
        	 pBS->CopyMem (StructurePtrTemp, Type1, BufferSize );
#if defined SmbiosType1_SerialNumber_Maximum_Length && SmbiosType1_SerialNumber_Maximum_Length
             if(str_LEN[3] > SmbiosType1_SerialNumber_Maximum_Length){
                 pBS->CopyMem (StructurePtrTemp + BufferSize, SerialAddess, SmbiosType1_SerialNumber_Maximum_Length);
                 pBS->SetMem((void *)(StructurePtrTemp + BufferSize + SmbiosType1_SerialNumber_Maximum_Length), 1, 0);
                 BufferSize  += SmbiosType1_SerialNumber_Maximum_Length + 1;
             }else
#endif
             {
                 pBS->CopyMem (StructurePtrTemp + BufferSize, SerialAddess, str_LEN[3] + 1);
                 BufferSize += str_LEN[3] + 1;
             }
            
             pBS->CopyMem (StructurePtrTemp + BufferSize, SerialAddess + str_LEN[3] + 1 ,str_LEN[4] + str_LEN[5] + 3);
             BufferSize += str_LEN[4] + str_LEN[5] + 3;
             if(!EFI_ERROR(SmbiosProtocol->SmbiosReadStrucByType( 1, 1, (UINT8**)&Hdr, &Size))) {
                  TypeHandle = Hdr->Handle;    
                  SmbiosProtocol->SmbiosWriteStructure(TypeHandle, (void *)StructurePtrTemp, BufferSize);
                  if(Hdr != NULL) pBS->FreePool(Hdr);
             }   
             if(StructurePtrTemp != NULL) pBS->FreePool(StructurePtrTemp);
        }
//LEM_D20150724_CZ_SerialNumSize End        
        if(Serial_style == 1){
            pBS->CopyMem (StructurePtrTemp, Type1, BufferSize );
            if(str_LEN[1] > 3)
            {
                pBS->CopyMem (StructurePtrTemp + BufferSize, MachineAddress, 4);
                BufferSize += 4;
            }else {
                pBS->CopyMem (StructurePtrTemp + BufferSize, MachineAddress, str_LEN[1]);
                BufferSize += str_LEN[1];
            }
            if(str_LEN[3] > 8){
                pBS->CopyMem (StructurePtrTemp + BufferSize, SerialAddess, 8);
                pBS->SetMem((void *)(StructurePtrTemp + BufferSize + 8), 1, 0);
                BufferSize += 9;
            }else{
                pBS->CopyMem (StructurePtrTemp + BufferSize, SerialAddess, str_LEN[3] + 1);
                BufferSize += str_LEN[3] + 1;
            }
            pBS->CopyMem (StructurePtrTemp + BufferSize, SerialAddess + str_LEN[3] + 1 ,str_LEN[4] + str_LEN[5] + 3);
            BufferSize += str_LEN[4] + str_LEN[5] + 3;
            if(!EFI_ERROR(SmbiosProtocol->SmbiosReadStrucByType( 1, 1, (UINT8**)&Hdr, &Size))) {
                TypeHandle = Hdr->Handle;
                //SmbiosProtocol->SmbiosDeleteStructure(Hdr->Handle);
                SmbiosProtocol->SmbiosWriteStructure(TypeHandle, (void *)StructurePtrTemp, BufferSize);
                if(Hdr != NULL) pBS->FreePool(Hdr);
            }
        //SmbiosProtocol->SmbiosAddStrucByHandle( 1, (void *)StructurePtrTemp, BufferSize); 
            if(StructurePtrTemp != NULL) pBS->FreePool(StructurePtrTemp);
        }        

        //Serial Number Style:MTM+SN
        if(Serial_style == 2){
            pBS->CopyMem (StructurePtrTemp, Type1, BufferSize );
            if(str_LEN[1] > 10)
            {
                pBS->CopyMem (StructurePtrTemp + BufferSize, MachineAddress, 10);
                BufferSize += 10;
            }else{
                pBS->CopyMem (StructurePtrTemp + BufferSize, MachineAddress, str_LEN[1]);
                BufferSize += str_LEN[1];
            }
            if(str_LEN[3] > 8){
                pBS->CopyMem (StructurePtrTemp + BufferSize, SerialAddess, 8);
                pBS->SetMem((void *)(StructurePtrTemp + BufferSize + 8), 1, 0);
                BufferSize += 9;
            }else{
                pBS->CopyMem (StructurePtrTemp + BufferSize, SerialAddess, str_LEN[3] + 1);
                BufferSize += str_LEN[3] + 1;
            }
            pBS->CopyMem (StructurePtrTemp+BufferSize,SerialAddess+str_LEN[3]+1 ,str_LEN[4] + str_LEN[5] + 3 );
            BufferSize += str_LEN[4] + str_LEN[5] + 3;
            if(!EFI_ERROR(SmbiosProtocol->SmbiosReadStrucByType(1, 1, (UINT8**)&Hdr, &Size))) {
                TypeHandle = Hdr->Handle;
                //SmbiosProtocol->SmbiosDeleteStructure(Hdr->Handle);
                SmbiosProtocol->SmbiosWriteStructure(TypeHandle, (void *)StructurePtrTemp, BufferSize);
                if(Hdr != NULL) pBS->FreePool(Hdr);
            }
            //SmbiosProtocol->SmbiosAddStrucByHandle(1, (void *)StructurePtrTemp, BufferSize); 
            if(StructurePtrTemp != NULL) pBS->FreePool(StructurePtrTemp);
        }

        //Serial Number Style:1S+MTM+SN
        if(Serial_style == 3){
            pBS->CopyMem (StructurePtrTemp, Type1, BufferSize );
            *(UINT8*)(StructurePtrTemp + BufferSize) = 0x31;
            *(UINT8*)(StructurePtrTemp + BufferSize + 1) = 0x53;
            BufferSize += 2;
            if(str_LEN[1] > 10)
            {
                pBS->CopyMem (StructurePtrTemp + BufferSize, MachineAddress, 10);
                BufferSize += 10;
            }else{
                pBS->CopyMem (StructurePtrTemp + BufferSize, MachineAddress, str_LEN[1]);
                BufferSize += str_LEN[1];
            }
            if(str_LEN[3] > 8){
                pBS->CopyMem (StructurePtrTemp + BufferSize, SerialAddess, 8);
                pBS->SetMem((void *)(StructurePtrTemp + BufferSize + 8), 1, 0);
                BufferSize += 9;
            }else{
                pBS->CopyMem (StructurePtrTemp + BufferSize, SerialAddess, str_LEN[3] + 1);
                BufferSize += str_LEN[3] + 1;
            }
            pBS->CopyMem (StructurePtrTemp + BufferSize, SerialAddess + str_LEN[3] + 1 , str_LEN[4] + str_LEN[5] + 3);
            BufferSize += str_LEN[4] + str_LEN[5] + 3;
            if(!EFI_ERROR(SmbiosProtocol->SmbiosReadStrucByType( 1, 1, (UINT8**)&Hdr, &Size))) {
                TypeHandle = Hdr->Handle;
                //SmbiosProtocol->SmbiosDeleteStructure(Hdr->Handle);
                SmbiosProtocol->SmbiosWriteStructure(TypeHandle, (void *)StructurePtrTemp, BufferSize);
                if(Hdr != NULL) pBS->FreePool(Hdr);
            }
            //SmbiosProtocol->SmbiosAddStrucByHandle( 1, (void *)StructurePtrTemp, BufferSize); 
            if(StructurePtrTemp != NULL) pBS->FreePool(StructurePtrTemp);
        } 
 
        //if(!Serial_NUM_backup.Flag){
        //SetupData.Serial_Num_Style = 0;
        //Status = pRS->SetVariable(
        //                    L"Setup",
        //                    &gSetupGuid,
        //                    SetupAttr,
        //                    SetupSize,
        //                    &SetupData
        //                    );
        //}              
    }
    
    if(StructureFoundPtr) pBS->FreePool(StructureFoundPtr);
    
    return Status;
}

/**
    Procedure:   SmbiosType0_EntryPoint
    Description:  SmbiosType0 driver entry point
    
    @param[in]EFI_HANDLE         ImageHandle,
    @param[in]EFI_SYSTEM_TABLE   *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS UpdateSerial_NUM_EntryPoint(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
    )
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    
    
    InitAmiLib(ImageHandle,SystemTable);
    
    Status = UpdateSerialNumberStyleMain();
    
    return EFI_SUCCESS;
}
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
