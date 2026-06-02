//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
/** 
    @file SmmWifiToolDriver.c
    SMM Wi-Fi Tool Driver main file.

**/

#include "SmmWifiToolDriver.h"
#include "AmiWifiManagerProtocol.h"
#include "WifiCfgRwLib.h"
#include "Wifi.h"

STATIC EFI_SMM_CPU_PROTOCOL      *gSmmCpu = NULL;
STATIC EFI_SMM_VARIABLE_PROTOCOL *gSmmVar = NULL;
STATIC UINT8 gTotalCount = 0;

/**
    Loop through the Wifi high priority AP variables and
    determine if it is empty, if so, return TRUE and it's number.

    @param[out]  EmptyApNum         The pointer to the returned number.
    @param[out]  HiPriApXXName[]    The pointer to array of CHAR16* high priority AP variable name.
    @param[in]   HiPriApXXNameSize  The string size of high priority AP variable name.

    @retval TRUE  Find the high priority AP variable that is empty.
    @retval FALSE None of the high priority AP variables are empty.

**/
STATIC
BOOLEAN
GetEmptyApNum (
       OUT UINT8  *EmptyApNum,
       OUT CHAR16 HiPriApXXName[],
    IN     UINTN  HiPriApXXNameSize
    )
{
    EFI_STATUS Status;
    UINT8 ApIdx;
    UINTN VarSize;

    for (ApIdx = 0; ApIdx < AMI_HI_PRI_APXX_MAX_COUNT; ApIdx++) {
        VarSize = 0;
        UnicodeSPrint (HiPriApXXName, HiPriApXXNameSize, AMI_HI_PRI_APXX_VARIABLE_NAME, ApIdx);
        HiPriApXXName[HiPriApXXNameSize - 1] = L'\0';

        Status = WifiCfgRead (
                    HiPriApXXName,
                    NULL,
                    &VarSize
                    );
        if (Status != EFI_BUFFER_TOO_SMALL || VarSize == 0) {
            *EmptyApNum = ApIdx;
            return TRUE;
        }
    }

    return FALSE;
}

/**
    Update the new AP order content to the Wifi high priority AP order list,
    and push it to the first priority.

    @param[in] HiPriApOrder         The pointer to the Wifi high priority AP order.
    @param[in] NewApOrderContent    The pointer to the new AP order content.

    @retval NewHiPriApOrder  If update the list succeed.
    @retval NULL             Failed to update the list.

**/
STATIC
AMI_HI_PRI_AP_ORDER *
AddContentToApOrder (
    IN AMI_HI_PRI_AP_ORDER         *HiPriApOrder,
    IN AMI_HI_PRI_AP_ORDER_CONTENT *NewApOrderContent
    )
{
    AMI_HI_PRI_AP_ORDER *NewHiPriApOrder = NULL;

    if ((HiPriApOrder == NULL) || (NewApOrderContent == NULL)) {
        return NULL;
    }

    if (HiPriApOrder->Count >= AMI_HI_PRI_APXX_MAX_COUNT) {
        return NULL;
    }

    NewHiPriApOrder = (AMI_HI_PRI_AP_ORDER *) AllocateZeroPool (
            sizeof (AMI_HI_PRI_AP_ORDER) +
            ((HiPriApOrder->Count + 1) * sizeof (AMI_HI_PRI_AP_ORDER_CONTENT))
            );

    NewHiPriApOrder->Enable = HiPriApOrder->Enable;
    NewHiPriApOrder->Count  = HiPriApOrder->Count + 1;
    CopyMem (
        &NewHiPriApOrder->Order[0],
        NewApOrderContent,
        sizeof (AMI_HI_PRI_AP_ORDER_CONTENT)
        );
    CopyMem (
        &NewHiPriApOrder->Order[1],
        &HiPriApOrder->Order[0],
        (sizeof (AMI_HI_PRI_AP_ORDER_CONTENT) * HiPriApOrder->Count)
        );

    return NewHiPriApOrder;
}

