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
// $Header:LenovoPkg\Universal\BuildNaming\CopyRight.c  2013/11/05 17:33:26 Cliff $
//
// $Revision: 1 $
//
// $Date:2013/11/05 17:33:26  $
//******************************************************************************
// Revision History
// ----------------
// $Log:LenovoPkg\Universal\BuildNaming\CopyRight.c$
//
// 2. 2015/2/10 18:28:30  $
//   Modify the method to write to F_seg & add support when CSM off.
//
// 1. 2013/11/5 11:19:38 Cliff $
//   Initial Version.
// 
/**
    Name: ChassisIntrusion.c
    Description: 
 
**/
//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------

#include <AmiDxeLib.h>
#include <Token.h>
#include <Efi.h>
#include <Protocol\LegacyBios.h>
#include <Protocol\LegacyRegion.h>
#include <Library\LEMCSPLib.h>
//LEM_D20150212_SK_AddOemStrWhenCsmOFF >>>
#if defined RsdpPlus_SUPPORT && RsdpPlus_SUPPORT == 1
#include <Protocol\ManageShadowProtocol.h>
#endif
//LEM_D20150212_SK_AddOemStrWhenCsmOFF <<<
#include <Protocol\LEMPostFlagProtocol.h>
#include "Library\OEMEMLib.h"
#include <Library\LEMBoardIdsLib.h>


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern BOOLEAN	LEMIsCsmOff();
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
#define F0000_BIT       1
#define E0000_BIT       2
#define RNR_SEG_ALIGNMENT   0x10
//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
 
/**
    Procedure:   CopyRightEntryPoint
    Description: Module entry point,add copyright string. 
    
    @param[in]EFI_HANDLE         ImageHandle,
    @param[in]EFI_SYSTEM_TABLE   *SystemTable
    
    @retval EFI_STATUS
 
**/
EFI_STATUS CopyRightEntryPoint(
  IN EFI_HANDLE         ImageHandle,
  IN EFI_SYSTEM_TABLE   *SystemTable 
)
{

    EFI_STATUS  Status = EFI_SUCCESS;
#if IBM_PC_BIOS
    UINT8       RnrStr1[]= "(C)COPYRIGHT 2007 IBM CORPORATION - ALL RIGHTS RESERVED";
#else
    UINT8       RnrStr1[]= "(C)COPYRIGHT 2007 LENOVO CORPORATION - ALL RIGHTS RESERVED";
#endif
    VOID*           legX16dest = NULL;
    UINTN           legX16size = 0;
    EFI_LEGACY_BIOS_PROTOCOL *legacyBios = NULL;
    UINT8       RnrStr3[]= "LEGEND Dragon";
    UINT8       RnrStrNEC[] = "NEC";
    UINT8       RnrStr4[]= "Mob914Set";
    CHAR8       RnrStr5[50]; 
    CHAR8       *LenovoBiosVersion = CONVERT_TO_STRING(LENOVO_BIOS_Version);
    UINTN       BIOSVersionFixedAddr = 0,BIOSVersionBufferLength = 0;
    UINTN       i = 0;
    UINT8       LenovoVersionString[] = CONVERT_TO_STRING(BB_NAME);
	UINT8       *pTempZeroBuffer = NULL;
	BOOLEAN      BoardIdNEC = FALSE;
    LEM_POST_FLAG_PROTOCOL  *PostFlagProtocol = NULL;
//LEM_D20160906_CZ_Reduce_PostTime_Start	
	UINT8       *StringBuffer = NULL;
	UINT8       *StringBufferStart = NULL;
	UINT8       StringSize = 0;
//LEM_D20160906_CZ_Reduce_PostTime_End	
//LEM_D20150212_SK_AddOemStrWhenCsmOFF >>>
#if defined RsdpPlus_SUPPORT && RsdpPlus_SUPPORT == 1   
    MANAGE_SHADOW_RAM_PROTOCOL  *ManageShadowRamProtocol =NULL;
    EFI_GUID    gManageShadowRamProtocolGuid = MANAGE_SHADOW_RAM_PROTOCOL_GUID;
#endif
//LEM_D20150212_SK_AddOemStrWhenCsmOFF <<<
    BOOLEAN                     ExitToSetupFlag;
    UINTN                       DataSize;
    
    
    InitAmiLib(ImageHandle, SystemTable);
    
    DataSize = sizeof(ExitToSetupFlag);
    Status = pRS->GetVariable(
                 L"Exitflag",
                 &gManageShadowRamProtocolGuid,
                 NULL,
                 &DataSize,
                 &ExitToSetupFlag);
    if(!EFI_ERROR(Status)) return EFI_ALREADY_STARTED;
    
//LEM_D20150212_SK_AddOemStrWhenCsmOFF >>>
#if defined RsdpPlus_SUPPORT && RsdpPlus_SUPPORT == 1
    Status = pBS->LocateProtocol(&gManageShadowRamProtocolGuid, NULL, &ManageShadowRamProtocol);
    
    if(EFI_ERROR(Status)) goto Exit;
//LEM_D20160906_CZ_Reduce_PostTime_Start   
    
    Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid, NULL, &PostFlagProtocol);
    if(EFI_ERROR(Status)) PostFlagProtocol = NULL;
    
    BoardIdNEC = IsNecBoardId();
    
    Status=pBS->AllocatePool( EfiBootServicesData, 200, &StringBuffer);
    pBS->SetMem((void *)StringBuffer, 200, 0);
    StringBufferStart = StringBuffer;
    
    legX16size = sizeof(RnrStr1);
    StringBuffer += 0x10;
    MemCpy(StringBuffer, (UINT8*)&RnrStr1, legX16size);
    StringSize = (sizeof(RnrStr1)/0x10 +1)*0x10;
    StringBuffer += StringSize; 
    
    if(BoardIdNEC){
	    legX16size = sizeof(RnrStrNEC);
	    MemCpy(StringBuffer, (UINT8*)&RnrStrNEC, legX16size);
	    StringSize = (sizeof(RnrStrNEC)/0x10 +1)*0x10;
	    StringBuffer += StringSize;
    }else{
        legX16size = sizeof(RnrStr3);
        MemCpy(StringBuffer, (UINT8*)&RnrStr3, legX16size);
        StringSize = (sizeof(RnrStr3)/0x10 +1)*0x10;
        StringBuffer += StringSize; 
    }
    
    legX16size = sizeof(RnrStr4);
    MemCpy(StringBuffer, (UINT8*)&RnrStr4, legX16size);
    StringSize = (sizeof(RnrStr4)/0x10 +1)*0x10;
    StringBuffer += StringSize; 
    
    pBS->SetMem(RnrStr5, sizeof(RnrStr5) , 0);
  //  MemCpy((UINT8*)(&(RnrStr5[(sizeof(RnrStr5)-5)-(sizeof(LenovoBiosVersion)-1)])),LenovoBiosVersion,sizeof(LenovoBiosVersion)-1);
    if(BoardIdNEC){
        Sprintf(RnrStr5 ,"BIOS Rev: %s 0.0",LenovoBiosVersion);
    }else{
        Sprintf(RnrStr5 ,"LENOVO BIOS Rev: %s 0.0",LenovoBiosVersion);
    }
    legX16size = sizeof(RnrStr5);
    MemCpy(StringBuffer, (UINT8*)&RnrStr5, legX16size);
    StringSize = (sizeof(RnrStr5)/0x10 +1)*0x10;
    legX16size = StringBuffer - StringBufferStart + StringSize;   
  
    Status = ManageShadowRamProtocol->HeapToF000(StringBufferStart,16,legX16size,NULL);
  
    if( !EFI_ERROR(Status)){
        //- pBS->FreePool(StringBuffer);    //<---- Debug mode hang in here.
        pBS->FreePool(StringBufferStart);
        
        goto Exit;
    }
