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

/**

EIP474443 Start >>
[Root cause]
The target BIOS will combine the Pre-Matisse BIOS(16MB) and Matisse BIOS(16MB) as one 32MB binary.
These 2 BIOS binary are independent build, so the FLASH_SIZE always shows 16MB for EBX.
Lenovo tool (flash2.efi) could not distinguish between Pre-Matisse and Matisse BIOS with same EBX value.

[Solution]
Return the EBX=32MB for Pre-Matisse and EBX=16MB for Matisse to meet the Lenovo tool behavior.

add EIP474443 solution here as a sample

EIP474443 End <<

**/
//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------

#define ADD_EIP474443_SAMPLE_CODE 0

#include <EFI.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Token.h>
#include <AmiSmm.h>
#include <LEMRomIDFFS.h>
#include <Library/OEMEMLib.h>
#include <Protocol/OemSwSmiDispatchProtocol.h>
#include <Protocol/LEMRomLayoutProtocol.h>
#include <BiosSwSmiCommon.h>
#if ADD_EIP474443_SAMPLE_CODE
#include <Library/BaseLib.h> //EIP474443
#endif
#include <LEMRomIDFFS.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
#if ADD_EIP474443_SAMPLE_CODE
//EIP474443 >>
#define CSP_AMD_CPUID_FMF      0x80000001  // Family Model Features information
#define CSP_RAW_FAMILY_ID_MASK 0x0FFF0F00
#define CSP_F17_ZP_RAW_ID      0x00800F00
#define CSP_F15_BR_RAW_ID      0x00660F00
#define CSP_F17_RV_RAW_ID      0x00810F00
#define CSP_F17_MTS_RAW_ID     0x00870F00
//EIP474443 <<
#endif
//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
#if ADD_EIP474443_SAMPLE_CODE
//EIP474443 >>
/**
    This function is used to check current CPU family type

    @param NONE

    @retval L"Kern" :  Fammly 15  example Bristol
            L"Taishan" :  Fammly 17 00h example Summit
            L"Sandstone" : Fammly 17 10h example Raven 
            L"Huashan" : Fammly 17 70h example Matisse 
**/
CHAR16* CspGetFamilyPkgType (
  )
{
    UINT32                      RegEax = 0;
    UINT32                      RegEbx = 0;
    UINT32                      RegEcx = 0;
    UINT32                      RegEdx = 0;
    CHAR16*                     String=0;
    
    AsmCpuid(CSP_AMD_CPUID_FMF, &RegEax, &RegEbx, &RegEcx, &RegEdx);

    switch (RegEax & CSP_RAW_FAMILY_ID_MASK) {
        case CSP_F15_BR_RAW_ID :
            String = (CHAR16*)L"Kern"; 
            break;
        case CSP_F17_ZP_RAW_ID : 
            String = (CHAR16*)L"Taishan";
            break;
        case CSP_F17_RV_RAW_ID :
            String = (CHAR16*)L"Sandstone";
            break;
        case CSP_F17_MTS_RAW_ID :
            String = (CHAR16*)L"Huashan";
            break;    
        default:
            String = (CHAR16*)L"Unknown";
            break;
    }
    return String;
}
//EIP474443 <<
#endif

