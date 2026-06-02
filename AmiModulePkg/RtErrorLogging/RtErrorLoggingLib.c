//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

//----------------------------------------------------------------------------
// Include(s)
//----------------------------------------------------------------------------

#include <Token.h>
#include <Pei.h>
#include <Sb.h>
#include <Library/SbCspLib.h>
#include <Nb.h>
#include <Pci.h>
#include <PciE.h>
#include <Library/PciLib.h>
#include <Library/DebugLib.h>
#include <RtErrorLoggingLib.h>

// Produced Protocols

// Consumed Protocols

//----------------------------------------------------------------------------
// Constant, Macro and Type Definition(s)
//----------------------------------------------------------------------------
// Constant Definition(s)
#define PCI_HEADER_TYPE_OFFSET        0x0E
#define HEADER_TYPE_MULTI_FUNCTION    0x80
// Macro Definition(s)
#ifdef PCIEX_BASE_ADDRESS 
#define PCIE_CFG_ADDRESS(bus, dev, func, reg) \
            ((UINTN)(PCIEX_BASE_ADDRESS + ((UINT8)(bus) << 20) + \
            ((UINT8)(dev) << 15) + ((UINT8)(func) << 12) + (reg)))
#endif
// Type Definition(s)

// Function Prototype(s)

//----------------------------------------------------------------------------
// Variable and External Declaration(s)
//----------------------------------------------------------------------------
// Variable Declaration(s)

// GUID Definition(s)

// Protocol Definition(s)

// External Declaration(s)

// Function Definition(s)

/**
    Find the specfic PCIe Capability

    @param CapToFind - The Cap need to be found
    @param Bus - Bus of the device
    @param Dev - Dev of the device
    @param Func - Fun of the device

    @retval UINT16 the offset of the capability
**/
UINT8
GetPciCapability (
    IN UINT8     CapToFind,
    IN UINT8     Bus,
    IN UINT8     Dev,
    IN UINT8     Func )
{
    UINT8     CapPtr;
    UINT8     CapId;

    if (READ_PCI16 (Bus, Dev, Func, PCI_STS) & BIT04) {
        CapPtr = *(UINT8 *)PCIE_CFG_ADDR (Bus, Dev, Func, PCI_CAPP);
        while (CapPtr) {
            CapId = *(UINT8 *)PCIE_CFG_ADDR (Bus, Dev, Func, CapPtr);    
            // If found, return.
            if (CapId == CapToFind) 
                return CapPtr;
            // Otherwise, get next capability.
            else 
                CapPtr = *(UINT8 *)PCIE_CFG_ADDR (Bus, Dev, Func, CapPtr + 1);
        }
    }

    return PCIE_CAP_ID_NOT_FOUND;
}

/**
    Find the specfic PCIe Extend Capability

    @param CapToFind - The Cap need to be found
    @param Bus - Bus of the device
    @param Dev - Dev of the device
    @param Func - Fun of the device

    @retval UINT16 the offset of the capability
**/
UINT16
GetPcieExCapability(
    IN UINT16    CapToFind,
    IN UINT8     Bus,
    IN UINT8     Dev,
    IN UINT8     Func ){

    UINT16  CapId;
    UINT16  Next=0x100;
    UINT32  Header;

    while(1) {
        Header = *(UINT32 *)PCIE_CFG_ADDR (Bus, Dev, Func, Next );
        if(!Header) {
            return PCIE_CAP_ID_NOT_FOUND;
        }
        CapId = Header & 0xFFFF;
        if(CapId==CapToFind) {
            return Next;
        }
        if(CapId==0xFFFF) {
            return PCIE_CAP_ID_NOT_FOUND;
        }
        Next  = (Header >> 20) & ~3;
        if(!Next) {
            return PCIE_CAP_ID_NOT_FOUND;
        }
    } ;
}

