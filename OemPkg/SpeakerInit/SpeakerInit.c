/**
  //***********************************************************************
  //***********************************************************************
  //**                                                                   **
  //**        (C)Copyright 1985-2014, American Megatrends, Inc.          **
  //**                                                                   **
  //**                       All Rights Reserved.                        **
  //**                                                                   **
  //**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093         **
  //**                                                                   **
  //**                       Phone: (770)-246-8600                       **
  //**                                                                   **
  //***********************************************************************
  //***********************************************************************
*/

/** @file

  The SpeakerInit is to Initialization HDAudio.
  
*/


//---------------------------------------------------------------------------
#include <SpeakerInit.h>
#include <Intel\ClientOneSiliconPkg\Pch\Include\Library\PchInfoLib.h>
#include <MdePkg\Include\Library\PciSegmentLib.h>
//#include <Intel\CometLakeSiliconPkg\SystemAgent\Include\Private\Library\GraphicsInitLib.h>
#include <Intel\ClientOneSiliconPkg\IpBlock\Graphics\IncludePrivate\Library\PeiGraphicsInitLib.h>
//#include <..\MdePkg\Include\Library\GraphicsInfoLib.h>
#include <Intel\ClientOneSiliconPkg\Include\Library\GraphicsInfoLib.h>
#include <Intel\ClientOneSiliconPkg\Include\ConfigBlock\Hda\HdAudioConfig.h>
#include <Register\HdaRegs.h>
#include <Intel\ClientOneSiliconPkg\Fru\TglPch\Include\PchBdfAssignment.h>
#include <Register\PchRegs.h>
#include <AmiSaRegsHostBridge.h>
#include <Register/IgdRegs.h>
#include <Library/PeiHdaLib.h>
#include <Hda.h>
//---------------------------------------------------------------------------

EFI_STATUS
EFIAPI
NotifyCallback (
  IN  EFI_PEI_SERVICES             **PeiServices,
  IN  EFI_PEI_NOTIFY_DESCRIPTOR    *NotifyDescriptor,
  IN  VOID                         *Ppi
  );


static EFI_PEI_NOTIFY_DESCRIPTOR NotifyList[] = 
{
    {
        EFI_PEI_PPI_DESCRIPTOR_NOTIFY_CALLBACK | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST,
        &gSiPreMemPolicyReadyPpiGuid, 
        NotifyCallback
    }  
};
/** @file
  Initializes the PCH HD Audio Controller and Codec.

@copyright
  Copyright (c) 1999 - 2016 Intel Corporation. All rights reserved
  This software and associated documentation (if any) is furnished
  under a license and may only be used or copied in accordance
  with the terms of the license. Except as permitted by the
  license, no part of this software or documentation may be
  reproduced, stored in a retrieval system, or transmitted in any
  form or by any means without the express written consent of
  Intel Corporation.
  This file contains an 'Intel Peripheral Driver' and is uniquely
  identified as "Intel Reference Module" and is licensed for Intel
  CPUs and chipsets under the terms of your license agreement with
  Intel or your vendor. This file may be modified by the user, subject
  to additional terms of the license agreement.

@par Specification Reference:
**/

/*
 * #define HDA_MAX_LOOP_TIME            200
#define HDA_WAIT_PERIOD              5

#define HDA_MAX_SDI_NUMBER_SKL_PCH   3
#define HDA_MAX_SDI_MASK_SKL_PCH     ((1 << HDA_MAX_SDI_NUMBER_SKL_PCH) - 1)
#define HDA_SDI_0_HDALINK            0
#define HDA_SDI_1_HDALINK            1
#define HDA_SDI_2_IDISPLINK          2
*/
//
#define HDA_MAX_LOOP_TIME            200
#define HDA_WAIT_PERIOD              5

#define HDA_MAX_SDI_NUMBER           3
#define HDA_MAX_SDI_MASK             ((1 << HDA_MAX_SDI_NUMBER) - 1)
#define HDA_SDI_0_HDALINK            0
#define HDA_SDI_1_HDALINK            1
#define HDA_SDI_2_IDISPLINK          2
//
/**
  Polling the Status bit.
  Maximum polling time (us) equals HDA_MAX_LOOP_TIME * HDA_WAIT_PERIOD.

  @param[in] StatusReg            The register address to read the status
  @param[in] PollingBitMap        The bit mapping for polling
  @param[in] PollingData          The Data for polling

  @retval EFI_SUCCESS             The function completed successfully
  @retval EFI_TIMEOUT             Polling the bit map time out
**/
EFI_STATUS
StatusPolling (
  IN      UINT32          StatusReg,
  IN      UINT32          PollingBitMap,
  IN      UINT32          PollingData
  )
{
  UINT32  LoopTime;

  for (LoopTime = 0; LoopTime < HDA_MAX_LOOP_TIME; LoopTime++) {
    if ((MmioRead32 (StatusReg) & PollingBitMap) == PollingData) {
      break;
    } else {
      MicroSecondDelay (HDA_WAIT_PERIOD);
    }
  }

  if (LoopTime >= HDA_MAX_LOOP_TIME) {
    return EFI_TIMEOUT;
  }

  return EFI_SUCCESS;
}

/**
  Sets HD Audio Controller Reset state.
  In reset all state machines, memory mapped registers and links are driven to reset values.

  @param[in] HdaBar             Memory Space Base Address
  @param[in] ResetDelay         Delay needed by codec to perform self-initialization
  @param[in] AssertResetSignal  TRUE to enter (assert) reset, FALSE to exit (de-assert) reset

  @return EFI_SUCCESS           Controller changed reset state successfully
  @retval EFI_TIMEOUT           Polling RESET# bit time out
**/
EFI_STATUS
SetHdaControllerReset (
  IN      UINT32                              HdaBar,
  IN      UINT32                              ResetDelay,
  IN      BOOLEAN                             AssertResetSignal
  )
{
  UINT32 ResetBitValue;

  ASSERT (HdaBar != 0);

  DEBUG ((DEBUG_INFO, "SetHdaControllerReset() - %a Reset\n", AssertResetSignal ? "Assert" : "De-assert"));

  if (AssertResetSignal) {
    ///
    /// Enter reset state: clear RESET# bit - GCTL.CRSTB (offset 08h, BIT0) = 0b
    ///
    MmioAnd32 ((UINTN) (HdaBar + R_HDA_MEM_GCTL), (UINT32) ~(B_HDA_MEM_GCTL_CRST));
    ResetBitValue = 0;
  } else {
    ///
    /// Exit reset state: set RESET# bit - GCTL.CRSTB (offset 08h, BIT0) = 1b
    ///
    MmioOr32 ((UINTN) (HdaBar + R_HDA_MEM_GCTL), (UINT32) B_HDA_MEM_GCTL_CRST);
    ResetBitValue = 1;
  }

  ///
  /// For some combo card that will need this delay because each codec has different latency to come out from RESET.
  /// This delay can make sure all codecs be recognized by BIOS after RESET sequence.
  /// Additional delay might be required to allow codec coming out of reset prior to subsequent operations,
  /// please contact your codec vendor for detail. When clearing this bit and setting it afterward,
  /// BIOS must ensure that minimum link timing requirements (minimum RESET# assertion time, etc.) are met.
  ///
  MicroSecondDelay (ResetDelay);

  ///
  /// Poll RESET# bit until it reads back as 1 if RESET# de-asserted or 0 if asserted
  ///
  return StatusPolling (HdaBar + R_HDA_MEM_GCTL, B_HDA_MEM_GCTL_CRST, ResetBitValue);
}