/**
    SMI handler for Wi-Fi tool.

    @param[in]     DispatchHandle  The unique handle assigned to this handler by SmiHandlerRegister().
    @param[in]     Context         Points to an optional handler context which was specified when the
                                   handler was registered.
    @param[in,out] CommBuffer      A pointer to a collection of data in memory that will be conveyed from a non-SMM
                                   environment into an SMM environment. The buffer must be contiguous, physically
                                   mapped, and be a physical address.
    @param[in,out] CommBufferSize  The size of the CommBuffer.

    @retval EFI_SUCCESS            The interrupt was handled and quiesced.

**/
EFI_STATUS
EFIAPI
SmmWifiToolHandler (
    IN      EFI_HANDLE  DispatchHandle,
    IN      CONST VOID  *Context OPTIONAL,
    IN  OUT VOID        *CommBuffer OPTIONAL,
    IN  OUT UINTN       *CommBufferSize OPTIONAL
    )
{
    EFI_STATUS          Status;
    UINT8               SmiNumber;
    UINT8               EmptyApNum;
    UINTN               CpuIndex;
    UINTN               OrderIndex;
    UINTN               OrderVarSize    = 0;
    UINTN               PropertyVarSize = 0;
    UINTN               Rbx;
    UINT32              Sum32;
    EFI_GUID            CfgVariableGuid = WIFI_CFG_VARIABLE_GUID;
    WIFI_PROPERTY       *Property       = NULL;
    WIFI_PROPERTY       *BiosProperty   = NULL;
    AMI_HI_PRI_AP_ORDER *HiPriOrder     = NULL;
    AMI_HI_PRI_AP_ORDER *NewHiPriOrder  = NULL;

    AMI_HI_PRI_AP_ORDER_CONTENT NewApOrderContent;
    CHAR16 HiPriApXXName[AMI_HI_PRI_APXX_VARIABLE_NAME_LEN];

    CONST UINT32 VariableAttributes = AMI_HI_PRI_AP_VARIABLE_ATTR;

    SmiNumber = ((EFI_SMM_SW_CONTEXT*)CommBuffer)->CommandPort;
    if (SmiNumber != WIFI_TOOL_SMI_NUMBER) {
        return EFI_SUCCESS;
    }

    CpuIndex = ((EFI_SMM_SW_CONTEXT*)CommBuffer)->SwSmiCpuIndex;
    if  (CpuIndex == (UINTN) - 1) {
        return EFI_SUCCESS;
    }

    Status = gSmmCpu->ReadSaveState (
        gSmmCpu,
        4, // 4 Bytes, 32-Bit
        EFI_SMM_SAVE_STATE_REGISTER_RBX,
        CpuIndex,
        &Rbx
        );
    if (EFI_ERROR(Status)) {
        return EFI_SUCCESS;
    }

    Status = AmiValidateMemoryBuffer ((VOID *)Rbx, sizeof (WIFI_PROPERTY_HDR));
    if (EFI_ERROR(Status)) {
        return EFI_SUCCESS;
    }

    Property = (WIFI_PROPERTY *)Rbx;
    if (Property->Hdr.Signature != WIFI_PROPERTY_SIGNATURE) {
        return EFI_SUCCESS;
    }

    if (Property->Hdr.Request == RequestTypeWrite) {
        Status = AmiValidateMemoryBuffer (
                    (VOID *)Property->Data.BufAddr,
                    (UINTN)Property->Hdr.BufSize
                    );
        if (EFI_ERROR(Status)) {
            Property->Hdr.ErrorCode = WIFI_TOOL_FAIL;
            return EFI_SUCCESS;
        }

        Sum32 = CalculateSum32 (
                (UINT32 *)Property->Data.BufAddr,
                (UINTN)Property->Hdr.BufSize
                );
        if (Sum32 != Property->Hdr.Checksum) {
            Property->Hdr.ErrorCode = WIFI_TOOL_FAIL;
            return EFI_SUCCESS;
        }
    }

    // Get high priority AP order.
    Status = gSmmVar->SmmGetVariable (
        AMI_HI_PRI_AP_ORDER_VARIABLE_NAME,
        &CfgVariableGuid,
        NULL,
        &OrderVarSize,
        NULL
        );
    if (Status != EFI_BUFFER_TOO_SMALL) {
        Property->Hdr.ErrorCode = WIFI_TOOL_FAIL;
        return EFI_SUCCESS;
    }

    HiPriOrder = (AMI_HI_PRI_AP_ORDER *)AllocateZeroPool (OrderVarSize);
    if (HiPriOrder == NULL) {
        Property->Hdr.ErrorCode = WIFI_TOOL_FAIL;
        return EFI_SUCCESS;
    }
    Status = gSmmVar->SmmGetVariable (
        AMI_HI_PRI_AP_ORDER_VARIABLE_NAME,
        &CfgVariableGuid,
        NULL,
        &OrderVarSize,
        HiPriOrder
        );
    if (EFI_ERROR(Status)) {
        Property->Hdr.ErrorCode = WIFI_TOOL_FAIL;
        goto EXIT;
    }

    switch (Property->Hdr.Request) {
    case RequestTypeRead:
        if (Property->Hdr.CurrCount > gTotalCount) {
            Property->Hdr.ErrorCode = WIFI_TOOL_FAIL;
            goto EXIT;
        }

        if (HiPriOrder->Count == 0) {
            // No any data in order
            Property->Hdr.ErrorCode = WIFI_TOOL_FAIL;
            goto EXIT;
        }

        ZeroMem (HiPriApXXName, sizeof (HiPriApXXName));

        UnicodeSPrint (
            HiPriApXXName,
            sizeof (HiPriApXXName),
            AMI_HI_PRI_APXX_VARIABLE_NAME,
            HiPriOrder->Order[(Property->Hdr.CurrCount - 1)].Num
            );

        Status = WifiCfgRead (
            HiPriApXXName,
            NULL,
            &PropertyVarSize
            );
        if (Status != EFI_BUFFER_TOO_SMALL) {
            Property->Hdr.ErrorCode = WIFI_TOOL_FAIL;
            goto EXIT;
        }

        BiosProperty = (WIFI_PROPERTY *)AllocateZeroPool (PropertyVarSize);
        if (BiosProperty == NULL) {
            Property->Hdr.ErrorCode = WIFI_TOOL_FAIL;
            goto EXIT;
        }
        Status = WifiCfgRead (
            HiPriApXXName,
            BiosProperty,
            &PropertyVarSize
            );
        if (EFI_ERROR(Status)) {
            Property->Hdr.ErrorCode = WIFI_TOOL_FAIL;
            goto EXIT;
        }

        Property->Hdr.BufSize = BiosProperty->Hdr.BufSize;
        Property->Hdr.Checksum = BiosProperty->Hdr.Checksum;
        CopyMem (Property->Data.BufAddr, BiosProperty->Data.BufAddr, BiosProperty->Hdr.BufSize);
        break;

    case RequestTypeWrite:
        ZeroMem (&NewApOrderContent, sizeof (AMI_HI_PRI_AP_ORDER_CONTENT));

        if (Property->Data.Common.EncryptType == EncryptTypeWpa2Personal) {
            CopyMem (
                &NewApOrderContent.Data,
                &Property->Data,
                sizeof (WIFI_PROPERTY_DATA_COMMON)
                );
        } else if (Property->Data.Common.EncryptType == EncryptTypeWpa2Enterprise) {
            CopyMem (
                &NewApOrderContent.Data,
                &Property->Data,
                sizeof (WIFI_PROPERTY_DATA_COMMON_EAP)
                );
        } else {
            Property->Hdr.ErrorCode = WIFI_TOOL_FAIL;
            goto EXIT;
        }

        ZeroMem (HiPriApXXName, sizeof (HiPriApXXName));
        if (GetEmptyApNum (&EmptyApNum, HiPriApXXName, sizeof (HiPriApXXName)) == FALSE) {
            // Full
            Property->Hdr.ErrorCode = WIFI_TOOL_FAIL;
            goto EXIT;
        }

        NewApOrderContent.Num = EmptyApNum;
        NewHiPriOrder = AddContentToApOrder (
            HiPriOrder,
            &NewApOrderContent
            );
        if (NewHiPriOrder == NULL) {
            Property->Hdr.ErrorCode = WIFI_TOOL_FAIL;
            goto EXIT;
        }

        Status = WifiCfgWrite (
            HiPriApXXName,
            Property,
            Property->Hdr.BufSize + sizeof (WIFI_PROPERTY_HDR)
            );
        if (EFI_ERROR(Status)) {
            Property->Hdr.ErrorCode = WIFI_TOOL_FAIL;
            goto EXIT;
        }

        Status = gSmmVar->SmmSetVariable(
            AMI_HI_PRI_AP_ORDER_VARIABLE_NAME,
            &CfgVariableGuid,
            VariableAttributes,
            (sizeof (AMI_HI_PRI_AP_ORDER) + (NewHiPriOrder->Count * sizeof (AMI_HI_PRI_AP_ORDER_CONTENT))),
            (VOID *)NewHiPriOrder
            );
        if (EFI_ERROR(Status)) {
            Property->Hdr.ErrorCode = WIFI_TOOL_FAIL;
            gSmmVar->SmmSetVariable (HiPriApXXName, &CfgVariableGuid, 0, 0, NULL);
            goto EXIT;
        }
        break;

    case RequestTypeClearAll:
        if (HiPriOrder->Count == 0) {
            // No any data in order
            Property->Hdr.ErrorCode = WIFI_TOOL_SUCCESS;
            goto EXIT;
        }

        // Clear ApXX
        for (OrderIndex = 0; OrderIndex < HiPriOrder->Count; OrderIndex++) {
            ZeroMem (HiPriApXXName, sizeof (HiPriApXXName));

            UnicodeSPrint (
                HiPriApXXName,
                sizeof (HiPriApXXName),
                AMI_HI_PRI_APXX_VARIABLE_NAME,
                HiPriOrder->Order[OrderIndex].Num
                );

            WifiCfgDelete (HiPriApXXName);
        }

        // Reset ApOrder
        ZeroMem (HiPriOrder, OrderVarSize);
        HiPriOrder->Enable = 1;

        gSmmVar->SmmSetVariable(
            AMI_HI_PRI_AP_ORDER_VARIABLE_NAME,
            &CfgVariableGuid,
            VariableAttributes,
            sizeof (AMI_HI_PRI_AP_ORDER),
            (VOID *)HiPriOrder
            );
        break;

    case RequestTypeGetCount:
        Property->Hdr.TotalCount = HiPriOrder->Count;
        gTotalCount = HiPriOrder->Count;
        break;

    default:
        Property->Hdr.ErrorCode = WIFI_TOOL_FAIL;
        goto EXIT;
    }

    Property->Hdr.ErrorCode = WIFI_TOOL_SUCCESS;

EXIT:
    if (BiosProperty != NULL) {
        FreePool (BiosProperty);
    }
    if (HiPriOrder != NULL) {
        FreePool (HiPriOrder);
    }
    if (NewHiPriOrder != NULL) {
        FreePool (NewHiPriOrder);
    }
    return EFI_SUCCESS;
}