/**
    Clear PCI Errors In Device.
    
    @param Bus, Device, Function, BootScript

    @retval ERI_STATUS

**/
EFI_STATUS
ClearPciErrorsInDevice (
    IN UINT8                        Bus,
    IN UINT8                        Device,
    IN UINT8                        Function,
    IN EFI_S3_SAVE_STATE_PROTOCOL   *BootScript )
{
    UINT8   PcieOffset;
    UINT16  Data16, PcieAerOffset;
    UINT32  Data32, DevBaseAddr;
    
    DevBaseAddr = (UINT32)PCIE_CFG_ADDR( Bus, Device, Function, 0);
    DEBUG((DEBUG_INFO, "Clear Error Status in [B%X|D%X|F%X]\n", Bus, Device, Function));
    
    // Check to see if the device is a PCIe device.
    PcieOffset = GetPciCapability( PCI_CAP_ID_PCIEXP, Bus, Device, Function );
    if (PcieOffset != PCIE_CAP_ID_NOT_FOUND) {
        // If device supports AER, clear AER status bits.
        PcieAerOffset = GetPcieExCapability( PCIE_CAP_ID_AER, Bus, Device, Function );
#ifdef CFL_PEG_AER_OFFSET
        //
        // The Coffee lake CPU PEG doesn't follow the PCIe standard. the AER capability can' be found.
        // Comment out the original method to find the AER Capability.
        // Hardcoding the AER Capability offset to 0x1C0, WA for Coffee lake CPU PEG.
        //
        if((Bus == PCIEBRN_BUS) && (Device == PCIEBRN_DEV) && (Function <= PCIEBRN_FUN2))
            PcieAerOffset = CFL_PEG_AER_OFFSET;
#endif
        
        DEBUG((DEBUG_INFO, "PCIE AER Offset = %X\n", PcieAerOffset));
        if (PcieAerOffset != PCIE_CAP_ID_NOT_FOUND) {
            // Clear Uncorrectable AER Status
            Data32 = READ_MEM32(DevBaseAddr + PcieAerOffset + PCIE_AER_UNCERRSTS_OFFSET);
            if(BootScript == NULL)
                WRITE_MEM32(DevBaseAddr + PcieAerOffset + PCIE_AER_UNCERRSTS_OFFSET, Data32);
            else
                WRITE_MEM32_S3(BootScript, DevBaseAddr + PcieAerOffset + PCIE_AER_UNCERRSTS_OFFSET, Data32);
            DEBUG((DEBUG_INFO, "Uncorrectable AER Status = %08X (Before Clear)\n", Data32));
            DEBUG((DEBUG_INFO, "Uncorrectable AER Status = %08X (After Clear)\n", READ_MEM32(DevBaseAddr + PcieAerOffset + PCIE_AER_UNCERRSTS_OFFSET)));

            // Clear Correctable AER Status
            Data32  = READ_MEM32(DevBaseAddr + PcieAerOffset + PCIE_AER_CORERRSTS_OFFSET);
            if(BootScript == NULL)
                WRITE_MEM32(DevBaseAddr + PcieAerOffset + PCIE_AER_CORERRSTS_OFFSET, Data32);
            else
                WRITE_MEM32_S3(BootScript, DevBaseAddr + PcieAerOffset + PCIE_AER_CORERRSTS_OFFSET, Data32);
            DEBUG((DEBUG_INFO, "Correctable AER Status = %08X (Before Clear)\n", Data32));
            DEBUG((DEBUG_INFO, "Correctable AER Status = %08X (After Clear)\n", READ_MEM32(DevBaseAddr + PcieAerOffset + PCIE_AER_CORERRSTS_OFFSET)));

            Data16 = *(UINT16*)PCIE_CFG_ADDR( Bus, Device, Function, PcieOffset + PCIE_CAP_OFFSET );
            if (((Data16 >> 4) & 0xF) == PCIE_TYPE_ROOTPORT) {
              // Clear Root Port AER Status
              Data32  = READ_MEM32(DevBaseAddr + PcieAerOffset + PCIE_AER_RPERRSTS_OFFSET);
              if(BootScript == NULL)
                  WRITE_MEM32(DevBaseAddr + PcieAerOffset + PCIE_AER_RPERRSTS_OFFSET, Data32);
              else
                  WRITE_MEM32_S3(BootScript, DevBaseAddr + PcieAerOffset + PCIE_AER_RPERRSTS_OFFSET, Data32);
              DEBUG((DEBUG_INFO, "Root Port AER Status = %08X (Before Clear)\n", Data32));
              DEBUG((DEBUG_INFO, "Root Port AER Status = %08X (After Clear)\n", READ_MEM32(DevBaseAddr + PcieAerOffset + PCIE_AER_RPERRSTS_OFFSET)));   
            }
        }

        // Clear Device Status Register
        DEBUG((DEBUG_INFO, "Device Status = %04X (Before Clear)\n", READ_MEM16(DevBaseAddr + PcieOffset + PCIE_DEV_STA_OFFSET)));
        if(BootScript == NULL)
            WRITE_MEM16(DevBaseAddr + PcieOffset + PCIE_DEV_STA_OFFSET, (BIT0 | BIT1 | BIT2 | BIT03));
        else
            WRITE_MEM16_S3(BootScript, DevBaseAddr + PcieOffset + PCIE_DEV_STA_OFFSET, (BIT0 | BIT1 | BIT2));
        DEBUG((DEBUG_INFO, "Device Status = %04X (After Clear)\n", READ_MEM16(DevBaseAddr + PcieOffset + PCIE_DEV_STA_OFFSET)));
        
    } // If PCIe Device
    
    // If the device is a PCI-to-PCI bridge,determine if an error has been forwarded from behind the bridge.
    Data16 = *(UINT16*)PCIE_CFG_ADDR( Bus, Device, Function, PCI_SCC );
    if (Data16 == ((PCI_CL_BRIDGE << 8) | PCI_CL_BRIDGE_SCL_P2P)) {
      // Clear bridge status bits.
        Data16 = READ_MEM16(DevBaseAddr + PCI_SECSTATUS);
        if(BootScript == NULL)
            WRITE_MEM16(DevBaseAddr + PCI_SECSTATUS, Data16);
        else
            WRITE_MEM16_S3(BootScript, DevBaseAddr + PCI_SECSTATUS, Data16);
        DEBUG((DEBUG_INFO, "Bridge Status = %04X (Before Clear)\n", Data16));
        DEBUG((DEBUG_INFO, "Bridge Status = %04X (After Clear)\n", READ_MEM16(DevBaseAddr + PCI_SECSTATUS)));
    }
    
    // Clear PCI_STS.
    Data16 = READ_MEM16(DevBaseAddr + PCI_STS);
    if(BootScript == NULL)
        WRITE_MEM16(DevBaseAddr + PCI_STS, Data16);
    else
        WRITE_MEM16_S3(BootScript, DevBaseAddr + PCI_STS, Data16);
    DEBUG((DEBUG_INFO, "PCI Status = %04X (Before Clear)\n", Data16)); 
    DEBUG((DEBUG_INFO, "PCI Status = %04X (After Clear)\n", READ_MEM16(DevBaseAddr + PCI_STS)));
    return EFI_SUCCESS;
}

