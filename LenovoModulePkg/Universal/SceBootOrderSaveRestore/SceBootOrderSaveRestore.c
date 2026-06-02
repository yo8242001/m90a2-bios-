//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2019, American Megatrends Software(KunShan) Co.,Ltd.  **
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
//**                     (C)Copyright 1984-2019  Lenovo Group                 **
//**                                                                          **
//**                               All Rights Reserved                        **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
//**                                                                          **
//**                            Phone: 86-10-58868888                         **
//**                                                                          **
//******************************************************************************
//******************************************************************************

/** SceBootOrderSaveRestore.c
 * 
 * This file implements SMI handler to save and restore the boot order data
 * This SMI handler will be invoked from any utility.
 * 
 **/
#include <Token.h>
#include <Uefi.h>
#include <LemProductType.h>
#include <Library/BaseLib.h>
#include <Library/DebugLib.h>
#include <Library/UefiLib.h>
#include <Library/IoLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Guid/SmmVariableCommon.h>
#if defined ExBootSequence_SUPPORT && ExBootSequence_SUPPORT == 1
#include "..\ExBootSequence\ExBootSequenceGuid.h"
#else
#include <Guid/OemExBootOrderGuid.h>
#endif
#include <Library/AmiBufferValidationLib.h>
#include <Protocol/SmmBase2.h>
#include <Protocol/SmmSwDispatch2.h>
#include <Protocol/OemSwSmiDispatchProtocol.h>
#include <Protocol/SmmVariable.h>
#include <GenericVar.h>

// macro declarations
#define MAX_BOOT_ORDER_VAR_NAME_LENGTH    32
#define SCE_BOOT_ORDER_TABLE_SIGNATURE    SIGNATURE_64 ('L','E','M','B','T','O','R','D')
#define SAVE_BOOT_ORDER_SUBFUNCTION       0x01
#define RESTORE_BOOTORDER_SUBFUNCTION     0x02
#define CARRY_FLAG                        1
#define BOOT_ORDER_MODIFIED               0x10001


// structure declaration
#pragma pack(1)

typedef struct _REG_BLOCK {
    UINT32 EAX;
    UINT32 EBX;
    UINT32 ECX;
    UINT32 EDX;
    UINT32 ESI;
    UINT32 EDI;
    UINT32 EFLAGS;
    UINT16 ES;
    UINT16 CS;
    UINT16 SS;
    UINT16 DS;
    UINT16 FS;
    UINT16 GS;
    UINT32 EBP;
    UINT32 ESP;
} REG_BLOCK;

typedef struct _SCE_BOOT_ORDER_TABLE_HEADER
{
    UINT64    Signature;
    UINTN     BootOrderDataLength;     // Boot order length without header
    UINT8     Data[1];                 // Extended data
}SCE_BOOT_ORDER_TABLE_HEADER;

typedef struct _BOOT_ORDER_NVRAM_DATA
{
    CHAR16    BootOrderVarName[MAX_BOOT_ORDER_VAR_NAME_LENGTH];
    UINTN     Varsize;
    UINT8     Data[1];                 // Extended data
}BOOT_ORDER_NVRAM_DATA;

#pragma pack()

// Global variable declarations

EFI_SMM_BASE2_PROTOCOL          *gSmmBase2;
EFI_SMM_SYSTEM_TABLE2           *gSmst2;
EFI_SMM_VARIABLE_PROTOCOL       *gSmmVarProtocol;

/** Calculates and returns the boot order data size.

 *  @retval UINTN
 */
