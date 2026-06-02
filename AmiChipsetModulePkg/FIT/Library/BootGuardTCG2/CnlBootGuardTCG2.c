//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2019, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
//**********************************************************************
/** @file CnlBootGuardTCG2.c
    TCG2 Initialization Flow for Boot Guard

**/
//**********************************************************************

#if defined(BTG_TCG2_CANON) && BTG_TCG2_CANON == 1

#include <Efi.h>
#include <Pei.h>
#include <Library/HobLib.h>
#include <AmiPeiLib.h>
#include <AmiTcg/TCGMisc.h>
#include <Token.h>
#include <Library/DebugLib.h>
#include <Library/CpuCspLib.h>
#include "CnlBootGuardTCG2.h"


EFI_GUID gIntEfiPeiTcgLogHobGuid            =   EFI_TCG_LOG_HOB_GUID;         // TCG TPM 1.2 HOB
EFI_GUID gIntEfiTcgTreeLogHobGuid           =   EFI_TCG_TREE_LOG_HOB_GUID;    // TCG TPM 2.0 HOB

EFI_GUID gIntTpm20HobGuid                   =   TPM20_HOB_GUID;
EFI_GUID gIntAmiTreePpiGuid                 =   AMI_TREE_PPI_GUID;


CONST CHAR8 DetailPCRStr[] = "Boot Guard Measured S-CRTM";
CONST CHAR16 AuthoritySCRTMStr[] = L"Boot Guard Measured S-CRTM";

void sha1_vector(UINTN num_elem, const UINT8* addr[], const UINTN* len, UINT8* mac);
void sha256_vector(UINTN num_elem, const UINT8* addr[], const UINTN* len, UINT8* mac);

#if CML_RKL_CPU_CHECK == 1
BOOLEAN
IsRklCpu (
  VOID
  );
#endif

VOID PrintBuf(
    CONST UINTN   unBufSize,
    CONST UINT8*  _buf
)
{
    UINTN   unIdx;
    for( unIdx = 0; unIdx<unBufSize; ++unIdx )
    {
        if( unIdx % 0x10 == 0 )
            DEBUG(( DEBUG_INFO, "\n" ));

        DEBUG(( DEBUG_INFO, " %02x", _buf[unIdx] ));
    }

    DEBUG(( DEBUG_INFO, "\n" ));
}

VOID PrintAryHashBuf(
    UINTN           unBufCount,
    CONST UINT8     *_buf[],
    CONST UINTN     bufSize[]
)
{
    UINTN   unIdx;
    DEBUG(( DEBUG_INFO, "\n" ));
    for( unIdx = 0; unIdx<unBufCount; ++unIdx )
    {
        DEBUG(( DEBUG_INFO, "Index[0x%04x], Size[0x%04x]:", unIdx, bufSize[unIdx]));
        PrintBuf (bufSize[unIdx], _buf[unIdx]);
    }
}

VOID ShowStruID( UINT8* Tbl )
{
    UINTN   unIdx;
    
    DEBUG(( DEBUG_INFO, "StructureID:"));
    for( unIdx=0; unIdx<8; ++unIdx)
    {
        DEBUG(( DEBUG_INFO, "%c", Tbl[unIdx]));
    }
    DEBUG(( DEBUG_INFO, "\nStructVersion[%02x]\n", Tbl[8]));
}

UINT64
GetAcmPolicySts (
  VOID
  )
{
  UINT64 AcmPolicyStatus = MmioRead64 (MMIO_ACM_POLICY_STATUS);

  return AcmPolicyStatus;
}

EFI_STATUS ACM_TpmStsChk(
    IN CONST EFI_PEI_SERVICES **PeiServices
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    UINT32      AcmStatus = MmioRead32 (MMIO_ACM_STATUS);
    UINT32      AcmErrClass;
    
    AcmErrClass = AcmStatus >> 4;
    AcmErrClass &= 0x3F;
    
    DEBUG(( DEBUG_INFO, "[%d]: Check ACM_STATUS[%x]\n", __LINE__, AcmStatus));
    
    switch ( AcmErrClass )
    {
        case 0x06 :
        case 0x0B :
        case 0x0C :
        case 0x15 :
            Status = EFI_NOT_READY;
            break;
    }
    
    return Status;
}

EFI_STATUS ACM_PostSuccess(
)
{
    UINT32  MsrValue;

    MsrValue = (UINT32) ReadMsr (MSR_BTG_SACM_INFO);
    if ( ((MsrValue & B_BTG_SACM_INFO_NEM_ENABLED) == B_BTG_SACM_INFO_NEM_ENABLED)  &&
         ((MsrValue & B_BTG_SACM_INFO_MEASURED_BOOT) == B_BTG_SACM_INFO_MEASURED_BOOT)  &&
         ((MsrValue & B_BTG_SACM_INFO_TPM_SUCCESS) == B_BTG_SACM_INFO_TPM_SUCCESS) ) {
        DEBUG(( DEBUG_INFO, "[BootGuardTCG2.c] : ACM_PostSuccess : EFI_SUCCESS\n"));
        return EFI_SUCCESS;
    }

    DEBUG(( DEBUG_INFO, "[BootGuardTCG2.c] : ACM_PostSuccess : EFI_UNSUPPORTED\n"));
    return EFI_UNSUPPORTED;
}

//#pragma pack(push, 1)
//typedef struct {
//    UINT32  PCRIndex;
//    UINT32  EventType;
//    UINT8[] Digest;
//    UINT32  EventSize;
//    UINT8[] Event;    
//} EVENT_COMMON_HEADER;
//#pragma pack(pop)

EFI_STATUS CreateBootGuardTPM12Event(
   CONST EFI_PEI_SERVICES **PeiServices,
    UINT32  PcrIndex,
    UINT32  EventType,
    UINT8*  Sha1Digest,
    UINT8*  EventData,
    UINT32  EventDataLen
)
{
    EFI_STATUS          Status = EFI_SUCCESS;
    UINT8               *ptrEvent;
    TCG_LOG_HOB         *TcgLog;
    VOID                *HobStart;
    UINTN               DigestSize = SHA1_DIGEST_SIZE;
    UINTN               Len;
    
    DEBUG(( DEBUG_INFO, "BootGuardTCG2.c[%d] : Enter CreateBootGuardTPM12Event(...)\n", __LINE__));

    Status = (*PeiServices)->GetHobList( PeiServices, &HobStart );

    if ( EFI_ERROR( Status ))
    {
        DEBUG(( DEBUG_ERROR, "BootGuardTCG2.c[%d] : Can not locate PEI HOB Logs\n", __LINE__));
        return EFI_NOT_FOUND;
    }

    TcgLog = (TCG_LOG_HOB*)GetNextGuidHob( &gIntEfiPeiTcgLogHobGuid, HobStart );
    if( NULL == TcgLog)
    {
        DEBUG(( DEBUG_ERROR, "BootGuardTCG2.c[%d] : Can not Find TCG HOB Logs\n", __LINE__));
        return EFI_NOT_FOUND;        
    }
    
    TcgLog = (TCG_LOG_HOB *)((UINTN)TcgLog + sizeof(EFI_HOB_GUID_TYPE));

    ptrEvent = (UINT8*)(UINTN)(TcgLog+1);
    
    // PCRIndex
    *(UINT32*)ptrEvent = PcrIndex;
    ptrEvent += sizeof(UINT32);
    // EventSize
    *(UINT32*)ptrEvent = EventType;
    ptrEvent += sizeof(UINT32);
    // Digest
    (*PeiServices)->CopyMem(ptrEvent, Sha1Digest, DigestSize);
    ptrEvent += DigestSize;
    // EventSize
    *(UINT32*)ptrEvent = EventDataLen;
    ptrEvent += sizeof(UINT32);
    // EventData
    (*PeiServices)->CopyMem(ptrEvent, EventData, EventDataLen);
    ptrEvent += EventDataLen;
    
    Len = (UINTN)ptrEvent - ((UINTN)(TcgLog+1) + TcgLog->TableSize);
    TcgLog->TableSize += Len;
    ++TcgLog->EventNum;

    return EFI_SUCCESS;
}

