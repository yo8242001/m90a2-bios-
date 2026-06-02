//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************


/** @file AmiTxtTcgPeim.c
    Issue the TPM2 Startup command if TPM2.0 device did not 
    execute startup before.

**/

#include <Uefi.h>
#include <Library/DebugLib.h>
#include <Library/BaseLib.h>
#include <Library/UefiLib.h>
#include <Library/IoLib.h>
#include <Library/TimerLib.h>
#include <Library/BaseMemoryLib.h>
#include <Ppi/ReadOnlyVariable2.h>
#include <SetupVariable.h>
#include <Library/HobLib.h>
#include "AmiTxtTcgPeim.h"

#define AMI_SGX_SINIT_DATA_GUID \
    { 0x51f30caa, 0x6f0b, 0x4460, 0x8a, 0x67, 0x91, 0x93, 0xf0, 0xf7, 0xd6,\
      0xf3}

static EFI_GUID     gEfiSetupGuid                  = SETUP_GUID;
EFI_GUID            gSgxSinitDataGuid = AMI_SGX_SINIT_DATA_GUID;

static EFI_PEI_PPI_DESCRIPTOR SkipTPMStartDesc[] = {
    { (EFI_PEI_PPI_DESCRIPTOR_PPI | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST), \
      &gSkipTpmStartupGuid, \
      NULL }
};

typedef struct {
  EFI_HOB_GUID_TYPE   EfiHobGuidType;
  UINT8  SgxSinitDataFromTpm;           ///< SGX SINIT Data from TPM
} SGX_SINIT_DATA_FROM_TPM;

#define TPM20_SGX_NVINDEX   0x01C10104
#define TPM12_SGX_NVINDEX   0x50000004

#define TPM_TIME_OUT  750  ///< TPM access polling timeout (~750ms)

/**
  Determines whether or not the platform has executed a TXT launch by
  examining the TPM Establishment bit.

  @param[in] VOID

  @retval TRUE        - If the TPM establishment bit is asserted.
  @retval FALSE       - If the TPM establishment bit is unasserted.
**/
BOOLEAN
TxtIsEstablishmentBitAsserted (
  VOID
  )
{
  UINT8             Access;
  UINT16            TimeOutCount;

  //
  // Set TPM.ACCESS polling timeout about 750ms.
  //
  TimeOutCount = TPM_TIME_OUT;
  do {
    //
    // Read TPM status register
    //
    Access = MmioRead8 (PORT_TPM_IOMEMBASE);

    //
    // if TPM.Access == 0xFF, TPM is not present.
    //
    if (Access == 0xFF || Access == 0x00) {
      return FALSE;
    }
    //
    // Check tpmRegValidSts bit before checking establishment bit.
    //
    if ((Access & 0x80) == 0x80) {
      //
      // tpmRegValidSts set, we can check establishment bit now.
      //
      break;
    } else {
      //
      // Delay 1ms
      //
      MicroSecondDelay (1000);
    }

    TimeOutCount--;
  } while (TimeOutCount != 0);

  //
  // ValidSts is not set.
  //
  if ((Access & 0x80) != 0x80) {
    // Follow TPM Spec, TPM should be already on this time
    DEBUG ((EFI_D_ERROR, "TPM Valid Status is not set!! TPM.ACCESS=%x\n", Access));
    return FALSE;
  }
  //
  // The bit we're interested in uses negative logic:
  // If bit 0 == 1 then return False,
  // Else return True.
  //
  return (BOOLEAN) ((Access & 0x1) ? FALSE : TRUE);
}

/**
  Through read TPM20 PCR to know if Tpm2 has been startup

  @param[in] PeiServices          General purpose services available to every PEIM.

  @retval TRUE                    TPM2 did not startup
  @retval FALSE                   TPM2 did startup
**/
BOOLEAN ChkIsTPM20NonInit()
{
    EFI_STATUS                      Status;
    
    // Execute the TPM2.0 PCR Read, Since if the Startup is not execute
    // Than the PCR_Read must be error.
    Status = Tpm2ReadPcr0 ();
    if (EFI_ERROR (Status))
    {
        DEBUG((EFI_D_ERROR, "[%d]: The TPM20 device did not execute Startup.\n", __LINE__));
        return TRUE;
    }
    
    return FALSE;
}

