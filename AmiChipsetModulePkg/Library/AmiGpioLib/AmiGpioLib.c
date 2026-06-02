//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmiGpioLib.c
    South Bridge Chipset GPIO Library implementation

*/

#include <Library/AmiGpioLib.h>
#include "Token.h"
//#include <PchAccess.h>
#include <Library/GpioLib.h>
#include <IpBlock/Gpio/Library/PeiDxeSmmGpioLib/GpioLibrary.h>
#include <Library/AmiChipsetIoLib.h>

//---------------------------------------------------------------------------
// Constant, Macro and Type Definition(s)
//---------------------------------------------------------------------------
// Constant Definition(s)

// Macro Definition(s)

// Type Definition(s)

// Function Prototype(s)

//---------------------------------------------------------------------------
// Variable and External Declaration(s)
//---------------------------------------------------------------------------
UINT32  gGpe0EnBackup = 0;
BOOLEAN gSaved = FALSE;

// GUID Definition(s)

// Protocol/Ppi Definition(s)

// External Declaration(s)

// Function Definition(s)

//---------------------------------------------------------------------------
//
// Copy GpioReadReg()/GpioWriteReg() from GpioLib.c and rename it to AmiGpioReadReg()/AmiGpioWriteReg()
// because GpioReadReg()/GpioWriteReg() are STATIC only
//
typedef enum {
  GpioHostOwnershipRegister = 0,
  GpioGpeEnableRegister,
  GpioGpeStatusRegister,
  GpioSmiEnableRegister,
  GpioSmiStatusRegister,
  GpioNmiEnableRegister,
  GpioPadConfigLockRegister,
  GpioPadLockOutputRegister
} GPIO_REG;

/**
  This procedure will read GPIO register

  @param[in] RegType              GPIO register type
  @param[in] Group                GPIO group
  @param[in] DwNum                Register number for current group (parameter applicable in accessing whole register).
                                  For group which has less then 32 pads per group DwNum must be 0.
  @param[out] ReadVal             Read data
**/
STATIC
VOID
AmiGpioReadReg (
  IN GPIO_REG               RegType,
  IN GPIO_GROUP             Group,
  IN UINT32                 DwNum,
  OUT UINT32                *ReadVal
  )
{
  UINT32                 RegOffset;
  UINT32                 GroupIndex;
  CONST GPIO_GROUP_INFO  *GpioGroupInfo;
  UINT32                 GpioGroupInfoLength;

  RegOffset = NO_REGISTER_FOR_PROPERTY;
  GroupIndex = GpioGetGroupIndexFromGroup (Group);

  GpioGroupInfo = GpioGetGroupInfoTable (&GpioGroupInfoLength);

  switch (RegType) {
    case GpioHostOwnershipRegister:
      RegOffset = GpioGroupInfo[GroupIndex].HostOwnOffset;
      break;
    case GpioGpeEnableRegister:
      RegOffset = GpioGroupInfo[GroupIndex].GpiGpeEnOffset;
      break;
    case GpioGpeStatusRegister:
      RegOffset = GpioGroupInfo[GroupIndex].GpiGpeStsOffset;
      break;
    case GpioSmiEnableRegister:
      RegOffset = GpioGroupInfo[GroupIndex].SmiEnOffset;
      break;
    case GpioSmiStatusRegister:
      RegOffset = GpioGroupInfo[GroupIndex].SmiStsOffset;
      break;
    case GpioNmiEnableRegister:
      RegOffset = GpioGroupInfo[GroupIndex].NmiEnOffset;
      break;
    case GpioPadConfigLockRegister:
      RegOffset = GpioGroupInfo[GroupIndex].PadCfgLockOffset;
      break;
    case GpioPadLockOutputRegister:
      RegOffset = GpioGroupInfo[GroupIndex].PadCfgLockTxOffset;
      break;
    default:
      break;
  }

  //
  // Check if selected register exists
  //
  if (RegOffset == NO_REGISTER_FOR_PROPERTY) {
    *ReadVal = 0;
    ASSERT (FALSE);
    return;
  }

  //
  // If there are more then 32 pads per group then certain
  // group information would be split into more then one DWord register.
  //
  if ((RegType == GpioPadConfigLockRegister) || (RegType == GpioPadLockOutputRegister)) {
    //
    // PadConfigLock and OutputLock registers when used for group containing more than 32 pads
    // are not placed in a continuous way, e.g:
    // 0x0 - PadConfigLock_DW0
    // 0x4 - OutputLock_DW0
    // 0x8 - PadConfigLock_DW1
    // 0xC - OutputLock_DW1
    //
    RegOffset += DwNum * 0x8;
  } else {
    RegOffset += DwNum * 0x4;
  }

  *ReadVal = MmioRead32 (PCH_PCR_ADDRESS (GpioGroupInfo[GroupIndex].Community, RegOffset));
}