/**
    Procedure:   Get the Offset of BIOS Version String in the BIOS Image File
    Description: This SMI is used to get the offset of BIOS Version string in the BIOS image file. If the input
                image file is BIOS-only image file. the offset is related to the file start position (which is zero).
                If the input image file is whole BIOS FLASH ROM image (BIOS + ME) file, the offset is related to the
                start position that jumps over the non-BIOS portion. The BIOS version string is defined as xxxKTnnAX.YY
                where xxxKTnnA is BIOS version and X.YY is boot block version.
    Input:
         AH = 03h
         BL = 00h
         ECX = BIOS Image File length (This parameter was only used for BIOS Guard enable system)
         ESI = High 32bit physical address that point to BIOS image memory buffer (This parameter was only used for BIOS Guard enable system)
         EDI = Low 32bit physical address that point to BIOS image memory buffer (This parameter was only used for BIOS Guard enable system)
         
    Output:
        EBX = Actual BIOS (without ME) size. This new defined return value is for the case that the input BIOS image file
            is whole BIOS FLASH ROM image file, where includes BIOS and ME. For example. the input file may be 8MB (BIOS + ME), 
            but actual BIOS size is 5MB. In the condition, the utility which utilizes this SMI should first jump over 3MB of the
            input file, then start to get the BIOS version string at the offset returned in ECX.
        ECX = Offset of BIOS version string in BIOS Image file.
        EDX = 0x02 This field is also new defined as SMI revision. The SMI revision should be fixed to 0x02
    
    @param[in][out]EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
    
    NOTE: 
    wflash2x64.exe imagexxx.bin /bgd
    if meet issue 'System hang up at OS', try modify below PCD
    
    PcdMapping
        Name = "AmiPcdSmmCommunicationBufferSize"
        GuidSpace = "gAmiModulePkgTokenSpaceGuid"
        PcdType = "PcdsFixedAtBuild"
        DataType = "Uint32"
        Value = "0x3200000" # 50M
        Offset = 00h
        Length = 04h
        TargetDSC = Yes
    End
    
    
**/
EFI_STATUS
GetTheOffsetOfBiosVersionStringRevision02(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
)
{
    EFI_STATUS      Status = EFI_SUCCESS;
    UINT8           *BiosImagePhysicalAddress = 0;
    UINT8           *bTempPointer = NULL;
    UINT64          i = 0,j=0;
    BOOLEAN         bFound = FALSE; //default FALSE
#if defined(LEM_DEBUG_ENABLE) && LEM_DEBUG_ENABLE
//    EFI_TIME        Time = {0};
#endif
    EFI_GUID        gLEMRomIdFFSGuid = LEM_ROMID_FFS_GUID;
    EFI_GUID        *gTempGuid = NULL;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "  GetTheOffsetOfBiosVersionStringRevision02 start \n"));
    LEM_DEBUG (( DEBUG_VERBOSE, "  BIOS Image File length %x, High 32bit physical address %x, Low 32bit physical address %x, The SMI revision %x \n",
                                  pOemSwSmiCpuState->RegECX, pOemSwSmiCpuState->RegESI, pOemSwSmiCpuState->RegEDI, pOemSwSmiCpuState->RegEDX ));
    
    pOemSwSmiCpuState->RegEDX = 0x02;   //This field is also new defined as SMI revision. The SMI revision should be fixed to 0x02
    pOemSwSmiCpuState->RegEBX = pOemSwSmiCpuState->RegECX;  //[out] BIOS size
    
    BiosImagePhysicalAddress = (UINT8 *)( ( ( (UINT64)pOemSwSmiCpuState->RegESI ) << 32 ) + pOemSwSmiCpuState->RegEDI );
    
#if defined(LEM_DEBUG_ENABLE) && LEM_DEBUG_ENABLE
//    LEM_DEBUG (( DEBUG_VERBOSE, "  search BIOS Image start \n"));
    
//    Status = pRS->GetTime(&Time, NULL);
//    if(!EFI_ERROR(Status))
//    {
//        LEM_DEBUG (( DEBUG_VERBOSE, "  %d Year %d Month %d Day %d Hour %d Minute %d Second \n",Time.Year, Time.Month, Time.Day, Time.Hour, Time.Minute, Time.Second));
//    }
#endif
    
    //check parameter
    if( pOemSwSmiCpuState->RegECX < sizeof(EFI_GUID) ) goto exit;
    
    //search BIOS Image
    bTempPointer = BiosImagePhysicalAddress;
    for( i = 0; i < ( pOemSwSmiCpuState->RegECX - sizeof(EFI_GUID) ); i++, bTempPointer++)
    {
#if defined(LEM_DEBUG_ENABLE) && LEM_DEBUG_ENABLE
//        if( (i == 0) || (i == 0xf70) || (i == 0x60000) || (i == 0x900e0) )
//        {
//            LEM_DEBUG (( DEBUG_VERBOSE, "  Bios Image Offset %x \n",i));
//            for( j=0;j<0xa0;j++)
//            {
//                if(j && (j%16 == 0) ) LEM_DEBUG (( DEBUG_VERBOSE, "\n"));
                
//                LEM_DEBUG (( DEBUG_VERBOSE, "%02x ",bTempPointer[j]));
//            }
//            LEM_DEBUG (( DEBUG_VERBOSE, "  \n"));
//        }
#endif
        gTempGuid = (EFI_GUID *)bTempPointer;
        
        //if the same
        if( guidcmp( gTempGuid, &gLEMRomIdFFSGuid ) == 0 )
        {
            bFound = TRUE;
            break;
        }
    }
    