/**
  Sets iDisplay Audio Codec T-Mode

  @param[in] HdaPciBase                 PCI Configuration Space Base Address
  @param[in] IDispTmode                 Display Codec T-Mode to be set
**/
VOID
SetIDisplayAudioTmode (
  IN      UINT64                              HdaPciBase,
  IN      HDAUDIO_IDISP_TMODE             RequestedIDispTmode
  )
{
  UINT32      Data32;

  DEBUG ((DEBUG_INFO, "HDA: Set iDisplay Audio T-Mode - "));
  switch (RequestedIDispTmode) {
    case HdaIDispMode1T:
      DEBUG ((DEBUG_INFO, "1T\n"));
      // 1T Mode: PCI Config Space + C0h[28:27_12] = 00_1b.
      Data32 = (V_HDA_CFG_SEM1_ETMODE_1T_2T << N_HDA_CFG_SEM1_ETMODE) | B_HDA_CFG_SEM1_TMODE;
      break;
    case HdaIDispMode2T:
      DEBUG ((DEBUG_INFO, "2T\n"));
      // 2T Mode: PCI Config Space + C0h[28:27_12] = 00_0b.
      Data32 = (V_HDA_CFG_SEM1_ETMODE_1T_2T << N_HDA_CFG_SEM1_ETMODE);
      break;
    case HdaIDispMode4T:
      DEBUG ((DEBUG_INFO, "4T\n"));
      // 4T Mode: PCI Config Space + C0h[28:27_12] = 01_0b.
      Data32 = (V_HDA_CFG_SEM1_ETMODE_4T << N_HDA_CFG_SEM1_ETMODE);
      break;
    case HdaIDispMode8T:
      DEBUG ((DEBUG_INFO, "8T\n"));
      // 8T Mode: PCI Config Space + C0h[28:27_12] = 10_0b.
      Data32 = (V_HDA_CFG_SEM1_ETMODE_8T << N_HDA_CFG_SEM1_ETMODE);
      break;
    case HdaIDispMode16T:
      DEBUG ((DEBUG_INFO, "16T\n"));
      // 16T Mode: PCI Config Space + C0h[28:27_12] = 11_0b.
      Data32 = (V_HDA_CFG_SEM1_ETMODE_16T << N_HDA_CFG_SEM1_ETMODE);
      break;
    default:
      DEBUG ((DEBUG_ERROR, "Unsupported iDisplay Audio T-Mode - Exit!\n"));
      Data32 = 0;
  }

  PciSegmentAndThenOr32 ((UINTN) (HdaPciBase + R_HDA_CFG_SEM1),
    (UINT32) ~(B_HDA_CFG_SEM1_ETMODE | B_HDA_CFG_SEM1_TMODE),
    (UINT32) Data32);
}

/**
  Polling the Status bit

  @param[in] StatusReg            The register address to read the status
  @param[in] PollingBitMap        The bit mapping for polling
  @param[in] PollingData          The Data for polling

  @retval EFI_SUCCESS             The function completed successfully
  @retval EFI_TIMEOUT             Polling the bit map time out
**/
/*EFI_STATUS
StatusPolling (
  IN      UINT32          StatusReg,
  IN      UINT32          PollingBitMap,
  IN      UINT32          PollingData
  )
{
  UINT32  LoopTime;

  for (LoopTime = 0; LoopTime < HDA_MAX_LOOP_TIME; LoopTime++) {
    if ((MmioRead32 (StatusReg) & PollingBitMap) == PollingData) {
      break;
    } else {
      MicroSecondDelay (HDA_WAIT_PERIOD);
    }
  }

  if (LoopTime >= HDA_MAX_LOOP_TIME) {
    return EFI_TIMEOUT;
  }

  return EFI_SUCCESS;
}*/

/**
  Send the command to the codec via the Immediate Command mechanism is written
  to the IC register

  @param[in] HdaBar                     Base address of Intel HD Audio memory mapped configuration registers
  @param[in, out] CodecCommandData      The Codec Command to be sent to the codec
  @param[in] ReadBack                   Whether to get the response received from the codec

  @retval EFI_DEVICE_ERROR              Device status error, operation failed
  @retval EFI_SUCCESS                   The function completed successfully
**/
EFI_STATUS
SendCodecCommand (
  IN      UINT32          HdaBar,
  IN OUT  UINT32          *CodecCommandData,
  IN      BOOLEAN         ReadBack
  )
{
  EFI_STATUS  Status;

  Status = StatusPolling (HdaBar + R_HDA_MEM_ICS, (UINT16) B_HDA_MEM_ICS_ICB, (UINT16) 0);
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "ICB bit is not zero before SendCodecCommand! \n"));
    return EFI_DEVICE_ERROR;
  }

  MmioWrite32 (HdaBar + R_HDA_MEM_IC, *CodecCommandData);
  MmioOr16 ((UINTN) (HdaBar + R_HDA_MEM_ICS), (UINT16) ((B_HDA_MEM_ICS_IRV | B_HDA_MEM_ICS_ICB)));

  Status = StatusPolling (HdaBar + R_HDA_MEM_ICS, (UINT16) B_HDA_MEM_ICS_ICB, (UINT16) 0);
  if (EFI_ERROR (Status)) {
    MmioAnd16 ((UINTN) (HdaBar + R_HDA_MEM_ICS), (UINT16) ~(B_HDA_MEM_ICS_ICB));
    return Status;
  }

  if (ReadBack == TRUE) {
    if ((MmioRead16 (HdaBar + R_HDA_MEM_ICS) & B_HDA_MEM_ICS_IRV) != 0) {
      *CodecCommandData = MmioRead32 (HdaBar + R_HDA_MEM_IR);
    } else {
      DEBUG ((DEBUG_ERROR, "SendCodecCommand: ReadBack fail! \n"));
      return EFI_DEVICE_ERROR;
    }
  }

  return EFI_SUCCESS;
}