/**
  This procedure will write GPIO register

  @param[in] RegType              GPIO register type
  @param[in] Group                GPIO group
  @param[in] DwNum                Register number for current group (parameter applicable in accessing whole register).
                                  For group which has less then 32 pads per group DwNum must be 0.
  @param[in] RegAndMask           Mask which will be AND'ed with register value
  @param[in] RegOrMask            Mask which will be OR'ed with register value
**/
STATIC
VOID
AmiGpioWriteReg (
  IN GPIO_REG               RegType,
  IN GPIO_GROUP             Group,
  IN UINT32                 DwNum,
  IN UINT32                 RegAndMask,
  IN UINT32                 RegOrMask
  )
{
  UINT32                 RegOffset;
  UINT32                 GroupIndex;
  CONST GPIO_GROUP_INFO  *GpioGroupInfo;
  UINT32                 GpioGroupInfoLength;
  UINT32                 PadCfgLock;
  BOOLEAN                Lockable;
  EFI_STATUS             Status;

  Lockable = FALSE;
  PadCfgLock = 0;
  RegOffset = NO_REGISTER_FOR_PROPERTY;
  GroupIndex = GpioGetGroupIndexFromGroup (Group);

  GpioGroupInfo = GpioGetGroupInfoTable (&GpioGroupInfoLength);

  switch (RegType) {
    case GpioHostOwnershipRegister:
      RegOffset = GpioGroupInfo[GroupIndex].HostOwnOffset;
      break;
    case GpioGpeEnableRegister:
      RegOffset = GpioGroupInfo[GroupIndex].GpiGpeEnOffset;
      Lockable = TRUE;
      break;
    case GpioGpeStatusRegister:
      RegOffset = GpioGroupInfo[GroupIndex].GpiGpeStsOffset;
      break;
    case GpioSmiEnableRegister:
      RegOffset = GpioGroupInfo[GroupIndex].SmiEnOffset;
      Lockable = TRUE;
      break;
    case GpioSmiStatusRegister:
      RegOffset = GpioGroupInfo[GroupIndex].SmiStsOffset;
      break;
    case GpioNmiEnableRegister:
      RegOffset = GpioGroupInfo[GroupIndex].NmiEnOffset;
      Lockable = TRUE;
      break;
    case GpioPadConfigLockRegister:
    case GpioPadLockOutputRegister:
    default:
      break;
  }

  //
  // Check if selected register exists
  //
  if (RegOffset == NO_REGISTER_FOR_PROPERTY) {
    return;
  }

  if (Lockable) {
    GpioGetPadCfgLockForGroupDw (Group, DwNum, &PadCfgLock);
    if (PadCfgLock) {
      //
      // Check if for pads which are going to be reconfigured lock is set.
      //
      if ((~RegAndMask | RegOrMask) & PadCfgLock) {
        //
        // Unlock all pads for this Group DW reg for simplicity
        // even if not all of those pads will have their settings reprogrammed
        //
        Status = GpioUnlockPadCfgForGroupDw (Group, DwNum, PadCfgLock);
        if (EFI_ERROR (Status)) {
          ASSERT (FALSE);
          return;
        }
      } else {
        //
        // No need to perform an unlock as pads which are going to be reconfigured
        // are not in locked state
        //
        PadCfgLock = 0;
      }
    }
  }

  //
  // If there are more then 32 pads per group then certain
  // group information would be split into more then one DWord register.
  //
  RegOffset += DwNum * 0x4;

  MmioAndThenOr32 (
    PCH_PCR_ADDRESS (GpioGroupInfo[GroupIndex].Community, RegOffset),
    RegAndMask,
    RegOrMask
    );

  if (Lockable && PadCfgLock) {
    //
    // Lock previously unlocked pads
    //
    Status = GpioLockPadCfgForGroupDw (Group, DwNum, PadCfgLock);
    if (EFI_ERROR (Status)) {
      ASSERT (FALSE);
      return;
    }
  }
}