#if defined(LEM_DEBUG_ENABLE) && LEM_DEBUG_ENABLE
//    LEM_DEBUG (( DEBUG_VERBOSE, "  search BIOS Image end bFound %x \n", bFound ));
    
//    Status = pRS->GetTime(&Time, NULL);
//    if(!EFI_ERROR(Status))
//    {
//        LEM_DEBUG (( DEBUG_VERBOSE, "  %d Year %d Month %d Day %d Hour %d Minute %d Second \n",Time.Year, Time.Month, Time.Day, Time.Hour, Time.Minute, Time.Second));
//    }
#endif
    
    if(bFound) pOemSwSmiCpuState->RegECX = (UINT32)( bTempPointer - BiosImagePhysicalAddress + sizeof(EFI_FFS_FILE_HEADER) );   //Offset of BIOS version string in BIOS Image file.
    
exit:
    LEM_DEBUG (( DEBUG_VERBOSE, "  GetTheOffsetOfBiosVersionStringRevision02 end \n"));
    LEM_DEBUG (( DEBUG_VERBOSE, "  Actual BIOS size %x, Offset of BIOS version string %x, The SMI revision %x \n",
                                pOemSwSmiCpuState->RegEBX, pOemSwSmiCpuState->RegECX, pOemSwSmiCpuState->RegEDX ));
    
    if(bFound) return EFI_SUCCESS;
    else return EFI_NOT_FOUND;
}

/**
    Procedure:   GetPositionofBiosVersion
    Description: This SMI is used to get the position of BIOS version string in the BIOS ROM file. 
                 The position is related to the start position (which is zero) of the image file.
    
    @param[in][out]EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
    
    @retval ECX =   Position of BIOS version string in BIOS ROM file
            
**/
EFI_STATUS
GetPositionofBiosVersion(
	IN OUT EFI_OEM_SWSMI_CPU_STATE	*pOemSwSmiCpuState
)
{
    EFI_STATUS      Status = EFI_SUCCESS;
    
#if defined LenovoRomId_SUPPORT && LenovoRomId_SUPPORT == 1
    UINTN           DataAddr = 0, DataSize = 0;
    UINT32          Flash4GBMapStart,BiosVersionOffset;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "  GetPositionofBiosVersion start RegESI %x, RegEDI %x \n", pOemSwSmiCpuState->RegESI, pOemSwSmiCpuState->RegEDI));
    
    //wflash2x64.exe imagexxx.bin /bgd
    if( pOemSwSmiCpuState->RegESI || pOemSwSmiCpuState->RegEDI )
        return GetTheOffsetOfBiosVersionStringRevision02( pOemSwSmiCpuState );
    
    Flash4GBMapStart = 0xFFFFFFFF - FLASH_SIZE;
    Flash4GBMapStart ++;

    Status = GetFFSDataAddress(gLEMRomIdFFSGuid, FV_MAIN_BASE, &DataAddr, &DataSize);
    LEM_DEBUG (( DEBUG_VERBOSE, " GetFFSDataAddress Status = %r \n",Status));
    if(EFI_ERROR(Status)){
        LEM_ROM_LAYOUT_PROTOCOL     *gLemRomLayoutProtocol = NULL;
        UINTN                       MaxRomAreaNum,i;
        EFI_PHYSICAL_ADDRESS        Address;
        
        Status = pSmst->SmmLocateProtocol (&gSmmLemRomLayoutProtocolGuid, NULL, &gLemRomLayoutProtocol);
        if(EFI_ERROR(Status)) goto LEMRomLayoutExit;
        
        Status = gLemRomLayoutProtocol->LemGetMaximumRomAreaNumber(&MaxRomAreaNum);
        if(EFI_ERROR(Status)) goto LEMRomLayoutExit;
        
        for(i=0; i<MaxRomAreaNum; i++)
        {
            Status = gLemRomLayoutProtocol->LemGetRomAreaAddressByIndex(i, &Address);
            if(EFI_ERROR(Status)) continue;
            
            Status = GetFFSDataAddress(gLEMRomIdFFSGuid, (UINTN)Address, &DataAddr, &DataSize);
            if(!EFI_ERROR(Status)) break;
        }
        
        if(i == MaxRomAreaNum)
        {
            goto LEMRomLayoutExit;
        }
        
        Status = gLemRomLayoutProtocol->LemGetEntryOffsetByRomAreaAddress(Address, &BiosVersionOffset);
        if(!EFI_ERROR(Status))
        {
#ifdef FULL_FLASH_SIZE
            pOemSwSmiCpuState->RegEBX = (UINT32)FULL_FLASH_SIZE;
#endif
            pOemSwSmiCpuState->RegECX = (UINT32)DataAddr - (UINT32)Address + (UINT32)BiosVersionOffset;
            pOemSwSmiCpuState->RegEDX = (UINT32)0x02;
        }
        
        LEM_DEBUG (( DEBUG_VERBOSE, "GetPositionofBiosVersion FOUND = %x\n",pOemSwSmiCpuState->RegECX));
        return Status;
    }
    
