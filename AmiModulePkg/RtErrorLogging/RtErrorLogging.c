//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
/** @file RtErrorLogging.c
    RtErrorLogging for DxeSmm Driver.
**/
//---------------------------------------------------------------------------
// Include(s)
//---------------------------------------------------------------------------
#include <Token.h>
#include <Setup.h>
#include <AmiChipsetIoLib.h>
#include <AmiDxeLib.h>
#include <Protocol/SmmBase2.h>
#include <Protocol/SmmSwDispatch2.h>
#include <Protocol/SmmSxDispatch2.h>
#include <Protocol/SmmPowerButtonDispatch2.h>
#include <Protocol/GenericElogProtocol.h>
#include <Protocol/SmbiosElogSupport.h>
#include <SbSmiProtocol.h>
#include <NbSmiProtocol.h>
#include <ChipsetFunctionRef.h> 
#include <RtErrorLoggingLinks.h>
#include <RtErrorLogging.h>
#include <RtErrorLoggingLib.h>
#if WHEA_SUPPORT
#include <Whea/SmmWhea/SmmWhea.h>
#include <Whea/DxeWhea/WheaHest.h>
#endif
#include <Pci.h>
#include <PciE.h>


//---------------------------------------------------------------------------
// Constant, Macro and Type Definition(s)
//---------------------------------------------------------------------------
// Constant Definition(s)
//
// General Info related to SEL Record
//
#define EFI_EVM_REVISION                    0x04
#define EFI_BIOS_ID                         0x18
#define EFI_FORMAT_REV                      0x00
#define EFI_FORMAT_REV1                     0x01
#define EFI_SOFTWARE_ID                     0x01
#define EFI_SENSOR_TYPE_EVENT_CODE_DISCRETE 0x6F

#define EFI_MEMORY_SENSOR_TYPE              0x0C
#define EFI_PROCESSOR_SENSOR_TYPE           0x07
#define SEL_SYSTEM_RECORD                   0x2  

#define EFI_SEL_SYSTEM_RECORD               0x02
#define EFI_SOFTWARE_ID_SELECT              0x01
#define EFI_PLATFORM_VAL_ID                 0x01
#define BIOS_SOFTWARE_ID                    0x00
#define SMI_HANDLER_SOFTWARE_ID             0x10
#define EFI_GENERATOR_ID(SOFTWARE_ID)       ( (SOFTWARE_ID << 1) | (EFI_SOFTWARE_ID_SELECT) )

#define SEL_SENS_TYPE_CRIT_ERR              0x13
#define SEL_SENS_PCI_PERR                   0x04      
#define SEL_SENS_PCI_SERR                   0x05
#define SEL_MEMORY_SENSOR_ECC_CORRECTABLE   0x00
#define SEL_MEMORY_SENSOR_ECC_UNCORRECTABLE 0x01
// Macro Definition(s)

// Type Definition(s)

// Function Prototype(s)

//---------------------------------------------------------------------------
// Variable and External Declaration(s)
//---------------------------------------------------------------------------
// Variable Declaration(s)
static SETUP_DATA  gSetupData = {0};
#if WHEA_SUPPORT
EFI_WHEA_PROTOCOL  *gSmmWheaProtocol = NULL;
#endif
UINT8 mMemoryRank;
// GUID Definition(s)

// Protocol Definition(s)

// External Declaration(s)
extern MEM_ERROR_HANDLER_FUNCTION MEM_ERROR_HANDLER_FUNCTION_LIST EndOfMemErrorHandlerList;
extern ERROR_INIT_FUNCTION        ERROR_INIT_FUNCTION_LIST        EndOfErrorInitList;
extern PCI_ERROR_HANDLER_FUNCTION PCI_ERROR_HANDLER_FUNCTION_LIST EndOfPciErrorHandlerList;

// Function Definition(s)