SB_GPE0_DESC BuildGpe0Desc (
  IN SB_GPE0_TYPE   Gpe0Type,
  IN BOOLEAN        Gpe0En
)
{
    SB_GPE0_DESC Gpe0Desc;
    
    if (Gpe0En)
        Gpe0Desc.Offset = R_ACPI_IO_GPE0_EN_127_96;
    else
        Gpe0Desc.Offset = R_ACPI_IO_GPE0_STS_127_96;

    switch (Gpe0Type) {
        case TYPE_HOT_PLUG:
            Gpe0Desc.Buffer32 = BIT1;
            break;
        case TYPE_SWGPE:
            Gpe0Desc.Buffer32 = BIT2;
            break;
        case TYPE_TCOSCI:
            Gpe0Desc.Buffer32 = BIT6;
            break;
        case TYPE_RI:
            Gpe0Desc.Buffer32 = BIT8;
            break;
        case TYPE_PCI_EXP:
            Gpe0Desc.Buffer32 = BIT9;
            break;
        case TYPE_BATLOW:
            Gpe0Desc.Buffer32 = BIT10;
            break;
        case TYPE_PME:
            Gpe0Desc.Buffer32 = BIT11;
            break;
        case TYPE_ME_SCI:
            Gpe0Desc.Buffer32 = BIT12;
            break;
        case TYPE_PME_B0:
            Gpe0Desc.Buffer32 = BIT13;
            break;
        case TYPE_ESPI_SCI:
            Gpe0Desc.Buffer32 = BIT14;
            break;
        case TYPE_GPIO_TIER2_SCI:
            Gpe0Desc.Buffer32 = BIT15;
            break;
        case TYPE_GP27:
            Gpe0Desc.Buffer32 = BIT16;
            break;            
        case TYPE_USB_CON_DSX_STS:
            Gpe0Desc.Buffer32 = BIT17;
            break;            
        case TYPE_WADT:
            Gpe0Desc.Buffer32 = BIT18;      
            break;
        default:
            Gpe0Desc.Offset = 0xFFFF;
            Gpe0Desc.Buffer32 = 0xFFFFFFFF;
            break;
    } // end of switch
    
    return Gpe0Desc;
}

/**
  This procedure is used to convert Gpio group and pad value

  @param[in]  AMI_OEM_GPIO        GPIO pad

  @retval     Gpio GroupPad value
**/
GPIO_PAD ConvertGpioGroupPad (
    IN AMI_OEM_GPIO Gpio
)
{
    GPIO_PAD ConvertValue = 0;
    
    ConvertValue = (GPIO_PAD)(Gpio.Group << 16) & 0xFFFF0000;
    ConvertValue |= (GPIO_PAD) Gpio.PinNum;

    return ConvertValue;
}