LEMRomLayoutExit:
    
    LEM_DEBUG (( DEBUG_VERBOSE, " RomLayoutProtocol DataAddr=%x,Status = %r \n",DataAddr,Status));
    if(EFI_ERROR(Status)) {
        pOemSwSmiCpuState->RegEAX = 0x80000000;
        return EFI_UNSUPPORTED;
    }
    
//CastlePeakWS
//#if defined FLASH_SIZE && FLASH_SIZE == 0x2000000
//    BiosVersionOffset = OEM_ROM_ID_Address;
//#else
    BiosVersionOffset = (UINT32)DataAddr - Flash4GBMapStart;
//#endif
    
    LEM_DEBUG (( DEBUG_VERBOSE, " BiosVersionOffset = %x \n",BiosVersionOffset));
//LEM_D20140904_FL_GetBiosVersionStringOffsetSmi Start
    pOemSwSmiCpuState->RegEBX = (UINT32)FLASH_SIZE;
//LEM_D20140904_FL_GetBiosVersionStringOffsetSmi End
    #if defined (FWCAPSULE_FILE_FORMAT) && FWCAPSULE_FILE_FORMAT 
        //0 - Include Aptio FW Signature Block inside the AMI.ROM as a ROM Hole Ffs file\1 - Generate Signed Aptio FW Capsule file. 
    BiosVersionOffset+=0x1000;  //if secure support ,then add the capsule header size
//LEM_D20140904_FL_GetBiosVersionStringOffsetSmi Start
    pOemSwSmiCpuState->RegEBX = (UINT32)FLASH_SIZE + 0x1000;
//LEM_D20140904_FL_GetBiosVersionStringOffsetSmi End
    #endif

    pOemSwSmiCpuState->RegECX = (UINT32)BiosVersionOffset;
//LEM_D20140904_FL_GetBiosVersionStringOffsetSmi Start
    pOemSwSmiCpuState->RegEDX = (UINT32)0x02;
//LEM_D20140904_FL_GetBiosVersionStringOffsetSmi End
    
#if ADD_EIP474443_SAMPLE_CODE
//EIP474443 >>
#if defined PRETEST_32M_MYRTLE_CRB_SUPPORT && PRETEST_32M_MYRTLE_CRB_SUPPORT == 1
    //32MB ROM
    //Check CPU Type 
    if(StrCmp(L"Huashan", CspGetFamilyPkgType()) != 0){ //non-Matisse
        pOemSwSmiCpuState->RegEBX = 0x2000000; //32MB
#if defined (FWCAPSULE_FILE_FORMAT) && FWCAPSULE_FILE_FORMAT 
        pOemSwSmiCpuState->RegEBX = (UINT32)0x2000000 + 0x1000; //32MB
#endif
    }
#endif
//EIP474443 <<
#endif
    
    return Status;
#endif  //#if defined LenovoRomId_SUPPORT && LenovoRomId_SUPPORT == 1
    
    pOemSwSmiCpuState->RegEAX = 0x80000000; //bit 31    = 1 if SMI unsupported
    return EFI_UNSUPPORTED;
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
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