/**
    Enable the error register of PCI-Express Device.

    @param Address PCIE devices Address

    @retval VOID

**/
VOID EnablePciDevErr(
     IN UINT64                       Address,
     IN SETUP_DATA                   *SetupData,
     IN EFI_S3_SAVE_STATE_PROTOCOL   *BootScript
)
{
  UINT32 DevBaseAddr = (UINT32)Address;
  UINT8  CapPtr;
  UINT8  Data8;
  UINT8  Bus, Dev, Fun;
  
#if defined PCIE_DEVICE_DISABLE_ERRORLOGGING 
  UINTN  Index;
  PCI_DEVICE_INFO gPcieDevicesTable[] = {
      PCIE_DEVICE_DISABLE_ERRORLOGGING
  };

  for(Index = 0; gPcieDevicesTable[Index].VID != 0xFFFF; Index++) {
    if ((READ_MEM16(Address) == gPcieDevicesTable[Index].VID) && (READ_MEM16(Address + 2) == gPcieDevicesTable[Index].DID)) {
      DEBUG((DEBUG_INFO, "Skip VID %x DID %x\n", gPcieDevicesTable[Index].VID, gPcieDevicesTable[Index].DID));      
      return;
    }
  }
#endif 
  
  //
  //Enable SERR# NMI and IOCHK# in port 61.
  //
  Data8 = IoRead8(R_PCH_IO_NMI_SC);
  Data8 &= 0xF3;
  IoWrite8(R_PCH_IO_NMI_SC, Data8);

  if (SetupData->RtSerrEnable){
      SET_MEM16_S3(BootScript, DevBaseAddr + PCI_CMD, BIT8);
      DEBUG((DEBUG_INFO, "READ PciCmdData (Enable SERR, BIT8)  = %x \n", READ_MEM16 (Address+PCI_CMD)));
  }
  if (SetupData->RtPerrEnable){
      SET_MEM16_S3(BootScript, DevBaseAddr + PCI_CMD, BIT6);
      DEBUG((DEBUG_INFO, "READ PciCmdData (Enable PERR, BIT6)  = %x \n", READ_MEM16 (Address+PCI_CMD)));
  }

  // Clear Error Status
  Bus = (DevBaseAddr >> 20) & ((UINT8)((PCIEX_LENGTH >> 20) - 1));
  Dev = (DevBaseAddr >> 15) & 0x1F;
  Fun = (DevBaseAddr >> 12) & 0x07;
  ClearPciErrorsInDevice(Bus, Dev, Fun, BootScript);
  
  CapPtr = GetPciCapability(PCI_CAP_ID_PCIEXP, Bus, Dev, Fun);
  if(CapPtr != 0)
  {
     // Enable the error bits of Device Control
     if (SetupData->RtCorrectedEnable)
         SET_MEM8_S3(BootScript, DevBaseAddr + CapPtr + CAP_DCTL, BIT0);
     if (SetupData->RtUnCorrectedEnable)
         SET_MEM8_S3(BootScript, DevBaseAddr + CapPtr + CAP_DCTL, BIT1);
     if (SetupData->RtFatalErrorEnable)
         SET_MEM8_S3(BootScript, DevBaseAddr + CapPtr + CAP_DCTL, BIT2);
  }

  // Root?
  //  if ((READ_MEM8(DevBaseAddr + CapPtr + 0x02) & 0xF0) == 0x40)
  // if device is bridge
  if (READ_MEM16(DevBaseAddr + PCI_SCC) == 0x0604)
  {
      if(CapPtr != 0){
         if (SetupData->RtCorrectedEnable)
             SET_MEM8_S3(BootScript, DevBaseAddr + CapPtr + CAP_RCTL, BIT0);
         if (SetupData->RtUnCorrectedEnable)
             SET_MEM8_S3(BootScript, DevBaseAddr + CapPtr + CAP_RCTL, BIT1);
         if (SetupData->RtFatalErrorEnable)
             SET_MEM8_S3(BootScript, DevBaseAddr + CapPtr + CAP_RCTL, BIT2);
      }
  }
}

