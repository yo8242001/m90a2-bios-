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

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <EFI.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <BootOptions.h>
#include <Win8UseDevice.h>

VOID DeleteBootOption(DLIST *BootOptionList, BOOT_OPTION *Option);
VOID ApplyOrphanBootOptionPolicy(
    DLIST *BootOptionList, BOOT_OPTION *Option, const int Policy
);

//extern BOOLEAN LNVCheckCSMOff();

/**
    Check if the generic boot option is present in bootoption list

    @param CHAR16 * Name
    
    @retval EFI_STATUS
    
**/
EFI_STATUS OEMCheckBootOptionMatch (
    IN CHAR16 * Name
)
{
    DLINK *Link =NULL;
    BOOT_OPTION *Option=NULL;
    EFI_DEVICE_PATH_PROTOCOL  *Dp = NULL; 
    UINTN   size1=0, size2=0;

    size1 = (Wcslen(Name) + 1) * sizeof(CHAR16);

    //check if the valid usb device present

    FOR_EACH_BOOT_OPTION(BootOptionList,Link,Option){
    
        size2 = (Wcslen(Option->Description) + 1) * sizeof(CHAR16);
        if(size1!=size2)    continue;

        if (MemCmp(Option->Description, Name, size1) == 0)
        {
            return  EFI_SUCCESS;

        }
    }
    return EFI_NOT_FOUND;
}

/**
    Create generic usb boot option for win8 demand

    @param 
    
    @retval EFI_STATUS
    
**/
EFI_STATUS CreateWin8GenericUsbDev(VOID)
{

    EFI_STATUS  Status;
    BOOT_OPTION *Option=NULL;
    CHAR16  *string = GENERIC_USB_STRING;

//    if(!LNVCheckCSMOff()) return EFI_ABORTED;

    Status = OEMCheckBootOptionMatch(string);
    if(!(EFI_ERROR(Status)))    return EFI_SUCCESS;

    Option = CreateBootOption(BootOptionList);
    Option->Attributes = 0x01;

    pBS->AllocatePool (
            EfiBootServicesData,
            ((Wcslen(string) + 1) * sizeof(CHAR16)),
            &Option->Description);

    MemCpy(Option->Description, 
             string, 
             ((Wcslen(string) + 1) * sizeof(CHAR16)) );

    Option->FilePathList = NULL;
    Option->FilePathListLength = 0;

    ApplyOrphanBootOptionPolicy(
        BootOptionList, Option, ORPHAN_BOOT_OPTIONS_POLICY_HIDE
    );
    return  Status;
}

/**
    Create CD/DVD ROM boot option for win8 demand

    @param 
    
    @retval EFI_STATUS
    
**/
EFI_STATUS CreateWin8CdDvdDev(VOID)
{

    EFI_STATUS  Status;
    BOOT_OPTION *Option=NULL;
    CHAR16  *string = CD_DVD_STRING;

//    if(!LNVCheckCSMOff()) return EFI_ABORTED;

    Status = OEMCheckBootOptionMatch(string);
    if(!(EFI_ERROR(Status)))    return EFI_SUCCESS;

    Option = CreateBootOption(BootOptionList);
    Option->Attributes = 0x01;

    pBS->AllocatePool (
            EfiBootServicesData,
            ((Wcslen(string) + 1) * sizeof(CHAR16)),
            &Option->Description);

    MemCpy(Option->Description, 
             string, 
             ((Wcslen(string) + 1) * sizeof(CHAR16)) );

    Option->FilePathList = NULL;
    Option->FilePathListLength = 0;

    ApplyOrphanBootOptionPolicy(
        BootOptionList, Option, ORPHAN_BOOT_OPTIONS_POLICY_HIDE
    );
    return  Status;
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
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
