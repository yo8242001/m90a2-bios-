//**        (C)Copyright 1985-2014, American Megatrends, Inc.            **

//----------------------------------------------------------------------------
// Include(s)
//----------------------------------------------------------------------------

#include <Token.h>
#include <Setup.h>
#include <AmiPeiLib.h>
//EIP593853 [Lenovo][USI][M90a-2]Bios post time is too long>>++
#include <MeBiosPayloadHob.h>
#include <Library/HobLib.h>
//EIP593853 [Lenovo][USI][M90a-2]Bios post time is too long<<++

#include <Ppi/HeciPpi.h> //CoffeeLake platform sample,need OEM porting depend on the platform
#include <AsfMsgs.h> //CoffeeLake platform sample,need OEM porting depend on the platform
//----------------------------------------------------------------------------
// Constant, Macro and Type Definition(s)
//----------------------------------------------------------------------------
// Constant Definition(s)

// Macro Definition(s)

// Type Definition(s)
#define USE_SOL 0x0001
#define ASF_BOOT_OPTIONS_PRESENT      0x16

// Function Prototype(s)

//----------------------------------------------------------------------------
// Variable and External Declaration(s)
//----------------------------------------------------------------------------
// Variable Declaration(s)

// GUID Definition(s)

// Function Definition(s)

/**
    Procedure:   LnvSolPeiInit
    Description: This function is the entry point for this PEI. This function initializes the OEM board
    
    @param FfsHeader   Pointer to the FFS file header
           PeiServices Pointer to the PEI services table
    
    @retval Return Status based on errors that occurred while waiting for time to expire.
    
    Notes: This function could initialize OEM for anything.
**/

