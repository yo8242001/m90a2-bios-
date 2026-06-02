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
//**                     (C)Copyright 1984-2009  Lenovo Group                 **
//**                                                                          **
//**                               All Rights Reserved                        **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
//**                                                                          **
//**                            Phone: 86-10-58868888                         **
//**                                                                          **
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Flash.h>
#include <Protocol\AmiFlash.h>
#include <Protocol\SmmCommunication.h>
#include <Protocol\LEMRomLayoutProtocol.h>
#include <Library\OEMEMLib.h>
#include <Library\LEMComputraceLib.h>
#include "LEMComputraceApi.h"


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern EFI_GUID     CptOptRomSectionGuidList[];

extern
EFI_STATUS
CptSmmCommunicateInterface(
  IN     UINT8  FunctionNumber
);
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
    Is CptPerDis InRom

    @param EFI_GUID    Guid
    @param UINTN       FvAddress
    @param UINTN       *DateAddress
    @param UINTN       *DateSize
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
GetRomHoleAddressByLEMRomLayoutProtocolDxe(
    IN  EFI_GUID    Guid,
    IN  UINTN       FvAddress,
    OUT UINTN       *DateAddress,
    OUT UINTN       *DateSize
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    LEM_ROM_LAYOUT_PROTOCOL     *gLemRomLayoutProtocol = NULL;
    UINTN                       MaxRomAreaNum,i;
    EFI_PHYSICAL_ADDRESS        Address;
    
    
    Status = pBS->LocateProtocol (&gLemRomLayoutProtocolGuid, NULL, &gLemRomLayoutProtocol);
    if(EFI_ERROR(Status)) return Status;
    
    Status = gLemRomLayoutProtocol->LemGetMaximumRomAreaNumber(&MaxRomAreaNum);
    if(EFI_ERROR(Status)) return Status;
    
    for(i=0; i<MaxRomAreaNum; i++)
    {
        Status = gLemRomLayoutProtocol->LemGetRomAreaAddressByIndex(i, &Address);
        if(EFI_ERROR(Status)) continue;
        
        Status = GetFFSDataAddress(Guid, (UINTN)Address, DateAddress, DateSize);
        if(!EFI_ERROR(Status)) return Status;
    }
    
    return EFI_NOT_FOUND;
}

/**
    Is CptPerDis InRom

    @param BOOLEAN *IsCptPerDisInRom
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
IsCptPerDisInRom(
    IN LEM_COMPUTRACE_PROTOCOL   *This,
    IN OUT BOOLEAN *IsCptPerDisInRom
)
{
    EFI_STATUS                  Status = EFI_UNSUPPORTED;
    UINTN                       i = 0, EfiFfsAddress = 0, SectionAddress = 0, EfiFfsSize = 0, SectionSize = 0;
    EFI_COMMON_SECTION_HEADER   *EfiFfsData = NULL;
    UINT8                       *Temp8 = NULL;
    EFI_GUID                    ZeroGuid = {0x00000000,0x0000,0x0000,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00};
    
    
    LEM_DEBUG (( DEBUG_INFO, "[LEM] IsCptPerDisInRom entry \n"));
    
#if defined LenovoComputraceefiInstnats && LenovoComputraceefiInstnats
    //init
    *IsCptPerDisInRom = FALSE;
    
    for(i=0; ; i++)
    {
        //the last
        if (!guidcmp(&(CptOptRomSectionGuidList[i]), &ZeroGuid)) break;
        
#if defined LEM_FV_DATA_SUPPORT && LEM_FV_DATA_SUPPORT
        Status = GetFFSDataAddress(CptOptRomSectionGuidList[i], LEM_FV_ADDRESS, &EfiFfsAddress, &EfiFfsSize);
        LEM_DEBUG (( DEBUG_INFO, "  GetFFSDataAddress %r EfiFfsAddress %x EfiFfsSize %x \n",Status,EfiFfsAddress,EfiFfsSize));
        if(EFI_ERROR(Status))
        {
            Status = GetRomHoleAddressByLEMRomLayoutProtocolDxe(CptOptRomSectionGuidList[i], LEM_FV_ADDRESS, &EfiFfsAddress, &EfiFfsSize);
            LEM_DEBUG (( DEBUG_INFO, "  GetRomHoleAddressByLEMRomLayoutProtocolDxe \n",Status));
        }
#else
        Status = GetFFSDataAddress(CptOptRomSectionGuidList[i], FV_MAIN_BASE, &EfiFfsAddress, &EfiFfsSize);
        LEM_DEBUG (( DEBUG_INFO, "  GetFFSDataAddress %r EfiFfsAddress %x EfiFfsSize %x \n",Status,EfiFfsAddress,EfiFfsSize));
        if(EFI_ERROR(Status))
        {
            Status = GetRomHoleAddressByLEMRomLayoutProtocolDxe(CptOptRomSectionGuidList[i], FV_MAIN_BASE, &EfiFfsAddress, &EfiFfsSize);
            LEM_DEBUG (( DEBUG_INFO, "  GetRomHoleAddressByLEMRomLayoutProtocolDxe \n",Status));
        }
#endif
        if(EFI_ERROR(Status)) continue;
        
        EfiFfsData = (EFI_COMMON_SECTION_HEADER *)EfiFfsAddress;
        SectionSize = (*((UINT32 *) (EfiFfsData->Size))) & 0x00FFFFFF;
        SectionSize = SectionSize - sizeof(EFI_COMMON_SECTION_HEADER);
        SectionAddress = EfiFfsAddress + sizeof(EFI_COMMON_SECTION_HEADER);
        
        LEM_DEBUG (( DEBUG_INFO, "  GetFFSDataAddress %r SectionAddress %x SectionSize %x \n",Status,SectionAddress,SectionSize));
        
        Temp8 = (UINT8 *)SectionAddress;
        //already Permanently Removal
        if(Temp8[0] == 0xFF && Temp8[1] == 0xFF && Temp8[2] == 0xFF && Temp8[3] == 0xFF)
        {
            *IsCptPerDisInRom = TRUE;
            break;
        }
    }
#else
    LEM_DEBUG ((DEBUG_VERBOSE, "  computrace module be disabled or efiinstnats.efi not include \n"));
    
    *IsCptPerDisInRom = TRUE;
#endif
    
    if(*IsCptPerDisInRom)
    {
        SetPerDisCptInRom(1);
        LEM_DEBUG (( DEBUG_VERBOSE, "  PostFlag SetPerDisCptInRom to 1 \n"));
    }
    
    LEM_DEBUG (( DEBUG_INFO, "  IsCptPerDisInRom IsCptPerDisInRom %x \n",*IsCptPerDisInRom));
    
    return EFI_SUCCESS;
}

/**
    Cpt SmmSw UnRegister

    @param 
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
CptSmmSwUnRegisterDxe(
    IN  LEM_COMPUTRACE_PROTOCOL   *This
)
{
    return CptSmmCommunicateInterface(CPT_SMMSW_UNREGISTER);
}

/**
    Computrace Permanently Removal
    
    @param 
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
CptPermanentlyRemovalDxe(
    IN  LEM_COMPUTRACE_PROTOCOL   *This
)
{
    return CptSmmCommunicateInterface(CPT_PERMANENTLY_REMOVAL);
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