EFI_STATUS  CreateBootGuardTPM20Event (
    CONST EFI_PEI_SERVICES **PeiServices,
    UINT32  PcrIndex,
    UINT32  EventType,
    UINT8*  Sha1Digest,
    UINT8*  Sha256Digest,
    UINT8*  EventData,
    UINT32  EventDataLen
)
{
    EFI_STATUS          Status = EFI_SUCCESS;
    UINT8               *ptrEvent;
    TCG_LOG_HOB         *TcgLog;
    VOID                *HobStart;
    UINTN               Len;
    UINT32              u32HashCount = 0;
    
    DEBUG(( DEBUG_INFO, "BootGuardTCG2.c[%d] : Enter CreateBootGuardTPM20Event(...)\n", __LINE__));

    Status = (*PeiServices)->GetHobList( PeiServices, &HobStart );

    if ( EFI_ERROR( Status ))
    {
        DEBUG(( DEBUG_ERROR, "BootGuardTCG2.c[%d] : Can not locate PEI HOB Logs\n", __LINE__));
        return EFI_NOT_FOUND;
    }

    TcgLog = (TCG_LOG_HOB*)GetNextGuidHob( &gIntEfiTcgTreeLogHobGuid, HobStart );
    
    if( NULL == TcgLog)
    {
        DEBUG(( DEBUG_ERROR, "BootGuardTCG2.c[%d] : Can not Find TCG HOB Logs\n", __LINE__));
        return EFI_NOT_FOUND;        
    }
    
    TcgLog = (TCG_LOG_HOB*)((UINTN)TcgLog + sizeof(EFI_HOB_GUID_TYPE));
    DEBUG(( DEBUG_INFO, "BootGuardTCG2.c[%d] : TcgLog Addr 0x%x\n", __LINE__, TcgLog));

    if( 0 == ( TcgLog->ActPcrBanks & (TREE_BOOT_HASH_ALG_SHA1|TREE_BOOT_HASH_ALG_SHA256) ) )
    {
        DEBUG(( DEBUG_ERROR, "BootGuardTCG2.c[%d] : Err ActPcrBanks, No SHA1/SHA256 banks\n", __LINE__));
        return EFI_INVALID_PARAMETER;
    }

    // if ( 0 == TcgLog->Tcg2SpecVersion ) means it is TPM 12 SHA1 Digest Event
    if( TCG2_PROTOCOL_SPEC_VERSION_1_0 == TcgLog->Tcg2SpecVersion || 0 == TcgLog->Tcg2SpecVersion )
    {
    }
    else if( TCG2_PROTOCOL_SPEC_VERSION_1_X == TcgLog->Tcg2SpecVersion )
    {
        if( TcgLog->ActPcrBanks & TREE_BOOT_HASH_ALG_SHA1 )
        {
            ++u32HashCount;
        }
        if( TcgLog->ActPcrBanks & TREE_BOOT_HASH_ALG_SHA256 )
        {
            ++u32HashCount;
        }
    }

    ptrEvent = (UINT8*)(UINTN)TcgLog->LastEntry;
    
    // PCRIndex
    *(UINT32*)ptrEvent = PcrIndex;
    ptrEvent += sizeof(UINT32);
    // EventType
    *(UINT32*)ptrEvent = EventType;
    ptrEvent += sizeof(UINT32);
    // if ( 0 == TcgLog->Tcg2SpecVersion ) means it is TPM 12 SHA1 Digest Event
    if( TCG2_PROTOCOL_SPEC_VERSION_1_0 == TcgLog->Tcg2SpecVersion || 0 == TcgLog->Tcg2SpecVersion )
    {
        // Digest
        (*PeiServices)->CopyMem(ptrEvent, Sha1Digest, SHA1_DIGEST_SIZE);
        ptrEvent += SHA1_DIGEST_SIZE;
    }
    else if( TCG2_PROTOCOL_SPEC_VERSION_1_X == TcgLog->Tcg2SpecVersion )
    {
        *(UINT32*)ptrEvent = u32HashCount;     // Count
        ptrEvent += sizeof(UINT32);
        
        if( TcgLog->ActPcrBanks & TREE_BOOT_HASH_ALG_SHA1 )
        {
            *(UINT16*)ptrEvent = 0x0004;    // AlgorithmId
            ptrEvent += sizeof(UINT16);

            (*PeiServices)->CopyMem(ptrEvent, Sha1Digest, SHA1_DIGEST_SIZE);
            ptrEvent += SHA1_DIGEST_SIZE;
        }

        if( TcgLog->ActPcrBanks & TREE_BOOT_HASH_ALG_SHA256 )
        {
            *(UINT16*)ptrEvent = 0x000B;    // AlgorithmId
            ptrEvent += sizeof(UINT16);

            (*PeiServices)->CopyMem(ptrEvent, Sha256Digest, SHA256_DIGEST_SIZE);
            ptrEvent += SHA256_DIGEST_SIZE;
        }
    }
    // EventSize
    *(UINT32*)ptrEvent = EventDataLen;
    ptrEvent += sizeof(UINT32);
    // EventData
    (*PeiServices)->CopyMem(ptrEvent, EventData, EventDataLen);
    ptrEvent += EventDataLen;
    
    Len = (UINTN)ptrEvent - (UINTN)TcgLog->LastEntry;
//    DEBUG(( DEBUG_INFO, "[%x]: ptrEvent[%x], Len[%x]\n", __LINE__, ptrEvent, Len));
    TcgLog->LastEventPtr = TcgLog->LastEntry;
    TcgLog->LastEntry = (UINT64)(UINTN)ptrEvent;
    TcgLog->TableSize += Len;
    ++TcgLog->EventNum;

    return EFI_SUCCESS;
}

EFI_STATUS
Tpm20MeasureCRTM(
    IN CONST EFI_PEI_SERVICES **PeiServices, 
    AMI_TREE_PPI *TrEEPeiPpi)
{
    tdTpm2Event         *TrEEEventData;
    UINT32              EventSize = 0;
    EFI_GUID            CrtmVersion = CRTM_GUID;
    UINT8               *EventDataPtr;
    UINTN               Len;
    UINT8               InBuf[0x100];

    if( NULL == TrEEPeiPpi )
    {
//        ASSERT_EFI_ERROR( Status );
        return EFI_NOT_FOUND;
    }

    EventSize  = sizeof(EFI_GUID);
    
    Len =  sizeof(tdTpm2EventHeader) +  sizeof(UINT32) + EventSize;

    TrEEEventData = (tdTpm2Event*)&InBuf[0];
    
    TrEEEventData->Size = Len;

    TrEEEventData->Header.EventType  = 0x00000008;
    TrEEEventData->Header.HeaderSize = sizeof(tdTpm2EventHeader);
    TrEEEventData->Header.HeaderVersion = 1; 
    TrEEEventData->Header.PCRIndex      = 0;
    
    EventDataPtr = (UINT8 *)TrEEEventData;

    EventDataPtr += sizeof(tdTpm2EventHeader) + sizeof(UINT32);

    (*PeiServices)->CopyMem(
        EventDataPtr,
        &CrtmVersion,
        EventSize
        );
    
    return TrEEPeiPpi->HashLogExtendEvent(TrEEPeiPpi,
            0, (EFI_PHYSICAL_ADDRESS)(UINT32)EventDataPtr, EventSize, TrEEEventData);
}