MEM_ERROR_HANDLER_FUNCTION* MemErrorHandlerList[] = { MEM_ERROR_HANDLER_FUNCTION_LIST NULL };
ERROR_INIT_FUNCTION*        ErrorInitList[]       = { ERROR_INIT_FUNCTION_LIST NULL };
PCI_ERROR_HANDLER_FUNCTION* PciErrorHandlerList[] = { PCI_ERROR_HANDLER_FUNCTION_LIST NULL };
//---------------------------------------------------------------------------
EFI_STATUS
UpdateGenericSelInfo (
  IN OUT  EFI_SEL_RECORD_DATA     *SelRecord
  )
{
  SelRecord->TimeStamp      = 0;
  SelRecord->RecordType     = SEL_SYSTEM_RECORD;
  SelRecord->GeneratorId    = (UINT16)EFI_GENERATOR_ID(SMI_HANDLER_SOFTWARE_ID);
  SelRecord->EvMRevision    = EFI_EVM_REVISION;
  SelRecord->EventDirType   = EFI_SENSOR_TYPE_EVENT_CODE_DISCRETE;
  return EFI_SUCCESS;
}

/**
    Takes in the address to a PCI device and a desired PCI Capability ID.
    Searches the capability list until finding the desired capability and
    returns the offset. If capability could not be found, returns
    PCIE_CAP_ID_NOT_FOUND.

    @param DispatchHandle  - Void
    @retval VOID
**/
#if WHEA_SUPPORT
EFI_STATUS
MemErrorWheaHook (
    IN UINT8    Socket,
    IN UINT8    Channel,
    IN UINT8    Dimm,
    IN UINT8    Type
)
{
    PLATFORM_MEM_ERR_SEC  MemErrData;
    //
    // Log Mem Error to WHEA
    //
    MemErrData.ValidBits  = 0x4088;
    MemErrData.Node       = Socket;
    MemErrData.Device     = Dimm;
    MemErrData.MemErrType = Type;
        
    if (Type == PLATFORM_MEM_ERROR_TYPE_MULTI_BIT_ECC) {
      gSmmWheaProtocol->WheaErrLog ( MEM_UNCORRECTABLE_FATAL, \
                                  ERR_SEVERITY_FATAL, \
                                  &MemErrData);
    } else if (Type == PLATFORM_MEM_ERROR_TYPE_SINGLE_BIT_ECC ) {
      gSmmWheaProtocol->WheaErrLog ( MEM_CORRECTABLE, \
                                  ERR_SEVERITY_CORRECTED, \
                                  &MemErrData);
    }
    return EFI_SUCCESS;
}
#endif

EFI_STATUS
MemErrorGpnvHook (
    IN UINT8    Socket,
    IN UINT8    Channel,
    IN UINT8    Dimm,
    IN UINT8    Type
 )
 {
    EFI_STATUS_CODE_ELOG_INPUT ChipsetLog;

    DEBUG((EFI_D_ERROR,"Socket = %x\n", Socket));
    DEBUG((EFI_D_ERROR,"Channel = %x\n", Channel));
    DEBUG((EFI_D_ERROR,"Dimm = %x\n", Dimm));
    DEBUG((EFI_D_ERROR,"Type = %x\n", Type));
    
    //
    // Log Mem Error to Gpnv
    //    
    ChipsetLog.StatusCodeType = (Type == COR_ERROR_TYPE ?
                          EFI_EVENT_LOG_TYPE_SINGLE_BIT_ECC_MEMORY_ERROR :
                          EFI_EVENT_LOG_TYPE_MULTI_BIT_ECC_MEMORY_ERROR);

    ChipsetLog.RecordType = EFI_EVENT_LOG_TYPE_OEM_GPNV_RUNTIME;
    ChipsetLog.StatusCodeValue = 0xff;
    LogDataSmmLib((UINT8 *)&ChipsetLog, EfiElogRedirSmSMBIOS);  
    

    return EFI_SUCCESS;
}

