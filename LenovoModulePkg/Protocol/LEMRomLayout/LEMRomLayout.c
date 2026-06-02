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
#include <AmiDxeLib.h>
#include <Token.h>
#include <GenericVar.h>
#include <Library\OEMEMLib.h>
#include <AmiHobs.h>
#include <Library\HobLib.h>
#include <Protocol\LEMRomLayoutProtocol.h>
#include <LEMRomLayoutLinks.h>
#include <LEMCommonDef.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

typedef struct
{
//    UINT8   EntryName[12];
    UINT32  EntryOffset;        //offset in 16M Rom
//    UINT32  EntrySize;
    EFI_PHYSICAL_ADDRESS  EntryAddress;       //Address in Memory Map
}LEM_LAYOUT_STRUCT;

EFI_STATUS
LemGetMaximumRomAreaNumber(
    IN OUT UINTN                       *MaximumRomAreaNumber
);

EFI_STATUS
LemGetRomAreaAddressByIndex(
    IN OUT UINTN                       RomAreaIndex,
    IN OUT EFI_PHYSICAL_ADDRESS        *Address
);

EFI_STATUS
LemGetEntryOffsetByRomAreaAddress(
    IN EFI_PHYSICAL_ADDRESS        Address,
    IN OUT UINT32        *EntryOffset
);

LEM_ROM_LAYOUT_PROTOCOL mLemRomLayoutProtocol = {
    LemGetMaximumRomAreaNumber,
    LemGetRomAreaAddressByIndex,
    LemGetEntryOffsetByRomAreaAddress
};