EFI_STATUS
Tpm12MeasureCRTMVersion(
    IN CONST EFI_PEI_SERVICES **PeiServices )
{
    UINT8                   *pBufTcgEvent;
    UINT8                   InBuf[0x100];
    UINT32                  EventNum;
    EFI_GUID                CrtmVersion   = CRTM_GUID;         
    PEI_TCG_PPI             *TcgPpi       = NULL;
    EFI_STATUS              Status;
    EFI_GUID gTcgPpiguid    =  PEI_TCG_PPI_GUID;
    
    pBufTcgEvent = &InBuf[0];
    
    *(UINT32*)pBufTcgEvent      = 0;                // PCRIndex
    pBufTcgEvent += sizeof(UINT32);
    *(UINT32*)pBufTcgEvent      = 0x00000008;       // EventType
    pBufTcgEvent += sizeof(UINT32);    
    pBufTcgEvent += 20;                             // Digest
    *(UINT32*)pBufTcgEvent      = sizeof(EFI_GUID); // EventDataSize
    pBufTcgEvent += sizeof(UINT32);
    // Event Data
    (*PeiServices)->CopyMem (
            pBufTcgEvent,
            &CrtmVersion,
            sizeof(EFI_GUID)
            );

    Status =  (*PeiServices)->LocatePpi(
                           PeiServices,
                           &gTcgPpiguid,
                           0, 
                           NULL,
                           (VOID **)&TcgPpi
                           );

    if(EFI_ERROR(Status)){
        DEBUG(( DEBUG_ERROR, "[%d]: gTcgPpiguid NOT found %r \n", __LINE__, Status)); 
        return Status;
    }

    return TcgPpi->TCGHashLogExtendEvent(
               TcgPpi,
               PeiServices,
               (UINT8*)&CrtmVersion,
               sizeof(EFI_GUID),
               &InBuf[0],
               &EventNum
               );
}

// 0: No TPM
// 1: TPM 1.2
// 2: TPM 2.0
// 3: PTT on HCI
UINTN CheckCpuMsrTpmDevice()
{
    UINT64      u64Msr13A;
    
    u64Msr13A = ReadMsr (MSR_BTG_SACM_INFO);
    
    u64Msr13A >>= 1;
    u64Msr13A &= 3;
    DEBUG(( DEBUG_INFO,  "[BootGuardTCG2.c] : Tpm Type in MSR 0x13A = 0x%x\n", u64Msr13A));
    // If M = 0, these bits will always be cleared. 
    // Also, if TPMSucces = 0 these bits may not 
    // deliver correct TPM family/type information 
    // and shall not be interpreted by IBB.
    
    return (UINTN)u64Msr13A;
}

// 0: No TPM
// 1: TPM 1.2
// 2: TPM 2.0
// 3: PTT on HCI
UINTN CheckTpmDevice(
    CONST EFI_PEI_SERVICES **PeiServices
)
{
    Tpm20DeviceHob          *TrEEDeviceHob;
    VOID                    *HobStart;
    EFI_STATUS              Status;
    VOID                    *TrEEPeiPpi = NULL;
    PEI_TCG_PPI             *TcgPpi       = NULL;
    EFI_GUID gTcgPpiguid    =  PEI_TCG_PPI_GUID;
    
    Status = (*PeiServices)->LocatePpi(
                 PeiServices,
                 &gIntAmiTreePpiGuid,
                 0, NULL,
                 &TrEEPeiPpi);
    if( EFI_ERROR(Status) )
    {
        DEBUG(( DEBUG_INFO, "BootGuardTCG2.c[%d] : Can not locate Ami Tree Ppi, It may TPM 1.2 Device\n", __LINE__));
        goto CHECK_TPM_12;
    }

    Status = (*PeiServices)->GetHobList( PeiServices, &HobStart );

    if ( EFI_ERROR( Status ))
    {
        DEBUG(( DEBUG_INFO, "BootGuardTCG2.c[%d] : Can not locate PEI HOB Logs, It may TPM 1.2 Device\n", __LINE__));
        goto CHECK_TPM_12;
    }

    TrEEDeviceHob = (Tpm20DeviceHob*)GetNextGuidHob( &gIntTpm20HobGuid, HobStart );
    TrEEDeviceHob = (Tpm20DeviceHob*)((UINTN)TrEEDeviceHob + sizeof(EFI_HOB_GUID_TYPE));
    if( 1 == TrEEDeviceHob->Tpm20DeviceState ) {
        if( 1 == TrEEDeviceHob->InterfaceType ) {
            DEBUG(( DEBUG_INFO, "BootGuardTCG2.c[%d]: TPM 2.0 found\n", __LINE__));
            return 2;   // dTPM
        } else {
            DEBUG(( DEBUG_INFO, "BootGuardTCG2.c[%d]: PTT found\n", __LINE__));
            return 3;   //fTPM
        }
    } else {
        DEBUG(( DEBUG_INFO, "BootGuardTCG2.c[%d] : TrEEDeviceHob->Tpm20DeviceState = 0, It may TPM 1.2 Device\n", __LINE__));
    }
    
CHECK_TPM_12:
    Status =  (*PeiServices)->LocatePpi(
                           PeiServices,
                           &gTcgPpiguid,
                           0, 
                           NULL,
                           (VOID **)&TcgPpi
                           );

    if(EFI_ERROR(Status)){
        DEBUG(( DEBUG_INFO, "BootGuardTCG2.c[%d]: gTcgPpiguid NOT found %r\n", __LINE__, Status)); 
        DEBUG(( DEBUG_INFO, "BootGuardTCG2.c[%d]: No TPM\n", __LINE__)); 
        return 0;
    }
    
    DEBUG(( DEBUG_INFO, "BootGuardTCG2.c[%d]: TPM 1.2 found\n", __LINE__));
    return 1;
}

// 0: No TPM
// 1: TPM 1.2
// 2: TPM 2.0
// 3: PTT on HCI
UINTN CheckTreeHobTpmDevice(
    CONST EFI_PEI_SERVICES **PeiServices
)
{
    Tpm20DeviceHob      *TrEEDeviceHob;
    VOID                *HobStart;
    EFI_STATUS          Status;

    Status = (*PeiServices)->GetHobList( PeiServices, &HobStart );

    if ( EFI_ERROR( Status ))
    {
        DEBUG(( DEBUG_ERROR, "BootGuardTCG2.c[%d] : Can not locate PEI HOB Logs, It may TPM 1.2 Device\n", __LINE__));
        return 1;
    }

    TrEEDeviceHob = (Tpm20DeviceHob*)GetNextGuidHob( &gIntTpm20HobGuid, HobStart );
    TrEEDeviceHob = (Tpm20DeviceHob*)((UINTN)TrEEDeviceHob + sizeof(EFI_HOB_GUID_TYPE));
    if( 1 == TrEEDeviceHob->Tpm20DeviceState )
        return 2;

    return 1;
}

