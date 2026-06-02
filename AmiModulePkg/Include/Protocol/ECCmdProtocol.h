#include <Protocol/AMIPostMgr.h>

#if defined(SMDBG_SUPPORT_LIB) && SMDBG_SUPPORT_LIB
  #define ECFW_PEI_TRACE(Arguments) SMDbgTrace Arguments
#else
  #define ECFW_PEI_TRACE
#endif

#if defined(SMDBG_SUPPORT_LIB) && SMDBG_SUPPORT_LIB
  #define ECFW_TRACE(Arguments) SMDbgTrace Arguments
#else
  #define ECFW_TRACE
#endif

/*/// For Reference ///
#pragma pack(push, 1)

typedef union {
  ///
  /// Individual bit fields
  ///
  struct {
    //Bit 0 : Reserved
    UINT32  Reserved0:1;
    //Bit 1 : 0 = Default, 1 = Initiate upgrade
    UINT32  Upgraed:1;
    //Bit 2 : 0 = Disarm WDT, 1 = ARM WDT
    UINT32  Active:1;
    //Bit 4:3
        //00 = Successful completion/NOP 
        //01 = Signature verification failure 
        //10 = Entry/Exit into/from debug mode 
        //11 = Entry/Exit into/from setup mode
    UINT32  Node:2;
    //Bit 6:5 Current BIOS state
        //00 = default state after reset
        //01 = BIOS massage received from PEI
        //10 = BIOS message received from DXE
        //11 = Reserved
    UINT32  State:2;
    //Bit 7 : Reserved
    UINT32  Reserved1:1;
    //Bit 15:8
    //Watchdog Timer Duration in increments of 0.5 seconds.
    //For example, in order to arm the WDT for 30 seconds the value of 0x3C is send on this byte
    UINT32  Timer:8;
    //Bit 23:16
    //Lenovo defined & known exception checkpoint handle
    //0x55: PEI Memory Not installed.
    UINT32  CheckPoint:8;
    //Bit 31:24 Reserved
    UINT32  Reserved2:8;
  } Bits;
  UINT32  Uint32;
} EC_WDT_WRITE_CONFIG_DATA;

typedef union {
  ///
  /// Individual bit fields
  ///
  struct {
    //Bit 0 : Reserved
    UINT32  Reserved0:1;
    //Bit 1 : 0 = Default, 1 = Initiate upgrade
    UINT32  Upgraed:1;
    //Bit 2 : 0 = ARM WDT, 1 = Disarm WDT
    UINT32  Active:1;
    //Bit 4:3
        //00 = Successful completion/NOP 
        //01 = Signature verification failure 
        //10 = Entry/Exit into/from debug mode 
        //11 = Entry/Exit into/from setup mode
    UINT32  Node:2;
    //Bit 6:5 Current BIOS state
        //00 = default state after reset
        //01 = BIOS massage received from PEI
        //10 = BIOS message received from DXE
        //11 = Reserved
    UINT32  State:2;
    //Bit 7 : Reserved
    UINT32  Reserved1:1;
    //Bit 15:8 Reserved
    UINT32  Reserved2:8;
    //Bit 23:16 Reserved
    UINT32  Reserved3:8;
    //Bit 31:24 Reserved
    UINT32  Reserved4:8;
  } Bits;
  UINT32  Uint32;
} EC_WDT_READ_CONFIG_DATA;

#pragma pack(pop)

*/