/**
    Get the enable bit setting in GPE0 per Gpe0Type

    @param Gpe0Type SB_GPE0_TYPE, like TYPE_HOT_PLUG .. etc.

    @retval TRUE = Enabled / FALSE = Disabled

**/
BOOLEAN SbGetGpe0En (
    IN SB_GPE0_TYPE Gpe0Type
)
{
    SB_GPE0_DESC SbGpe0Desc;
    
    SbGpe0Desc = BuildGpe0Desc (Gpe0Type, TRUE);
    if (SbGpe0Desc.Buffer32 == 0xFFFFFFFF) return FALSE;

    if (READ_IO32(PM_BASE_ADDRESS + SbGpe0Desc.Offset) & SbGpe0Desc.Buffer32)
        return TRUE;
    else
        return FALSE;
}

/**
    Set the enable bit in GPE0 per Gpe0Type

    @param Gpe0Type SB_GPE0_TYPE, like TYPE_HOT_PLUG .. etc.

    @retval VOID

**/
VOID SbSetGpe0En (
    IN SB_GPE0_TYPE Gpe0Type
)
{
    SB_GPE0_DESC SbGpe0Desc;
    
    SbGpe0Desc = BuildGpe0Desc (Gpe0Type, TRUE);
    if (SbGpe0Desc.Buffer32 == 0xFFFFFFFF) return;
    SET_IO32 (PM_BASE_ADDRESS + SbGpe0Desc.Offset, SbGpe0Desc.Buffer32);
}

/**
    Reset the enable bit in GPE0 per Gpe0Type

    @param Gpe0Type SB_GPE0_TYPE, like TYPE_HOT_PLUG .. etc.

    @retval VOID

**/
VOID SbResetGpe0En (
    IN SB_GPE0_TYPE Gpe0Type
)
{
    SB_GPE0_DESC SbGpe0Desc;
    
    SbGpe0Desc = BuildGpe0Desc (Gpe0Type, TRUE);
    if (SbGpe0Desc.Buffer32 == 0xFFFFFFFF) return;
    RESET_IO32 (PM_BASE_ADDRESS + SbGpe0Desc.Offset, SbGpe0Desc.Buffer32);
}

/**
    Save/Restore/ClearAll GPE0 register per Operation

    @param Operation  GPE0_EN_OP. GPE0_EN_OP_SAVE, GPE0_EN_OP_RESTORE,
                      GPE0_EN_OP_CLEAR_ALL.

    @retval VOID

**/
VOID SbGpe0Operation (
    IN GPE0_EN_OP   Operation
)
{
    // BIT14: ESPI_SCI_EN, BIT15: GPIO_TIER2_SCI_EN
    UINT32 PchGpe0EnMask = ( B_ACPI_IO_GPE0_EN_127_96_HOT_PLUG | \
                             B_ACPI_IO_GPE0_EN_127_96_SWGPE    | \
                             B_ACPI_IO_GPE0_EN_127_96_TC0SCI   | \
                             B_ACPI_IO_GPE0_EN_127_96_RI       | \
                             B_ACPI_IO_GPE0_EN_127_96_PCI_EXP  | \
                             B_ACPI_IO_GPE0_EN_127_96_BATLOW   | \
                             B_ACPI_IO_GPE0_EN_127_96_PME      | \
                             B_ACPI_IO_GPE0_EN_127_96_ME_SCI   | \
                             B_ACPI_IO_GPE0_EN_127_96_PME_B0   | \
                             BIT14                             | \
                             BIT15                             | \
                             B_ACPI_IO_GPE0_EN_127_96_LAN_WAKE | \
                             B_ACPI_IO_GPE0_EN_127_96_WADT);

    switch (Operation) {
        case GPE0_EN_OP_SAVE:
            if (!gSaved) {
                gGpe0EnBackup = READ_IO32 (PM_BASE_ADDRESS + R_ACPI_IO_GPE0_EN_127_96) & PchGpe0EnMask;
                gSaved = TRUE;
            }
            break;
        case GPE0_EN_OP_RESTORE:
            if (gSaved) {
                RW_IO32 (PM_BASE_ADDRESS + R_ACPI_IO_GPE0_EN_127_96, gGpe0EnBackup, PchGpe0EnMask);
                gSaved = FALSE;
            }
            break;
        case GPE0_EN_OP_CLEAR_ALL:
            RESET_IO32 (PM_BASE_ADDRESS + R_ACPI_IO_GPE0_EN_127_96, PchGpe0EnMask);
            break;
        default:
            break;
    } // end of switch
}