/**
    Init Pcie devices error register

    @param Address PCIE devices Address

    @retval VOID

**/
VOID PciExpressDeviceInitialize(
     IN BOOLEAN                      IsSbRp,
     IN UINT64                       Address,
     IN SETUP_DATA                   *SetupData,
     IN PCH_SETUP                    *PchSetup,
     IN EFI_S3_SAVE_STATE_PROTOCOL   *BootScript
)
{
  UINT8   Dev;
  UINT8   Func;
  UINT8   CurrentBus;
  UINT16  Buffer16;
  UINT64  DevAddress;
  UINT8   PciFun = (Address >> 12) & 0x07;
  UINT8   CapPtr;
  UINT8   Buffer8;
  UINT8   RpBus, RpDev, RpFun;
  UINT32  BusSetting;
  
  RpBus = (Address >> 20) & ((UINT8)((PCIEX_LENGTH >> 20) - 1));
  RpDev = (Address >> 15) & 0x1F;
  RpFun = (Address >> 12) & 0x07;

  CapPtr = GetPciCapability(PCI_CAP_ID_PCIEXP, RpBus, RpDev, RpFun);
  Buffer8 = READ_MEM8(Address + CapPtr + CAP_DCTL);
  Buffer8 &= 0xF0;

  if (IsSbRp) {
      if (PchSetup != NULL) {
          if (PchSetup->PcieRootPortURE[PciFun]){
              Buffer8 |= BIT03;
          }
          
          if (PchSetup->PcieRootPortFEE[PciFun] || (SetupData->RtFatalErrorEnable == 0x01)){
              PchSetup->PcieRootPortFEE[PciFun] = SetupData->RtFatalErrorEnable;
              Buffer8 |= BIT02;
          }
          
          if (PchSetup->PcieRootPortNFE[PciFun] || (SetupData->RtUnCorrectedEnable == 0x01)){
              PchSetup->PcieRootPortNFE[PciFun] = SetupData->RtUnCorrectedEnable ;
              Buffer8 |= BIT01;
          }
          
          if (PchSetup->PcieRootPortCEE[PciFun] || (SetupData->RtCorrectedEnable)){
              PchSetup->PcieRootPortCEE[PciFun] = SetupData->RtCorrectedEnable;
              Buffer8 |= BIT00;
          }
      } else {
          DEBUG((DEBUG_INFO, "Skip Sb Pcie rootport error enabling.\n"));
      }
  } else {
      if (SetupData->RtCorrectedEnable)
          Buffer8 |= BIT00;
      if (SetupData->RtUnCorrectedEnable)
          Buffer8 |= BIT01;
      if (SetupData->RtFatalErrorEnable)
          Buffer8 |= BIT02;
  }
  DEBUG((DEBUG_INFO, "Write 0x%X to Device Control.\n", Buffer8));

  WRITE_MEM8_S3( BootScript, \
                 Address + CapPtr + CAP_DCTL, \
                 Buffer8 );
                 
  // Save Bus Setting for S3 resuming.
  BusSetting = READ_MEM32((UINT32)Address + PCI_PBUS);
  WRITE_MEM32_S3(BootScript, Address + PCI_PBUS, BusSetting);

  CurrentBus = READ_MEM8((UINT32)Address + PCIEBRN_REG_SBUSN);

  for (Dev = 0; Dev < 32; Dev++)
  {
    for (Func = 0; Func < 8; Func++)
    {
      if (READ_MEM16((UINT64)NB_PCIE_CFG_ADDRESS(CurrentBus, Dev, 0, 0)) == 0xFFFF)
        break;
        
      DevAddress = (UINT64)PCIE_CFG_ADDRESS(CurrentBus, Dev, Func, 0);

      if (READ_MEM16(DevAddress) == 0xFFFF)
          continue;

      DEBUG((DEBUG_INFO, "Device : [B%X|D%X|F%X] - Start\n", CurrentBus, Dev, Func));
      EnablePciDevErr(DevAddress, SetupData, BootScript);

      Buffer16 = READ_MEM16((UINT32)PCIE_CFG_ADDRESS(CurrentBus, Dev, 0, 0) + PCI_SCC);
      if (Buffer16 == 0x0604)
      {
          DEBUG((DEBUG_INFO, "This device [B%X|D%X|F%X] is a bridge\n", CurrentBus, Dev, Func));
          DevAddress = (UINT64)PCIE_CFG_ADDRESS(CurrentBus, Dev, 0, 0);

          if (SetupData->RtSerrEnable){
              SET_MEM8_S3(BootScript, DevAddress + PCI_BRIDGE_CNTL, BIT1);
              DEBUG((DEBUG_INFO, "READ BCTRL (Enable SERR, BIT1)  = %x \n", READ_MEM16 (DevAddress+PCI_BRIDGE_CNTL)));
          }

          if (SetupData->RtPerrEnable){
              SET_MEM8_S3(BootScript, DevAddress + PCI_BRIDGE_CNTL, BIT0);
              DEBUG((DEBUG_INFO, "READ BCTRL (Enable PERR, BIT0)  = %x \n", READ_MEM16 (DevAddress+PCI_BRIDGE_CNTL)));
          }
          PciExpressDeviceInitialize(IsSbRp, DevAddress, SetupData, PchSetup, BootScript);
      }
      if (Func == 0) {
        UINT8   HeaderType;
        HeaderType = READ_MEM8((UINT32)NB_PCIE_CFG_ADDRESS(CurrentBus, Dev, 0, 0) + PCI_HEADER_TYPE_OFFSET);
        if ((HeaderType == 0xFF) || ((HeaderType & HEADER_TYPE_MULTI_FUNCTION) == 0)) {
          ///
          /// No other functions present if the device is not a multifunction device
          ///
          break;
        }
      }
      DEBUG((DEBUG_INFO, "Device : [B%X|D%X|F%X] - End\n", CurrentBus, Dev, Func));
    }
  }
}