EFI_STATUS
MemErrorBmcSelHook (
    IN UINT8    Socket,
    IN UINT8    Channel,
    IN UINT8    Dimm,
    IN UINT8    Type
)
{
    EFI_SEL_RECORD_DATA  SelRecord;
    EFI_STATUS           Status;
    UINT8                ErrorType;
    
    DEBUG((EFI_D_ERROR,"\nMemErrorBmcSelHook() Starts.\n"));

    Status = UpdateGenericSelInfo( &SelRecord );
    
    ErrorType = (Type == COR_ERROR_TYPE ?
            SEL_MEMORY_SENSOR_ECC_CORRECTABLE :
            SEL_MEMORY_SENSOR_ECC_UNCORRECTABLE);
        
    SelRecord.SensorType = EFI_MEMORY_SENSOR_TYPE;
    SelRecord.SensorNumber = 0x2;
    SelRecord.OEMEvData1 = 0xA0 | ErrorType;
    SelRecord.OEMEvData2 = mMemoryRank;                             // Fill with Rank#.
    SelRecord.OEMEvData3 = (Socket << 5) | (Channel << 3) | Dimm;   // Fill with Socket#/Channel#/Dimm#.
        
    LogDataSmmLib((UINT8 *)&SelRecord, EfiElogRedirSmIPMI);
    
    DEBUG((EFI_D_ERROR,"MemErrorBmcSelHook() Ends.\n"));
    return EFI_SUCCESS;
}

#if WHEA_SUPPORT
EFI_STATUS
InitWHEA (
    IN BOOLEAN	PreInit)
{
    EFI_STATUS	Status = EFI_SUCCESS;
	    
    Status = pSmst->SmmLocateProtocol ( &gEfiSmmWheaProtocolGuid,\
                                        NULL, \
                                        &gSmmWheaProtocol
                                      );
    return Status;
}
#endif

EFI_STATUS
PcieErrorBmcSelHook (
    IN UINT8    Bus,
    IN UINT8    Dev,
    IN UINT8    Func,
    IN BOOLEAN  IsBridge,
    IN UINT16   SecondaryStatus,
    IN UINT8    PcieOffset,
    IN UINT16   PcieDeviceStatus,
    IN UINT16   AerOffset,
    IN UINT32   UncorrErrStatus,
    IN UINT32   CorrErrStatus,
    IN UINT32   RootErrStatus
)
{
    UINT16               Data16;
    EFI_SEL_RECORD_DATA  SelRecord;
    EFI_STATUS           Status;
    UINT8                ErrorType;
    
    DEBUG((EFI_D_ERROR,"\nPcieErrorBmcSelHook() Starts.\n"));

    Status = UpdateGenericSelInfo( &SelRecord );
    
    // Determine what sort of error occurred.
    Data16 = *(UINT16*)PCIE_CFG_ADDR( Bus, Dev, Func, PCI_STS );
    Data16 &= (PCI_STS_MSTR_DATA_PERR | PCI_STS_SIG_SERR | PCI_STS_DET_PERR);
    if (Data16){

        // Determine whether PERR or SERR.
        if (Data16 & (PCI_STS_MSTR_DATA_PERR | PCI_STS_DET_PERR))        	
            ErrorType = SEL_SENS_PCI_PERR;
        else
            ErrorType = SEL_SENS_PCI_SERR;
        
        SelRecord.SensorType = SEL_SENS_TYPE_CRIT_ERR;
        SelRecord.SensorNumber = 0x00;
        SelRecord.OEMEvData1 = 0xA0 | ErrorType;    // OEM Data for byte 2, 3.
        SelRecord.OEMEvData2 = Bus;                 // Fill with Bus.
        SelRecord.OEMEvData3 = (Dev << 3) | Func;   // Fill with Dev and Func.
        
        LogDataSmmLib((UINT8 *)&SelRecord, EfiElogRedirSmIPMI);
    }
    
    DEBUG((EFI_D_ERROR,"PcieErrorBmcSelHook() Ends.\n"));
    return EFI_SUCCESS;
}

