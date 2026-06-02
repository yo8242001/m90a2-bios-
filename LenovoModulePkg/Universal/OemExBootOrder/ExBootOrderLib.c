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

//******************************************************************************
// $Header:\Universal\OemExBootOrder\ExBootOrderLib.c   2016/2/22 14:56:00 IvanHu $
//
// $Revision: 1 $
//
// $Date: 2016/2/22 14:56:00 $
//******************************************************************************
// Revision History
// ----------------
// $Log:\Universal\OemExBootOrder\ExBootOrderLib.c $
//
// 1. 2016/2/22 14:56:00 IvanHu
//    Initial Version.
//
/** 
  Name: ExBootOrderLib.c
  
  Description: 
        Just a lib.

**/
//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "token.h"
#include "EFI.h"
#include "Pci.h"
#include "Setup.h"
#include "PciHostBridge.h"
#include "minisetup.h"
#include "Library\OEMEMLib.h"
#if defined CSM_SUPPORT && CSM_SUPPORT == 1
#include "Protocol\LegacyBios.h"
#endif
#include "Protocol\UsbIo.h"
#include "Protocol\LEMSataPortOverrideProtocol.h" 
#include "Protocol\LEMDiskRelatedProtocol.h"
#include "OemExBootOrder.h"
#include <LemProductType.h>
#include <Library\LEMBSPLib.h>
#include <LenovoModulePkg\Universal\Bds\OemRaidSequenceByPort\LemPriorityOfRaidHdd.h>


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
#if EFI_SPECIFICATION_VERSION < 0x2000A
extern EFI_HII_PROTOCOL *gHiiProtocol;
#endif
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
BBS_TABLE   *gBBSInfo = NULL;
UINT16      gBBSCount = 0;
HDD_INFO    *gHDDInfo = NULL;
//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
 
/**
    Procedure:   RemoveUefiFromString
    Description: function to remove the uefi: from device name
    
    @param CHAR16 *String - point to the device name
    
    @retval 
**/
void RemoveUefiFromString(CHAR16 *String)
{
    UINT16   i, StrIndex =0;

    for (i=0 ; i<60 ; i++)
    {
        if (StrIndex != 0)
        {
            String[StrIndex] = String[i];
            StrIndex++;
        }
            
        if ((String[i] == L':') && (StrIndex == 0))
        {
            i=i+2;
            String[StrIndex] = String[i];
            StrIndex++;
        }
        if (String[i] == L'\0') break;
    }

}
 
/**
    Procedure:   GetBootOrderItemType
    Description: This function return BootOrderItem's Type
    
    @param BOOT_ORDER_ITEM *BootOrderItem, 
    @param UINT16 *BootOrderCount, 
    @param UINT16 GroupIndex 
    
    @retval 
**/
UINT8
GetBootOrderItemType(BOOT_ORDER_ITEM *BootOrderItem, UINT16 *BootOrderCount, UINT16 GroupIndex)
{
    if (GroupIndex >= *BootOrderCount) return TYPE_BOOT_ORDER_INVALID_ITEM;
    
    if (BootOrderItem[GroupIndex].Catalog == TRUE)
        return TYPE_CATALOG_ITEM;
    
    if(BootOrderItem[GroupIndex].Group == TRUE)
        return TYPE_GROUP_ITEM;
    
    if (BootOrderItem[GroupIndex].Device == TRUE)
        return TYPE_DEVICE_ITEM;
    
    return TYPE_BOOT_ORDER_INVALID_ITEM;
}
 
/**
    Procedure:   GetBootOrderCatalogItemType
    Description: This function return BootOrderItem Catalog's Type
    
    @param BOOT_ORDER_ITEM *BootOrderItem, 
    @param UINT16 *BootOrderCount,  
    @param UINT16 GroupIndex
    
    @retval 
**/
UINT8
GetBootOrderCatalogItemType(BOOT_ORDER_ITEM *BootOrderItem, UINT16 *BootOrderCount, UINT16 GroupIndex)
{
    UINT16      CatalogType;
    
    if (GroupIndex >= *BootOrderCount) return TYPE_BOOT_ORDER_INVALID_ITEM;
    
    if(!BootOrderItem[GroupIndex].Catalog) return TYPE_BOOT_ORDER_INVALID_ITEM;
    
    if (BootOrderItem[GroupIndex].Device == TRUE)
        CatalogType = TYPE_DEVICE_ITEM;
    else if (BootOrderItem[GroupIndex].Group == TRUE)
        CatalogType = TYPE_GROUP_ITEM;
    else if (BootOrderItem[GroupIndex].Catalog == TRUE)
        CatalogType = TYPE_CATALOG_ITEM;
    
    if ((CatalogType == TYPE_CATALOG_ITEM) || (CatalogType == TYPE_GROUP_ITEM))
        return TYPE_GROUP_ITEM;
    if (CatalogType == TYPE_DEVICE_ITEM)
        return TYPE_DEVICE_ITEM;
    
    return TYPE_BOOT_ORDER_INVALID_ITEM;
}
 