/**
    Get the status bit setting in GPE0 per GPE0 Type

    @param Gpe0Type SB_GPE0_TYPE, like TYPE_HOT_PLUG .. etc.

    @retval TRUE = Set / FALSE= Clear

**/
BOOLEAN SbGetGpe0Sts (
    IN SB_GPE0_TYPE Gpe0Type
)
{
    SB_GPE0_DESC SbGpe0Desc;
    
    SbGpe0Desc = BuildGpe0Desc (Gpe0Type, FALSE);
    if (SbGpe0Desc.Buffer32 == 0xFFFFFFFF) return FALSE;
    
    if (READ_IO32 (PM_BASE_ADDRESS + SbGpe0Desc.Offset) & SbGpe0Desc.Buffer32)
        return TRUE;
    else
        return FALSE;
}

/**
    Clear the status bit in GPE0 per GPE0 Type

    @param Gpe0Type SB_GPE0_TYPE, like TYPE_HOT_PLUG .. etc.

    @retval VOID 

**/
VOID SbClearGpe0Sts (
    IN SB_GPE0_TYPE Gpe0Type
)
{
    SB_GPE0_DESC SbGpe0Desc;

    SbGpe0Desc = BuildGpe0Desc (Gpe0Type, FALSE);
    if (SbGpe0Desc.Buffer32 == 0xFFFFFFFF) return;
    WRITE_IO32 (PM_BASE_ADDRESS + SbGpe0Desc.Offset, SbGpe0Desc.Buffer32);
}

/**
    Set GPI Pin Enable bit in Gpe0

    @param Gpio - Define the group and Pin# of the GPIO

    @retval VOID

**/
VOID SbSetGpe0GpinEn (
    IN AMI_OEM_GPIO Gpio
)
{
    UINT32    PadNumber;

    PadNumber = (UINT32) Gpio.PinNum;
    
    AmiGpioWriteReg (
      GpioGpeEnableRegister,
      (GPIO_GROUP) Gpio.Group,
      GPIO_GET_DW_NUM (PadNumber),
      ~(1 << GPIO_GET_PAD_POSITION (PadNumber)),
      1 << GPIO_GET_PAD_POSITION (PadNumber)
      );
}

/**
    Get GPI Pin Enable bit setting in Gpe0

    @param Gpio - Define the group and Pin# of the GPIO

    @retval TRUE = Enabled / FALSE= Disabled

**/
BOOLEAN SbGetGpe0GpinEn (
    IN AMI_OEM_GPIO Gpio
)
{
    UINT32    PadNumber;
    UINT32    Data32;

    PadNumber = (UINT32) Gpio.PinNum;
    
    AmiGpioReadReg (
      GpioGpeEnableRegister,
      (GPIO_GROUP) Gpio.Group,
      GPIO_GET_DW_NUM (PadNumber),
      &Data32
      );
              
    if (Data32 & (BIT0 << Gpio.PinNum)) return TRUE;
    else return FALSE;
}

/**
    Reset GPI Pin Enable bit in Gpe0

    @param Gpio - Define the group and Pin# of the GPIO

    @retval VOID

**/
VOID SbResetGpe0GpinEn (
    IN AMI_OEM_GPIO Gpio
)
{
    UINT32    PadNumber;

    PadNumber = (UINT32) Gpio.PinNum;
    
    AmiGpioWriteReg (
      GpioGpeEnableRegister,
      (GPIO_GROUP) Gpio.Group,
      GPIO_GET_DW_NUM (PadNumber),
      ~(1 << GPIO_GET_PAD_POSITION (PadNumber)),
      0
      );
}