EFI_STATUS
PcieErrorGpnvHook (
    IN UINT8    Bus,
    IN UINT8    Dev,
    IN UINT8    Func,
    IN BOOLEAN  IsBridge,
    IN UINT16   SecondaryStatus,
    IN UINT8    PcieOffset,
    IN UINT16   PcieDeviceStatus,
    IN UINT16   AerOffset,
    IN UINT32   UncorrErrStatus,
    IN UINT32   CorrErrStatus,
    IN UINT32   RootErrStatus
)
{
    UINT16                      Data16;
    EFI_STATUS_CODE_ELOG_INPUT  ChipsetLog;

    DEBUG((EFI_D_ERROR,"\nPcieErrorGpnvHook() Starts.\n"));
    DEBUG((EFI_D_ERROR,"Bus = %x\n", Bus));
    DEBUG((EFI_D_ERROR,"Dev = %x\n", Dev));
    DEBUG((EFI_D_ERROR,"Func = %x\n", Func));
    DEBUG((EFI_D_ERROR,"IsBridge = %x\n", IsBridge));
    DEBUG((EFI_D_ERROR,"SecondaryStatus = %x\n", SecondaryStatus));
    DEBUG((EFI_D_ERROR,"PcieOffset = %x\n", PcieOffset));
    DEBUG((EFI_D_ERROR,"PcieDeviceStatus = %x\n", PcieDeviceStatus));
    DEBUG((EFI_D_ERROR,"AerOffset = %x\n", AerOffset));
    DEBUG((EFI_D_ERROR,"UncorrErrStatus = %x\n", UncorrErrStatus));
    DEBUG((EFI_D_ERROR,"CorrErrStatus = %x\n", CorrErrStatus));
    DEBUG((EFI_D_ERROR,"RootErrStatus = %x\n", RootErrStatus));
    
    // Determine what sort of error occurred.
    Data16 = *(UINT16*)PCIE_CFG_ADDR( Bus, Dev, Func, PCI_STS );
    Data16 &= (PCI_STS_MSTR_DATA_PERR | PCI_STS_SIG_SERR | PCI_STS_DET_PERR);
    if (Data16){

        // Determine whether PERR or SERR.
        if (Data16 & (PCI_STS_MSTR_DATA_PERR | PCI_STS_DET_PERR))        	
            ChipsetLog.StatusCodeType = EFI_EVENT_LOG_TYPE_PCI_PARITY_ERROR;
        else
            ChipsetLog.StatusCodeType = EFI_EVENT_LOG_TYPE_PCI_SYSTEM_ERROR;

        ChipsetLog.RecordType = 0xe2;
        ChipsetLog.StatusCodeValue = 0xff;
        LogDataSmmLib((UINT8 *)&ChipsetLog, EfiElogRedirSmSMBIOS);
    }
    DEBUG((EFI_D_ERROR,"PcieErrorGpnvHook() Ends.\n"));

    return EFI_SUCCESS;
}