/**
  Check if Tpm20 has been startup, if not, send TPm start up command and install
  skip start up PPI for TCG.

  @param[in] PeiServices          General purpose services available to every PEIM.

  @retval EFI_SUCCESS             Succeeds.
**/
EFI_STATUS ChkExeTxtTpm20Init(
    CONST EFI_PEI_SERVICES     **PeiServices
)
{
    EFI_STATUS          Status;
    EFI_BOOT_MODE       BootMode;

    Status = (*PeiServices)->GetBootMode (PeiServices, &BootMode);
    if (EFI_ERROR (Status))
        return EFI_PROTOCOL_ERROR;
    
    if (FALSE == ChkIsTPM20NonInit ()) 
    {
        Status = (*PeiServices)->InstallPpi (PeiServices, &SkipTPMStartDesc[0]);
        ASSERT_EFI_ERROR (Status);
        return EFI_SUCCESS;
    }

    // Issue the TPM2 Startup command
    if( BootMode == BOOT_ON_S3_RESUME)
    {
        Status = Tpm2StartUpState ();
    }
    else
    {
		Status = Tpm2StartUpClear ();
    }

    if (EFI_ERROR (Status))
    {
        DEBUG(( EFI_D_ERROR, "[%d]: Tpm might: (1): TPM 1.2, (2): TPM2 have already startup\n", __LINE__));
        return EFI_DEVICE_ERROR;
    }

    // Install the Skip TpmStartup    
    Status = (*PeiServices)->InstallPpi (PeiServices, &SkipTPMStartDesc[0]);
    ASSERT_EFI_ERROR (Status);
    if (EFI_ERROR (Status))
    {
        DEBUG ((EFI_D_ERROR, "[AmiTxtTcgPeim.c][%d] Failed to install Skip TPM Startup\n", __LINE__));
        return EFI_PROTOCOL_ERROR;
    }
    return EFI_SUCCESS;
}

/**
  Through read TPM12 PCR to know if Tpm12 has been startup

  @param[in] PeiServices          General purpose services available to every PEIM.

  @retval TRUE                    TPM12 did not startup
  @retval FALSE                   TPM12 did startup
**/
BOOLEAN ChkIsTPM12NonInit ()
{
    EFI_STATUS                      Status;
    
    // Execute the TPM2.0 PCR Read, Since if the Startup is not execute
    // Than the PCR_Read must be error.
    Status = Tpm12ReadPcr0 ();
    if (EFI_ERROR (Status))
    {
        DEBUG((EFI_D_ERROR, "[%d]: The TPM12 devic did not execute Startup.\n", __LINE__));
        return TRUE;
    }
    
    return FALSE;
}

/**
  Check if Tpm12 has been startup, if not, send TPm start up command and install
  skip start up PPI for TCG.

  @param[in] PeiServices          General purpose services available to every PEIM.

  @retval EFI_SUCCESS             Succeeds.
**/
EFI_STATUS ChkExeTxtTpm12Init(
    IN CONST EFI_PEI_SERVICES     **PeiServices
)
{
    EFI_STATUS      Status;
    
    EFI_BOOT_MODE        BootMode;

    Status = (*PeiServices)->GetBootMode (PeiServices, &BootMode);
    if (EFI_ERROR (Status))
        return Status;

    if (FALSE == ChkIsTPM12NonInit ())
    {
        Status = (*PeiServices)->InstallPpi (PeiServices, &SkipTPMStartDesc[0]);
        ASSERT_EFI_ERROR (Status);
        return EFI_SUCCESS;
    }

    // Issue the TPM12 Startup command
    if (BOOT_ON_S3_RESUME == BootMode)
        Status = Tpm12StartUpState ();
    else
        Status = Tpm12StartUpClear ();

    if (EFI_ERROR (Status))
    {
        DEBUG(( EFI_D_ERROR, "[%d]: Tpm12 might have already startup or TPM is 2.0 device \n", __LINE__));
        return EFI_DEVICE_ERROR;
    }

    // Install the Skip TpmStartup    
    Status = (*PeiServices)->InstallPpi(PeiServices, &SkipTPMStartDesc[0]);
    ASSERT_EFI_ERROR (Status);
    if (EFI_ERROR (Status) )
    {
        DEBUG ((EFI_D_ERROR, "[AmiTxtTcgPeim.c][%d] Failed to install Skip TPM Startup\n", __LINE__));
        return EFI_PROTOCOL_ERROR;
    }
    return EFI_SUCCESS;
}