/**
    The SMM Wi-Fi Tool Driver entry point.

    @param[in] ImageHandle       The driver image handle.
    @param[in] SystemTable       The system table.

    @retval EFI_SUCEESS      The entry point is executed successfully.
    @retval Other            Some error occurs when executing this entry point.

**/
EFI_STATUS
EFIAPI
SmmWifiToolDriverEntry (
    IN  EFI_HANDLE          ImageHandle,
    IN  EFI_SYSTEM_TABLE    *SystemTable
    )
{
    EFI_STATUS                      Status;
    EFI_SMM_SW_DISPATCH2_PROTOCOL   *SwDispatch2;
    EFI_SMM_SW_REGISTER_CONTEXT     SwRegisterContext;
    EFI_HANDLE                      Handle;

    Status = gSmst->SmmLocateProtocol (
        &gEfiSmmCpuProtocolGuid,
        NULL,
        (VOID **)&gSmmCpu
        );
    if (EFI_ERROR(Status)) {
        return Status;
    }

    Status = gSmst->SmmLocateProtocol (
        &gEfiSmmVariableProtocolGuid,
        NULL,
        (VOID **)&gSmmVar
        );
    if (EFI_ERROR(Status)) {
        return Status;
    }

    Status = gSmst->SmmLocateProtocol (
        &gEfiSmmSwDispatch2ProtocolGuid,
        NULL,
        (VOID **)&SwDispatch2
        );
    if (EFI_ERROR(Status)) {
        return Status;
    }

    SwRegisterContext.SwSmiInputValue = WIFI_TOOL_SMI_NUMBER;
    Handle = NULL;
    Status = SwDispatch2->Register (
        SwDispatch2,
        SmmWifiToolHandler,
        &SwRegisterContext,
        &Handle
        );
    if (EFI_ERROR(Status)) {
        return Status;
    }

    return EFI_SUCCESS;
}
//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