/**
  Checks if connected codec supports statically switchable BCLK clock frequency.

  @param[in] HdaBar                     Base address of Intel HD Audio memory mapped configuration registers
  @param[in] CodecSdiNum                SDI number to which codec is connected
  @param[out] BclkFrequencySupportMask  Bit mask of supported frequencies

  @retval EFI_NO_RESPONSE               Verb response has not been received from codec
  @retval EFI_UNSUPPORTED               Codec does not support frequency switching
  @retval EFI_SUCCESS                   Codec supports frequency switching, the function completed successfully
**/
EFI_STATUS
GetCodecFrequencySwitchingSupport (
  IN      UINT32                             HdaBar,
  IN      UINT8                              CodecSdiNum,
  OUT     UINT32                             *BclkFrequencySupportMask
  )
{
  UINT32          BclkFreqSupport;
  EFI_STATUS      Status;

  *BclkFrequencySupportMask = 0;

  ///
  /// Read Statically Switchable BCLK Frequency capabilities from the attached codec (VerbId = F00h, ParameterId = 16h)
  ///
  BclkFreqSupport = 0x000F0016 | (CodecSdiNum << 28);
  Status   = SendCodecCommand (HdaBar, &BclkFreqSupport, TRUE);
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "Error: Reading the Codec BCLK Frequency Switching support fail!\n"));
    return EFI_NO_RESPONSE;

  }
  DEBUG ((DEBUG_INFO, "SDI:%d Verb F00h ParamtererId = 16h response = 0x%08x\n", CodecSdiNum, BclkFreqSupport));

  ///
  /// If the codec returns value of all 0s, it implies that it does not support static frequency switching.
  /// HDAudio-Link (SDIN 0/1) : BIT2 (24MHz) must be always set if supported
  /// iDisp-Link:  (SDIN 2)   : BIT4 (96MHz) must be always set if supported
  ///
  if (BclkFreqSupport == 0 ||
      ((CodecSdiNum == HDA_SDI_0_HDALINK || CodecSdiNum == HDA_SDI_1_HDALINK) && ((BclkFreqSupport & BIT2) == 0)) ||
      ((CodecSdiNum == HDA_SDI_2_IDISPLINK) && ((BclkFreqSupport & BIT4) == 0))) {
    DEBUG ((DEBUG_INFO, "HDA: Codec Static Frequency Switching not supported!\n"));
    return EFI_UNSUPPORTED;
  }

  *BclkFrequencySupportMask = (BclkFreqSupport & 0x1F); // 1Fh = BITS[4:0] - 96/48/24/12/6 MHz
  DEBUG ((DEBUG_INFO, "HDA: Codec Static Frequency Switching supported - FrequencySupportMask = 0x%08x\n", *BclkFrequencySupportMask));
  return EFI_SUCCESS;
}

/**
  Get codec's current BCLK clock frequency.

  @param[in] HdaBar                     Base address of Intel HD Audio memory mapped configuration registers
  @param[in] CodecSdiNum                SDI number to which codec is connected
  @param[out] CurrentBclkFrequency      Current BCLK frequency of codec

  @retval EFI_NO_RESPONSE               Verb response has not been received from codec
  @retval EFI_NOT_FOUND                 Could not match current codec frequency with any supported frequency
  @retval EFI_SUCCESS                   Supported frequency found, the function completed successfully
**/
EFI_STATUS
GetCodecCurrentBclkFrequency (
  IN      UINT32                              HdaBar,
  IN      UINT8                               CodecSdiNum,
  OUT     HDAUDIO_LINK_FREQUENCY             *CurrentBclkFrequency
  )
{
  UINT32          BclkFreq;
  UINT32          FreqIndex;
  EFI_STATUS      Status;

  *CurrentBclkFrequency = HdaLinkFreqInvalid;
  ///
  /// Read BCLK Freq from the attached codec
  ///
  BclkFreq = 0x000F3700 | (CodecSdiNum << 28);
  Status   = SendCodecCommand (HdaBar, &BclkFreq, TRUE);
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "Error: Reading the Codec current BCLK Frequency fail!\n"));
    return EFI_NO_RESPONSE;
  }
  DEBUG ((DEBUG_INFO, "SDI:%d Verb F37h (GET_CCF) response = 0x%08x\n", CodecSdiNum, BclkFreq));

  for (FreqIndex = 0, Status = EFI_NOT_FOUND; FreqIndex < HdaLinkFreqInvalid; FreqIndex++) {
    if ((BclkFreq >> FreqIndex) & BIT0) {
      *CurrentBclkFrequency = FreqIndex;
      DEBUG ((DEBUG_INFO, "SDI:%d Codec BCLK frequency = %d\n", CodecSdiNum, *CurrentBclkFrequency));
      Status = EFI_SUCCESS;
      break;
    }
  }

  DEBUG ((DEBUG_INFO, "GetCodecCurrentBclkFrequency() Status = %r\n", Status));
  return Status;
}