EFI_STATUS FindEntryInFit(
    IN UINT8    FitType,
    VOID        **pFitTable
)
{
    EFI_STATUS      Status = EFI_SUCCESS;
    UINT32          FitEntryPointer, FitEntryNumber, i;
    FIT_ENTRY       *FitEntry = NULL;
    BOOLEAN         bFoundTbl = FALSE;

    do
    {
        FitEntryPointer = MmioRead32(IBB_ENTRYPOINT_M);
        FitEntry = (FIT_ENTRY*)(UINTN)FitEntryPointer;
        
        if ((0xFFFFFFFF == (UINTN)FitEntry) || (NULL == FitEntry))
        {
            Status = EFI_NOT_FOUND;
            DEBUG(( DEBUG_ERROR, "[BootGuardTCG2.c] : FitEntryPointer(%x) is Invalid\n", FitEntryPointer));
            break;
        }
        
        FitEntryNumber = FitEntry->TblSIZE;

        for(i=1; i<FitEntryNumber; i++)
        {
            FitEntry = (FIT_ENTRY*)(FitEntryPointer + i*16);
//            DEBUG(( DEBUG_INFO, "[BootGuardTCG2.c] : FitEntry->TblType = %x\n", FitEntry->TblType));
            if ( FitEntry->TblType == FitType )
            {
                bFoundTbl =1;
                break;
            }
        }

        if( FALSE == bFoundTbl )
        {
            Status = EFI_NOT_FOUND;
            DEBUG(( DEBUG_INFO, "[BootGuardTCG2.c] : Error, Did not find Tbl type = %x\n", FitType));
            break;
        }

        *pFitTable = (VOID*)(UINTN)FitEntry->TblAddress;
    } while( FALSE );

    if( EFI_ERROR(Status) )
    {
        // Do something
    }
    return Status;
}

BOOLEAN NeedLocalityEvent (
  VOID
)
{
    EFI_STATUS      Status = EFI_SUCCESS;
    BpmStruct       *BpmStructure = NULL;
    BOOLEAN         bLocality3 = FALSE;

    DEBUG(( DEBUG_INFO, "BootGuardTCG2.c[%d]: Enter NeedLocalityEvent(...)\n", __LINE__));
    do
    {
        Status = FindEntryInFit( FIT_BPM_TYPE, (VOID **)&BpmStructure );
        if( EFI_ERROR(Status) )
        {
            DEBUG(( DEBUG_INFO, "BootGuardTCG2.c[%d]: TRACE ERROR - %r\n", __LINE__, Status ));
            break;
        }

        DEBUG(( DEBUG_INFO, "[%d]: BPM Segment Element Flags [%x]\n", __LINE__, BpmStructure->SE[0].Flags));
        bLocality3 = (BpmStructure->SE[0].Flags & 0x02) ? TRUE : FALSE;
        if (TRUE == bLocality3)
        {
            DEBUG(( DEBUG_INFO, "[%d]: TPM20 Startup Locality 3\n", __LINE__));
        }
        else
        {
            DEBUG(( DEBUG_INFO, "[%d]: TPM20 Startup Locality 0\n", __LINE__));
        }
    } while(FALSE);
    return bLocality3;
}

EFI_STATUS LogLocalityStartupEvent(
    IN CONST EFI_PEI_SERVICES **PeiServices,
    IN UINT8 TpmType,
    IN UINT8 StartupLocality
)
{
    EFI_STATUS                          Status;
    TCG_EFI_STARTUP_LOCALITY_EVENT      LocalityEventData;
    UINT8                               Sha1Digest[SHA1_DIGEST_SIZE];
    UINT8                               Sha256Digest[SHA256_DIGEST_SIZE];

    DEBUG(( DEBUG_INFO,  "[BootGuardTCG2.c] : Enter LogLocalityStartupEvent(...)\n"));
    (*PeiServices)->SetMem( Sha1Digest, sizeof(Sha1Digest), 0 );
    (*PeiServices)->SetMem( Sha256Digest, sizeof(Sha256Digest), 0 );

#if defined CBNT_TCG_EVENT && CBNT_TCG_EVENT == 0
    if (NeedLocalityEvent())
    {
#endif
        // Make sure the Startup Event must be null terminal. Form TCG PC Client Platform Spec Define.
        (*PeiServices)->SetMem( LocalityEventData.Signature, sizeof(LocalityEventData.Signature), 0 );
        (*PeiServices)->CopyMem (LocalityEventData.Signature, (UINT8 *) "StartupLocality", sizeof ("StartupLocality"));
        LocalityEventData.StartupLocality = StartupLocality;

        if( 1 == TpmType )
        {
            DEBUG(( DEBUG_INFO,  "[BootGuardTCG2.c] : For TPM 1.2, did not need the startup event locality event\n"));
        }
        else if ( (2 == TpmType ) || ( 3 == TpmType ) )
        {
            Status =  CreateBootGuardTPM20Event(
                                    PeiServices,
                                    0,                      // PcrIndex
                                    0x00000003,             // EventType : EV_NO_ACTION
                                    Sha1Digest,             // HashData
                                    Sha256Digest,           // HashDataLen
                                    (UINT8*)&LocalityEventData,
                                    sizeof(LocalityEventData)
                                    );

            if( EFI_ERROR(Status) )
            {
               // Log Event Error
            }

            return EFI_SUCCESS;
        }
#if defined CBNT_TCG_EVENT && CBNT_TCG_EVENT == 0
    }
#endif
    return EFI_SUCCESS;
}

VOID SwapByteReverse(
    UINT8           *Key,
    UINTN           unKeySize
)
{
//    UINTN       unKeySize = 0x100;
    UINTN       unIdx, unLastOfst;
    UINT8       u8TmpVal;

    for( unIdx=0, unLastOfst=0xff; unIdx < unKeySize/2; ++unIdx, --unLastOfst )
    {
        u8TmpVal = Key[unIdx];
        Key[unIdx] = Key[unLastOfst];
        Key[unLastOfst] = u8TmpVal;
    }
}