//LEM_D20160906_CZ_Reduce_PostTime_End    
    //RnrStr1
    legX16dest = NULL;
    legX16size = sizeof(RnrStr1);
    Status = ManageShadowRamProtocol->HeapToF000((UINT8*)&RnrStr1,16,legX16size,NULL);

    //RnrStr3
    legX16dest = NULL;
    legX16size = sizeof(RnrStr3);
    Status = ManageShadowRamProtocol->HeapToF000((UINT8*)&RnrStr3,16,legX16size,NULL);
        
    //RnrStr4
    legX16dest = NULL;
    legX16size = sizeof(RnrStr4);
    Status = ManageShadowRamProtocol->HeapToF000((UINT8*)&RnrStr4,16,legX16size,NULL);

    //RnrStr5
	pBS->SetMem(RnrStr5, sizeof(RnrStr5) , 0);
    //MemCpy((UINT8*)(&(RnrStr5[(sizeof(RnrStr5)-5)-(sizeof(LenovoBiosVersion)-1)])),LenovoBiosVersion,sizeof(LenovoBiosVersion)-1);
    if(BoardIdNEC){
        Sprintf(RnrStr5 ,"BIOS Rev: %s0.0",LenovoBiosVersion);
    }else{
        Sprintf(RnrStr5 ,"LENOVO BIOS Rev: %s0.0",LenovoBiosVersion);
    }
    legX16dest = NULL;
    legX16size = sizeof(RnrStr5)+2;
    Status=pBS->AllocatePool( EfiBootServicesData, legX16size, &pTempZeroBuffer);
    if(!EFI_ERROR(Status)) {
        MemSet(pTempZeroBuffer, legX16size, 0x00);
        Status = ManageShadowRamProtocol->HeapToF000((UINT8*)&pTempZeroBuffer,16,legX16size,NULL);
    }

    legX16size = sizeof(RnrStr5);
    legX16dest= (void*)((UINT32)(legX16dest)+1);
    Status = ManageShadowRamProtocol->HeapToF000((UINT8*)&RnrStr5,16,legX16size,NULL);
    /*
#else
    //LEM_D20150212_SK_AddOemStrWhenCsmOFF <<<
    if (LEMIsCsmOff())  goto Exit;

    Status = pBS->LocateProtocol (
                  &gEfiLegacyBiosProtocolGuid,
                  NULL,
                  &legacyBios
                  );
    if( EFI_ERROR(Status)) goto Exit;

    //
    //RnrStr1
    //
    legX16dest = NULL;
    legX16size = sizeof(RnrStr1);
    legacyBios->GetLegacyRegion(legacyBios, legX16size,0,
        RNR_SEG_ALIGNMENT, &legX16dest );
    legacyBios->CopyLegacyRegion(legacyBios, legX16size, legX16dest, RnrStr1);

    //
    //RnrStr3
    //
    legX16dest = NULL;
    legX16size = sizeof(RnrStr3);
    legacyBios->GetLegacyRegion(legacyBios, legX16size,F0000_BIT,
        RNR_SEG_ALIGNMENT, &legX16dest );

    legacyBios->CopyLegacyRegion(legacyBios, legX16size, legX16dest, RnrStr3);

    //
    //RnrStr4
    //
    legX16dest = NULL;
    legX16size = sizeof(RnrStr4);
    legacyBios->GetLegacyRegion(legacyBios, legX16size,0,
        RNR_SEG_ALIGNMENT, &legX16dest );
    legacyBios->CopyLegacyRegion(legacyBios, legX16size, legX16dest, RnrStr4);

    //
    //RnrStr5
    //
    MemCpy((UINT8*)(&(RnrStr5[(sizeof(RnrStr5)-5)-(sizeof(LenovoBiosVersion)-1)])),LenovoBiosVersion,sizeof(LenovoBiosVersion)-1);

    legX16dest = NULL;
    legX16size = sizeof(RnrStr5)+2;

    legacyBios->GetLegacyRegion(legacyBios, legX16size+RNR_SEG_ALIGNMENT,F0000_BIT,//0,   //LEM_D20130315_DL_BIOSVERSIONFSEG
        RNR_SEG_ALIGNMENT, &legX16dest );
//J_200900312_002 <<

    Status=pBS->AllocatePool( EfiBootServicesData, legX16size, &pTempZeroBuffer);
    if(!EFI_ERROR(Status)) {
        MemSet(pTempZeroBuffer, legX16size, 0x00);
        legacyBios->CopyLegacyRegion(legacyBios, legX16size, legX16dest, pTempZeroBuffer);
    }

    legX16size = sizeof(RnrStr5);
    legX16dest= (void*)((UINT32)(legX16dest)+1);
    legacyBios->CopyLegacyRegion(legacyBios, legX16size, legX16dest, RnrStr5);
    */
    