/**
  Sets link clock frequency.
  Controller must be out of reset to set Output/Input payload registers.
  Link must be turned off before setting Link Control register, then turned on again.

  @param[in] HdaPciBase                 PCI Configuration Space Base Address
  @param[in] HdaBar                     Base address of Intel HD Audio memory mapped configuration registers
  @param[in] LinkTypeIndex              Link index: 0 = HDA link, 1 = iDisp link
  @param[in] RequestedBclkFrequency     Clock frequency to be set

  @retval EFI_NOT_READY                 Link reset cannot be asserted
  @retval EFI_DEVICE_ERROR              iDisplay link frequency switching failed
  @retval EFI_INVALID_PARAMETER         Incorrect link index given
  @retval EFI_SUCCESS                   Requested frequency set, the function completed successfully
**/
EFI_STATUS
SetCodecBclkFrequency (
  IN      UINT64                               HdaPciBase,
  IN      UINT32                              HdaBar,
  IN      UINT8                               LinkTypeIndex,
  IN      HDAUDIO_LINK_FREQUENCY          RequestedBclkFrequency,
  IN      HDAUDIO_LINK_FREQUENCY             RequestedIDispTmode
  )
{
  UINT16      OutputPayloadWords;
  UINT16      InputPayloadWords;
  UINT32      Data32;
  EFI_STATUS  Status;

  // Assert link RESET# before frenquency switching
  MmioAnd32 ((UINTN) (HdaBar + R_HDA_MEM_LCTLX (LinkTypeIndex)), (UINT32) ~(B_HDA_MEM_LCTLX_SPA));
  Status = StatusPolling (HdaBar + R_HDA_MEM_LCTLX (LinkTypeIndex), (UINT32) B_HDA_MEM_LCTLX_CPA, (UINT32) 0);
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "HDA: Turn off the link (SPA = 0) failed! CPA polling Status = %r\n", Status));
    return EFI_NOT_READY;
  }

  if (LinkTypeIndex == HDA_HDALINK_INDEX) {
    DEBUG ((DEBUG_INFO, "HDA: HDA-Link Static BCLK Frequency Switch ID = %d - ", RequestedBclkFrequency));

    // For HDA-Link change OUTPAY and INPAY
    switch (RequestedBclkFrequency) {
      case HdaLinkFreq24MHz:
        DEBUG ((DEBUG_INFO, "24MHz\n"));
        // Output: 24MHz -> 1000 bits/frame - 40 bits (command & control) = 960 bits -> 60 words of payload
        // Input : 24MHz -> 500 bits/frame - 36 bits (response) = 464 bits -> 29 words of payload (limit to 28)
        OutputPayloadWords = 0x3C; // 60 words of payload
        InputPayloadWords  = V_HDA_MEM_INPAY_DEFAULT; // 28 words of payload
        break;
      case HdaLinkFreq12MHz:
        DEBUG ((DEBUG_INFO, "12MHz\n"));
        // Output: 12MHz -> 500 bits/frame - 40 bits (command & control) = 460 bits -> 28 words of payload
        // Input : 12MHz -> 250 bits/frame - 36 bits (response) = 214 bits -> 13 words of payload
        OutputPayloadWords = 0x1C; // 28 words of payload
        InputPayloadWords  = 0x0D; // 13 words of payload
        break;
      case HdaLinkFreq6MHz:
        DEBUG ((DEBUG_INFO, "6MHz\n"));
        // Output: 6MHz -> 250 bits/frame - 40 bits (command & control) = 210 bits -> 13 words of payload
        // Input : 6MHz -> 125 bits/frame - 36 bits (response) = 89 bits -> 5 words of payload
        OutputPayloadWords = 0x0D; // 13 words of payload
        InputPayloadWords  = 0x05; // 5 words of payload
        break;
      default:
        DEBUG ((DEBUG_INFO, "Default 24MHz\n"));
        // Default for 24MHz
        OutputPayloadWords = 0x3C; // 60 words of payload
        InputPayloadWords  = V_HDA_MEM_INPAY_DEFAULT; // 28 words of payload
        break;
    }

    // Controller must be out of reset (CRSTB = 1) to set the following registers
    MmioWrite16 ((UINTN) (HdaBar + R_HDA_MEM_OUTPAY), OutputPayloadWords);
    MmioWrite16 ((UINTN) (HdaBar + R_HDA_MEM_INPAY), InputPayloadWords);

    Data32 = MmioRead16 ((UINTN) (HdaBar + R_HDA_MEM_OUTPAY));
    DEBUG ((DEBUG_INFO, "HDA: OUTPAY (Output Payload Capability) = 0x%04x\n", Data32));
    Data32 = MmioRead16 ((UINTN) (HdaBar + R_HDA_MEM_INPAY));
    DEBUG ((DEBUG_INFO, "HDA: INPAY (Input Payload Capability) = 0x%04x\n", Data32));

  } else if (LinkTypeIndex == HDA_IDISPLINK_INDEX) {
    DEBUG ((DEBUG_INFO, "HDA: iDisplay-Link Static BCLK Frequency Switch ID = %d - ", RequestedBclkFrequency));
    //WISAIO_BACCHUS++ Fix Debug mode build error.DEBUG ((DEBUG_INFO, (RequestedBclkFrequency == PchHdaLinkFreq96MHz) ? "96MHz " : "48MHz "));
    //WISAIO_BACCHUS++ Fix Debug mode build error.DEBUG ((DEBUG_INFO, (RequestedIDispTmode    == PchHdaIDispMode2T)   ? "(2T Mode)\n" : "(1T Mode)\n"));

    // Configure iDisplay link frequency on System Agent counterpart (iGFX)
//    Status = ConfigureIDispAudioFrequency (RequestedBclkFrequency, RequestedIDispTmode);
//    if (EFI_ERROR (Status)) {
//      DEBUG ((DEBUG_ERROR, "HDA SA: iDisplay-Link frequency switching failed! Status = %r\n", Status));
//      return EFI_DEVICE_ERROR;
//    }

    // For iDisp-Link set T-Mode
    /*switch (RequestedBclkFrequency) {
      case PchHdaLinkFreq96MHz:
        // PCH HDA: PCI Config Space + C0h[12] = 0b.
        MmioAnd32 ((UINTN) (HdaPciBase + R_PCH_HDA_SEM1), (UINT32) ~(B_PCH_HDA_SEM1_TMODE));
        break;
      case PchHdaLinkFreq48MHz:
        if (RequestedIDispTmode == PchHdaIDispMode2T) {
          // PCH HDA: PCI Config Space + C0h[12] = 0b.
          MmioAnd32 ((UINTN) (HdaPciBase + R_PCH_HDA_SEM1), (UINT32) ~(B_PCH_HDA_SEM1_TMODE));
        } else {
          // PCH HDA: PCI Config Space + C0h[12] = 1b.
          MmioOr32 ((UINTN) (HdaPciBase + R_PCH_HDA_SEM1), (UINT32) B_PCH_HDA_SEM1_TMODE);
        }
        break;
      default:
        DEBUG ((DEBUG_ERROR, "HDA: Unsupported iDisplay Audio link frequency - Exit!\n"));
        return EFI_UNSUPPORTED;
    }*/
    if (IsAudioIDispTmodeSupported (RequestedIDispTmode)) {
          SetIDisplayAudioTmode (HdaPciBase, RequestedIDispTmode);
        }

        // Configure iDisplay link frequency on System Agent counterpart (iGFX)
        //Status = ConfigureIDispAudioFrequency (RequestedBclkFrequency, RequestedIDispTmode);
        //if (EFI_ERROR (Status)) {
        //  DEBUG ((DEBUG_ERROR, "HDA SA: iDisplay-Link frequency switching failed! Status = %r\n", Status));
        //  return EFI_DEVICE_ERROR;
        //}
  } else {
    DEBUG ((DEBUG_ERROR, "HDA: Incorrect Link Type!\n"));
    return EFI_INVALID_PARAMETER;
  }

  MmioAndThenOr32 ((UINTN) (HdaBar + R_HDA_MEM_LCTLX (LinkTypeIndex)),
    (UINT32) ~(BIT3 | BIT2 | BIT1 | BIT0),
    (UINT32) (RequestedBclkFrequency << N_HDA_MEM_LCTLX_SCF));

  Data32 = MmioRead32 ((UINTN) (HdaBar + R_HDA_MEM_LCTLX (LinkTypeIndex)));
  DEBUG ((DEBUG_INFO, "HDA: LCTLx (Link %d Control) = 0x%08x\n", LinkTypeIndex, Data32));

  // De-assert link RESET# after frenquency switching
  MmioOr32 ((UINTN) (HdaBar + R_HDA_MEM_LCTLX (LinkTypeIndex)), (UINT32) B_HDA_MEM_LCTLX_SPA);
  Status = StatusPolling (HdaBar + R_HDA_MEM_LCTLX (LinkTypeIndex), (UINT32) B_HDA_MEM_LCTLX_CPA, (UINT32) B_HDA_MEM_LCTLX_CPA);
  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "HDA: Turn on the link (SPA = 1) failed! CPA polling Status = %r\n", Status));
  }

  return EFI_SUCCESS;
}

