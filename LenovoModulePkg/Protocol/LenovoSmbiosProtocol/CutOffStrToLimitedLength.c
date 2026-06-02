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
// $Header:LenovoPkg\Protocol\LenovoSmbiosProtocol\CutOffStrToLimitedLength.c   2018/03/23 09:44:27    CliffZhu $
//
// $Revision: 1 $
//
// $Date:  2018/03/23 09:44:27  $
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: CutOffStrToLimitedLength.c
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
#include <Protocol\Smbios.h>
#include <Protocol\AmiSmbios.h>
#include <Protocol\LenovoSmbios.h>


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
#define BDS_ALL_DRIVERS_CONNECTED_PROTOCOL_GUID \
    {0xdbc9fd21, 0xfad8, 0x45b0, 0x9e, 0x78, 0x27, 0x15, 0x88, 0x67, 0xcc, 0x93}
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

#pragma pack(1)
typedef struct {
    UINT8   Type;
    UINT8   Instance;
    UINTN   StringNumber;
    UINTN   Length;
} SMBIOS_STRING_MAXIMUM_LENGTH;
#pragma pack()

//Lenovo Desktop Standard BIOS Spec draft.docx
//System Management BIOS (SMBIOS)

//Instance start from 1
//StringNumber start from 1
//Maximum Length set to 0; Invalid
SMBIOS_STRING_MAXIMUM_LENGTH SmbiosStrMaximumLength[] = {
//     Type    Instance    StringNumber    Maximum Length               Amide tool Cmd
        {1,     1,          2,              SmbiosType1_ProductName_Maximum_Length},        //Product Name      //sp
        {1,     1,          3,              SmbiosType1_Version_Maximum_Length},            //Version           //sv
        {1,     1,          4,              SmbiosType1_SerialNumber_Maximum_Length},       //Serial Number     //ss
        {1,     1,          6,              SmbiosType1_Family_Maximum_Length},             //Family            //sf
        
        {2,     1,          3,              SmbiosType2_Version_Maximum_Length},            //Version           //bv
        {2,     1,          4,              SmbiosType2_SerialNumber_Maximum_Length},       //Serial Number     //bs
        {2,     1,          5,              SmbiosType2_AssetTag_Maximum_Length},           //Asset Tag         //bt
        
        {3,     1,          3,              SmbiosType3_SerialNumber_Maximum_Length},       //Serial Number     //cs
        {3,     1,          4,              SmbiosType3_AssetTag_Maximum_Length}            //Asset Tag         //ca
};

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    CutOffStrToLimitedLengthCallback
    
    @param EFI_EVENT        Event,
    @param VOID             *Context
    
    @retval VOID
    
**/
VOID
CutOffStrToLimitedLengthCallback(
    IN EFI_EVENT        Event,
    IN VOID             *Context
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    LENOVO_SMBIOS_PROTOCOL          *gLenovoSmbiosProtocol = NULL;
    UINTN                           i = 0;
    
    
    if(Event) pBS->CloseEvent(Event);
    
    Status = pBS->LocateProtocol (&gLenovoSmbiosProtocolGuid, NULL, &gLenovoSmbiosProtocol);
    if(EFI_ERROR(Status)) return;
    
    for(i=0;i<sizeof(SmbiosStrMaximumLength)/sizeof(SMBIOS_STRING_MAXIMUM_LENGTH);i++){
        if(SmbiosStrMaximumLength[i].Length == 0) continue; //0: no limit of Maximum Length
        
        Status = gLenovoSmbiosProtocol->CutOffStringToLimitedLength(
                                    gLenovoSmbiosProtocol,
                                    SmbiosStrMaximumLength[i].Type,
                                    SmbiosStrMaximumLength[i].Instance,
                                    SmbiosStrMaximumLength[i].StringNumber,
                                    SmbiosStrMaximumLength[i].Length
                                );
    }
    
    return;
}

/**
    CutOffStrToLimitedLengthEntryPoint
    
    @param EFI_HANDLE           ImageHandle,
    @param EFI_SYSTEM_TABLE     *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS CutOffStrToLimitedLengthEntryPoint(
    IN EFI_HANDLE           ImageHandle,
    IN EFI_SYSTEM_TABLE     *SystemTable
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    EFI_EVENT                       gEvent = NULL;
    VOID                            *gRegistration;
    EFI_GUID                        BdsAllDriversConnectedProtocolGuid = BDS_ALL_DRIVERS_CONNECTED_PROTOCOL_GUID;
    
    
    InitAmiLib(ImageHandle,SystemTable);
    
    Status = RegisterProtocolCallback(
            &BdsAllDriversConnectedProtocolGuid,
            CutOffStrToLimitedLengthCallback,
            NULL,
            &gEvent,
            &gRegistration
         );
    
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