EFI_STATUS EFIAPI LnvSolPeiInit (
    IN       EFI_PEI_FILE_HANDLE   FileHandle,
    IN CONST EFI_PEI_SERVICES      **PeiServices )
{
    EFI_STATUS                     Status = EFI_SUCCESS;
    HECI_PPI                       *HeciPpi;
    UINT32                         MeStatus;
    UINT32                         MeMode;
    GET_BOOT_OPTIONS               GetBootOptions;
    GET_BOOT_OPTIONS_RESPONSE      GetBootOptionsResponse;
    UINT32                         HeciLength;
//EIP593853 [Lenovo][USI][M90a-2]Bios post time is too long>>++
    EFI_BOOT_MODE                  BootMode;
    ME_BIOS_PAYLOAD_HOB            *MbpHob;
//EIP593853 [Lenovo][USI][M90a-2]Bios post time is too long<<++
    LEM_DEBUG((DEBUG_INFO,"[LnvSolPeiInit] Enter\n"));

//EIP593853 [Lenovo][USI][M90a-2]Bios post time is too long>>++
    Status = (*PeiServices)->GetBootMode( PeiServices, &BootMode );
    if (BootMode == BOOT_ON_S3_RESUME){
        LEM_DEBUG((DEBUG_INFO,"[LnvSolPeiInit] BootMode is %x\n", BootMode));
        return EFI_SUCCESS;
    }
    
    MbpHob  = (ME_BIOS_PAYLOAD_HOB *) GetFirstGuidHob (&gMeBiosPayloadHobGuid);
    if ((MbpHob != NULL) && (MbpHob->MeBiosPayload.FwPlatType.RuleData.Fields.IntelMeFwImageType == IntelMeConsumerFw)){
        return EFI_SUCCESS;
    }

//EIP593853 [Lenovo][USI][M90a-2]Bios post time is too long<<++
        
    Status = (*PeiServices)->LocatePpi (PeiServices,
                                        &gHeciPpiGuid,
                                        0,
                                        NULL,
                                        &HeciPpi
                                        );
    LEM_DEBUG((DEBUG_INFO,"[LnvSolPeiInit] Locate HeciPpi status = %r\n", Status));    
    if (EFI_ERROR(Status)) {
        return EFI_SUCCESS;
    }

    Status = HeciPpi->GetMeMode (&MeMode);
    if (EFI_ERROR (Status) || (MeMode != ME_MODE_NORMAL)) {
        LEM_DEBUG((DEBUG_INFO,"[LnvSolPeiInit] MeMode is %x\n", MeMode));
      return EFI_UNSUPPORTED;
    }

    Status = HeciPpi->GetMeStatus (&MeStatus);
    if (EFI_ERROR (Status) || (ME_STATUS_ME_STATE_ONLY (MeStatus) != ME_READY)) {
        LEM_DEBUG((DEBUG_INFO,"[LnvSolPeiInit] MeStatus is %x\n", MeStatus));
      return EFI_UNSUPPORTED;
    }
    
    ///
    /// Prepare Boot Option Command header
    ///
    GetBootOptions.AsfHeader.Fields.Command        = 0x03;
    GetBootOptions.AsfHeader.Fields.ByteCount      = ASF_MESSAGE_BYTE_COUNT_MAP (GET_BOOT_OPTIONS);
    GetBootOptions.AsfHeader.Fields.SubCommand     = 0x16;
    GetBootOptions.AsfHeader.Fields.VersionNumber  = 0x10;
    HeciLength                                     = sizeof (GET_BOOT_OPTIONS);

    Status = HeciPpi->SendMsg (
                     0,
                     (UINT32 *) &GetBootOptions,
                     HeciLength,
                     1,
                     0x02
                     );
    LEM_DEBUG((DEBUG_INFO,"[LnvSolPeiInit] Send Get BootOptions status = %r\n", Status));

    HeciLength = sizeof (GET_BOOT_OPTIONS_RESPONSE);
    LEM_DEBUG((DEBUG_INFO,"[LnvSolPeiInit] Get BootOptions size = %x\n", HeciLength));
    Status = HeciPpi->ReadMsg (
                     0,
                     1,
                     (UINT32 *) &GetBootOptionsResponse,
                     &HeciLength
                     );
    LEM_DEBUG((DEBUG_INFO,"[LnvSolPeiInit] Get BootOptions status = %r\n", Status));
    LEM_DEBUG((DEBUG_INFO,"[LnvSolPeiInit] Get BootOptions size = %x\n", HeciLength));

    if (EFI_ERROR (Status)) {
      return Status;
    }

    LEM_DEBUG((DEBUG_INFO,"[LnvSolPeiInit] GetBootOptionsResponse.Command = %x\n", GetBootOptionsResponse.Command ));
    LEM_DEBUG((DEBUG_INFO,"[LnvSolPeiInit] GetBootOptionsResponse.ByteCount = %x\n", GetBootOptionsResponse.ByteCount ));
    LEM_DEBUG((DEBUG_INFO,"[LnvSolPeiInit] GetBootOptionsResponse.AsfBootOptions.SubCommand = %x\n", GetBootOptionsResponse.AsfBootOptions.SubCommand ));
    LEM_DEBUG((DEBUG_INFO,"[LnvSolPeiInit] GetBootOptionsResponse.AsfBootOptions.Version = %x\n", GetBootOptionsResponse.AsfBootOptions.Version ));
    LEM_DEBUG((DEBUG_INFO,"[LnvSolPeiInit] GetBootOptionsResponse.AsfBootOptions.SpecialCommand = %x\n", GetBootOptionsResponse.AsfBootOptions.SpecialCommand ));
    LEM_DEBUG((DEBUG_INFO,"[LnvSolPeiInit] GetBootOptionsResponse.AsfBootOptions.BootOptions = %x\n", GetBootOptionsResponse.AsfBootOptions.BootOptionsMaskByte1 ));
    LEM_DEBUG((DEBUG_INFO,"[LnvSolPeiInit] GetBootOptionsResponse.AsfBootOptions.OemParameters = %x\n", GetBootOptionsResponse.AsfBootOptions.OemParameterByte1 ));

    if ( (GetBootOptionsResponse.AsfBootOptions.SubCommand == ASF_BOOT_OPTIONS_PRESENT) &&
         (GetBootOptionsResponse.AsfBootOptions.OemParameterByte1 &= USE_SOL) )
    {
        PcdSetBool(PcdForceTseMode, 1);
        LEM_DEBUG((DEBUG_INFO,"[LnvSolPeiInit] SOL connected, Set PcdForceTseMode to 1\n"));
    }
    return EFI_SUCCESS;
}

//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2014, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