EFI_STATUS LogAuthorityPCREvent(
    IN CONST EFI_PEI_SERVICES **PeiServices,
    IN UINT8 TpmType
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINTN                       unIdx;
    PCR7_DATA                   *Pcr7Data;
    UINT8                       PcrDataBuffer[MAX_PCR7_DATA_LEN];
    KEY_MANIFEST_STRAUCTURE     *KmStructure = NULL;
    BpmStruct                   *BpmStructure = NULL;
    UINT8                       *AcmTable = NULL;
    BPM_COMMON_HEADER           *BpmCommHdr = NULL;
    CONST UINT8*                HashDataAddr[6];
    UINTN                       HashDataAddrLen[6];
    UINT32                      u32IBBElementFlag;
    UINT8                       Sha1Digest[SHA1_DIGEST_SIZE];
    UINT8                       Sha256Digest[SHA256_DIGEST_SIZE];
    UINT64                      u64TmpVal;
    UINT32                      u32TmpVal;
    UINT8                       BpKeyHashBuffer[RSA_MAX_KEY_SUPPORT_BYTES + sizeof(UINT32)];
    COMMON_KEY_SIG_STRUCT_A     *KeySigA = NULL;
    COMMON_KEY_SIG_STRUCT_B     *KeySigB = NULL;
    // COMMON_KEY_SIG_STRUCT_C     *KeySigC = NULL;
    KM_HASH_STRUCTURE           *KmHash = NULL;
    UINT32                      Data32;
    BOOLEAN                     BPKEYFOUND = FALSE;

    DEBUG(( DEBUG_INFO,  "[BootGuardTCG2.c] : Enter LogAuthorityPCREvent(...)\n"));

    Pcr7Data = (PCR7_DATA*)&PcrDataBuffer[0];
    (*PeiServices)->SetMem (Pcr7Data, sizeof(PcrDataBuffer), 0);

    do
    {
        Status = FindEntryInFit( FIT_BPM_TYPE, (VOID **)&BpmStructure );
        if( EFI_ERROR(Status) )
        {
            DEBUG(( DEBUG_INFO, "BootGuardTCG2.c[%d]: TRACE ERROR - %r\n", __LINE__, Status ));
            break;
        }
        u32IBBElementFlag = BpmStructure->SE[0].Flags;
        // Check the AuthorityMeasure bit set or not?
        if( 0x04 != (u32IBBElementFlag & 0x04) )
        {
            DEBUG(( DEBUG_INFO, "BootGuardTCG2.c[%d]: Skip Log Authority Event\n", __LINE__ ));
            Status = EFI_SUCCESS;
            break;
        }

        // (1). AcmPolicyStatus
        (*PeiServices)->CopyMem (&Pcr7Data->AcmPolicyStatus, (VOID*)MMIO_ACM_POLICY_STATUS, sizeof(Pcr7Data->AcmPolicyStatus));
        DEBUG(( DEBUG_INFO, "Pcr7Data->AcmPolicyStatus = [0x%08x]\n", Pcr7Data->AcmPolicyStatus ));

        Status = FindEntryInFit( FIT_ACM_TYPE, (VOID **)&AcmTable );
        if( EFI_ERROR(Status) )
        {
            DEBUG(( DEBUG_INFO, "BootGuardTCG2.c[%d]: TRACE ERROR - %r\n", __LINE__, Status ));
            break;
        }
        DEBUG(( DEBUG_INFO, "\nAcmTable: Addr[0x%08x]\n", (UINTN)AcmTable));

        // (2). Get ACM SVN
        Pcr7Data->AcmHeaderSvn = *(UINT16*)((UINTN)AcmTable + 0x1C);
        DEBUG(( DEBUG_INFO, "ACM_SVN locate at AcmTable Offset[0x1C], Addr[%x]: %x\n", (UINTN)AcmTable + 0x1C , *(UINT16*)((UINTN)AcmTable + 0x1C)));
        DEBUG(( DEBUG_INFO, "Pcr0Data->ACM_SVN = [0x%04x]\n", Pcr7Data->AcmHeaderSvn ));

        // (3). Get ACM KeyHash from MSR 20..23
        u64TmpVal = ReadMsr (MSR_ACM_CPU_KEY_HASH_0);
        (*PeiServices)->CopyMem (&Pcr7Data->AcmKeyHash[0], &u64TmpVal, sizeof(u64TmpVal));
        u64TmpVal = ReadMsr (MSR_ACM_CPU_KEY_HASH_1);
        (*PeiServices)->CopyMem (&Pcr7Data->AcmKeyHash[8], &u64TmpVal, sizeof(u64TmpVal));
        u64TmpVal = ReadMsr (MSR_ACM_CPU_KEY_HASH_2);
        (*PeiServices)->CopyMem (&Pcr7Data->AcmKeyHash[16], &u64TmpVal, sizeof(u64TmpVal));
        u64TmpVal = ReadMsr (MSR_ACM_CPU_KEY_HASH_3);
        (*PeiServices)->CopyMem (&Pcr7Data->AcmKeyHash[24], &u64TmpVal, sizeof(u64TmpVal));
        DEBUG(( DEBUG_INFO, "\nMSR ACM HASH"));
        PrintBuf( sizeof(Pcr7Data->AcmKeyHash), Pcr7Data->AcmKeyHash );

        Status = FindEntryInFit( FIT_BPM_TYPE, (VOID **)&BpmStructure );
        if( EFI_ERROR(Status) )
        {
            DEBUG(( DEBUG_INFO, "BootGuardTCG2.c[%d]: TRACE ERROR - %r\n", __LINE__, Status ));
            break;
        }
        DEBUG(( DEBUG_INFO, "\nBpmStructure: Addr[0x%08x]\n", (UINTN)BpmStructure));
        ShowStruID( (UINT8*)BpmStructure );

        // (4) Calculate BP.Key
        // For Intel FIT RSA format is Little Endian (LE) format,
        // OpenSSL treats all series of bytes as Big Endian.
        KeySigA   = (COMMON_KEY_SIG_STRUCT_A*)((UINTN)BpmStructure + (UINTN)BpmStructure->BPMH.KeySignatureOffset);
        KeySigB   = (COMMON_KEY_SIG_STRUCT_B*)((UINTN)KeySigA + sizeof(COMMON_KEY_SIG_STRUCT_A));
        // KeySigC   = (COMMON_KEY_SIG_STRUCT_C*)((UINTN)KeySigB + KeySigA->Pub_KeySize/8);
        (*PeiServices)->CopyMem (&BpKeyHashBuffer[0], (UINT8*)KeySigB, KeySigA->Pub_KeySize/8);

        // Default exponent.
        u32TmpVal = 0x00010001;
        (*PeiServices)->CopyMem (&BpKeyHashBuffer[KeySigA->Pub_KeySize/8], &u32TmpVal , sizeof(UINT32));
        DEBUG(( DEBUG_INFO, "\nBP PubKey Hash Buffer, Size[0x%08x]", KeySigA->Pub_KeySize/8 + sizeof(UINT32)));
        PrintBuf( KeySigA->Pub_KeySize/8 + sizeof(UINT32), &BpKeyHashBuffer[0] );
        HashDataAddr[0] = &BpKeyHashBuffer[0];
        HashDataAddrLen[0] = KeySigA->Pub_KeySize/8 + sizeof(UINT32);
        // TO CHECK: Current use the SHA256 Hash
        sha256_vector( 1, HashDataAddr, HashDataAddrLen, Pcr7Data->BpKeyHash);
        DEBUG(( DEBUG_INFO, "\nBP PubKey Hash, Size[0x%04x]:", sizeof(Pcr7Data->BpKeyHash) ));
        PrintBuf( sizeof(Pcr7Data->BpKeyHash), Pcr7Data->BpKeyHash );

        Status = FindEntryInFit( FIT_KM_TYPE, (VOID **)&KmStructure );
        if( EFI_ERROR(Status) )
        {
            DEBUG(( DEBUG_INFO, "BootGuardTCG2.c[%d]: TRACE ERROR - %r\n", __LINE__, Status ));
            break;
        }

        // (5). Get KM.BPKey.hashBuffer[BRM pubkey digeest size]
        KmHash = (KM_HASH_STRUCTURE *)KmStructure->KmHash;
        for(unIdx = 0; unIdx < KmStructure->KeyCount; unIdx++)
        {
            if(KmHash->Usage & USAGE_BPM_PUB_DIGEST) {
                BPKEYFOUND = TRUE;
                break;
            }
            Data32 = (UINT32)KmHash + sizeof(KM_HASH_STRUCTURE) + KmHash->Digest.Size - 1;
            KmHash = (KM_HASH_STRUCTURE *)Data32;
        }
        if( !BPKEYFOUND )
        {
            DEBUG(( DEBUG_INFO, "BootGuardTCG2.c[%d]: TRACE ERROR - %r\n", __LINE__, Status ));
            break;
        }
        
        (*PeiServices)->CopyMem (Pcr7Data->BpmPubkeyHashBuffer, KmHash->Digest.HashBuffer , KmHash->Digest.Size);
        DEBUG(( DEBUG_INFO, "\nKM.BPKey.hashBuffer, size[0x%04x]:", KmHash->Digest.Size ));
        PrintBuf( KmHash->Digest.Size, Pcr7Data->BpmPubkeyHashBuffer );

        Data32 = sizeof(PCR7_DATA) - DEFAULT_BPKEY_HASH_SIZE + KmHash->Digest.Size;
        DEBUG(( DEBUG_INFO, "\nPCR7_DATA, Size[0x%08x]", Data32));
        PrintBuf( Data32, (UINT8*)Pcr7Data );

        HashDataAddr[0] = (UINT8*)Pcr7Data;
        HashDataAddrLen[0] = Data32;

        sha1_vector( 1, HashDataAddr, HashDataAddrLen, &Sha1Digest[0]);
        sha256_vector( 1, HashDataAddr, HashDataAddrLen, &Sha256Digest[0]);

        DEBUG(( DEBUG_INFO, "\nPCR7_DATA SHA1 Digest" ));
        PrintBuf( sizeof(Sha1Digest), &Sha1Digest[0] );

        DEBUG(( DEBUG_INFO, "\nPCR7_DATA SHA256 Digest" ));
        PrintBuf( sizeof(Sha256Digest), &Sha256Digest[0] );

        if( 1 == TpmType )
        {
            // TPM 1.2 did not support the Authority Measure.
        }
        else if ( (2 == TpmType ) || ( 3 == TpmType ) )
        {
            Status =  CreateBootGuardTPM20Event(
                                                    PeiServices,
                                                    7,                      // PcrIndex
                                                    0x80000001,             // EV_EFI_VARIABLE_DRIVER_CONFIG
                                                    &Sha1Digest[0],
                                                    &Sha256Digest[0],
                                                    (UINT8 *)AuthoritySCRTMStr,
                                                    sizeof(AuthoritySCRTMStr)
                                                    );
            if( EFI_ERROR(Status) )
            {
                // Log Event Error
                break;
            }
        }
    } while( FALSE );

    if( EFI_ERROR(Status) )
    {
        // Do something
    }
    return Status;

}