/**
  Configures static link frequency for HD-Audio link and iDisplay link.

  @param[in] HdaConfig                  HD-A Configuration
  @param[in] HdaPciBase                 PCI Configuration Space Base Address
  @param[in] HdaBar                     Base address of Intel HD Audio memory mapped configuration registers
  @param[in] CodecSdiNum                SDI number to which codec is connected

  @retval EFI_NOT_STARTED               iDisplay link frequency switch not supported (iGfx disabled)
  @retval EFI_INVALID_PARAMETER         Incorrect SDI number given
  @retval EFI_UNSUPPORTED               Codec does not support frequency switching
  @retval EFI_NOT_FOUND                 Codec current frequency does not match with any supported frequency
  @retval EFI_DEVICE_ERROR              Codec supports requested frequency, but the switching failed (default frequency set)
  @retval EFI_SUCCESS                   Requested frequency successfully set (or correct frequency is already configured)
**/
EFI_STATUS
ConfigureLinkFrequency (
//  IN      PCH_HDAUDIO_CONFIG                  *HdaConfig,
  IN      UINT64                               HdaPciBase,
  IN      UINT32                              HdaBar,
  IN      UINT8                               CodecSdiNum
  )
{
    HDAUDIO_LINK_FREQUENCY RequestedFreq;
    HDAUDIO_LINK_FREQUENCY CurrentFreq;
  UINT32                     FreqSupportMask;
  UINT8                      LinkTypeIndex;
  EFI_STATUS                 Status;

  DEBUG ((DEBUG_INFO, "ConfigureLinkFrequency() Start [SDI:%d]\n", CodecSdiNum));

  switch (CodecSdiNum) {
    case HDA_SDI_0_HDALINK:
    case HDA_SDI_1_HDALINK:
      // HDAudio link frequency change
      DEBUG ((DEBUG_INFO, "HDA: HDAudio-Link frequency configuration\n"));
      LinkTypeIndex = HDA_HDALINK_INDEX;
      //RequestedFreq = HdaConfig->HdAudioLinkFrequency;
      RequestedFreq = 0x02;
      
      // Program INPAY register with value 1Ch instead of the default value of 1Dh (controller must be out of reset, CRSTB = 1)
      MmioWrite16 ((UINTN) (HdaBar + R_HDA_MEM_INPAY), V_HDA_MEM_INPAY_DEFAULT);
      break;
    case HDA_SDI_2_IDISPLINK:
      // iDisplay link frequency change
      if (MmioRead16 (MmPciBase (IGD_BUS_NUM, IGD_DEV_NUM, IGD_FUN_NUM) + PCI_VENDOR_ID_OFFSET) == 0xFFFF) {
        DEBUG ((DEBUG_INFO, "HDA: iGFX not enabled - frequency switch for iDisplay link not supported!\n"));
        return EFI_NOT_STARTED;
      }

      DEBUG ((DEBUG_INFO, "HDA iDisplay-Link frequency configuration\n", CodecSdiNum));
      LinkTypeIndex = HDA_IDISPLINK_INDEX;
      //RequestedFreq = HdaConfig->IDispLinkFrequency;
      RequestedFreq = 0x04;
      break;
    default:
      DEBUG ((DEBUG_ERROR, "HDA: Invalid SDI number for frequency configuration!\n"));
      return EFI_INVALID_PARAMETER;
  }

  Status = GetCodecFrequencySwitchingSupport (HdaBar, CodecSdiNum, &FreqSupportMask);
  if (EFI_ERROR (Status)) {
    return Status;
  }

  Status = GetCodecCurrentBclkFrequency (HdaBar, CodecSdiNum, &CurrentFreq);
  if (EFI_ERROR (Status)) {
    return Status;
  }

  if (CurrentFreq == RequestedFreq) {
    DEBUG ((DEBUG_INFO, "HDA: Requested BCLK clock frequency matches current frequency (ID = %d) - Exit\n", CurrentFreq));
    return EFI_SUCCESS;
  }

  if ((FreqSupportMask >> RequestedFreq) & BIT0) {
    DEBUG ((DEBUG_INFO, "HDA: Requested Frequency ID = %d - Supported!\n", RequestedFreq));
    Status = SetCodecBclkFrequency (HdaPciBase, HdaBar, LinkTypeIndex, RequestedFreq, 0x00);
    if (EFI_ERROR (Status)) {
      return EFI_DEVICE_ERROR;
    }

    // Delay needed after switching frequency (link reset), before sending verb to codec.
    MicroSecondDelay (0x258);

    Status = GetCodecCurrentBclkFrequency (HdaBar, CodecSdiNum, &CurrentFreq);
    if ((Status == EFI_NOT_FOUND) || (CurrentFreq != RequestedFreq)) {
      DEBUG ((DEBUG_ERROR, "HDA: Frequency switching failed - return to default!\n"));
      RequestedFreq = (LinkTypeIndex == HDA_IDISPLINK_INDEX) ? HdaLinkFreq96MHz : HdaLinkFreq24MHz;
      SetCodecBclkFrequency (HdaPciBase, HdaBar, LinkTypeIndex, RequestedFreq, HdaIDispMode2T);
      return EFI_DEVICE_ERROR;
    }
  }

  DEBUG ((DEBUG_INFO, "ConfigureLinkFrequency() End\n"));
  return EFI_SUCCESS;
}

/**
  Locates HD Audio codec verb table.

  @param[in] HdaConfig        HD-A Configuration
  @param[in] VendorDeviceId   Codec vendor ID  and device ID
  @param[in] RevisionId       Codec revision ID
  @param[in] SdiNum           SDI channel number

  @return HDAUDIO_VERB_TABLE  pointer
  @retval NULL                Table not found.
**/
SB_HDA_VERB_TABLE*
LocateVerbTable (
//  IN      PCH_HDAUDIO_CONFIG      *HdaConfig,
  IN      UINT32                  VendorDeviceId,
  IN      UINT8                   RevisionId,
  IN      UINT8                   SdiNum
  )
{
    
  SB_HDA_VERB_TABLE         *VerbTable;
  UINTN                      Num,TotalNum;
  HDAUDIO_VERB_TABLE        *OEMVerbTable;
  UINT32                        Index;
  UINT32                        *CodecCmdData;
  
 // ASSERT (VendorDeviceId != 0);

  VerbTable = HdaVerbTbl;
  
  TotalNum = sizeof(HdaVerbTbl) / sizeof(SB_HDA_VERB_TABLE);
  DEBUG ((DEBUG_INFO,"VendorDeviceId %x  RevisionId %x  SdiNum %x TotalNum %x \n",VendorDeviceId,RevisionId,SdiNum,TotalNum));

  for (Num = 0; Num < TotalNum; ++Num) {
    VerbTable = &(HdaVerbTbl[Num]);
    
    DEBUG ((DEBUG_INFO,
            "Found verb table for vendor Speaker 0x%04X devId 0x%04X "
            "rev 0x%02X (SDI:%X, size: %d dwords)\n",
            VerbTable->VerbTableHeader.VendorId,
            VerbTable->VerbTableHeader.DeviceId,
            VerbTable->VerbTableHeader.RevisionId,
            VerbTable->VerbTableHeader.SdiNum,
            VerbTable->VerbTableHeader.DataDwords));


    CodecCmdData  = VerbTable->VerbPtr;
        for (Index = 0; Index < VerbTable->VerbTableHeader.DataDwords; ++Index) {
          CodecCmdData = CodecCmdData + 1;
          if(!((Index+1) %0x10))
                DEBUG ((DEBUG_INFO, "\n "));
        }
    if ((VerbTable != NULL) &&
        ((((UINT32) (VerbTable->VerbTableHeader.VendorId) << 16) | VerbTable->VerbTableHeader.DeviceId) == VendorDeviceId) &&
        ((VerbTable->VerbTableHeader.RevisionId == 0xFF) || (VerbTable->VerbTableHeader.RevisionId == RevisionId)) &&
        ((VerbTable->VerbTableHeader.SdiNum == 0xFF) || VerbTable->VerbTableHeader.SdiNum == SdiNum)) {
      break;
    }
  }
  if (Num >= TotalNum) {
    VerbTable = NULL;
  }
    OEMVerbTable = NULL;
  return VerbTable;
}