/**
    Procedure:   BootOptionInOemBootOrderVar
    Description:  
    
    @param BOOT_ORDER_ITEM *BootOrderItem, 
    @param UINT16 *BootOrderCount,  
    @param UINT16 BootOption
    
    @retval 
**/
BOOLEAN BootOptionInOemBootOrderVar(BOOT_ORDER_ITEM *BootOrderItem, UINT16 *BootOrderCount, UINT16 BootOption)
{
    UINT16      Index;
    
    // Find insert point        
    for (Index=0; Index<*BootOrderCount ; Index++)
    {
        if (BootOrderItem[Index].Option == BootOption) return TRUE;
    }
    
    return FALSE;
}

/**
    Procedure:   BootOptionInOemBootOrderVar
    Description:  This function will add a bootitem to bootorder list.
    
    @param BOOT_ORDER_ITEM *BootOrderItem, 
    @param UINT16 *BootOrderCount,  
    @param UINT16 GroupIndex, 
    @param UINT16 BbsNumber, 
    @param UINT16 BootOption
    
    @retval 
**/
EFI_STATUS AddBootOptionItem(BOOT_ORDER_ITEM *BootOrderItem, UINT16 *BootOrderCount, UINT16 GroupIndex, UINT16 BbsNumber, UINT16 BootOption)
{
    EFI_STATUS  Status = EFI_INVALID_PARAMETER;
    UINT16      DeviceType, CatalogType;
    UINT16      i,Index;

    if (GroupIndex >= *BootOrderCount) return Status;
    DeviceType = BootOrderItem[GroupIndex].Type;

    if (BootOrderItem[GroupIndex].Device == TRUE)
        CatalogType = TYPE_DEVICE_ITEM;
    else if (BootOrderItem[GroupIndex].Group == TRUE)
        CatalogType = TYPE_GROUP_ITEM;
    else if (BootOrderItem[GroupIndex].Catalog == TRUE)
        CatalogType = TYPE_CATALOG_ITEM;

    // Find insert point        
    for (Index=GroupIndex+1 ; Index<*BootOrderCount ; Index++)
    {
        if (BootOrderItem[Index].Type != DeviceType)
            break;
        
        if (CatalogType == TYPE_CATALOG_ITEM)
        {
            if (BootOrderItem[Index].Group == 0)
                break;
        }
        if ((CatalogType == TYPE_GROUP_ITEM) ||
            (CatalogType == TYPE_DEVICE_ITEM))
        {
            if (BootOrderItem[Index].Device == 0)
                break;
        }
    }

    for (i=*BootOrderCount ; i>=Index ; i--)
    {
        BootOrderItem[i] = BootOrderItem[i-1];
    }

    if ((CatalogType == TYPE_CATALOG_ITEM) || (CatalogType == TYPE_GROUP_ITEM))
    {
        BootOrderItem[Index].Catalog = FALSE;
        BootOrderItem[Index].Group = TRUE;
        BootOrderItem[Index].Device= FALSE;
        BootOrderItem[Index].BbsNumber= BbsNumber;
        BootOrderItem[Index].Option= BootOption;
    }
    
    if (CatalogType == TYPE_DEVICE_ITEM)
    {
        BootOrderItem[Index].Catalog = FALSE;
        BootOrderItem[Index].Group = FALSE;
        BootOrderItem[Index].Device= TRUE;
        BootOrderItem[Index].BbsNumber= BbsNumber;
        BootOrderItem[Index].Option= BootOption;
    }
    
    (*BootOrderCount)++;
    
    return EFI_SUCCESS;
}