EFI_STATUS LogDetailPCREvent(
    IN CONST EFI_PEI_SERVICES **PeiServices,
    IN UINT8 TpmType
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINTN                       unIdx;
    PCR0_DATA                   *Pcr0Data;
    UINT8                       PcrDataBuffer[MAX_PCR0_DATA_LEN];
    KEY_MANIFEST_STRAUCTURE     *KmStructure = NULL;
    BOOT_POLICY_MANIFEST_HEADER *BpmStructure = NULL;
    UINT8                       *AcmTable = NULL;
    RSA2048_KEY_SIGNATURE_STRUCT    *RsaKss = NULL;
    BPM_COMMON_HEADER           *BpmCommHdr = NULL;
    HASH_STRUCTURE              *pCommHashStru = NULL;
    UINT8                       *Buffer = NULL;
    UINT8                       Sha1Digest[SHA1_DIGEST_SIZE];
    UINT8                       Sha256Digest[SHA256_DIGEST_SIZE];
    CONST UINT8*                HashDataAddr[10];
    UINTN                       HashDataAddrLen[10];
    UINTN                       HashDataCount = 0;
    UINTN                       unTmpVal;
    UINTN                       AcmSigOffset = 0;
    COMMON_KEY_SIG_STRUCT_A     *KeySigA = NULL;
    COMMON_KEY_SIG_STRUCT_B     *KeySigB = NULL;
    COMMON_KEY_SIG_STRUCT_C     *KeySigC = NULL;
    UINT8                       *Signature = NULL;
    IBB_ELEMENT_A               *IbbElmA = NULL;
    UINT8                       *IbbElmB = NULL;
    IBB_ELEMENT_C               *IbbElmC = NULL;
    HASH_STRUCTURE              *IbbElmD = NULL;
    
    UINTN                       ModuleSize;
    UINTN                       ReserveBit;
    BOOLEAN                     RklCpuCheck = FALSE;

    DEBUG(( DEBUG_INFO,  "[BootGuardTCG2.c] : Enter LogDetailPCREvent(...)\n"));

    Pcr0Data = (PCR0_DATA*)&PcrDataBuffer[0];
    (*PeiServices)->SetMem (Pcr0Data, sizeof(PcrDataBuffer), 0);

    do
    {
        DEBUG(( DEBUG_INFO, "MSR[0x%x]:[%08x]\n", MSR_BTG_SACM_INFO, ReadMsr (MSR_BTG_SACM_INFO) ));
        DEBUG(( DEBUG_INFO, "ACM_STATUS Addr: %x:[%08x]\n", MMIO_ACM_STATUS, ACM_STATUS ));
        DEBUG(( DEBUG_INFO, "ACM_POLICY_STATUS Addr: %x:[%08x]\n", MMIO_ACM_POLICY_STATUS, ACM_POLICY_STATUS ));

        //
        HashDataAddr[HashDataCount] = (UINT8*)MMIO_ACM_POLICY_STATUS;
        HashDataAddrLen[HashDataCount] = sizeof(Pcr0Data->AcmPolicyStatus);
        ++HashDataCount;
        DEBUG(( DEBUG_INFO, "Pcr0Data->AcmPolicyStatus = [0x%08x]\n", ACM_POLICY_STATUS ));

        Status = FindEntryInFit( FIT_ACM_TYPE, (VOID **)&AcmTable );
        if( EFI_ERROR(Status) )
        {
            DEBUG(( DEBUG_INFO, "BootGuardTCG2.c[%d]: TRACE ERROR - %r\n", __LINE__, Status ));
            break;
        }
        DEBUG(( DEBUG_INFO, "\nAcmTable: Addr[0x%08x]\n", (UINTN)AcmTable));

        // Get ACM SVN
        HashDataAddr[HashDataCount] = (UINT8*)((UINTN)AcmTable + 0x1C);
        HashDataAddrLen[HashDataCount] = sizeof(Pcr0Data->AcmHeaderSvn);
        ++HashDataCount;
        DEBUG(( DEBUG_INFO, "ACM_SVN locate at AcmTable Offset[0x1C], Addr[%x]: %x\n", (UINTN)AcmTable + 0x1C ));
        DEBUG(( DEBUG_INFO, "Pcr0Data->ACM_SVN = [0x%04x]\n", MmioRead16( (UINTN)AcmTable + 0x1C) ));

        // Check Module Size
        ModuleSize = *(UINT32*)((UINTN)AcmTable + 24);
        // Check Reserve Bit
        ReserveBit = *(UINT32*)((UINTN)AcmTable + 56);
        
        // Check if is RKL Cpu
#if(CML_RKL_CPU_CHECK == 1)
        {
            if (IsRklCpu()) 
                RklCpuCheck = TRUE;
        }
#endif

        // Check ACM Key Size
        if (ReserveBit == 1){
            
            unTmpVal = *(UINT32*)((UINTN)AcmTable + (ModuleSize * 4) - 0x6c0 + 120);
            if(!RklCpuCheck)
                unTmpVal = *(UINT32*)((UINTN)AcmTable + 120);
            
            if ( 64 == unTmpVal || 96 == unTmpVal ) // RSA2048 or RSA3072
            {
                if(64 == unTmpVal){
                    
                    AcmSigOffset = (ModuleSize * 4) - 0x4c0 + SIZE_ACM_HEADER + unTmpVal*4 + 4;
                    if(!RklCpuCheck)
                        AcmSigOffset = SIZE_ACM_HEADER + unTmpVal*4 + 4;
                
                }else{
                    
                    AcmSigOffset = (ModuleSize * 4) - 0x6c0 + SIZE_ACM_HEADER + unTmpVal*4;
                    if(!RklCpuCheck)
                        AcmSigOffset = SIZE_ACM_HEADER + unTmpVal*4;
                
                }
            }else{
                DEBUG(( DEBUG_INFO, "BootGuardTCG2.c[%d]: TRACE ERROR - %r\n", __LINE__, Status ));
                break;
            }  
        }else {
            unTmpVal = *(UINT32*)((UINTN)AcmTable + 120);
            if ( 64 == unTmpVal || 96 == unTmpVal ) // RSA2048 or RSA3072
            {
                if(64 == unTmpVal){
                    AcmSigOffset = SIZE_ACM_HEADER + unTmpVal*4 + 4;
                }else{
                    AcmSigOffset = SIZE_ACM_HEADER + unTmpVal*4;
                }
            }else{
                DEBUG(( DEBUG_INFO, "BootGuardTCG2.c[%d]: TRACE ERROR - %r\n", __LINE__, Status ));
                break;
            }
        }
        DEBUG(( DEBUG_INFO, "\nModuleSize: [0x%08x]\n", ModuleSize));
        DEBUG(( DEBUG_INFO, "\nReserveBit: [0x%08x]\n", ReserveBit));
        DEBUG(( DEBUG_INFO, "\nunTmpVal: [0x%08x]\n", unTmpVal));
        DEBUG(( DEBUG_INFO, "\nAcmSigOffset: [0x%08x]\n", AcmSigOffset));
        
        
        HashDataAddr[HashDataCount] = (UINT8*)((UINTN)AcmTable + AcmSigOffset);
        HashDataAddrLen[HashDataCount] = unTmpVal * 4;
        ++HashDataCount;
        DEBUG(( DEBUG_INFO, "\nACM Sig locate at AcmTable Offset[0x%x], Addr[0x%08x]", AcmSigOffset, (UINTN)AcmTable + 0x184 ));
        PrintBuf( HashDataAddrLen[HashDataCount-1], HashDataAddr[HashDataCount-1] );

        Status = FindEntryInFit( FIT_KM_TYPE, (VOID **)&KmStructure );
        if( EFI_ERROR(Status) )
        {
            DEBUG(( DEBUG_INFO, "BootGuardTCG2.c[%d]: TRACE ERROR - %r\n", __LINE__, Status ));
            break;
        }
        DEBUG(( DEBUG_INFO, "\nKmStructure: Addr[0x%08x]\n", (UINTN)KmStructure));
        ShowStruID( (UINT8*)KmStructure );

        KeySigA   = (COMMON_KEY_SIG_STRUCT_A*)((UINTN)KmStructure + (UINTN)KmStructure->KeySignatureOffset);
        KeySigB   = (COMMON_KEY_SIG_STRUCT_B*)((UINTN)KeySigA + sizeof(COMMON_KEY_SIG_STRUCT_A));
        KeySigC   = (COMMON_KEY_SIG_STRUCT_C*)((UINTN)KeySigB + KeySigA->Pub_KeySize/8);
        Signature =                   (UINT8*)((UINTN)KeySigC + sizeof(COMMON_KEY_SIG_STRUCT_C));
        DEBUG(( DEBUG_INFO, "\nPcr0Data->KmSignature"));
        HashDataAddr[HashDataCount] = Signature;
        HashDataAddrLen[HashDataCount] = KeySigC->Sig_KeySize/8;
        ++HashDataCount;
        PrintBuf( HashDataAddrLen[HashDataCount-1], HashDataAddr[HashDataCount-1] );

        Status = FindEntryInFit( FIT_BPM_TYPE, (VOID **)&BpmStructure );
        if( EFI_ERROR(Status) )
        {
            DEBUG(( DEBUG_INFO, "BootGuardTCG2.c[%d]: TRACE ERROR - %r\n", __LINE__, Status ));
            break;
        }
        DEBUG(( DEBUG_INFO, "\nBpmStructure: Addr[0x%08x]\n", (UINTN)BpmStructure));
        ShowStruID( (UINT8*)BpmStructure );
        
        KeySigA   = (COMMON_KEY_SIG_STRUCT_A*)((UINTN)BpmStructure + (UINTN)BpmStructure->KeySignatureOffset);
        KeySigB   = (COMMON_KEY_SIG_STRUCT_B*)((UINTN)KeySigA + sizeof(COMMON_KEY_SIG_STRUCT_A));
        KeySigC   = (COMMON_KEY_SIG_STRUCT_C*)((UINTN)KeySigB + KeySigA->Pub_KeySize/8);
        Signature =                   (UINT8*)((UINTN)KeySigC + sizeof(COMMON_KEY_SIG_STRUCT_C));

        IbbElmA =  (IBB_ELEMENT_A*)((UINTN)BpmStructure + sizeof(BOOT_POLICY_MANIFEST_HEADER));
        IbbElmB =          (UINT8*)((UINTN)IbbElmA + sizeof(IBB_ELEMENT_A));
        IbbElmC =  (IBB_ELEMENT_C*)((UINTN)IbbElmB + IbbElmA->PostIbbHashSize/8);
        IbbElmD = (HASH_STRUCTURE*)((UINTN)IbbElmC + sizeof(IBB_ELEMENT_C));

        DEBUG(( DEBUG_INFO, "\nPcr0Data->BpmSignature"));
        HashDataAddr[HashDataCount] = Signature;
        HashDataAddrLen[HashDataCount] = KeySigC->Sig_KeySize/8;
        ++HashDataCount;
        PrintBuf( HashDataAddrLen[HashDataCount-1], HashDataAddr[HashDataCount-1] );

        DEBUG(( DEBUG_INFO, "\nIBB Segment Element: Addr[0x%08x]\n", (UINTN)IbbElmA));
        ShowStruID((UINT8*)IbbElmA);

        Status = EFI_SUCCESS;
        pCommHashStru = IbbElmD;
        for (unIdx=0; unIdx < IbbElmC->IbbDigestListCount; ++unIdx)
        {
            if (TPM_ALG_SHA256 == pCommHashStru->HashAlg)
            {
                HashDataAddr[HashDataCount] = pCommHashStru->HashBuffer;
                HashDataAddrLen[HashDataCount] = SHA256_DIGEST_SIZE;
                sha256_vector( HashDataCount + 1, HashDataAddr, HashDataAddrLen, (UINT8*)&Sha256Digest[0] );
                DEBUG(( DEBUG_INFO, "\nIBB SHA256 Digest"));
                PrintBuf( HashDataAddrLen[HashDataCount], HashDataAddr[HashDataCount] );
            }
            else if (TPM_ALG_SHA1 == pCommHashStru->HashAlg)
            {
                HashDataAddr[HashDataCount] = pCommHashStru->HashBuffer;
                HashDataAddrLen[HashDataCount] = SHA1_DIGEST_SIZE;
                sha1_vector( HashDataCount + 1, HashDataAddr, HashDataAddrLen, (UINT8*)&Sha1Digest[0] );
                DEBUG(( DEBUG_INFO, "\nIBB SHA1 Digest"));
                PrintBuf( HashDataAddrLen[HashDataCount], HashDataAddr[HashDataCount] );
            }
            else if (TPM_ALG_SHA384 == pCommHashStru->HashAlg)
            {
                HashDataAddr[HashDataCount] = pCommHashStru->HashBuffer;
                HashDataAddrLen[HashDataCount] = SHA384_DIGEST_SIZE;
                // TODO: To Support the SHA384 Algorithm
                DEBUG(( DEBUG_INFO, "\nIBB SHA384 Digest"));
                PrintBuf( HashDataAddrLen[HashDataCount], HashDataAddr[HashDataCount] );
            }
            else if (TPM_ALG_SM3_256 == pCommHashStru->HashAlg)
            {
                HashDataAddr[HashDataCount] = pCommHashStru->HashBuffer;
                HashDataAddrLen[HashDataCount] = SM3_256_DIGEST_SIZE;
                // TODO: To Support the SM3 Algorithm
                DEBUG(( DEBUG_INFO, "\nIBB SM3 Digest"));
                PrintBuf( HashDataAddrLen[HashDataCount], HashDataAddr[HashDataCount] );
            }
            else
            {
                Status = EFI_NOT_FOUND;
                DEBUG(( DEBUG_INFO, "BootGuardTCG2.c[%d]: TRACE ERROR - %r\n", __LINE__, Status ));
                break;
            }
            pCommHashStru = (HASH_STRUCTURE*)((UINTN)pCommHashStru->HashBuffer + (UINTN)pCommHashStru->Size);
        }

        if (EFI_ERROR (Status))
        {
            break;
        }
        // Increase the Hash Data Count
        ++HashDataCount;

        DEBUG(( DEBUG_INFO, "\nDump PCR0_DATA Common Hash Structure" ));
        PrintAryHashBuf( HashDataCount - 1, HashDataAddr, HashDataAddrLen);

        DEBUG(( DEBUG_INFO, "\nPCR0_DATA SHA1 Digest" ));
        PrintBuf( sizeof(Sha1Digest), &Sha1Digest[0] );
        
        DEBUG(( DEBUG_INFO, "\nPCR0_DATA SHA256 Digest" ));
        PrintBuf( sizeof(Sha256Digest), &Sha256Digest[0] );

        if( 1 == TpmType )
        {
            Status =  CreateBootGuardTPM12Event(
                                                PeiServices, 
                                                0,                      // PcrIndex
                                                0x00000007,             // EventType
                                                &Sha1Digest[0],
                                                (UINT8 *)DetailPCRStr,
                                                sizeof(DetailPCRStr)
                                                );
            if( EFI_ERROR(Status) )
            {
                // Log Event Error
                break;
            }
        }
        else if ( (2 == TpmType ) || ( 3 == TpmType ) )
        {
            Status =  CreateBootGuardTPM20Event(
                                                    PeiServices,
                                                    0,                      // PcrIndex
                                                    0x00000007,             // EventType
                                                    &Sha1Digest[0],
                                                    &Sha256Digest[0],
                                                    (UINT8 *)DetailPCRStr,
                                                    sizeof(DetailPCRStr)
                                                    );
            if( EFI_ERROR(Status) )
            {
                // Log Event Error
                break;
            }
        }
    } while( FALSE );

    if( EFI_ERROR(Status) )
    {
        // Do something
    }

    return EFI_SUCCESS;
}