VOID HandlePciErrorInDevice(UINT8 Bus, UINT8 Dev, UINT8 Fun)
{
    PCI_ERROR_RECORD            PciErrorData;
    UINT16                      Data16;
    UINTN                       Index;
    UINT8                       PcieDeviceType;
    UINTN                       PcieAerAddress;    
        
    // Initialize PciErrorData
    MemSet((VOID*)&PciErrorData, sizeof(PCI_ERROR_RECORD), 0);
    
    PciErrorData.BusNum  = Bus;
    PciErrorData.DevNum  = Dev;
    PciErrorData.FuncNum = Fun;
    
    Data16 = READ_PCI16(Bus, Dev, Fun, PCI_SCC);
    if (Data16 == PCI_BRIDGE_CLASS_CODE)
      PciErrorData.IsBridge = TRUE;
    else
      PciErrorData.IsBridge = FALSE;
    
    PciErrorData.PcieCapOffset = GetPciCapability ( 
                                    PCI_CAP_ID_PCIEXP, 
                                    Bus, 
                                    Dev, 
                                    Fun
                                    );

    if (PciErrorData.PcieCapOffset) {
        PciErrorData.AerOffset = GetPcieExCapability ( 
                                    PCIE_CAP_ID_AER, 
                                    Bus, 
                                    Dev, 
                                    Fun
                                    );
    }
    
    if (PciErrorData.IsBridge) {
        PciErrorData.SecondaryStatus = READ_PCI16( 
                                            Bus, 
                                            Dev, 
                                            Fun,
                                            PCI_SECSTATUS 
                                            );
    }
    
    if (PciErrorData.PcieCapOffset) {

        // Populate PCIe Device Status.
        PciErrorData.PcieDeviceStatus = READ_PCI16 ( 
                                            Bus, 
                                            Dev, 
                                            Fun,
                                            PciErrorData.PcieCapOffset + PCIE_DEV_STA_OFFSET 
                                            );
    }

    if((PciErrorData.PcieDeviceStatus & (PCIE_DEVSTS_CORRERR | PCIE_DEVSTS_NERR | PCIE_DEVSTS_FERR)) && PciErrorData.AerOffset){
        // Populate AER information.
	    PcieAerAddress = CSP_PCIE_CFG_ADDRESS (Bus, Dev, Fun, PciErrorData.AerOffset);
        PciErrorData.UncorrErrStatus = READ_MEM32 ( PcieAerAddress + PCIE_AER_UNCERRSTS_OFFSET );
        PciErrorData.UncorrErrStatus &= ~( READ_MEM32 ( PcieAerAddress + PCIE_AER_UNCERRMSK_OFFSET ));
            
        PciErrorData.CorrErrStatus = READ_MEM32 ( PcieAerAddress + PCIE_AER_CORERRSTS_OFFSET );
        PciErrorData.CorrErrStatus &= ~( READ_MEM32 ( PcieAerAddress + PCIE_AER_CORERRMSK_OFFSET ));
        // Check device type.
        PcieDeviceType = READ_PCI8( 
                            Bus, 
                            Dev, 
                            Fun, 
                            PciErrorData.PcieCapOffset + PCIE_CAP_OFFSET
                            );
        PcieDeviceType = (PcieDeviceType >> 4) & 0x0F;
        switch( PcieDeviceType )
        {
            case PCIE_TYPE_ROOTPORT:  // Root Port of PCI Express Root Complex
            case 9:  // Root Complex Integrated Endpoint
            case 10: // Root Complex Event Collector
                PciErrorData.RootErrStatus = READ_MEM32 ( PcieAerAddress + PCIE_AER_RPERRSTS_OFFSET );
                break;
            default: // PCIe endpoint
                PciErrorData.RootErrStatus = 0;
                break;
        }            
    }
    
    //
    // Elink PciErrorHandlerList for OEM use
    //
    for (Index = 0; PciErrorHandlerList[Index]; Index++) {
        PciErrorHandlerList[Index] (
            PciErrorData.BusNum,
            PciErrorData.DevNum,
            PciErrorData.FuncNum,
            PciErrorData.IsBridge,
            PciErrorData.SecondaryStatus,
            PciErrorData.PcieCapOffset,
            PciErrorData.PcieDeviceStatus,
            PciErrorData.AerOffset,
            PciErrorData.UncorrErrStatus,
            PciErrorData.CorrErrStatus,
            PciErrorData.RootErrStatus
        );
    }
}

