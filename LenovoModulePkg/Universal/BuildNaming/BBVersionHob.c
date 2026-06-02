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
#include "Efi.h"
#include "token.h"
#include <PEI.h>
#include <Hob.h>
#include <LEMBuildNamingFFS.h>
#include <Library\OEMEMLib.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
#pragma pack(1)
typedef struct {
   UINT8 BBMinV1;
   UINT8 BBMinV2;
} BBVersionHob;

// {08838476-4FB4-4b74-B097-410C600646D7}
#define LEM_BB_VERSION_HOB_GUID \
        {0x8838476, 0x4fb4, 0x4b74, 0xb0, 0x97, 0x41, 0xc, 0x60, 0x6, 0x46, 0xd7}
#pragma pack()
//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
 
/**
    Procedure:   InternalPeiBuildHobGuid
    Description: Internal abstracted function to create a Hob
    
    @param[in]EFI_PEI_SERVICES **PeiServices,
    @param[in]EFI_GUID         *Guid,
    @param[in]UINTN            DataLength,
    @param[out]VOID **Hob
    
    @retval EFI_STATUS
 
**/
EFI_STATUS InternalPeiBuildHobGuid(
    IN EFI_PEI_SERVICES **PeiServices,
    IN EFI_GUID         *Guid,
    IN UINTN            DataLength,
    OUT VOID            **Hob )
{
    EFI_STATUS Status;

    Status = (*PeiServices)->CreateHob(
                 PeiServices,
                 EFI_HOB_TYPE_GUID_EXTENSION,
                 (UINT16) ( sizeof (EFI_HOB_GUID_TYPE) + DataLength ),
                 Hob
             );

    if ( EFI_ERROR( Status ))
    {
        return Status;
    }
    
    ((EFI_HOB_GUID_TYPE*)(*Hob))->Name = *Guid;

    return EFI_SUCCESS;
}
 
/**
    Procedure:   BBVersionHobEntry
    Description:  
    
    @param[in]EFI_FFS_FILE_HEADER *FfsHeader,
    @param[in][const]EFI_PEI_SERVICES    **PeiServices
    
    @retval EFI_STATUS
 
**/
EFI_STATUS
BBVersionHobEntry(
        IN EFI_FFS_FILE_HEADER *FfsHeader,
        IN CONST EFI_PEI_SERVICES    **PeiServices
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    UINTN                   DataAddr = 0;
    BBVersionHob            *LEMBBVersionHob = NULL;
    EFI_HOB_GUID_TYPE       *Hob;
    EFI_GUID                gLEMBBVersionHobGuid = LEM_BB_VERSION_HOB_GUID;
    UINT8                   i = 0;
    UINT8                   DataStr[10];
    UINT8                   *bBuildNamingAddr = NULL;
    
    
    Status = PeiGetFFSDataAddress((EFI_PEI_SERVICES **)PeiServices, gBuildNamingFfsGuid, &DataAddr);
    if (!EFI_ERROR(Status)) {
        bBuildNamingAddr = (UINT8 *)DataAddr;
        
        while((bBuildNamingAddr[i] != 0xff) && (bBuildNamingAddr[i] != 0x00)){
            DataStr[i] = ((UINT8*)DataAddr)[i];
            i++;
        }
        Status = InternalPeiBuildHobGuid((EFI_PEI_SERVICES **)PeiServices, &gLEMBBVersionHobGuid,
                                         (sizeof(BBVersionHob)),  &Hob);
        LEMBBVersionHob = (BBVersionHob*)(Hob + 1);
        LEMBBVersionHob->BBMinV1 = DataStr[i-3]; 
        LEMBBVersionHob->BBMinV2 = DataStr[i-2];
    }
    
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
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