BOOLEAN CheckCpuMsrBootGuardSupport()
{
    UINT64      u64Msr13A;

    u64Msr13A = ReadMsr (MSR_BTG_SACM_INFO);

    u64Msr13A = u64Msr13A & B_BTG_SACM_INFO_CAPABILITY;

    if (u64Msr13A != 0)
    {
        DEBUG ((DEBUG_INFO, "Processor supports Boot Guard.\n"));
    }
    else
    {
        DEBUG ((DEBUG_INFO, "Processor does not support Boot Guard.\n"));
    }

    return u64Msr13A ? TRUE : FALSE;
}

EFI_STATUS
BootGuardTcg2MeasureCRTMVersion (
    CONST EFI_PEI_SERVICES **PeiServices, 
    VOID *_TrEEPeiPpi )
{
    ACM_BIOS_POLICY     AcmPolicySts;
    UINT8               TpmStartupLocality;
    EFI_STATUS          Status = EFI_NOT_READY;
    VOID                *TrEEPeiPpi = NULL;
    UINT8               TpmType;
    
    DEBUG(( DEBUG_INFO, "BootGuardTCG2.c[%d]: Enter BootGuardTcg2MeasureCRTMVersion\n", __LINE__));
    
    TpmType = CheckTpmDevice(PeiServices);
    
    AcmPolicySts.Data = GetAcmPolicySts ();
    DEBUG(( DEBUG_INFO, "BootGuardTCG2.c[%d]: AcmPolicy = 0x%016llX\n", __LINE__, AcmPolicySts.Data));
	
#if defined CBNT_TCG_EVENT && CBNT_TCG_EVENT == 0
	TpmStartupLocality = TPM_STARTUP_LOCALITY_3;
#endif
#if defined CBNT_TCG_EVENT && CBNT_TCG_EVENT == 1    
	TpmStartupLocality = TPM_STARTUP_LOCALITY_0;
    //
    // If BootGuard ACM is the S-CRTM, check for the TPM Startup locality used.
    //   b'001--> BTG / b'010 (2) --> TXT / b'100 (4) --> PFR
    //
    if (AcmPolicySts.Bits.SCrtmStatus != 0) {
      //
      // Update TPM startup locality based on the ACM Policy Status TpmStartupLocality field:
      //   0x0 : Startup Locality = 3
      //   0x1 : Startup Locality = 0
      //
      if (AcmPolicySts.Bits.TpmStartupLocality == 0) {
        TpmStartupLocality = TPM_STARTUP_LOCALITY_3;
      }
    }
#endif
    DEBUG(( DEBUG_INFO, "BootGuardTCG2.c[%d]: TpmStartupLocality = 0x%X\n", __LINE__, TpmStartupLocality));

    Status = (*PeiServices)->LocatePpi(
                 PeiServices,
                 &gIntAmiTreePpiGuid,
                 0, NULL,
                 &TrEEPeiPpi);
    if( EFI_ERROR(Status) )
    {
        TrEEPeiPpi = NULL;
    }

    if ( CheckCpuMsrBootGuardSupport() == FALSE ) {
        goto TCG_TPM_CRTM_L;
    }
    
#if defined CBNT_TCG_EVENT && CBNT_TCG_EVENT == 0
    Status = ACM_PostSuccess();
    if( !EFI_ERROR(Status) )
    {
        Status = ACM_TpmStsChk( PeiServices );
        if( !EFI_ERROR(Status) ) {
            Status = LogLocalityStartupEvent( PeiServices, TpmType, TpmStartupLocality);
            ASSERT_EFI_ERROR ( Status );
            Status = LogDetailPCREvent( PeiServices, TpmType );
            ASSERT_EFI_ERROR ( Status );
            Status = LogAuthorityPCREvent( PeiServices, TpmType );
            ASSERT_EFI_ERROR ( Status );
        } else {
            goto TCG_TPM_CRTM_L;   	    
        }
    }
    else
    {
        DEBUG(( DEBUG_INFO, "[%d]: The BootGuard ACM did not Enable\n", __LINE__));
        Status = EFI_SUCCESS;
    }
#endif
#if defined CBNT_TCG_EVENT && CBNT_TCG_EVENT == 1
    Status = LogLocalityStartupEvent( PeiServices, TpmType, TpmStartupLocality);
    ASSERT_EFI_ERROR ( Status );

    if (AcmPolicySts.Bits.SCrtmStatus != 0) {
        Status = LogDetailPCREvent( PeiServices, TpmType );
        ASSERT_EFI_ERROR ( Status );
        Status = LogAuthorityPCREvent( PeiServices, TpmType );
        ASSERT_EFI_ERROR ( Status );
    }
#endif
    
    DEBUG(( DEBUG_INFO, "BootGuardTCG2.c[%d]: End of BootGuardTcg2MeasureCRTMVersion\n", __LINE__));
    
TCG_TPM_CRTM_L: ;
    if( 1 == TpmType )
    {
        Tpm12MeasureCRTMVersion( PeiServices );
    }
    else if ( (2 == TpmType ) || ( 3 == TpmType ) )
    {
        Tpm20MeasureCRTM( PeiServices, TrEEPeiPpi );
    }
    else
    {
        if( 2 == CheckTreeHobTpmDevice( PeiServices ) )
        {
            Tpm20MeasureCRTM( PeiServices, TrEEPeiPpi );
        }
        else
        {
            Tpm12MeasureCRTMVersion( PeiServices );
        }
    }
    
    return EFI_SUCCESS;
}

#endif //   #if defined(BTG_TCG2_CANON) && BTG_TCG2_CANON == 1

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2019, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