/**
  Read Tpm Nv index call back.

  @param[in] PeiServices          General purpose services available to every PEIM.
  @param[in] NotifyDescriptor     The notification structure this PEIM registered on install.
  @param[in] Ppi                  The memory discovered PPI.  Not used.

  @retval EFI_SUCCESS             Succeeds.
**/
EFI_STATUS
EFIAPI
Tpm20ReadSgxIndexNotifyCallback (
  IN CONST EFI_PEI_SERVICES     **PeiServices,
  IN EFI_PEI_NOTIFY_DESCRIPTOR  *NotifyDescriptor,
  IN VOID                       *Ppi
  )
{
    EFI_STATUS  Status;
    UINT8       DataBuf[0x10];
    UINT8       SvnNumber;   // Default for SvnNumber is 0xFF;

    Status = Tpm2NvReadPP (TPM20_SGX_NVINDEX, 8, DataBuf);
    if (EFI_ERROR (Status) )
    {
        DEBUG (( EFI_D_ERROR, "TXTSVN::Tpm 2.0 Reading SINIT SVN Number failed, Status = %r\n", Status));
    }
    else
    {
        SGX_SINIT_DATA_FROM_TPM *SgxSinitDataFromTpm;

        SvnNumber = DataBuf[0];

        Status = (*PeiServices)->CreateHob(
                           PeiServices,
                           EFI_HOB_TYPE_GUID_EXTENSION,
                           sizeof(SGX_SINIT_DATA_FROM_TPM),
                          (VOID**)&SgxSinitDataFromTpm );
        if (!EFI_ERROR (Status))
        {
            CopyMem(&SgxSinitDataFromTpm->EfiHobGuidType.Name, &gSgxSinitDataGuid, sizeof(EFI_GUID));
            SgxSinitDataFromTpm->SgxSinitDataFromTpm = SvnNumber;
            DEBUG (( EFI_D_INFO, "TXTSVN::Tpm 2.0 Reading SINIT SVN Number = %x\n", SvnNumber));
        }
    }
    return EFI_SUCCESS;
}

static EFI_PEI_NOTIFY_DESCRIPTOR mMemDiscoveredTpm20Notify = {
  (EFI_PEI_PPI_DESCRIPTOR_NOTIFY_CALLBACK | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST),
  &gEfiPeiMemoryDiscoveredPpiGuid,
  (EFI_PEIM_NOTIFY_ENTRY_POINT) Tpm20ReadSgxIndexNotifyCallback
};

/**
  If Tpm has been startup, read SGX index svn value.

  @param[in] PeiServices          General purpose services available to every PEIM.
  @param[in] NotifyDescriptor     The notification structure this PEIM registered on install.
  @param[in] Ppi                  The memory discovered PPI.  Not used.

  @retval EFI_SUCCESS             Succeeds.
**/
EFI_STATUS EFIAPI TxtTpmInitExeChk (
    IN CONST EFI_PEI_SERVICES    **PeiServices,
    IN EFI_PEI_NOTIFY_DESCRIPTOR *NotifyDescriptor,
    IN VOID *InvokePpi)
{
    EFI_STATUS  Status;
    
    Status = ChkExeTxtTpm20Init( PeiServices );
    if (!EFI_ERROR (Status))
    {
        //Intel PPT only can read TPM NV after MRC, dTPM did not has this limitation.
        //For convenient, all change to read TPM NV after MRC.
        (*PeiServices)->NotifyPpi ( PeiServices, &mMemDiscoveredTpm20Notify);
        return EFI_SUCCESS;
    }
    
    Status = ChkExeTxtTpm12Init (PeiServices);
    
    if( !EFI_ERROR(Status) )
    {
        // The Device is TPM12
        UINT8    Data[20], *DataPtr;
        UINTN    DataSize = 8;

        DataPtr = &Data[0];
        Status = ReadTPMNVIdxData (TPM12_SGX_NVINDEX, &DataSize, DataPtr);
        if ( EFI_ERROR (Status) )
        {
            DEBUG (( EFI_D_ERROR, "TXTSVN::TPM 1.2 Reading SINIT SVN Number failed, Status = %r\n", Status));
        }
        else
        {
            SGX_SINIT_DATA_FROM_TPM *SgxSinitDataFromTpm;
            UINT8    SvnNumber;   // Default for SvnNumber is 0xFF;

            SvnNumber = Data[0];

            Status = (*PeiServices)->CreateHob (
                                PeiServices,
                                EFI_HOB_TYPE_GUID_EXTENSION,
                                sizeof(SGX_SINIT_DATA_FROM_TPM),
                                (VOID**)&SgxSinitDataFromTpm );
            if (!EFI_ERROR (Status))
            {
                CopyMem (&SgxSinitDataFromTpm->EfiHobGuidType.Name, &gSgxSinitDataGuid, sizeof(EFI_GUID));
                SgxSinitDataFromTpm->SgxSinitDataFromTpm = SvnNumber;
                DEBUG (( EFI_D_INFO, "TXTSVN::Tpm 1.2 Reading SINIT SVN Number = %x\n", SvnNumber));
            }
        }
    }   
    return Status;
}

