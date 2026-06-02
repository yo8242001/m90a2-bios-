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
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "token.h"
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <LEMCommonDef.h>
#include <Library\OEMEMLib.h>
#include <OA2RomHoleData.h>
#include <Protocol\SmmCpu.h>
#include <Protocol\SmmSwDispatch2.h>
#include <Protocol\SmramRomHoleK0Protocol.h>
#include <Protocol\OemSwSmiDispatchProtocol.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
SMRAM_ROMHOLE_K0_BUFFER   *Smram_RomHole_K0_Buffer = NULL;

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    EncodeMarker_OEMSMIHandler
        
    @param EFI_OEM_SWSMI_CPU_STATE    *pOemSwSmiCpuState
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
EncodeMarker_OEMSMIHandler(
    IN OUT EFI_OEM_SWSMI_CPU_STATE    *pOemSwSmiCpuState
)
{
    Smram_RomHole_K0_Buffer->EncodeFlag = 1; //need Encode 
    return EFI_SUCCESS;
}

/**
    OA3Flag_OEMSMIHandler
        
    @param EFI_OEM_SWSMI_CPU_STATE    *pOemSwSmiCpuState
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
OA3Flag_OEMSMIHandler(
    IN OUT EFI_OEM_SWSMI_CPU_STATE    *pOemSwSmiCpuState
)
{
    Smram_RomHole_K0_Buffer->OA3Flag = 1; //need Encode 
    return EFI_SUCCESS;
}

//[Del]LEM_D20140905_IG_CombineOA2andOA3Backdoor Start
/**
    MarkerFlagSMIHandler
        
    @param EFI_HANDLE                  DispatchHandle
    @param VOID                        *Context OPTIONAL,
    @param VOID                     *CommBuffer OPTIONAL,
    @param UINTN                    *CommBufferSize OPTIONAL
    
    @retval EFI_STATUS
    
**/
//EFI_STATUS 
//MarkerFlagSMIHandler (
//    IN  EFI_HANDLE                  DispatchHandle,
//    IN  VOID                        *Context OPTIONAL,
//    IN OUT VOID                     *CommBuffer OPTIONAL,
//    IN OUT UINTN                    *CommBufferSize OPTIONAL
//)
//{
//    EFI_STATUS    Status = EFI_SUCCESS;
//    UINT32     pRandomNumBuff = 0;
//    UINTN      Cpu=(UINTN)-1;
//    UINT8      Data;
//    UINT32     EAX = 0;
//    UINTN      DateSize = 0;
//    LE_SLP20_ROMHOLE_DATA   *RomHoleData_K0 = NULL; 
//    EFI_SMM_CPU_PROTOCOL    *gSmmCpu = NULL;     
    
    
//    Status = pSmst->SmmLocateProtocol(&gEfiSmmCpuProtocolGuid, NULL, &gSmmCpu);
//    ASSERT_EFI_ERROR(Status);
//    if(EFI_ERROR(Status)) return Status;  

//    if (CommBuffer != NULL && CommBufferSize != NULL) {
//        Cpu = ((EFI_SMM_SW_CONTEXT*)CommBuffer)->SwSmiCpuIndex;
//        Data = ((EFI_SMM_SW_CONTEXT*)CommBuffer)->CommandPort;
//    }
    //
    // Found Invalid CPU number, return 
    //
//    if(Cpu == (UINTN)-1) return Status;

//    Status = gSmmCpu->ReadSaveState ( gSmmCpu, \
//                                      4, \
//                                      EFI_SMM_SAVE_STATE_REGISTER_RAX, \
//                                      Cpu, \
//                                      &EAX );                                     
//    Status = gSmmCpu->ReadSaveState ( gSmmCpu, \
//                                      4, \
//                                      EFI_SMM_SAVE_STATE_REGISTER_RSI, \
//                                      Cpu, \
//                                      &pRandomNumBuff );

//    Status = GetFFSDataAddress(gLenovoOA2RomHoleGuid,LEM_OA2_ROMHOLE_FV_ADDR,&(UINTN)RomHoleData_K0,&DateSize);
//    if(EFI_ERROR(Status)) return Status;

//    EAX &= 0xffff0000;
//    EAX |= 0x000001aa;

//     Smram_RomHole_K0_Buffer->OA3BackDoorFlag = 1; 