UINTN
GetBootOrderDataSize () {
    
    EFI_STATUS       Status;
    UINTN            BootOrderDataSize = 0;
    UINTN            VarSize = 0;
#if defined ExBootSequence_SUPPORT && ExBootSequence_SUPPORT == 1
    
    Status = EFI_SUCCESS;
    VarSize = 0;
    Status = gSmmVarProtocol->SmmGetVariable(
                        ExPrimaryBootSequenceVarName,
                        &gExBootManagerGuid,
                        NULL,
                        &VarSize,
                        NULL
                        );
    
    if(Status == EFI_BUFFER_TOO_SMALL) {
        BootOrderDataSize += (OFFSET_OF (BOOT_ORDER_NVRAM_DATA, Data)) + VarSize;
    }
    
    Status = EFI_SUCCESS;
    VarSize = 0;
    Status = gSmmVarProtocol->SmmGetVariable(
                        ExExcludeBootOptionVarName,
                        &gExBootManagerGuid,
                        NULL,
                        &VarSize,
                        NULL
                        );
    
    if(Status == EFI_BUFFER_TOO_SMALL) {
        BootOrderDataSize += (OFFSET_OF (BOOT_ORDER_NVRAM_DATA, Data)) + VarSize;
    }
    
#else
    UINT8            Index = 0,ProductType;
    CHAR16           *OemExBootOrderItemVarName[] = {\
                            ExPrimaryBootOrderVarName, \
                            ExErrorBootOrderVarName, \
                            ExAutoMaticBootOrderVarName, \
                            ExManufactureBootOrderVarName};
    
    LEM_GET_PRODUCT_TYPE(&ProductType);

    for(Index = 0; Index < OEM_EX_BOOT_ORDER_NUMBER; Index++)
    {
        if((ProductType == LNV_PRODUCT_CONSUMER) && (Index == 1 || Index == 2 ) ) {
            continue;
        }
        Status = EFI_SUCCESS;
        VarSize = 0;
        Status = gSmmVarProtocol->SmmGetVariable(
                            OemExBootOrderItemVarName[Index],
                            &gExBootManagerGuid,
                            NULL,
                            &VarSize,
                            NULL
                            );
        if(Status == EFI_BUFFER_TOO_SMALL) {
            BootOrderDataSize += (OFFSET_OF (BOOT_ORDER_NVRAM_DATA, Data)) + VarSize;
        }
    }
#endif
    
    LEM_DEBUG((DEBUG_VERBOSE,"BootOrderDataSize:%x\n", BootOrderDataSize));
    return BootOrderDataSize;
}
/** Fills boot order data in the address referred by BootOrderData.
 * 
 *  @param BootOrderData          - starting address
    @param BootOrderDataSize      - length.

          
 *  @retval EFI_STATUS
 */