/**
    Get GPI Pin Status bit setting in Gpe0

    @param Gpio - Define the group and Pin# of the GPIO

    @retval VOID

**/
BOOLEAN SbGetGpe0GpinSts (
    IN AMI_OEM_GPIO Gpio
)
{
    UINT32    PadNumber;
    UINT32    Data32;

    PadNumber = (UINT32) Gpio.PinNum;
    
    AmiGpioReadReg (
      GpioGpeStatusRegister,
      (GPIO_GROUP) Gpio.Group,
      GPIO_GET_DW_NUM (PadNumber),
      &Data32
      );
    
    if (Data32 & (BIT0 << Gpio.PinNum)) return TRUE;
    else return FALSE;
}

/**
    Clear GPI Pin Status bit in Gpe0

    @param Gpio - Define the group and Pin# of the GPIO

    @retval VOID

**/
VOID SbClearGpe0GpinSts (
    IN AMI_OEM_GPIO Gpio
)
{
    GPIO_PAD    GpioPad = 0;
    
    GpioPad = ConvertGpioGroupPad(Gpio);    
    GpioClearGpiGpeSts (GpioPad);  
}

/**
    Get GPIO Use Setting

    @param Gpio - Define the group and Pin# of the GPIO

    @retval TRUE = GPIO MODE / FALSE= NATIVE MODE

**/
BOOLEAN SbGetGpioUseSel (
    IN AMI_OEM_GPIO Gpio
)
{
    GPIO_PAD         GpioPad = 0;
    GPIO_PAD_MODE    GpioMode = 0;
    
    GpioPad = ConvertGpioGroupPad(Gpio);
    GpioGetPadMode (GpioPad, &GpioMode);
    
    if (GpioMode == GpioPadModeGpio) return TRUE;
    else return FALSE;
}

/**
    Program GPIO Use Setting

    @param Gpio - Define the group and Pin# of the GPIO
    @param GpioMode - TRUE = GPIO MODE / FALSE= NATIVE MODE
    @param MulFunc - While this pin is a multi-function pin and GpioMode
                     is Native Mode, BIOS will refer to MulFunc to
                     determine which native function this pin will be
                     used.

    @retval VOID

**/
VOID SbProgGpioUseSel (
    IN AMI_OEM_GPIO Gpio,
    IN BOOLEAN      GpioMode,
    IN UINT8        MulFunc
)
{
    GPIO_PAD         GpioPad = 0;
    GPIO_PAD_MODE    PadMode = 0;
    
    GpioPad = ConvertGpioGroupPad(Gpio);
    
    if (GpioMode) {
      PadMode = GpioPadModeGpio;
    }
    else {
      switch (MulFunc) {
        case 1:
          PadMode = GpioPadModeNative1;            
          break;
        case 2:
          PadMode = GpioPadModeNative2;            
          break;
        case 3:
          PadMode = GpioPadModeNative3;            
          break;
        case 4:
          PadMode = GpioPadModeNative4;            
          break;
        case 5:
          PadMode = GpioPadModeNative5;            
          break;          
        default:
          break;          
      }
    }
    
    if (PadMode != 0) {
      GpioSetPadMode (GpioPad, PadMode);            
    }
}

