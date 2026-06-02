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
#include <Setup.h>
#include <Library\OEMEMLib.h>
#include <Protocol\LEMRomLayoutProtocol.h>
#include <GenericVar.h>
#include <Library\LEMComputraceLib.h>
#include "LEMComputraceApi.h"


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
extern EFI_GUID     CptOptRomSectionGuidList[];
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
GetRomHoleAddressByLEMRomLayoutProtocolSmm(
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
    
    
    Status = pSmst->SmmLocateProtocol (&gSmmLemRomLayoutProtocolGuid, NULL, &gLemRomLayoutProtocol);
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
    Computrace Permanently Removal
    
    @param 
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
CptPermanentlyRemovalDxeSmm(
    IN  LEM_COMPUTRACE_PROTOCOL   *This
)
{
    EFI_STATUS                  Status = EFI_UNSUPPORTED;
    AMI_FLASH_PROTOCOL          *Flash = NULL;
    UINTN                       i = 0, EfiFfsAddress = 0, SectionAddress = 0, EfiFfsSize = 0, SectionSize = 0;
    EFI_COMMON_SECTION_HEADER   *EfiFfsData = NULL;
    UINTN                       StartOfBlock = 0, EndOfBlock = 0;
    UINT8                       *Buffer = NULL, *Temp8 = NULL;
    BOOLEAN                     PerDisCpt = FALSE;
    EFI_GUID                    ZeroGuid = {0x00000000,0x0000,0x0000,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00};
    
    
    LEM_DEBUG (( DEBUG_INFO, "[LEM] CptPermanentlyRemovalDxeSmm entry \n"));
    
    if( This->ValidFlashProtocol == 0 )
    {
        LEM_DEBUG (( DEBUG_ERROR, "  CptPermanentlyRemoval from bios rom unsupported ! \n"));
        return EFI_UNSUPPORTED;
    }
    
    Flash = This->FlashProtocol;
    if(Flash == NULL) return EFI_WRITE_PROTECTED;
    
    Buffer = NULL;
    for(i=0; ; i++)
    {
        if(GetPerDisCptInRom())
        {
            //already done
            PerDisCpt = TRUE;
            break;
        }
        
        //the last
        if (!guidcmp((&CptOptRomSectionGuidList[i]), &ZeroGuid)) break;
        
#if defined LEM_FV_DATA_SUPPORT && LEM_FV_DATA_SUPPORT
        Status = GetFFSDataAddress(CptOptRomSectionGuidList[i], LEM_FV_ADDRESS, &EfiFfsAddress, &EfiFfsSize);
        LEM_DEBUG (( DEBUG_INFO, "  GetFFSDataAddress %r EfiFfsAddress %x EfiFfsSize %x \n",Status,EfiFfsAddress,EfiFfsSize));
        if(EFI_ERROR(Status))
        {
            Status = GetRomHoleAddressByLEMRomLayoutProtocolSmm(CptOptRomSectionGuidList[i], LEM_FV_ADDRESS, &EfiFfsAddress, &EfiFfsSize);
            LEM_DEBUG (( DEBUG_INFO, "  GetRomHoleAddressByLEMRomLayoutProtocolSmm \n",Status));
        }
#else
        Status = GetFFSDataAddress(CptOptRomSectionGuidList[i], FV_MAIN_BASE, &EfiFfsAddress, &EfiFfsSize);
        LEM_DEBUG (( DEBUG_INFO, "  GetFFSDataAddress %r EfiFfsAddress %x EfiFfsSize %x \n",Status,EfiFfsAddress,EfiFfsSize));
        if(EFI_ERROR(Status))
        {
            Status = GetRomHoleAddressByLEMRomLayoutProtocolSmm(CptOptRomSectionGuidList[i], FV_MAIN_BASE, &EfiFfsAddress, &EfiFfsSize);
            LEM_DEBUG (( DEBUG_INFO, "  GetRomHoleAddressByLEMRomLayoutProtocolSmm \n",Status));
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
        if(Temp8[0] == 0xFF && Temp8[1] == 0xFF && Temp8[2] == 0xFF && Temp8[3] == 0xFF) continue;
        
        StartOfBlock = SectionAddress & (0xFFFFFFFF - FLASH_BLOCK_SIZE + 1);
        EndOfBlock = ((SectionAddress + SectionSize -1) & (0xFFFFFFFF - FLASH_BLOCK_SIZE + 1)) + FLASH_BLOCK_SIZE;
        LEM_DEBUG (( DEBUG_INFO, "  pStartBlock %x,pEndBlock %x \n",(UINTN)StartOfBlock, (UINTN)EndOfBlock));
        
        if(Buffer != NULL)
        {
            ComputraceFreePool(Buffer);
            Buffer = NULL;
        }
        //allocte buffer.
        Status = ComputraceAllocatePool(EndOfBlock - StartOfBlock, (VOID**)&Buffer);
        if (EFI_ERROR(Status)) return EFI_BUFFER_TOO_SMALL;
        
        //init buffer.
        MemSet(Buffer, EndOfBlock - StartOfBlock, 0xFF);
        
        Status = Flash->DeviceWriteEnable();
        LEM_DEBUG (( DEBUG_INFO, "  Flash DeviceWriteEnable %r \n",Status));
        if(EFI_ERROR(Status)) continue;
        
        Status = Flash->Read((UINT8 *)StartOfBlock, SectionAddress - StartOfBlock, Buffer);
        LEM_DEBUG (( DEBUG_INFO, "  Flash Read 01 %r \n",Status));
        if(EFI_ERROR(Status)) continue;
        Status = Flash->Read((UINT8 *)(SectionAddress + SectionSize), EndOfBlock - (SectionAddress + SectionSize), (UINT8 *)(Buffer + (SectionAddress - StartOfBlock) + SectionSize));
        LEM_DEBUG (( DEBUG_INFO, "  Flash Read 02 %r \n",Status));
        if(EFI_ERROR(Status)) continue;
        
        Status = Flash->Update((UINT8*)StartOfBlock, EndOfBlock - StartOfBlock, Buffer);
        if(!EFI_ERROR(Status)) PerDisCpt = TRUE;
        LEM_DEBUG (( DEBUG_INFO, "  Flash Update %r \n",Status));
        if(EFI_ERROR(Status)) continue;
        
        Status = Flash->DeviceWriteDisable();
        LEM_DEBUG (( DEBUG_INFO, "  Flash DeviceWriteDisable %r \n",Status));
        if(EFI_ERROR(Status)) continue;
        
    }
    
    if(Buffer != NULL)
    {
        ComputraceFreePool(Buffer);
        Buffer = NULL;
    }
    
    if(PerDisCpt == TRUE)
    {
        SetPerDisCptInRom(1);
        LEM_DEBUG (( DEBUG_VERBOSE, "  set LEMPerDisCptInRomVarName to 1 \n"));
        
        return EFI_SUCCESS;
    }
    
    return EFI_ABORTED;
}

/**
    Cpt SmmSw UnRegister
        be override when cpt smmsw register
    
    @param 
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
CptSmmSwUnRegisterDxeSmm(
    IN  LEM_COMPUTRACE_PROTOCOL   *This
)
{
    return EFI_NOT_READY;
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