/**
  Initialize the Intel High Definition Audio Codec(s) present in the system.
  For each codec, a predefined codec verb table should be programmed.
  The list contains 32-bit verbs to be sent to the corresponding codec.
  If it is not programmed, the codec uses the default verb table, which may or may not
  correspond to the platform jack information.

  @param[in] HdaConfig            HD-A Configuration
  @param[in] HdaPciBase           PCI Configuration Space Base Address
  @param[in] HdaBar               Memory Space Base Address

  @retval EFI_SUCCESS             The function completed successfully
  @retval EFI_INVALID_PARAMETER   Provided VerbTableData is null
**/
EFI_STATUS
DetectAndInitializeCodec (
  IN      UINT64                               HdaPciBase,
  IN      UINT32                              HdaBar
  )
{
    EFI_STATUS                    Status;
      UINT32                        Index;
      UINT32                        VendorDeviceId;
      UINT32                        RevisionId;
      UINT16                        Data16;
      UINT32                        *CodecCmdData;
      UINT32                        LoopTime;
      SB_HDA_VERB_TABLE            *VerbTable;
      UINT8                         ByteReg;
      UINT8                         AzaliaSdiNum;

      PostCode (0xB0F);
      DEBUG ((DEBUG_INFO, "DetectAndInitializeCodec() Start\n"));

      ///
      /// Un-reset HDA and turn on the link
      ///
      Status = SetHdaControllerReset (HdaBar, 600, FALSE);
      if (EFI_ERROR (Status)) {
        DEBUG ((DEBUG_ERROR, "Un-reset High Definition Audio (CRSTB = 1) Time Out!\n"));
        goto ExitInitCodec;
      }

      ///
      /// Read the "State Change Status Register" STATESTS bits twice to find out if any SDIN
      /// is connected to a codec.
      ///
      Data16 = HDA_MAX_SDI_MASK;

      for (LoopTime = 0, ByteReg = 0, AzaliaSdiNum = 0; LoopTime < HDA_MAX_LOOP_TIME; LoopTime++) {
        ByteReg = (UINT8) (MmioRead8 (HdaBar + R_HDA_MEM_WAKESTS) & Data16);
        if (ByteReg != 0 && (ByteReg == AzaliaSdiNum)) {
          break;
        } else {
          AzaliaSdiNum = ByteReg;
        }
        MicroSecondDelay (HDA_WAIT_PERIOD);
      }

      ///
      /// BIT2(100) -- SDI2
      /// BIT1(010) -- SDI1
      /// BIT0(001) -- SDI0
      ///
      if (ByteReg == 0) {
        ///
        /// HDA codec not detected on any link
        ///
        PostCode (0xB10);
        DEBUG ((DEBUG_ERROR, "HD-Audio Codec not detected (SDIN not connected to a codec)\n"));
        Status = EFI_NOT_FOUND;
        goto ExitInitCodec;
      }

      ///
      /// PME Enable for Audio controller, this bit is in the resume well
      ///
      /*if (HdaConfig->Pme == TRUE) {
        PciSegmentOr32 ((UINTN) (HdaPciBase + R_HDA_CFG_PCS), (UINT32) B_HDA_CFG_PCS_PMEE);
      }*/

      Data16 = HDA_MAX_SDI_NUMBER;
      for (AzaliaSdiNum = 0; AzaliaSdiNum < Data16; AzaliaSdiNum++, ByteReg >>= 1) {
        if ((ByteReg & 0x1) == 0) {
          ///
          /// SDIx has no HD-Audio device
          ///
          DEBUG ((DEBUG_ERROR, "SDI#%d has no HD-Audio device.\n", AzaliaSdiNum));
          continue;
        }

        ///
        /// PME Enable for each existing codec, these bits are in the resume well
        ///
        /*if (HdaConfig->Pme != FALSE) {
          MmioOr16 (
            (UINTN) (HdaBar + R_HDA_MEM_WAKEEN),
            (UINT16) ((B_HDA_MEM_WAKEEN_SDI_0 << AzaliaSdiNum))
            );
        }*/

        ///
        /// Verb:  31~28   27  26~20                   19~0
        ///         CAd    1    NID   Verb Command and data
        ///       0/1/2
        ///
        /// Read the Vendor ID/Device ID pair from the attached codec (ParameterId = 0x00)
        ///
        VendorDeviceId  = 0x000F0000 | (AzaliaSdiNum << 28);
        Status          = SendCodecCommand (HdaBar, &VendorDeviceId, TRUE);
        if (EFI_ERROR (Status)) {
          DEBUG ((DEBUG_ERROR, "SDI#%d Error: Reading the Codec Vendor ID/Device ID fail!\n", AzaliaSdiNum));
          goto ExitInitCodec;
        }
        ///
        /// Read the Revision ID from the attached codec (ParameterId = 0x02)
        ///
        RevisionId  = 0x000F0002 | (AzaliaSdiNum << 28);
        Status      = SendCodecCommand (HdaBar, &RevisionId, TRUE);
        if (EFI_ERROR (Status)) {
          DEBUG ((DEBUG_ERROR, "SDI#%d Error: Reading the Codec Revision ID fail!\n", AzaliaSdiNum));
          goto ExitInitCodec;
        }

        RevisionId = (RevisionId >> 8) & 0xFF;

        DEBUG ((DEBUG_INFO, "SDI#%d: Detected HD-Audio Codec 0x%08X rev 0x%02X\n", AzaliaSdiNum, VendorDeviceId, RevisionId));

        ///
        /// Link static frequency switching
        ///
        Status = ConfigureLinkFrequency (HdaPciBase, HdaBar, AzaliaSdiNum);
        DEBUG ((DEBUG_INFO, "ConfigureLinkFrequency() Exit, Status = %r\n", Status));

        ///
        /// Locate Verb Table and initialize detected codec
        ///
        VerbTable = LocateVerbTable (VendorDeviceId, (UINT8) RevisionId, AzaliaSdiNum);

        if (VerbTable == NULL) {
            {UINTN j; for (j=0;j<=0x3ffff;j++) IoWrite8(0x80, 0x99); }
            continue;
        }
        DEBUG ((DEBUG_INFO,
                "Found verb table for vendor 0x%04X devId 0x%04X "
                "rev 0x%02X (SDI:%X, size: %d dwords)\n",
                VerbTable->VerbTableHeader.VendorId,
                VerbTable->VerbTableHeader.DeviceId,
                VerbTable->VerbTableHeader.RevisionId,
                VerbTable->VerbTableHeader.SdiNum,
                VerbTable->VerbTableHeader.DataDwords));
        ///
        /// Send the entire list of verbs in the matching verb table one by one to the codec
        ///
        DEBUG ((DEBUG_VERBOSE, "HDA: Sending verbs to codec:\n"));
        CodecCmdData  = VerbTable->VerbPtr;
        for (Index = 0; Index < VerbTable->VerbTableHeader.DataDwords; ++Index) {
          //CodecCmdData  = VerbTable->VerbPtr[Index];
//          ASSERT ((CodecCmdData >> 28) == 0);
          ///
          /// Program CAd Field per the SDI number got during codec detection
          ///
          *CodecCmdData  |= (UINT32) (AzaliaSdiNum << 28);
          Status = SendCodecCommand (HdaBar, CodecCmdData, FALSE);
          CodecCmdData = CodecCmdData + 1;
          if (EFI_ERROR (Status)) {
            ///
            /// Skip the Azalia verb table loading when find the verb table content is not
            /// properly matched with the HDA hardware, though IDs match.
            ///
            break;
          }

          DEBUG ((DEBUG_VERBOSE, "[%03d] 0x%08X\n", Index, CodecCmdData));
        }
      }

      Status = EFI_SUCCESS;

    ExitInitCodec:
      DEBUG ((DEBUG_INFO, "DetectAndInitializeCodec() Exit, Status = %r\n", Status));
      return Status;
}