/**
    Get GPIO I/O Setting

    @param Gpio - Define the group and Pin# of the GPIO

    @retval TRUE : Input Mode / FALSE : Output Mode

    retval : 0 = Output Mode 
             1 = Input Mode
             2 = InOut Mode 
             FF = Error
**/
UINT8 SbGetGpioIoSel (
    IN AMI_OEM_GPIO Gpio
)
{
    GPIO_PAD    GpioPad = 0;
    UINT32      PadCfgDw0Reg;
    
    GpioPad = ConvertGpioGroupPad(Gpio);    
    
    // Read PADCFG DW0 register
    PadCfgDw0Reg = GpioReadPadCfgReg (GpioPad, 0);
     
    if (PadCfgDw0Reg == 0xFFFFFFFF) return 0xFF;
    
    if ((PadCfgDw0Reg &(B_GPIO_PCR_TXDIS | B_GPIO_PCR_RXDIS)) == 0) return 2;
    else if (PadCfgDw0Reg & B_GPIO_PCR_TXDIS) return 1;  // Input
    else if (PadCfgDw0Reg & B_GPIO_PCR_RXDIS) return 0;  // Output
    else return 0xFF;
}

/**
    Set GPIO I/O Setting

    @param Gpio - Define the group and Pin# of the GPIO
    @param InputMode - TRUE : Input Mode / FALSE : Output Mode

    @retval VOID

**/
VOID SbSetGpioIoSel (
    IN AMI_OEM_GPIO Gpio,
    IN BOOLEAN      InputMode
)
{
    GPIO_PAD    GpioPad = 0;    
    UINT32      PadCfgOrMask;
    
    GpioPad = ConvertGpioGroupPad(Gpio);    
    
    if (InputMode) {
      PadCfgOrMask = B_GPIO_PCR_TXDIS;
    }
    else {
      PadCfgOrMask = B_GPIO_PCR_RXDIS;
    }
      
    GpioWritePadCfgReg (
      GpioPad,
      0,
      (UINT32)~((B_GPIO_PCR_TXDIS | B_GPIO_PCR_RXDIS)),
      PadCfgOrMask
      );
}

/**
    Get GPIO Level Setting

    @param Gpio - Define the group and Pin# of the GPIO

    @retval TRUE: High level / FALSE: Low level

**/
BOOLEAN SbGetGpioLvlSel (
    IN AMI_OEM_GPIO Gpio
)
{
    GPIO_PAD    GpioPad = 0;        
    UINT8       GpioIoMode;
    UINT32      Data = 0;

    GpioPad = ConvertGpioGroupPad(Gpio);        
    GpioIoMode = SbGetGpioIoSel (Gpio);
    
    if (GpioIoMode == 0) {
      // Gpio Output 
      GpioGetOutputValue (GpioPad, &Data);
    }
    else {
      // Gpio Input        
      GpioGetInputValue (GpioPad, &Data);
    }
    
    if (Data) return TRUE;
    else return FALSE;
}

/**
    Set GPIO Level

    @param Gpio - Define the group and Pin# of the GPIO
    @param High - TRUE: Set to High level / FALSE: Set to Low level

    @retval VOID

**/
VOID SbSetGpioLvlSel (
    IN AMI_OEM_GPIO Gpio,
    IN BOOLEAN      High
)
{
    GPIO_PAD    GpioPad = 0;        

    GpioPad = ConvertGpioGroupPad(Gpio);     
    GpioSetOutputValue (GpioPad, (UINT32)High);
}

/**
    Read Alternate GPI SMI Status Register

    @param VOID

    @return The value read from Alternate GPI SMI Status Register

**/
UINT32 SbReadAltGpiSmiSts (
    VOID
)
{
    // not support 
    return 0xFFFFFFFF;
}

/**
    Clear Alternate GPI SMI Status

    @param Gpio - Define the group and Pin# of the GPIO

    @retval VOID

**/
VOID SbClearAltGpiSmiSts (
    IN AMI_OEM_GPIO Gpio
)
{
    GPIO_PAD    GpioPad = 0;        

    GpioPad = ConvertGpioGroupPad(Gpio); 
    GpioClearGpiSmiSts (GpioPad);
}