VOID
LocateErrorBehindBridge (
  IN UINT8  Bus,
  IN UINT8  Device,
  IN UINT8  Function )
{
  UINT8   SecBus, SubBus;
  UINT8   DevNum, FuncNum;
  UINT16  Data16;
      
  // Get the secondary and subordinate bus numbers.
  SecBus = *(UINT8*)PCIE_CFG_ADDR( Bus, Device, Function, PCI_SBUS );
  SubBus = *(UINT8*)PCIE_CFG_ADDR( Bus, Device, Function, PCI_SUBUS );

  // Iterate through all devices Behind Bridges, handling each in turn.
  if (SecBus && SubBus) {
//    for (Bus = SecBus; Bus <= SubBus; Bus++) {
    for (Bus = SubBus; Bus >= SecBus; Bus--) {
      for (DevNum = 0x00; DevNum < MAX_PCI_DEVICE; DevNum++) {
        for (FuncNum = 0x00; FuncNum < MAX_PCI_FUNCTION; FuncNum++) {
          // If the device doesn't exist, skip it.
          Data16 = *(UINT16 *)PCIE_CFG_ADDR( Bus, DevNum, FuncNum, PCI_VID );
          if (Data16 == 0xFFFF) continue;
            HandlePciErrorInDevice( Bus, DevNum, FuncNum );
            // Clear any status bits that have become set.
            ClearPciErrorsInDevice( Bus, DevNum, FuncNum, NULL );
          }
        }
      }
    }
  return;
}

VOID InitMemErrorData(MEMORY_ERROR_RECORD *pMemErrorData, NB_ERROR_INFO NbErrorInfo)
{
    if(pMemErrorData == NULL)
        return;
    // Initialize MemErrorData
    
    // Socket
    pMemErrorData->Socket = 1;    // always report 1
    
    // Channel
    if(NbErrorInfo.EccErrorInfo.Ch0EccErrLog0 || NbErrorInfo.EccErrorInfo.Ch0EccErrLog1) {
        // Channel
        pMemErrorData->Channel = 0;
        // Rank
        mMemoryRank = (UINT8)((NbErrorInfo.EccErrorInfo.Ch0EccErrLog1 >> 27) & 0x03);
    }
        
    if(NbErrorInfo.EccErrorInfo.Ch1EccErrLog0 || NbErrorInfo.EccErrorInfo.Ch1EccErrLog1) {
        // Channel
        pMemErrorData->Channel = 1;    
        // Rank
	    mMemoryRank = (UINT8)((NbErrorInfo.EccErrorInfo.Ch1EccErrLog1 >> 27) & 0x03);
    }
    
    // Dimm
    pMemErrorData->Dimm = NbErrorInfo.EccErrorInfo.EccErrDimmNum % 2;
    
    // Type
    if(NbErrorInfo.EccErrorInfo.Correctable == 1)
        pMemErrorData->Type = COR_ERROR_TYPE;
    if(NbErrorInfo.EccErrorInfo.UnCorrectable == 1)
        pMemErrorData->Type = UNCOR_ERROR_TYPE; 
}

EFI_STATUS NbErrorLoggingHandler (
    IN EFI_HANDLE  DispatchHandle,
    IN NB_ERROR_INFO NbErrorInfo )
{
    UINTN                       Index;
    MEMORY_ERROR_RECORD         MemErrorData;

    if (NbErrorInfo.ErrorType == NbEccError) {
      MemSet((VOID*)&MemErrorData, sizeof(MEMORY_ERROR_RECORD), 0);
      InitMemErrorData(&MemErrorData, NbErrorInfo);
      for(Index = 0; MemErrorHandlerList[Index]; Index++){
          MemErrorHandlerList[Index] (
              MemErrorData.Socket,
              MemErrorData.Channel,
              MemErrorData.Dimm,
              MemErrorData.Type
          );
      }
    }
    if (( NbErrorInfo.PcieErrorInfo.ParityError ) || \
        ( NbErrorInfo.PcieErrorInfo.SystemError ))
    {
      // Log errors behind root port.
      LocateErrorBehindBridge ( NbErrorInfo.PcieErrorInfo.Bus, \
                                NbErrorInfo.PcieErrorInfo.Dev, \
                                NbErrorInfo.PcieErrorInfo.Fun
		              );
      // Log error of root port.
      HandlePciErrorInDevice ( NbErrorInfo.PcieErrorInfo.Bus, \
                               NbErrorInfo.PcieErrorInfo.Dev, \
                               NbErrorInfo.PcieErrorInfo.Fun
		             );
    }

    return EFI_SUCCESS;
}