//    if(!MemCmp((UINT8*)pRandomNumBuff,RomHoleData_K0->Random_Number,8))
//    { 
//        EAX &= 0xffff00ff;
//        Smram_RomHole_K0_Buffer->SLP20MarkerFlag = 1; 
//    }
    
//    Status = gSmmCpu->WriteSaveState ( gSmmCpu, \
//                                      4, \
//                                      EFI_SMM_SAVE_STATE_REGISTER_RAX, \
//                                      Cpu, \
//                                      &EAX ); 
//    return Status;                                          
//}
//[Del]LEM_D20140905_IG_CombineOA2andOA3Backdoor End

/**
    InSmmFunction
        
    @param EFI_HANDLE       ImageHandle,
    @param EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
InSmmFunction(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
    )
{
    EFI_STATUS          Status = EFI_SUCCESS;
    EFI_HANDLE          Handle = NULL;
    EFI_OEM_SWSMI_DISPATCH_PROTOCOL  *pOemSwSmiDispatchProtocol = NULL;
    EFI_OEM_SWSMI_DISPATCH_CONTEXT EncodeMarkerBiosSwContext = { \
                                        EncodeMarker_SW_SMI_VALUE,
                                        OemSwSmiValueWidthByte ,
                                        EncodeMarker_OEMSMIHandler};
    EFI_OEM_SWSMI_DISPATCH_CONTEXT OA3FlagBiosSwContext = { \
                                        OA3Flag_SW_SMI_VALUE,
                                        OemSwSmiValueWidthByte ,
                                        OA3Flag_OEMSMIHandler};
    
    InitAmiSmmLib( ImageHandle, SystemTable );
    
    Status = pSmst->SmmLocateProtocol( &gEfiOemSwSmiDispatchProtocolGuid, NULL, &pOemSwSmiDispatchProtocol );
    if(EFI_ERROR(Status)) return Status;
    
    // allocate buffer and init to 0
    pSmst->SmmAllocatePool(EfiRuntimeServicesData, sizeof(SMRAM_ROMHOLE_K0_BUFFER), &Smram_RomHole_K0_Buffer);
    MemSet(Smram_RomHole_K0_Buffer, sizeof(SMRAM_ROMHOLE_K0_BUFFER), 0);
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LL] Smram_RomHole_K0_Buffer addr=%x\n",Smram_RomHole_K0_Buffer)); 
    
    // install Smram_RomHole_K0 protocol to SMM  
    Status = pSmst->SmmInstallProtocolInterface (
                    &Handle,
                    &gSmramRomHoleK0ProtocolGuid,
                    EFI_NATIVE_INTERFACE,
                    Smram_RomHole_K0_Buffer
                    );
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LL]Install Smram_RomHole_K0_Buffer=%r\n", Status));
    
    //register Swsmi
    Status = pOemSwSmiDispatchProtocol->Register(
            pOemSwSmiDispatchProtocol,
            &EncodeMarkerBiosSwContext,
            &Handle
    );
    if(EFI_ERROR(Status)) return Status;
    
    //register Swsmi
    Status = pOemSwSmiDispatchProtocol->Register(
            pOemSwSmiDispatchProtocol,
            &OA3FlagBiosSwContext,
            &Handle
    );
    if(EFI_ERROR(Status)) return Status;

//[Del]LEM_D20140905_IG_CombineOA2andOA3Backdoor Start
//    SwContext.SwSmiInputValue    = SetMarkerFlag_SW_SMI_VALUE; //0x55;
//    Status = pSwDispatch->Register(pSwDispatch, MarkerFlagSMIHandler, &SwContext, &Handle);
//    if(EFI_ERROR(Status)){
//       return  EFI_SUCCESS;          
//    }
//[Del]LEM_D20140905_IG_CombineOA2andOA3Backdoor End
       
    return EFI_SUCCESS;
}

/**
    InstallSmramRomHoleK0Protocol
        
    @param EFI_HANDLE       ImageHandle,
    @param EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
InstallSmramRomHoleK0Protocol(
        IN EFI_HANDLE       ImageHandle,
        IN EFI_SYSTEM_TABLE *SystemTable
)
{
    InitAmiLib(ImageHandle, SystemTable);
    return InitSmmHandler(ImageHandle, SystemTable, InSmmFunction, NULL);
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
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************