/**
    Program Alternate GPI SMI Register

    @param Gpio - Define the group and Pin# of the GPIO
    @param Set - TRUE: Set / FALSE: Clear corresponding Alternate GPI SMI
                 Enable bit.

    @retval VOID

**/
VOID SbProgramAltGpiSmi (
    IN AMI_OEM_GPIO Gpio,
    IN BOOLEAN      Set
)
{
    UINT32    PadNumber;

    PadNumber = (UINT32) Gpio.PinNum;
    
    AmiGpioWriteReg (
      GpioSmiEnableRegister,
      (GPIO_GROUP) Gpio.Group,
      GPIO_GET_DW_NUM (PadNumber),
      ~(1 << GPIO_GET_PAD_POSITION (PadNumber)),
      Set << GPIO_GET_PAD_POSITION (PadNumber)
      );
}

/**
    Program GPIO Rout

    @param Gpio - Define the group and Pin# of the GPIO
    @param Mode - NO_EFFECT/SMI_MODE/SCI_MODE/NMI_MODE

    @retval VOID
    
    Mode : BIT0 - NMI 
           BIT1 - SMI
           BIT2 - SCI
           BIT3 - IOxAPIC
**/
VOID SbProgramGpioRout (
    IN AMI_OEM_GPIO Gpio,
    IN UINT8        Mode
)
{
    GPIO_PAD         GpioPad = 0;
    GPIO_INT_CONFIG  GpioIntConfig = 0;

    GpioPad = ConvertGpioGroupPad(Gpio);     
    
    switch (Mode) {
      case BIT0:
        GpioIntConfig = GpioIntNmi;
        break;
      case BIT1:
        GpioIntConfig = GpioIntSmi;
        break;
      case BIT2:
        GpioIntConfig = GpioIntSci;
        break;
      case BIT3:
        GpioIntConfig = GpioIntApic;
        break;
      default:
        break;
    }
    
    if (GpioIntConfig != 0) {
      GpioSetPadInterruptConfig (GpioPad, GpioIntConfig);
    }
}

/**
    Program GPIO Register

    @param Gpio - Define the group and Pin# of the GPIO
    @param RegType - The register type which is going to read
    @param AndData - The value to AND with read value from the GPIO register.
    @param OrData - The value to OR with the result of the AND operation.

    @retval VOID

**/
VOID SbProgramGpioRegister (
    IN AMI_OEM_GPIO   Gpio,
    IN GPIO_REG_TYPE  RegType,
    IN UINT32         AndData,
    IN UINT32         OrData
)
{
    GPIO_PAD    GpioPad = 0;
    UINT8       DwReg;

    GpioPad = ConvertGpioGroupPad(Gpio);
    
    if (RegType == PCONF0)
        DwReg = 0;
    else if (RegType == PCONF1)
        DwReg = 1;
    else if (RegType == PCONF2)
        DwReg = 2;
    else
        return;
    
    GpioWritePadCfgReg (GpioPad, DwReg, AndData, OrData);
}

/**
    Read GPIO Register

    @param Gpio - Define the group and Pin# of the GPIO
    @param RegType - The register type which is going to read

    @retval 0xFFFFFFFF - Failed to read the register
    @retval Others - The data read from the register

**/
UINT32 SbReadGpioRegister (
    IN AMI_OEM_GPIO   Gpio,
    IN GPIO_REG_TYPE  RegType
)
{
    GPIO_PAD    GpioPad = 0;
    UINT8       DwReg;

    GpioPad = ConvertGpioGroupPad(Gpio);
    
    if (RegType == PCONF0)
        DwReg = 0;
    else if (RegType == PCONF1)
        DwReg = 1;
    else if (RegType == PCONF2)
        DwReg = 2;
    else
        return 0xFFFFFFFF;
    
    return GpioReadPadCfgReg (GpioPad, DwReg);
}

//---------------------------------------------------------------------------
/**
  This procedure is used to program GPIO to enable GPI_GPE_EN

  @param[in]  AMI_OEM_GPIO        GPIO pad

**/
VOID SbProgramGpioGPE (
  IN AMI_OEM_GPIO Gpio
)
{   
    SbProgramGpioRout(Gpio, BIT2);
}