/**
    Enable Root Port Error Report.
    
    @param IsSbRp
    @param RpBus - Rp Bus Number
    @param RpDevice - Rp Device Number
    @param RpFunction - Rp Function Number
    @param *BootScript - Pointer to Boot Script Save Protocol
    @param *SetupData - Pointer to the SetupData
    @param *PchSetup - Pointer to the SetupData of the SB PCIE root port configuration
    
    @retval VOID

    @retval ERI_STATUS

**/
EFI_STATUS
RootPortInitialize (
    IN BOOLEAN                      IsSbRp,
    IN UINT8                        RpBus,
    IN UINT8                        RpDevice,
    IN UINT8                        RpFunction,
    IN EFI_S3_SAVE_STATE_PROTOCOL   *BootScript,
    IN SETUP_DATA                   *SetupData,
    IN PCH_SETUP                    *PchSetup)
{
    UINTN       RpAddress;
    UINT8       CapPtr;
    UINT16      IsBridge;
    
    if((BootScript == NULL) || (SetupData == NULL))
        return EFI_INVALID_PARAMETER;
    
    RpAddress = PCIE_CFG_ADDRESS(RpBus, RpDevice, RpFunction, 0);
    IsBridge = READ_MEM16(RpAddress + PCI_SCC);
    
    DEBUG((DEBUG_INFO, "Initialize Errorlogging...\n"));
    DEBUG((DEBUG_INFO, "Root Bridge : [B%X|D%X|F%X] - Start\n", RpBus, RpDevice, RpFunction));
    
    //Set SERR/PERR for Root Bridge.
    if (SetupData->RtSerrEnable){
        SET_MEM16_S3(BootScript, RpAddress + PCI_CMD, BIT8);
        DEBUG((DEBUG_INFO, "READ Primary PciCmdData (Enable SERR, BIT8) = %x \n", READ_MEM16 (RpAddress+PCI_CMD)));
    }
    if (SetupData->RtPerrEnable){
        SET_MEM16_S3(BootScript, RpAddress + PCI_CMD, BIT6);
        DEBUG((DEBUG_INFO, "READ Primary PciCmdData (Enable PERR, BIT6) = %x \n", READ_MEM16 (RpAddress+PCI_CMD)));
    }
    
     //Check if it's bridge. If it's bridge, set 0x3E Bit0 and Bit 1 for SERR and PERR.
     if (IsBridge == 0x0604){
        if (SetupData->RtSerrEnable){
            SET_MEM8_S3(BootScript, RpAddress + PCI_BRIDGE_CNTL, BIT1);
            DEBUG((DEBUG_INFO, "READ BCTRL (Enable SERR, BIT1) = %x \n", READ_MEM16 (RpAddress+PCI_BRIDGE_CNTL)));
     }

        if (SetupData->RtPerrEnable){
            SET_MEM8_S3(BootScript, RpAddress + PCI_BRIDGE_CNTL, BIT0);
            DEBUG((DEBUG_INFO, "READ BCTRL (Enable PERR, BIT0) = %x \n", READ_MEM16 (RpAddress+PCI_BRIDGE_CNTL)));
        }
     }
     
     // if enable PCI SERR and PERR
     if((READ_MEM16(RpAddress + PCI_CMD) & (BIT6 | BIT8)) == (BIT6 | BIT8))
     {
         PciExpressDeviceInitialize(IsSbRp, RpAddress, SetupData, PchSetup, BootScript);

         // Clear Error status
         ClearPciErrorsInDevice( RpBus, RpDevice, RpFunction, BootScript );

         CapPtr = GetPciCapability(PCI_CAP_ID_PCIEXP, RpBus, RpDevice, RpFunction);

         if (CapPtr != 0) {
             // Enable the error bits of Device Control
             if (SetupData->RtCorrectedEnable)
                 SET_MEM8_S3(BootScript, RpAddress + CapPtr + CAP_DCTL, BIT0);
             if (SetupData->RtUnCorrectedEnable)
                 SET_MEM8_S3(BootScript, RpAddress + CapPtr + CAP_DCTL, BIT1);
             if (SetupData->RtFatalErrorEnable)
                 SET_MEM8_S3(BootScript, RpAddress + CapPtr + CAP_DCTL, BIT2);

             // Enable the error bits of Root Control
             if (SetupData->RtCorrectedEnable)
                 SET_MEM8_S3(BootScript, RpAddress + CapPtr + CAP_RCTL, BIT0);
             if (SetupData->RtUnCorrectedEnable)
                 SET_MEM8_S3(BootScript, RpAddress + CapPtr + CAP_RCTL, BIT1);
             if (SetupData->RtFatalErrorEnable)
                 SET_MEM8_S3(BootScript, RpAddress + CapPtr + CAP_RCTL, BIT2);
          }
     }
    DEBUG((DEBUG_INFO, "Root Bridge : [B%X|D%X|F%X] - End\n", RpBus, RpDevice, RpFunction));
    return EFI_SUCCESS;
}