/**
    Procedure:   RemoveBootOptionItem
    Description:  This function will remove a bootitem to bootorder list.
    
    @param BOOT_ORDER_ITEM *BootOrderItem, 
    @param UINT16 *BootOrderCount,  
    @param UINT16 RemoveIndex
    
    @retval 
**/
EFI_STATUS RemoveBootOptionItem(BOOT_ORDER_ITEM *BootOrderItem, UINT16 *BootOrderCount, UINT16 RemoveIndex)
{
    EFI_STATUS Status = EFI_INVALID_PARAMETER;
    UINT16 i;
    

    if (RemoveIndex >= *BootOrderCount) return Status;
    
    if (BootOrderItem[RemoveIndex].Catalog == TRUE)
    {
        BootOrderItem[RemoveIndex].BbsNumber =0;
        BootOrderItem[RemoveIndex].Option=0xFFFF;
        return EFI_SUCCESS;
    }
    (*BootOrderCount)--;
    for (i=RemoveIndex ; i<*BootOrderCount ; i++)
    {
        BootOrderItem[i] = BootOrderItem[i+1];
    }
    MemSet( &BootOrderItem[i], sizeof(BOOT_ORDER_ITEM), 0);

    return Status;
}

/**
    Procedure:   GetPhysicalBlockIoHandle2
    Description:  Takes a handle with BlockIo providing partition access and returns
                  the handle with the BlockIo providing raw access to the drive that
                  contains the partition.
    
    @param IN EFI_HANDLE BlockIoHandle - Image handle with BlockIo partition access.
    
    @retval 
**/
EFI_HANDLE GetPhysicalBlockIoHandle2 (
    IN EFI_HANDLE BlockIoHandle
)
{
        EFI_BLOCK_IO_PROTOCOL    *BlkIo;
        EFI_DEVICE_PATH_PROTOCOL *DevicePath, *Dp;
        EFI_STATUS               Status;
        EFI_HANDLE               Handle = BlockIoHandle;

        Status=pBS->HandleProtocol(
            Handle, &gEfiBlockIoProtocolGuid, &BlkIo
        );
        if (EFI_ERROR(Status)) return Handle;
        if (!BlkIo->Media->LogicalPartition) return Handle;
        Status=pBS->HandleProtocol(
            Handle, &gEfiDevicePathProtocolGuid, &DevicePath
        );
        if (EFI_ERROR(Status)) return Handle;
        Dp=DevicePath;
        while(BlkIo->Media->LogicalPartition){
            EFI_DEVICE_PATH_PROTOCOL *PrevDp=Dp;
            //We need to cut Devicepath node to get Phisycal Partition
            Dp=DPCut(PrevDp);
            if (PrevDp!=DevicePath) pBS->FreePool(PrevDp);
            if (Dp == NULL) break;
            PrevDp=Dp;
            Status=pBS->LocateDevicePath(
                &gEfiBlockIoProtocolGuid,&PrevDp,&Handle
            );
            if(EFI_ERROR(Status)) break;
            Status=pBS->HandleProtocol(
                Handle, &gEfiBlockIoProtocolGuid, &BlkIo
            );
            if(EFI_ERROR(Status)) break;
        }
        if (Dp!=NULL && Dp!=DevicePath) pBS->FreePool(Dp);
        //if physical Block I/O handle is not found, return original handle
        return (BlkIo->Media->LogicalPartition) ? BlockIoHandle : Handle;
}
 
/**
    Procedure:   GetConfigurationModeByPort
    Description:  This function will return the configuratin mode of individual sata port. 
              
    @param  IN  UINT16  PortIndex
    
    @retval LEM_SATA_MODE
**/
LEM_SATA_MODE GetConfigurationModeByPort(
  IN  UINT16  PortIndex)
{
   EFI_STATUS  Status = EFI_SUCCESS;
   LEM_DISK_RELATED_PROTOCOL      *LemDiskRelatedPortocol = NULL;  
   LEM_SATA_MODE  ConfigurationMode = LEM_SATA_MODE_INVALID;
   UINT8  PrintedPortNum;
  
   PrintedPortNum = (UINT8)(PortIndex - OEM_SATA_PORT1) +1;

   Status = pBS->LocateProtocol(&gEfiLEMDiskRelatedProtocolGuid,NULL, &LemDiskRelatedPortocol);
   if(EFI_ERROR(Status))  return ConfigurationMode; 
        
   Status = LemDiskRelatedPortocol->GetControllerConfigurationMode(PrintedPortNum, &ConfigurationMode);        
   if(EFI_ERROR(Status)) ConfigurationMode = LEM_SATA_MODE_INVALID;
   
   LEM_DEBUG (( DEBUG_VERBOSE, "  [Lenovo Boot Sequence] get configuration mode port num is %x, mode is %x\n",PrintedPortNum,(UINT8)ConfigurationMode)); 
   return   ConfigurationMode;
}