/**
  Disables Intel High Definition Audio Subsystem
  (inclusive of Intel Smart Sound Technology)

  @retval EFI_SUCCESS             The function completed successfully
  @retval EFI_INVALID_PARAMETER   PCR transaction error
**/
/*EFI_STATUS
DisableHdAudio (
  IN      UINTN                               HdaPciBase
  )
{
  EFI_STATUS                    Status;
  UINT32                        PchPwrmBase;

  ///
  /// Put controller to D3 - set PCS.PS = 11b
  ///
  MmioOr32 ((UINTN) (HdaPciBase + R_HDA_CFG_PCS), B_HDA_CFG_PCS_PS);

  ///
  /// Set PWRMBASE + 628h [23] = 1
  ///
  PchPwrmBaseGet (&PchPwrmBase);
  MmioOr32 (
    (UINTN) (PchPwrmBase + R_PCH_PWRM_NST_PG_FDIS_1),
    (UINT32) B_PCH_PWRM_NST_PG_FDIS_1_ADSP_FDIS_PMC
    );


  ///
  /// Set PCR[HDA] + 530h[3] to 0
  /// Function disable step 1 - Clock Gating Enabled
  ///
  Status = PchPcrAndThenOr32 (PID_DSP,
             R_PCH_PCR_HDA_FNCFG,
             (UINT32) ~B_PCH_PCR_HDA_FNCFG_CGD,
             (UINT32) 0);
  if (EFI_ERROR (Status)) {
    return Status;
  }

  ///
  /// Set PCR[HDA] + 530h [5,4,2,0] = 0b,1b,1b,1b
  /// Function disable step 2 - Power Gating Enabled, BIOS Configuration Lock Down, ADSP Disabled, HDA Disabled
  ///
  Status = PchPcrAndThenOr32 (PID_DSP,
             R_PCH_PCR_HDA_FNCFG,
             (UINT32) ~B_PCH_PCR_HDA_FNCFG_PGD,
             (UINT32) (B_PCH_PCR_HDA_FNCFG_BCLD | B_PCH_PCR_HDA_FNCFG_ADSPD | B_PCH_PCR_HDA_FNCFG_HDASD));
  if (EFI_ERROR (Status)) {
    return Status;
  }

  ///
  /// Disable HDA in PSF
  ///
  PsfDisableHdaDevice ();

  return Status;
}*/


/**
  Configures Audio PLL settings.
  Workaround for SKL PCH:
  The Audio PLL configuration setting is not at the optimal value by default.
  BIOS is required to program with the expected setting before controller is out of reset.

  @retval EFI_SUCCESS             The function completed successfully
  @retval EFI_INVALID_PARAMETER   PCR transaction error
**/
/*EFI_STATUS
ConfigureAudioPll (
  VOID
  )
{
  EFI_STATUS                    Status;
  ///
  /// Set APLLP0.KPKISC, PCR[HDA] + 610h [31:30] = 11b
  /// Set APLLP0.KIS,    PCR[HDA] + 610h [29:28] = 11b
  /// Set APLLP0.KPS,    PCR[HDA] + 610h [27:26] = 11b
  /// Set APLLP0.PLLWC,  PCR[HDA] + 610h [22:16] = 1Eh
  ///
  Status = PchPcrAndThenOr32 (PID_DSP, R_PCH_PCR_HDA_APLLP0, (UINT32) ~(0xFC7F0000), (UINT32) V_PCH_PCR_HDA_APLLP0);

  ///
  /// Set APLLP1.DCOTC, PCR[HDA] + 614h [13:8] = 1Eh
  ///
  Status = PchPcrAndThenOr32 (PID_DSP, R_PCH_PCR_HDA_APLLP1, (UINT32) ~(0x00003F00), (UINT32) V_PCH_PCR_HDA_APLLP1);
  ///
  /// Set APLLP2.KPCE, PCR[HDA] + 618h [11:8] = 1h
  /// Set APLLP2.KICE, PCR[HDA] + 618h [4:0] = 1Dh
  ///
  Status = PchPcrAndThenOr32 (PID_DSP, R_PCH_PCR_HDA_APLLP2, (UINT32) ~(0x00000F1F), (UINT32) V_PCH_PCR_HDA_APLLP2);

  return Status;
}*/