static EFI_PEI_NOTIFY_DESCRIPTOR  mBootModePpi[] =
{
        { EFI_PEI_PPI_DESCRIPTOR_NOTIFY_CALLBACK |  EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST,
          &gEfiPeiMasterBootModePpiGuid,//&gMasterBootModeGuid,
          (EFI_PEIM_NOTIFY_ENTRY_POINT)TxtTpmInitExeChk
        },
};

/**
  Entry for AmiTxtTcgPeim driver.

  @param[in] FileHandle           The file handle of the file, Not used.
  @param[in] PeiServices          General purpose services available to every PEIM.

  @retval EFI_SUCCESS             The function completes successfully
**/
EFI_STATUS
EFIAPI
AmiTxtTcgPeimEntry(
    IN       EFI_PEI_FILE_HANDLE  FileHandle,
    IN CONST EFI_PEI_SERVICES     **PeiServices
    )
{
    EFI_STATUS      Status;    
    EFI_PEI_READ_ONLY_VARIABLE2_PPI    *ReadOnlyVariable2;
    UINTN           VariableSize;
    SETUP_DATA         SetupData;
    ME_SETUP        MeSetup;
    CPU_SETUP       CpuSetup;
    
    Status = (*PeiServices)->LocatePpi (
            PeiServices, &gEfiPeiReadOnlyVariable2PpiGuid, 0, NULL, (VOID**)&ReadOnlyVariable2       
    );
    if (EFI_ERROR (Status)) return EFI_SUCCESS;
    
    VariableSize = sizeof (SETUP_DATA);
    
    Status = ReadOnlyVariable2->GetVariable (
                 ReadOnlyVariable2,
                 L"Setup",
                 &gEfiSetupGuid,
                 NULL,
                 &VariableSize,
                 &SetupData
                 );
    if (EFI_ERROR(Status)) return EFI_SUCCESS;
    
    VariableSize = sizeof (ME_SETUP);
    Status = ReadOnlyVariable2->GetVariable (
                 ReadOnlyVariable2,
                 L"MeSetup",
                 &gMeSetupVariableGuid,
                 NULL,
                 &VariableSize,  
                 &MeSetup
                 );
    if (EFI_ERROR (Status)) return EFI_SUCCESS;
    
    VariableSize = sizeof(CPU_SETUP);    
    Status = ReadOnlyVariable2->GetVariable (
                 ReadOnlyVariable2,
                 L"CpuSetup",
                 &gCpuSetupVariableGuid,
                 NULL,
                 &VariableSize,  
                 &CpuSetup
                 );
    if (EFI_ERROR (Status)) return EFI_SUCCESS;

    //If Txt is not enabled, don't need to run startup command.
    if (CpuSetup.Txt == 0)
    {
        if (!(TxtIsEstablishmentBitAsserted ())) {
            return EFI_SUCCESS;
        }
    }

    if (SetupData.TpmSupport == 0)
    {
        return EFI_SUCCESS;
    }

    if ( EFI_ERROR(IsTxtTpmPresent()) )
    {
        DEBUG(( EFI_D_ERROR, "[%d] No TPM Device Detected\n ", __LINE__));
        return EFI_SUCCESS;
    }

    Status = (*PeiServices)->NotifyPpi ( PeiServices, mBootModePpi);

    return Status;
}