/**
    Procedure:   AddStringsToDataBase
    Description:  This routine add the string to the data base 
    
    @param  EFI_HII_HANDLE Handle - data base handle
    @param  STRING_REF StrName - the string that will be added
    
    @retval 
**/
#if EFI_SPECIFICATION_VERSION >= 0x2000A
STRING_REF AddStringsToDataBase(EFI_HII_HANDLE Handle, STRING_REF StrName)
{
    EFI_STATUS Status;

    STRING_REF Token = 0;
    CHAR8      *LanguageStrings = NULL;
    CHAR8      *LanguagesIterator = NULL;

    // Buffer to get the ISO lang strings
    CHAR8 Language[0x40];

    // Get the full list of strings supported in the system, and create a copy to iterate through it
    LanguageStrings = _GetSupportedLanguages(gHiiHandle);
    LanguagesIterator = LanguageStrings;

    // iterate through the strings supported by the system
    while(*LanguagesIterator != 0)
    {
        UINTN StrSize = 0;
        CHAR16 *Str = NULL;

        // Language is a blank buffer right now, fill it with the current language
        _GetNextLanguage(&LanguagesIterator, Language);

        // Get the string token in the specified langauge
        Status = gHiiString->GetString(gHiiString, Language, gHiiHandle, StrName, Str, &StrSize, NULL);
        if(Status == EFI_BUFFER_TOO_SMALL)
        {
            Status = pBS->AllocatePool(EfiBootServicesData, (StrSize+1)*sizeof(UINT16), &Str);
            if(EFI_ERROR(Status))
            {
                LEM_DEBUG (( DEBUG_INFO , "  AllocatePool Error:%r \n",Status )) ;
                break;
            }
            pBS->SetMem(Str, (StrSize+1)*sizeof(UINT16), 0);
            Status = gHiiString->GetString(gHiiString, Language, gHiiHandle, StrName, Str, &StrSize, NULL);
        }

        if(!EFI_ERROR(Status))
        {
            // Add the string to the database under the specified token, or add the string under the token in the
            //  specified language
            if(Token == 0) Status = gHiiString->NewString(gHiiString, Handle, &Token, Language, NULL, Str, NULL);
            else Status = gHiiString->SetString(gHiiString, Handle, Token, Language, Str, NULL);
        }

        //LEM_DEBUG (( DEBUG_VERBOSE, "\n Str = %S \n",Str));
        // Free the allocated space
        if(Str != NULL) pBS->FreePool(Str);
    }

    // If language strings is non-null, free the LanguageStrings pool
    if(LanguageStrings != NULL) pBS->FreePool(LanguageStrings);

    return Token;
}
#else
STRING_REF AddStringsToDataBase(EFI_HII_HANDLE *Handle, STRING_REF StrName)
{
    EFI_STATUS Status;
    STRING_REF Token = 0;
    UINTN      StrSize=0;
    CHAR16     *Str=NULL;

    // Get string from Hii database
    Status = gHiiProtocol->GetString( gHiiProtocol, (EFI_HII_HANDLE)gHiiHandle, StrName, TRUE, L"   ", &StrSize, Str);

    if(Status == EFI_BUFFER_TOO_SMALL)
    {
        pBS->AllocatePool(EfiBootServicesData, (StrSize+1)*sizeof(UINT16), &Str);
        pBS->SetMem(Str, (StrSize+1)*sizeof(UINT16), 0);
        Status = gHiiProtocol->GetString( gHiiProtocol, (EFI_HII_HANDLE)gHiiHandle, StrName, TRUE, L"   ", &StrSize, Str);
    }

    if (Status == EFI_SUCCESS)
        Status = gHiiProtocol->NewString( gHiiProtocol, L"   ", (EFI_HII_HANDLE)Handle, &Token, Str );

    return Token;
}
#endif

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
