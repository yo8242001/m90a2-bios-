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
// $Header:\Universal\LEMSecureFlash\KeepCriticalData\RestoreData.c  2014/1/20 17:28:17  DerekLun $
//
// $Revision: 1 $
//
// $Date: 2014/1/20 17:28:44 $
//******************************************************************************
// Revision History
// ----------------
// $Log:\Universal\LEMSecureFlash\KeepCriticalData\RestoreData.c $
//
// 1. 2014/1/20 17:28:56	DerekLun
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: RestoreData.c
//
// Description: 
//   This file will keep critical data when processing secure flash with capsule mode.
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "efi.h"
#include "token.h"
#include <HOB.h>
#include "AmiHobs.h"
#include <AmiDxeLib.h>
#include <LSguidlist.h>
#include <Library\OEMEMLib.h>
#include <Guid\HobList.h>
#include <Protocol\LEMRomLayoutProtocol.h>


#define FLASH_DEVICE_BASE_ADDRESS       (0xFFFFFFFF-FLASH_SIZE+1)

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
    Procedure:   GetRomHoleAddressByLEMRomLayoutProtocol
    Description: Get RomHole Address By LEMRomLayout Protocol
    Notes:
    Here is the control flow of this function:
    
    @param[in]EFI_GUID    Guid,
    @param[in]UINTN       FvAddress,
    @param[out] UINTN     *DateAddress,
    @param[out] UINTN      *DateSize

    @retval  EFI_STATUS