//J_200900313_006 >>
//Override Lenovo Version String to 0xFF550 cause KBL platform hang Post Set Text Mode status code 0xA2 >>
//    BIOSVersionFixedAddr = (UINTN)0xFF550;
//    BIOSVersionBufferLength = (UINTN)(0x100 - (BIOSVersionFixedAddr & 0xff));

    //Enale shadow
//    EnableDisableAllShadowWriteRoutine(1);
    
    //Clear data!
//    for(i=0;i<BIOSVersionBufferLength;i++)
//        ((UINT8*)BIOSVersionFixedAddr)[i] = 0xff;

    //Set Bios version!!!
//    MemCpy((UINT8*)BIOSVersionFixedAddr, LenovoVersionString,sizeof(LenovoVersionString)-1);
    //MemCpy((UINT8*)BIOSVersionFixedAddr + sizeof(LenovoVersionString)- 1,"US",2);
//    MemSet((UINT8*)BIOSVersionFixedAddr + sizeof(LenovoVersionString)- 1/* + 2*/, 1, 0x0d);
//    MemSet((UINT8*)BIOSVersionFixedAddr + sizeof(LenovoVersionString)- 1/* + 2*/ + 1, 1, 0x0a);

    //Disable shadow
//    EnableDisableAllShadowWriteRoutine(0);
//Override Lenovo Version String to 0xFF550 cause KBL platform hang Post Set Text Mode status code 0xA2 <<
    
Exit:
#endif
    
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