EFI_STATUS
FillBootOrderData(
    UINT8       *BootOrderData,
    UINTN       BootOrderDataSize) 
{
    EFI_STATUS       Status;
    UINTN            VarSize = 0;
    BOOT_ORDER_NVRAM_DATA   *BootOrderNvramDataPtr = (BOOT_ORDER_NVRAM_DATA*) BootOrderData;
#if defined ExBootSequence_SUPPORT && ExBootSequence_SUPPORT == 1
    UINT8            MfgFlag = 1;

    VarSize = sizeof(UINT8);
    Status = gSmmVarProtocol->SmmGetVariable(
                        ManufactureModeVarName,
                        &gEfiManufactureModeVarGuid,
                        NULL,
                        &VarSize,
                        &MfgFlag
                        );
    if(EFI_ERROR(Status)) MfgFlag = 1;

    SetMem(BootOrderData,BootOrderDataSize,0);
    
    Status = EFI_SUCCESS;
    VarSize = 0;
    
    Status = gSmmVarProtocol->SmmGetVariable(
                        ExPrimaryBootSequenceVarName,
                        &gExBootManagerGuid,
                        NULL,
                        &VarSize,
                        NULL
                        );
    if(Status == EFI_BUFFER_TOO_SMALL) {
        StrCpyS(BootOrderNvramDataPtr->BootOrderVarName,
                MAX_BOOT_ORDER_VAR_NAME_LENGTH,
                ExPrimaryBootSequenceVarName);
        
        Status = gSmmVarProtocol->SmmGetVariable(
                        ExPrimaryBootSequenceVarName,
                        &gExBootManagerGuid,
                        NULL,
                        &VarSize,
                        &BootOrderNvramDataPtr->Data
                        );
        ASSERT_EFI_ERROR(Status);
        LEM_DEBUG((DEBUG_VERBOSE,"SmmGetVariable Variable:%s Status:%r\n",ExPrimaryBootSequenceVarName,Status));
        if(!EFI_ERROR(Status)) {
            if(MfgFlag)
                BootOrderNvramDataPtr->Varsize = 0;
            else
                BootOrderNvramDataPtr->Varsize = VarSize;
            
            BootOrderNvramDataPtr = (BOOT_ORDER_NVRAM_DATA*)((UINT8*)BootOrderNvramDataPtr + \
                                        (OFFSET_OF (BOOT_ORDER_NVRAM_DATA, Data)) + VarSize);
        }
    }
    
    Status = EFI_SUCCESS;
    VarSize = 0;
    
    Status = gSmmVarProtocol->SmmGetVariable(
                        ExExcludeBootOptionVarName,
                        &gExBootManagerGuid,
                        NULL,
                        &VarSize,
                        NULL
                        );
    if(Status == EFI_BUFFER_TOO_SMALL) {
        StrCpyS(BootOrderNvramDataPtr->BootOrderVarName,
                MAX_BOOT_ORDER_VAR_NAME_LENGTH,
                ExExcludeBootOptionVarName);
        
        Status = gSmmVarProtocol->SmmGetVariable(
                        ExExcludeBootOptionVarName,
                        &gExBootManagerGuid,
                        NULL,
                        &VarSize,
                        &BootOrderNvramDataPtr->Data
                        );
        ASSERT_EFI_ERROR(Status);
        LEM_DEBUG((DEBUG_VERBOSE,"SmmGetVariable Variable:%s Status:%r\n",ExPrimaryBootSequenceVarName,Status));
        if(!EFI_ERROR(Status)) {
            if(MfgFlag)
                BootOrderNvramDataPtr->Varsize = 0;
            else
                BootOrderNvramDataPtr->Varsize = VarSize;
        }
    }
    
#else
    UINT8            Index = 0,ProductType;
    CHAR16           *OemExBootOrderItemVarName[] = {\
                            ExPrimaryBootOrderVarName, \
                            ExErrorBootOrderVarName, \
                            ExAutoMaticBootOrderVarName, \
                            ExManufactureBootOrderVarName};

    
    SetMem(BootOrderData,BootOrderDataSize,0);
    LEM_GET_PRODUCT_TYPE(&ProductType);

    for(Index=0; Index < OEM_EX_BOOT_ORDER_NUMBER; Index++)
    {
        if((ProductType == LNV_PRODUCT_CONSUMER) && (Index == 1 || Index == 2)) {
            continue;
        }
        Status = EFI_SUCCESS;
        VarSize = 0;

        Status = gSmmVarProtocol->SmmGetVariable(
                            OemExBootOrderItemVarName[Index],
                            &gExBootManagerGuid,
                            NULL,
                            &VarSize,
                            NULL
                            );
       
        if(Status == EFI_BUFFER_TOO_SMALL) {
            
            StrCpyS(BootOrderNvramDataPtr->BootOrderVarName,
                    MAX_BOOT_ORDER_VAR_NAME_LENGTH,
                    OemExBootOrderItemVarName[Index]);
            
            Status = gSmmVarProtocol->SmmGetVariable(
                            OemExBootOrderItemVarName[Index],
                            &gExBootManagerGuid,
                            NULL,
                            &VarSize,
                            &BootOrderNvramDataPtr->Data
                            );
            ASSERT_EFI_ERROR(Status);
            LEM_DEBUG((DEBUG_VERBOSE,"SmmGetVariable Variable:%s Status:%r\n",OemExBootOrderItemVarName[Index],Status));
            if(!EFI_ERROR(Status)) {
                BootOrderNvramDataPtr->Varsize = VarSize;
                BootOrderNvramDataPtr = (BOOT_ORDER_NVRAM_DATA*)((UINT8*)BootOrderNvramDataPtr + \
                                            (OFFSET_OF (BOOT_ORDER_NVRAM_DATA, Data)) + VarSize);
            }
        }
    }
#endif   
 
    return Status;
}
/** Update the boot order data from the input address and 
 *  do Set it to NVRAM.
 * 
 *  @param BootOrderData          - starting address
    @param BootOrderDataSize      - length.
    @param BootOrderUpdatedFlag   - Flag to indicate whether boot order NVRAM
                                    modification.

 *  @retval EFI_STATUS
 */