**/
EFI_STATUS
GetRomHoleAddressByLEMRomLayoutProtocol(
 IN EFI_GUID    Guid,
 IN UINTN       FvAddress,
 OUT UINTN     *DateAddress,
 OUT UINTN      *DateSize
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    LEM_ROM_LAYOUT_PROTOCOL     *gLemRomLayoutProtocol = NULL;
    UINTN                       MaxRomAreaNum,i;
    EFI_PHYSICAL_ADDRESS        Address;
    
    
    LEM_DEBUG (( DEBUG_INFO, "[LEM] GetRomHoleAddressByLEMRomLayoutProtocol entry \n"));
    Status = GetFFSDataAddress(Guid, (UINTN)FvAddress, DateAddress, DateSize);
    LEM_DEBUG (( DEBUG_INFO, "  GetFFSDataAddress %r \n",Status));
    if(!EFI_ERROR(Status)) return Status;
    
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
    Procedure:   GetRecoveryImage
    Description:   This function will get the base address of recovery image.
    
    @param[in]EFI_HANDLE           ImageHandle
    @param[in]EFI_SYSTEM_TABLE     *SystemTable

    @retval RECOVERY_IMAGE_HOB*

**/
RECOVERY_IMAGE_HOB*
GetRecoveryImage(
	IN EFI_HANDLE ImageHandle, 
	IN EFI_SYSTEM_TABLE *SystemTable
)
{
	EFI_STATUS	Status;

	RECOVERY_IMAGE_HOB *RecoveryHob = NULL; 
//    EFI_HOB_HANDOFF_INFO_TABLE *pHit =NULL;
	EFI_GUID RecoveryHobGuid = AMI_RECOVERY_IMAGE_HOB_GUID;
//	EFI_GUID HobListGuid = HOB_LIST_GUID;

    RecoveryHob = GetEfiConfigurationTable(SystemTable, &gEfiHobListGuid);

//	if(((EFI_HOB_HANDOFF_INFO_TABLE*)RecoveryHob)->BootMode != BOOT_ON_FLASH_UPDATE)	return NULL;

    if (RecoveryHob!=NULL) {
            // there should only be one Recovery HOB installed 
            // so only look for the first one
        Status = FindNextHobByGuid(&RecoveryHobGuid, &RecoveryHob);
    }

    if(RecoveryHob->Status != EFI_SUCCESS) return NULL;

    return	RecoveryHob;  //May be NULL
}
//LEM_D20150605_IH_CapsuleCan'tKeepPAP&POP
 
/**
    Procedure:   RestoreFVMAINRomholeData
    Description:  This function will restore the data to the recovery image.
    
    @param[in]UINT8*    Address

    @retval  EFI_STATUS

**/
EFI_STATUS
RestoreFVMAINRomholeData(
	IN	UINT8*	Address
)
{
	EFI_STATUS	Status;
	UINTN	RamBaseAddres =0 , RecoveryFvMain = 0;
	UINTN	i, DataAddress=0 ,DataSize=0 ,RamDataAddress=0 ,RamDataSize=0 ;
	UINT32	BaseAddress;

	EFI_GUID	guidlist[]={RESTORE_GUIL_LIST};
	BaseAddress = FV_MAIN_BASE;


	RamBaseAddres= ((UINTN)Address+(BaseAddress - FLASH_DEVICE_BASE_ADDRESS));

	
	RecoveryFvMain = ((UINTN)Address +  (FV_MAIN_BASE-FLASH_DEVICE_BASE_ADDRESS));	
	for(i=0;i<sizeof(guidlist)/sizeof(EFI_GUID);i++)
	{	
		//get ram data address
		//Status = GetFFSDataAddress(guidlist[i],(UINTN)RamBaseAddres,&RamDataAddress,&RamDataSize);
		Status = GetRomHoleAddressByLEMRomLayoutProtocol(guidlist[i],(UINTN)RamBaseAddres,&RamDataAddress,&RamDataSize);
		if(EFI_ERROR(Status))	continue;
		
		//Status = GetFFSDataAddress(guidlist[i],BaseAddress,&DataAddress,&DataSize);
		Status = GetRomHoleAddressByLEMRomLayoutProtocol(guidlist[i],BaseAddress,&DataAddress,&DataSize);
		if(EFI_ERROR(Status))	continue;
		
		if(RamDataSize != DataSize) continue; //in case rom crash				
		
		MemCpy((UINT8*)RamDataAddress,(UINT8*)DataAddress,RamDataSize);

	}
	return	Status;
}

/**
    Computrace Permanently Removal

    @param UINT8*  Address
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
ComputracePermanentlyRemoval(
    IN  UINT8*  Address
)
{
    EFI_STATUS          Status;
    UINTN               RecoveryLEMFv = 0;
    UINTN               i, DataAddress = 0 ,DataSize = 0 ,RamDataAddress = 0 ,RamDataSize = 0;
    UINT8               *Temp8 = NULL;
    UINT32              BaseAddress;
    UINTN               EmptySize = 0;
    UINTN               RamFfsAddress = 0;
    UINT8               *EmptyData = 0;
    UINT32              SectionSize = 0;
    EFI_GUID                CptOptRomSectionGuidList[] = {
                                    //LenovoModulePkg\Universal\ExtendedComputrace\Computrace\ComputraceDxe\efiinstnats64.efi
                                    {0x31e5caf3, 0xa471, 0x4e73, { 0x9f, 0x93, 0x6f, 0x59, 0xdd, 0x44, 0x24, 0xf1 } },
                                    //LenovoModulePkg\Universal\ExtendedComputrace\Absolute\efiinstnats.efi
                                    {0x821aca26, 0x29ea, 0x4993, { 0x83, 0x9f, 0x59, 0x7f, 0xc0, 0x21, 0x70, 0x8d } }
                                };
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] RestoreData ComputracePermanentlyRemoval entry \n"));
    
#if defined(LEM_FV_DATA_SUPPORT) && LEM_FV_DATA_SUPPORT
    BaseAddress = LEM_FV_ADDRESS;
    LEM_DEBUG (( DEBUG_INFO, "[LEM] BaseAddress %x \n",BaseAddress));
    
    RecoveryLEMFv = ((UINTN)Address +  (LEM_FV_ADDRESS - FLASH_DEVICE_BASE_ADDRESS));
    LEM_DEBUG (( DEBUG_INFO, "[LEM] RecoveryLEMFv %x \n",RecoveryLEMFv));
#else
    BaseAddress = FV_MAIN_BASE;
    LEM_DEBUG (( DEBUG_INFO, "[LEM] BaseAddress %x \n",BaseAddress));
    
    RecoveryLEMFv = ((UINTN)Address +  (FV_MAIN_BASE - FLASH_DEVICE_BASE_ADDRESS));
    LEM_DEBUG (( DEBUG_INFO, "[LEM] RecoveryLEMFv %x \n",RecoveryLEMFv));
#endif
    
    for(i=0; i<sizeof(CptOptRomSectionGuidList)/sizeof(EFI_GUID); i++){
        //get ram data address
        
        //-Status = GetFFSDataAddress(CptOptRomSectionGuidList[i], BaseAddress, &DataAddress, &DataSize);
        Status = GetRomHoleAddressByLEMRomLayoutProtocol(CptOptRomSectionGuidList[i], BaseAddress, &DataAddress, &DataSize);
        if(EFI_ERROR(Status)) continue;
        DataAddress = DataAddress + sizeof(EFI_COMMON_SECTION_HEADER);
        Temp8 = (UINT8 *)DataAddress;
        //Permanently Removal
        if(!(Temp8[0] == 0xFF && Temp8[1] == 0xFF && Temp8[2] == 0xFF && Temp8[3] == 0xFF)) continue;
        
        //-Status = GetFFSDataAddress(CptOptRomSectionGuidList[i], (UINTN)RecoveryLEMFv, &RamDataAddress, &RamDataSize);
        Status = GetRomHoleAddressByLEMRomLayoutProtocol(CptOptRomSectionGuidList[i], (UINTN)RecoveryLEMFv, &RamDataAddress, &RamDataSize);
        LEM_DEBUG (( DEBUG_INFO, "[LEM] RamDataAddress %x RamDataSize %x \n",RamDataAddress,RamDataSize));
        if(EFI_ERROR(Status)) continue;
        
        RamFfsAddress = RamDataAddress - sizeof(EFI_FFS_FILE_HEADER);
        LEM_DEBUG (( DEBUG_INFO, "[LEM] RamFfsAddress %x \n",RamFfsAddress));
        LEM_DEBUG (( DEBUG_INFO, "[LEM] Name %g \n",((EFI_FFS_FILE_HEADER*)RamFfsAddress)->Name));
        LEM_DEBUG (( DEBUG_INFO, "[LEM] Type %x \n",((EFI_FFS_FILE_HEADER*)RamFfsAddress)->Type));
        LEM_DEBUG (( DEBUG_INFO, "[LEM] State %x \n",((EFI_FFS_FILE_HEADER*)RamFfsAddress)->State));
        
        SectionSize = (*((UINT32 *) ((EFI_COMMON_SECTION_HEADER *) (UINTN) RamDataAddress)->Size) & 0x00ffffff);
        SectionSize = SectionSize - sizeof(EFI_COMMON_SECTION_HEADER);
        RamDataAddress = RamDataAddress + sizeof(EFI_COMMON_SECTION_HEADER);
        LEM_DEBUG (( DEBUG_INFO, "[LEM] SectionSize %x \n",SectionSize));
        LEM_DEBUG (( DEBUG_INFO, "[LEM] RamDataAddress %x \n",RamDataAddress));
        
        pBS->AllocatePool (EfiBootServicesData, SectionSize, &EmptyData);
        pBS->SetMem (EmptyData, SectionSize, 0xff);
        
        MemCpy((UINT8*)RamDataAddress, EmptyData, SectionSize);
    }
    
    return  Status;
}

//LEM_D20150605_IH_CapsuleCan'tKeepPAP&POP
/**
    Procedure:   RestoreBBRomholeData
    Description:  This function will restore the data to the recovery image.
    
    @param[in]UINT8*    Address

    @retval  EFI_STATUS

**/
EFI_STATUS
RestoreBBRomholeData(
	IN	UINT8*	Address
)
{
//LEM_D20150605_IH_CapsuleCan'tKeepPAP&POP
//NOT NEED AGAIN 
	EFI_STATUS	Status;
	UINTN	RamBaseAddres =0;
	UINTN	i, DataAddress=0 ,DataSize=0 ,RamDataAddress=0 ,RamDataSize=0;
	UINT32	BaseAddress;

	EFI_GUID	guidlist[]={RESTORE_GUIL_LIST};
	BaseAddress = FV_BB_BASE;


	RamBaseAddres= ((UINTN)Address+(BaseAddress - FLASH_DEVICE_BASE_ADDRESS));

	for(i=0;i<sizeof(guidlist)/sizeof(EFI_GUID);i++)
//	for(i=0;i<sizeof(guidlist)guidlist[i].Data1 != 0;i++)
	{	
		//get ram data address
		//Status = GetFFSDataAddress(guidlist[i],(UINTN)RamBaseAddres,&RamDataAddress,&RamDataSize);
		Status = GetRomHoleAddressByLEMRomLayoutProtocol(guidlist[i],(UINTN)RamBaseAddres,&RamDataAddress,&RamDataSize);
		if(EFI_ERROR(Status))	continue;
		//Status = GetFFSDataAddress(guidlist[i],BaseAddress,&DataAddress,&DataSize);
		Status = GetRomHoleAddressByLEMRomLayoutProtocol(guidlist[i],BaseAddress,&DataAddress,&DataSize);
		if(EFI_ERROR(Status))	continue;

		if(RamDataSize != DataSize) continue; //in case rom crash

		MemCpy((UINT8*)RamDataAddress,(UINT8*)DataAddress,RamDataSize);

	}


	return	Status;
}
//NOT NEED AGAIN 
//LEM_D20150605_IH_CapsuleCan'tKeepPAP&POP
 
/**
    Procedure:   KeepCriticalDataEntryPoint
    Description: Entry point of restore critical data driver.
    
    @param[in]EFI_HANDLE           ImageHandle
    @param[in]EFI_SYSTEM_TABLE    *SystemTable

    @retval  EFI_STATUS

**/
EFI_STATUS
KeepCriticalDataEntryPoint(
	IN EFI_HANDLE     ImageHandle,
	IN EFI_SYSTEM_TABLE   *SystemTable 
)
{
	EFI_STATUS	Status = EFI_SUCCESS;
	EFI_BOOT_MODE BootMode; 
	RECOVERY_IMAGE_HOB *RecoveryHob = NULL; 
	UINT8*	RamAddress;
    
    
    InitAmiLib(ImageHandle, SystemTable);
    
    //1, Check if is capsule mode
    BootMode = GetBootMode();
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] KeepCriticalDataEntryPoint \n"));
    
    LEM_DEBUG (( DEBUG_VERBOSE, "secure flash mode is %x\n",(UINT16)BootMode));
//LEM_D20160127_CZ_BBRResetoreData Start
    if((BootMode != BOOT_ON_FLASH_UPDATE)&&(BootMode != BOOT_IN_RECOVERY_MODE))
        goto Exit;
//LEM_D20160127_CZ_BBRResetoreData End
   
    //get boot image addr;;
    RecoveryHob = GetRecoveryImage(ImageHandle,SystemTable);
    if(RecoveryHob == NULL){
        Status = EFI_NOT_FOUND;
        goto Exit;
    }
    
    LEM_DEBUG (( DEBUG_INFO, "[LEM] RecoveryHob->Address %x \n",RecoveryHob->Address));
    LEM_DEBUG (( DEBUG_INFO, "[LEM] RecoveryHob->ImageSize %x \n",RecoveryHob->ImageSize));
    
    RamAddress = (UINT8*)RecoveryHob->Address;
    
    Status = RestoreBBRomholeData(RamAddress);
//LEM_D20150605_IH_CapsuleCan'tKeepPAP&POP
    Status = RestoreFVMAINRomholeData(RamAddress);
//LEM_D20150605_IH_CapsuleCan'tKeepPAP&POP
    
    
#if defined(LEM_REFLASH_KEEP_PERDISCPT_SUPPORT) && LEM_REFLASH_KEEP_PERDISCPT_SUPPORT
    //will rollback perdiscpt in next power cycle
#else
    Status = ComputracePermanentlyRemoval(RamAddress);
#endif
    
Exit:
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