EFI_GUID LEMRomLayoutOverrideHobGuidList[] = {
    LEM_ROM_LAYOUT_OVERRIDE_HOB_GUID_LIST
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

LEM_LAYOUT_STRUCT *gAddressMap = NULL;
UINTN    gMaximumRomAreaNumber = 0;

/**
    InstallLemRomLayoutProtocol
        
    @param void     *DxeDriver,
    @param void     *DxeSmmDriver
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
InstallLemRomLayoutProtocol(
    IN void     *DxeDriver,
    IN void     *DxeSmmDriver
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_HANDLE                  gHandle = NULL;
    VOID                        *gHobList = NULL;
    EFI_GUID                    gHobListGuid = HOB_LIST_GUID;
    EFI_GUID                    AmiRomLayoutHobGuid = AMI_ROM_LAYOUT_HOB_GUID;
    ROM_LAYOUT_HOB              *RomLayoutHob = NULL;
    BOOLEAN                     AmiRomLayoutHobExist = FALSE,RomLayoutOverrideHobExist = FALSE;
    UINT8                       i = 0;
    VOID                        *Hob = NULL;
    APL_LAYOUT_HOB              *AplLayoutHob = NULL;
    ROM_AREA                    *RomArea;
    
    if(DxeDriver)
        Status = pBS->InstallProtocolInterface(
                &gHandle,
                &gLemRomLayoutProtocolGuid,
                EFI_NATIVE_INTERFACE,
                &mLemRomLayoutProtocol);
    
    if(DxeSmmDriver)
        Status = pSmst->SmmInstallProtocolInterface(
                &gHandle,
                &gSmmLemRomLayoutProtocolGuid,
                EFI_NATIVE_INTERFACE,
                &mLemRomLayoutProtocol);
    
    if(DxeDriver && DxeSmmDriver) return EFI_SUCCESS;
    if(!DxeDriver && !DxeSmmDriver) return EFI_SUCCESS;
    
    gHobList = GetEfiConfigurationTable(pST, &gHobListGuid);
    if (gHobList) {
        RomLayoutHob = (ROM_LAYOUT_HOB*)gHobList;
        while (!EFI_ERROR(FindNextHobByGuid(&AmiRomLayoutHobGuid, &RomLayoutHob))) {
            AmiRomLayoutHobExist = TRUE;
            break;
        }
    }
    
    if(AmiRomLayoutHobExist)
    {
        gMaximumRomAreaNumber = (RomLayoutHob->Header.Header.HobLength - sizeof(ROM_LAYOUT_HOB))/sizeof(ROM_AREA);
        
        if(DxeDriver)
            Status = pBS->AllocatePool ( EfiBootServicesData, gMaximumRomAreaNumber * sizeof(LEM_LAYOUT_STRUCT), (VOID**)&gAddressMap );
        if(DxeSmmDriver)
            Status = pSmst->SmmAllocatePool ( EfiRuntimeServicesData, gMaximumRomAreaNumber * sizeof(LEM_LAYOUT_STRUCT), (VOID**)&gAddressMap );
        
        RomArea = (ROM_AREA *)(RomLayoutHob + 1);
        for(i=0; i<gMaximumRomAreaNumber; i++)
        {
            gAddressMap[i].EntryAddress = (EFI_PHYSICAL_ADDRESS)RomArea[i].Address;
            gAddressMap[i].EntryOffset = RomArea[i].Offset;
            
            LEM_DEBUG (( DEBUG_VERBOSE, "[LEM]gAddressMap Num = %x Address = %x \n",i,gAddressMap[i]));
        }
    }
    
    for(i = 0; LEMRomLayoutOverrideHobGuidList[i].Data1 != 0; i++) {
        Hob = GetFirstGuidHob( &LEMRomLayoutOverrideHobGuidList[i] );
        if(Hob)
        {
            RomLayoutOverrideHobExist = TRUE;
            goto RomLayoutOverrideHob;
        }
    }
    
    if(!RomLayoutOverrideHobExist) return EFI_SUCCESS;
RomLayoutOverrideHob:
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM]gAddressOverrideMap \n"));
    
    AplLayoutHob = (APL_LAYOUT_HOB*)GET_GUID_HOB_DATA(Hob);
    gMaximumRomAreaNumber = (UINTN)AplLayoutHob->NumbersOfEntry;
    
    if(DxeDriver)
        Status = pBS->AllocatePool ( EfiBootServicesData, gMaximumRomAreaNumber * sizeof(LEM_LAYOUT_STRUCT), (VOID**)&gAddressMap );
    if(DxeSmmDriver)
        Status = pSmst->SmmAllocatePool ( EfiRuntimeServicesData, gMaximumRomAreaNumber * sizeof(LEM_LAYOUT_STRUCT), (VOID**)&gAddressMap );
    
    for(i=0; i<gMaximumRomAreaNumber; i++)
    {
        gAddressMap[i].EntryAddress = (EFI_PHYSICAL_ADDRESS)AplLayoutHob->Entries[i].EntryAddress;
        gAddressMap[i].EntryOffset = AplLayoutHob->Entries[i].EntryOffset;
        LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] gAddressOverrideMap Num = %x ;EntryName = %s;EntryOffset = %x;EntryAddress = %x \n",i,AplLayoutHob->Entries[i].EntryName,
                gAddressMap[i].EntryOffset,gAddressMap[i].EntryAddress));
    }
    
    return EFI_SUCCESS;
}

/**
    LemGetMaximumRomAreaNumber
        
    @param UINTN                       *MaximumRomAreaNumber
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
LemGetMaximumRomAreaNumber(
    IN OUT UINTN                       *MaximumRomAreaNumber
)
{
    if(gMaximumRomAreaNumber ==0)
        return EFI_UNSUPPORTED;
    
    *MaximumRomAreaNumber = gMaximumRomAreaNumber;
    
    return EFI_SUCCESS;
}

/**
    LemGetRomAreaAddressByIndex
        
    @param UINTN                       RomAreaIndex,
    @param EFI_PHYSICAL_ADDRESS        *Address
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
LemGetRomAreaAddressByIndex(
    IN OUT UINTN                       RomAreaIndex,
    IN OUT EFI_PHYSICAL_ADDRESS        *Address
)
{
    if(gMaximumRomAreaNumber == 0)
        return EFI_UNSUPPORTED;
    
    if(RomAreaIndex >= gMaximumRomAreaNumber)
        return EFI_UNSUPPORTED;
    
    if(gAddressMap == NULL)
        return EFI_UNSUPPORTED;
    
    if(gAddressMap[RomAreaIndex].EntryAddress == 0)
        return EFI_UNSUPPORTED;
    
    *Address = gAddressMap[RomAreaIndex].EntryAddress;
    
    return EFI_SUCCESS;
}

/**
    LemGetEntryOffsetByRomAreaAddress
        
    @param EFI_PHYSICAL_ADDRESS        Address,
    @param UINT32        *EntryOffset
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
LemGetEntryOffsetByRomAreaAddress(
    IN EFI_PHYSICAL_ADDRESS        Address,
    IN OUT UINT32        *EntryOffset
)
{
    UINTN                       RomAreaIndex = 0;
    
    if(gMaximumRomAreaNumber == 0)
        return EFI_UNSUPPORTED;
    
    if(gAddressMap == NULL)
        return EFI_UNSUPPORTED;
    
    for(RomAreaIndex = 0; RomAreaIndex < gMaximumRomAreaNumber; RomAreaIndex++)
    {
        if(gAddressMap[RomAreaIndex].EntryAddress == 0)
            continue;
        
        if(gAddressMap[RomAreaIndex].EntryAddress == Address)
        {
            *EntryOffset = gAddressMap[RomAreaIndex].EntryOffset;
            return EFI_SUCCESS;
        }
    }
    
    return EFI_NOT_FOUND;
}

/**
    InSmmFunction
        
    @param EFI_HANDLE        ImageHandle,
    @param EFI_SYSTEM_TABLE    *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
InSmmFunction(
    IN EFI_HANDLE        ImageHandle,
    IN EFI_SYSTEM_TABLE    *SystemTable
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    
    Status = InitAmiSmmLib( ImageHandle, SystemTable );
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] LEMRomLayout InSmmFunction \n"));
    InstallLemRomLayoutProtocol(NULL, pSmst);
    
    return EFI_SUCCESS;
}

/**
    NotInSmmFunction
        
    @param EFI_HANDLE        ImageHandle,
    @param EFI_SYSTEM_TABLE    *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
NotInSmmFunction(
    IN EFI_HANDLE        ImageHandle,
    IN EFI_SYSTEM_TABLE    *SystemTable
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM]LEMRomLayout NotInSmmFunction \n"));
    
    InstallLemRomLayoutProtocol(pBS, NULL);
    
    return EFI_SUCCESS;
}

/**
    LEMRomLayoutEntry
        
    @param EFI_HANDLE        ImageHandle,
    @param EFI_SYSTEM_TABLE    *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
LEMRomLayoutEntry(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    InitAmiLib(ImageHandle, SystemTable);
    
    return InitSmmHandler (ImageHandle, SystemTable, InSmmFunction, NotInSmmFunction);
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