/**
  Initialize the Intel High Definition Audio Codec(s) present in the system.
  For each codec, a predefined codec verb table should be programmed.
  The list contains 32-bit verbs to be sent to the corresponding codec.
  If it is not programmed, the codec uses the default verb table, which may or may not
  correspond to the platform jack information.

  @param[in] HdaConfig            HD-A Configuration
  @param[in] HdaPciBase           PCI Configuration Space Base Address
  @param[in] HdaBar               Memory Space Base Address

  @retval EFI_SUCCESS             The function completed successfully
  @retval EFI_INVALID_PARAMETER   Provided VerbTableData is null
**/
EFI_STATUS
ConfigureHdAudio (
  IN      UINT64                               HdaPciBase,
  IN      UINT32                              HdaBar
  )
{
  EFI_STATUS                    Status;
  UINT32                        Data32AndFncfg;
  UINT32                        Data32OrFncfg;
  UINT32                        DspBar;			              
  HDAUDIO_LINK_FREQUENCY    HdaLinkFrequency;

  Data32AndFncfg = (UINT32) ~0;
  Data32OrFncfg  = 0;
  HdaLinkFrequency = HdaLinkFreqInvalid;


  DspBar = HdaBar + (UINT32) V_HDA_CFG_HDABAR_SIZE;	          
  PciSegmentWrite32 (HdaPciBase + R_HDA_CFG_HDALBA, HdaBar);
  PciSegmentWrite32 (HdaPciBase + R_HDA_CFG_HDAUBA, 0);
  PciSegmentWrite32 (HdaPciBase + R_HDA_CFG_ADSPLBA, DspBar); 
  PciSegmentWrite32 (HdaPciBase + R_HDA_CFG_ADSPUBA, 0);      
  PciSegmentOr16 (HdaPciBase + PCI_COMMAND_OFFSET, (UINT16) EFI_PCI_COMMAND_MEMORY_SPACE);


//  //
//  // 1. PCI power management capability structure PC.PMES reporting PME support for D0, but HW does not generate PME in D0.
//  // Program PC.PMES[15:11] = 18h before locking FNCFG.BCLD.
//  //
//  PciSegmentAndThenOr16 (HdaPciBase + R_HDA_CFG_PC, (UINT16) ~(0xF800), (UINT16) (V_HDA_CFG_PC_PMES << N_HDA_CFG_PC_PMES));
//
//  ///
//  /// Update PCI PMCS.PID.NEXT value from 60h (MSI) to 80h (D0i3)
//  ///
//  PciSegmentAndThenOr16 (HdaPciBase + R_HDA_CFG_PID, (UINT16) ~(0xFF00), (UINT16) (V_HDA_CFG_PID_NEXT_D0I3 << N_HDA_CFG_PID_NEXT));
//
//  ///
//  /// Disable Resume Trunk Clock Gating before Clock Gating is enabled
//  /// Set CGCTL.RSMTCGE to 0b before claring FNCFG.CGD
//  ///
//  PciSegmentAnd32 (HdaPciBase + R_HDA_CFG_CGCTL, (UINT32) ~B_HDA_CFG_CGCTL_RSMTCGE);
//
//  ///
//  /// Set EM1/SEM1 register (HDABAR + 1000h / HDA PCI Config Space + C0h):
//  /// 1) Set LFLCS[24] = 1b - use XTAL oscillator clock source for low frequencies link clock
//  /// 2) Set FIFORDYSEL[10:9] = 11b
//  /// 3) Set BBRK[31:30] = 00b
//  /// 4) Set ECCWRBKD[29] = 1b
//  ///
//  PciSegmentAndThenOr32 (HdaPciBase + R_HDA_CFG_SEM1,
//    (UINT32) ~(B_HDA_CFG_SEM1_BBRK),
//    (UINT32) (B_HDA_CFG_SEM1_ECCWRBKD | B_HDA_CFG_SEM1_LFLCS | B_HDA_CFG_SEM1_FIFORDYSEL));


  Status = DetectAndInitializeCodec (HdaPciBase, HdaBar);
 
  ///
  /// Set HDABAR + 104Bh[5,3] = 1b and clear bit 2,1,0
  ///
  PciSegmentAndThenOr8 ((HdaBar + R_HDA_MEM_PCE), (UINT8) ~(BIT2 | BIT1 | BIT0), (UINT8) (BIT5 | BIT3));

  ///
  /// Set Buffer Size Minimum Threshold to 128B.
  /// Program the VC0 cycles to use SNR = 0.
  /// Program the DPIB status write policy to always send update at the end of the HD-A 48 KHz frame period.
  /// Disable the Cx break L1 opportunistic exit.
  /// Set EM2/SEM2.BSMT [BIT27:26] to 01b
  /// Set EM2/SEM2.VC0SNR [BIT24] to 0b
  /// Set EM2/SEM2.DUM [BIT23] to 1b
  /// Set EM2/SEM2.CBL1EXEN [BIT12] to 0b
  ///
  PciSegmentAndThenOr32 (HdaPciBase + R_HDA_CFG_SEM2,
    (UINT32) ~(B_HDA_CFG_SEM2_BSMT | B_HDA_CFG_SEM2_VC0SNR | B_HDA_CFG_SEM2_CBL1EXEN),
    (UINT32) ((V_HDA_CFG_SEM2_BSMT << N_HDA_CFG_SEM2_BSMT) | B_HDA_CFG_SEM2_DUM));

  ///
  /// Set Input Stream L1 Exit Threshold 2 to 1/8 of FIFO size
  /// Set EM3L/SEM3L.ISL1EXT2 to 10b
  ///
  PciSegmentAndThenOr32 (HdaPciBase + R_HDA_CFG_SEM3L,
    (UINT32) ~B_HDA_CFG_SEM3L_ISL1EXT2,
    (UINT32) (V_HDA_CFG_SEM3L_ISL1EXT2 << N_HDA_CFG_SEM3L_ISL1EXT2));

  ///
  /// Set Output Stream L1 Exit Threshold 2 to 1/4 of FIFO size
  /// Set EM4L/SEM4L.OSL1EXT2 to 11b
  ///
  PciSegmentAndThenOr32 (HdaPciBase + R_HDA_CFG_SEM4L,
    (UINT32)~B_HDA_CFG_SEM4L_OSL1EXT2,
    (UINT32)(V_HDA_CFG_SEM4L_OSL1EXT2 << N_HDA_CFG_SEM4L_OSL1EXT2));

  ///
  /// Configure HD Audio interrupt
  ///
  //  ***0X01 means that the value of the Configure HD Audio interrupt is 0x01***
  PciSegmentWrite8 (HdaPciBase + PCI_INT_PIN_OFFSET, 0x01);

  ///
  /// Clear HDBAR and disable memory map access
  ///
  PciSegmentAnd16 (HdaPciBase + PCI_COMMAND_OFFSET, (UINT16) (~EFI_PCI_COMMAND_MEMORY_SPACE));
  PciSegmentWrite32 (HdaPciBase + R_HDA_CFG_HDALBA, 0);
  PciSegmentWrite32 (HdaPciBase + R_HDA_CFG_HDAUBA, 0);

  DEBUG ((DEBUG_INFO, "ConfigureHdAudio() End - Status = %r\n", Status));
  
  return Status;
}

/**
  Initialize the Intel High Definition Audio Controller

  @param[in] SiPolicy             Policy
  @param[in] TempMemBaseAddr      Temporary Memory Base Address for PCI
                                  devices to be used to initialize MMIO
                                  registers.

  @retval EFI_SUCCESS             The function completed successfully
  @retval EFI_NOT_FOUND           HDA PCI device not found - fuse disabled
  @retval EFI_INVALID_PARAMETER   Provided VerbTableData is null
**/
EFI_STATUS
NotifyCallback (
        IN EFI_PEI_SERVICES **PeiServices,
        IN EFI_PEI_NOTIFY_DESCRIPTOR *NotifyDescriptor,
        IN VOID *Ppi
)
{
    UINT64                        HdaPciBase;
      UINT32                        HdaBar;
      EFI_STATUS                Status = EFI_SUCCESS;
      HdaPciBase = PCI_SEGMENT_LIB_ADDRESS (
                     DEFAULT_PCI_SEGMENT_NUMBER_PCH,
                     DEFAULT_PCI_BUS_NUMBER_PCH,
                     PCI_DEVICE_NUMBER_PCH_HDA,
                     PCI_FUNCTION_NUMBER_PCH_HDA,
                     0
                     );

      
        HdaBar = PcdGet32 (PcdSiliconInitTempMemBaseAddr);
        Status = ConfigureHdAudio ( HdaPciBase, HdaBar);
         //SMDbgPrint ("[Wade] HdaPciBase = %x , HdaBar = %x\n", HdaPciBase , HdaBar);
        return Status;
    /*
  EFI_STATUS                Status = EFI_SUCCESS;
  UINT32                    TempMemBaseAddr;
  UINT32                    HdaBar;
  UINTN                     HdaPciBase;
  UINT32                    Hda_VidDid;
  
  TempMemBaseAddr = TEMP_MEM_BASE_ADDRESS;

  HdaPciBase = MmPciBase (
                 DEFAULT_PCI_BUS_NUMBER_PCH,
                 PCI_DEVICE_NUMBER_PCH_HDA,
                 PCI_FUNCTION_NUMBER_PCH_HDA
                 );
  
  Hda_VidDid = MmioRead32 (HdaPciBase + PCI_VENDOR_ID_OFFSET);
  if (MmioRead16 (HdaPciBase + PCI_VENDOR_ID_OFFSET) == 0xFFFF) {
    return EFI_NOT_FOUND;
  }
  HdaBar = TempMemBaseAddr;
  Status = ConfigureHdAudio ( HdaPciBase, HdaBar);
  return Status;*/
}

/**
    This function is the entry point for SpeakerInit.

    @param FfsHeader Pointer to the FFS file header
    @param PeiServices Pointer to the PEI services table

    @retval Return Status based on NotifyPpi.

**/

EFI_STATUS
EFIAPI
SpeakerInit(
  IN       EFI_PEI_FILE_HANDLE  FileHandle,
  IN CONST EFI_PEI_SERVICES     **PeiServices
  )
{
    EFI_STATUS Status;
    Status = (*PeiServices)->NotifyPpi(PeiServices, NotifyList);
    DEBUG((-1,"NotifyPpi for Speaker CallBack %r\n",Status));

    return Status;
}