EFI_STATUS SbErrorLoggingHandler (
    IN EFI_HANDLE  DispatchHandle,
    IN SB_PCIE_ERR SbPcieErrorInfo )
{
    if ((SbPcieErrorInfo.ParityError) || \
        (SbPcieErrorInfo.SystemError))
    {
      // Log errors behind root port.
      LocateErrorBehindBridge( SbPcieErrorInfo.Bus, \
                               SbPcieErrorInfo.Dev, \
                               SbPcieErrorInfo.Fun
                              );
      // Log error of root port.
      HandlePciErrorInDevice( SbPcieErrorInfo.Bus, \
                              SbPcieErrorInfo.Dev, \
                              SbPcieErrorInfo.Fun
                             );
    }
	    
    return EFI_SUCCESS;
}

/**
    Installs CRB SMM Child Dispatcher Handler.

    @param ImageHandle - Image handle
        *SystemTable - Pointer to the system table

        EFI_STATUS
    @retval EFI_NOT_FOUND The SMM Base protocol is not found.
    @retval EFI_SUCCESS Installs CRB SMM Child Dispatcher Handler
        successfully.
**/

EFI_STATUS InSmmFunction (
    IN EFI_HANDLE           ImageHandle,
    IN EFI_SYSTEM_TABLE     *SystemTable )
{
    EFI_STATUS                              Status;
    EFI_HANDLE                              Handle;
    EFI_NB_ERROR_LOG_DISPATCH_PROTOCOL      *NbErrorLog;
    EFI_SB_PCIE_ERROR_LOG_DISPATCH_PROTOCOL *SbErrorLog; 
    UINTN                                   Index;
    
    Status = InitAmiSmmLib (ImageHandle, SystemTable);
    if (EFI_ERROR(Status)) return Status;    
    
    for(Index = 0; ErrorInitList[Index]; Index++) {
      ErrorInitList[Index] (FALSE);
    }

    Status = pSmst->SmmLocateProtocol (&gNbErrorLogDispatchProtocolGuid, NULL, &NbErrorLog);
    if (!EFI_ERROR(Status)) {
      Status = NbErrorLog->Register ( NbErrorLog, \
                                      NbErrorLoggingHandler,\
                                      &Handle );  
    }

    Status = pSmst->SmmLocateProtocol (&gSbPcieErrorLogDispatchProtocolGuid, NULL, &SbErrorLog);
    if (!EFI_ERROR(Status)) {
      Status = SbErrorLog->Register ( SbErrorLog, \
                                      SbErrorLoggingHandler,\
                                      &Handle );
    }	    
    
    // clear bit 7 of port 70h to make sure NMI_EN is enabled.
    IoWrite8(0x70,IoRead8(0x74));
    return EFI_SUCCESS;
}


/**
    Installs CRB SMM Child Dispatcher Handler.

    @param ImageHandle - Image handle
    @param *SystemTable - Pointer to the system table


    @retval EFI_NOT_FOUND The SMM Base protocol is not found.
    @retval EFI_SUCCESS Installs CRB SMM Child Dispatcher Handler
        successfully.
**/

EFI_STATUS InitializeRtErrorLoggingSmm (
    IN EFI_HANDLE           ImageHandle,
    IN EFI_SYSTEM_TABLE     *SystemTable )
{
    EFI_STATUS              Status;
    EFI_GUID                SetupGuid = SETUP_GUID;
    UINTN                   Size = sizeof(SETUP_DATA);
    
    InitAmiLib(ImageHandle, SystemTable);
    
    Status = pRS->GetVariable ( L"Setup", \
                                &SetupGuid, \
                                NULL,\
                                &Size, \
                                &gSetupData );
    
    if (gSetupData.RtSystemEnable == 0)
    {
	TRACE((-1,"RtSystemEnable is Disable,so RtErrorlogging is not supported.\n"));
        return EFI_UNSUPPORTED;
    }
    
    return InitSmmHandler(ImageHandle, SystemTable, InSmmFunction, NULL);
}