EFI_STATUS
UpdateBootOrderNvram(
    UINT8       *BootOrderData,
    UINTN       BootOrderDataSize,
    BOOLEAN     *BootOrderUpdatedFlag) 
{
    EFI_STATUS              Status;
    UINTN                   VarSize = 0;
	BOOT_ORDER_NVRAM_DATA   *BootOrderNvramDataPtr = (BOOT_ORDER_NVRAM_DATA*) BootOrderData;
	
#if defined ExBootSequence_SUPPORT && ExBootSequence_SUPPORT == 1
	
	VarSize = BootOrderNvramDataPtr->Varsize;
	
	if(VarSize == 0) return EFI_SUCCESS;
	
    Status = gSmmVarProtocol->SmmSetVariable(L"BackupExPrimaryBootSequence",
                                             &gLenovoGlobalVariableGuid,
                                             EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                                             VarSize,
                                             (UINT8*)&BootOrderNvramDataPtr->Data
                                             );
    LEM_DEBUG((DEBUG_VERBOSE,"SetVariable Status:%r\n",Status));
    ASSERT_EFI_ERROR(Status);
    
    BootOrderNvramDataPtr = (BOOT_ORDER_NVRAM_DATA*)((UINT8*)BootOrderNvramDataPtr + (OFFSET_OF (BOOT_ORDER_NVRAM_DATA, Data))+ VarSize);
    
    VarSize = BootOrderNvramDataPtr->Varsize;
    Status = gSmmVarProtocol->SmmSetVariable(ExExcludeBootOptionVarName,\
                                             &gExBootManagerGuid,\
                                             EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                                             VarSize,
                                             (UINT8*)&BootOrderNvramDataPtr->Data
                                             );
    LEM_DEBUG((DEBUG_VERBOSE,"SetVariable Status:%r\n",Status));
    ASSERT_EFI_ERROR(Status);
    
    *BootOrderUpdatedFlag = TRUE;

	
#else
    UINTN                   InputVarSize = 0;
    UINT8                   *CurrentBootOrderData = NULL;
    
    while(BootOrderDataSize) {
        // First check whether there is NVRAM variable present in this system 
        // with this name.
        InputVarSize = BootOrderNvramDataPtr->Varsize;
        VarSize = 0;
        Status = gSmmVarProtocol->SmmGetVariable(
                        BootOrderNvramDataPtr->BootOrderVarName,
                        &gExBootManagerGuid,
                        NULL,
                        &VarSize,
                        CurrentBootOrderData
                        );
        if(EFI_ERROR(Status) && (Status != EFI_BUFFER_TOO_SMALL)) {
            LEM_DEBUG((DEBUG_VERBOSE,"GetVariable:%s Status:%r\n", BootOrderNvramDataPtr->BootOrderVarName,Status));
            return EFI_INVALID_PARAMETER;
        }
        // Check if there is change in NVRAM data, if there is no change skip setting
        // the NVRAM variable.
        if(VarSize == InputVarSize) {
            // Allocate memory for the variable
            Status = gSmst2->SmmAllocatePool ( EfiRuntimeServicesData, 
                                               VarSize,
                                               (VOID**)&CurrentBootOrderData);
            if( EFI_ERROR(Status) ) {
               ASSERT_EFI_ERROR(Status);
               return Status;
            }
            Status = gSmmVarProtocol->SmmGetVariable(
                                    BootOrderNvramDataPtr->BootOrderVarName,
                                    &gExBootManagerGuid,
                                    NULL,
                                    &VarSize,
                                    CurrentBootOrderData
                                    );
            if( EFI_ERROR(Status) ) {
               ASSERT_EFI_ERROR(Status);
               gSmst2->SmmFreePool(CurrentBootOrderData);
               return Status;
            }
        }
        // Check for change in NVRAM data.
        if((VarSize != InputVarSize) || \
            ((VarSize == InputVarSize) && CompareMem(BootOrderNvramDataPtr->Data,CurrentBootOrderData,VarSize)) ) {
            Status = gSmmVarProtocol->SmmSetVariable(BootOrderNvramDataPtr->BootOrderVarName,
                      &gExBootManagerGuid,
                      EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                      InputVarSize,
                      (UINT8*)&BootOrderNvramDataPtr->Data
                     );
            LEM_DEBUG((DEBUG_VERBOSE,"SetVariable:%s Status:%r\n",BootOrderNvramDataPtr->BootOrderVarName,Status));
            *BootOrderUpdatedFlag = TRUE;
            ASSERT_EFI_ERROR(Status);
        }
        
        BootOrderDataSize -= (OFFSET_OF (BOOT_ORDER_NVRAM_DATA, Data)) + InputVarSize;
        BootOrderNvramDataPtr = (BOOT_ORDER_NVRAM_DATA*)((UINT8*)BootOrderNvramDataPtr +\
                                            (OFFSET_OF (BOOT_ORDER_NVRAM_DATA, Data))+ InputVarSize);
        if(CurrentBootOrderData != NULL) {
            gSmst2->SmmFreePool(CurrentBootOrderData);
            CurrentBootOrderData = NULL;
        }
    }
#endif    

    return Status;
}
/**
    SceBootOrderSaveRestore SMI handler which implements two sub functions to 
    save and restore the boot order. Uses CPU save state registers to 
    obtain the passed boot order data and saves to boot order NVRAM variable.
    
    @param EFI_OEM_SWSMI_CPU_STATE

    @retval EFI_STATUS

**/
EFI_STATUS 
EFIAPI
SceBootOrderSaveRestoreSMIHandler (
    IN OUT EFI_OEM_SWSMI_CPU_STATE    *OemSwSmiCpuState
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    SCE_BOOT_ORDER_TABLE_HEADER     *SceBootOrderTable = NULL;
    UINTN                           BootOrderDataSize = 0;
    REG_BLOCK                       *RegBlockPtr = NULL;
    BOOLEAN                         BootOrderUpdatedFlag = FALSE;
    
    // ESI contains the Buffer passed by the SCE tool.
    // This buffer contains Register block followed by SCE boot order table.
    if (EFI_ERROR(AmiValidateMemoryBuffer((VOID*)OemSwSmiCpuState->RegESI, sizeof(REG_BLOCK)))) {
        return EFI_SUCCESS;
    }
    RegBlockPtr = (REG_BLOCK*)OemSwSmiCpuState->RegESI;
    LEM_DEBUG(( DEBUG_VERBOSE,"SceBootOrderSaveRestoreSMIHandler SubFunction:%x\n", RegBlockPtr->EAX));
    switch((RegBlockPtr->EAX & 0xff)) {

        case SAVE_BOOT_ORDER_SUBFUNCTION:
            
            // Address of the VARIABLE_BLOCK parameter block
            SceBootOrderTable = (SCE_BOOT_ORDER_TABLE_HEADER*)RegBlockPtr->EBX;
            
            // check address range to avoid TSEG area (return EFI_ACCESS_DENIED)
            Status = AmiValidateMemoryBuffer((VOID*)SceBootOrderTable, \
                            sizeof(SCE_BOOT_ORDER_TABLE_HEADER));
            if (EFI_ERROR(Status)) {
                break;
            }
            // Now Validate the SCE boot order table header signature.
            if(SceBootOrderTable->Signature != SCE_BOOT_ORDER_TABLE_SIGNATURE) {
                Status  = EFI_INVALID_PARAMETER;
                break;
            }
            //Get the size of Whole boot order data.
            BootOrderDataSize = GetBootOrderDataSize();
            if(!BootOrderDataSize) {
                Status = EFI_UNSUPPORTED;
                break;
            }
            if(!SceBootOrderTable->BootOrderDataLength || \
                    SceBootOrderTable->BootOrderDataLength < BootOrderDataSize) {
                Status = EFI_BUFFER_TOO_SMALL;
                SceBootOrderTable->BootOrderDataLength = BootOrderDataSize;
                LEM_DEBUG(( DEBUG_VERBOSE,"Required BootOrderDataLength:%x\n",BootOrderDataSize));
                break;
            }
            // check address range to avoid TSEG area (return EFI_ACCESS_DENIED)
            Status = AmiValidateMemoryBuffer((VOID*)SceBootOrderTable->Data, BootOrderDataSize);
            if (EFI_ERROR(Status)) break;

            Status = FillBootOrderData((UINT8*)SceBootOrderTable->Data, BootOrderDataSize);
            SceBootOrderTable->BootOrderDataLength = BootOrderDataSize;
            break;

        case RESTORE_BOOTORDER_SUBFUNCTION:
            // Address of the VARIABLE_BLOCK parameter block
            SceBootOrderTable = (SCE_BOOT_ORDER_TABLE_HEADER*)RegBlockPtr->EBX;
            
            // check address range to avoid TSEG area (return EFI_ACCESS_DENIED)
            Status = AmiValidateMemoryBuffer((VOID*)(UINTN)SceBootOrderTable, \
                    sizeof(SCE_BOOT_ORDER_TABLE_HEADER));
            if (EFI_ERROR(Status)) {
                break;
            }
            // Now Validate the SCE boot order table header signature.
            if(SceBootOrderTable->Signature != SCE_BOOT_ORDER_TABLE_SIGNATURE) {
                Status  = EFI_INVALID_PARAMETER;
                break;
            }
            
            BootOrderDataSize = SceBootOrderTable->BootOrderDataLength;
            // check address range to avoid TSEG area (return EFI_ACCESS_DENIED)
            Status = AmiValidateMemoryBuffer((VOID*)(UINTN)SceBootOrderTable->Data, \
                                            BootOrderDataSize);
            if (EFI_ERROR(Status)) break;
            
            // check address range to avoid TSEG area (return EFI_ACCESS_DENIED)
            Status = AmiValidateMemoryBuffer((VOID*)(UINTN)SceBootOrderTable->Data, \
                                        BootOrderDataSize);
            if (!EFI_ERROR(Status)) {
                Status = UpdateBootOrderNvram((UINT8*)(UINTN)SceBootOrderTable->Data,\
                                     BootOrderDataSize,&BootOrderUpdatedFlag);
            }
            break;

        default: 
            Status = EFI_INVALID_PARAMETER;
            break;
    }
    
    LEM_DEBUG((DEBUG_VERBOSE,"SceBootOrderSaveRestore SMI handler final Status:%r\n", Status));
    LEM_DEBUG((DEBUG_VERBOSE,"RegBlockPtr input EAX %x, EFLAGS %x, ECX %x  \n", RegBlockPtr->EAX, RegBlockPtr->EFLAGS, RegBlockPtr->ECX ));
    
    RegBlockPtr->EAX &= 0x00;
    RegBlockPtr->ECX &= 0x00;
    if (EFI_ERROR(Status)) {
        RegBlockPtr->EFLAGS |= CARRY_FLAG;  // set CF
        // Conversion of the EFI Status to standard INT 0x15 error codes.
        RegBlockPtr->EAX |= (Status | 0x80);
    } else {
        RegBlockPtr->EFLAGS &= ~CARRY_FLAG; // clear CF
        // Flag for utilities indication to know about the boot order modification,
        // Should be used only during RESTORE_BOOTORDER_SUBFUNCTION SMI.
        if(BootOrderUpdatedFlag) {
            RegBlockPtr->ECX = BOOT_ORDER_MODIFIED;
        }
    }
    
    LEM_DEBUG((DEBUG_VERBOSE,"RegBlockPtr output EAX %x, EFLAGS %x, ECX %x  \n", RegBlockPtr->EAX, RegBlockPtr->EFLAGS, RegBlockPtr->ECX ));
    
    return  EFI_SUCCESS;
}
/**
    Loads SceBootOrderSaveRestore SMM module into SMM and registers SMI handler
    which will be used by SCE tool to save and restore the Boot order data.

    @param ImageHandle,
    @param *SystemTable

    @retval EFI_STATUS

**/
EFI_STATUS
EFIAPI
SceBootOrderSaveRestoreEntry(
    IN EFI_HANDLE ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS                        Status;
    EFI_HANDLE                        Handle;
    EFI_OEM_SWSMI_DISPATCH_PROTOCOL   *OemSwSmiDispatch = NULL;
    EFI_OEM_SWSMI_DISPATCH_CONTEXT    SwSmiContext = { \
                                         SCE_BOOT_ORDER_SW_SMI_VALUE,
                                         OemSwSmiValueWidthByte,
                                         SceBootOrderSaveRestoreSMIHandler};
    
    Status = gBS->LocateProtocol(&gEfiSmmBase2ProtocolGuid, NULL, (VOID**)&gSmmBase2);
    if (EFI_ERROR(Status)) {
        return EFI_SUCCESS;
    }

    Status = gSmmBase2->GetSmstLocation (gSmmBase2, &gSmst2);
    if (EFI_ERROR(Status)) {
        return EFI_SUCCESS;
    }

    Status = gSmst2->SmmLocateProtocol( \
                            &gEfiOemSwSmiDispatchProtocolGuid, NULL, &OemSwSmiDispatch);

    ASSERT_EFI_ERROR(Status);
    if (EFI_ERROR(Status)) {
       return EFI_SUCCESS;
    }

    //Register SW SMI handler using EFI_OEM_SWSMI_DISPATCH_PROTOCOL.
    Status = OemSwSmiDispatch->Register(
                        OemSwSmiDispatch,
                        &SwSmiContext,
                        &Handle
                        );
    
    ASSERT_EFI_ERROR(Status);
    if (EFI_ERROR(Status)) {
       return EFI_SUCCESS;
    }

    Status =  gSmst2->SmmLocateProtocol(&gEfiSmmVariableProtocolGuid, \
                                NULL, \
                                (void **)&gSmmVarProtocol);
    
    return EFI_SUCCESS;
}
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                    (C)Copyright 1984-2019  Lenovo Group                  **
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
//**  (C)Copyright 1985-2019, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
