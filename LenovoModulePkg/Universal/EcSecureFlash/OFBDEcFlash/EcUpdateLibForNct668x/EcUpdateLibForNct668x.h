#ifndef _NCT_668X_FIRMWARE_UPDATE_LIBRARY_
#define _NCT_668X_FIRMWARE_UPDATE_LIBRARY_

#ifdef __cplusplus
extern "C" {
#endif

#include <Token.h>
#include <Uefi.h>


// Default IO Port
#define IOBASE_FDC	0x3F0
#define IOBASE_LPT	0x278
#define IOBASE_COM1	0x3F8
#define IOBASE_COM2	0x2F8
#define IOBASE_COM3	0x3E0
#define IOBASE_COM4	0x2E0
#define IOBASE_COM5	0x3E8
#define IOBASE_COM6	0x2E8
#define	IOBASE_IR	0x2F8
#define IOBASE_CIR	0x600
#define IOBASE_CIRW	0x610
#define	IOBASE_SPI	0x3F8
#define IOBASE_HM	0x290

//------------------------------------
// Reg Defined for HM, 668
#define CH0     0x00
#define CH1     0x01

#define Page0   0x00
#define Page1   0x01
#define Page2   0x02
#define Page3   0x03
#define Page4   0x04
#define Page5   0x05
#define Page6   0x06
#define Page7   0x07
#define Page8   0x08
#define Page9   0x09
#define PageA   0x0A
#define PageB   0x0B
#define PageC   0x0C
#define PageD   0x0D
#define PageE   0x0E
#define PageF   0x0F
//------------------------------------
// Reg Defined for I2C
#define REG_CMD         0x04
#define REG_CMDLo       0x04
#define REG_CMDHi       0x05
#define REG_STS         0x06
#define REG_STSLo       0x06
#define REG_STSHi       0x07
#define REG_SMBASE      0x20
#define REG_HOSTC       0x40
//------------------------------------

//------------------------------------
// Internal Debug
#if NUVOTON_EC_UPDATE_INTERNAL_DEBUG_SWITCH
#define NCT_DEBUG(Expression)	DebugPrint Expression
#else
#define NCT_DEBUG(Expression)
#endif

typedef enum {
	NCT6681 = 0, 
	NCT6683,
	NCT6685
}WBCHIP;

enum IspEndTypeEnum {
	KeepIspEngine = 0, 
	JumpUserModeCode = 1, 
	ResetMCU = 2
};

struct FWINFO_T
{
    UINT8 CHIP_ID0;
    UINT8 CHIP_ID1;

    UINT8 CUSTOMER_ID0;
    UINT8 CUSTOMER_ID1;

    UINT8 OEM_VER[8];
    UINT8 ROM_VER[4];
    UINT8 PROFILE_VER;

    UINT8 ISP_VER0;
    UINT8 ISP_VER1;
    UINT8 ISP_BUILD_YEAR;
    UINT8 ISP_BUILD_MONTH;
    UINT8 ISP_BUILD_DAY;
    UINT8 ISP_BUILD_SERIALNUM;

    UINT8 FW_VER0;
    UINT8 FW_VER1;
    UINT8 FW_BUILD_YEAR;
    UINT8 FW_BUILD_MONTH;
    UINT8 FW_BUILD_DAY;
    UINT8 FW_BUILD_SERIALNUM;
};


#pragma pack(1) // This should be compatible with EFI_UGA_PIXEL 
typedef struct {    
  UINT8 b;    
  UINT8 g;    
  UINT8 r;    
  UINT8 a;
} BMPIXEL;

typedef struct {    
  UINTN       Width;    
  UINTN       Height;    
  BOOLEAN     HasAlpha;    
  BMPIXEL    *PixelData;
} BMIMAGE;

typedef struct {    
  CHAR8         CharB;    
  CHAR8         CharM;    
  UINT32        bfSize;    
  UINT16        Reserved[2];    
  UINT32        ImageOffset;    
  UINT32        HeaderSize;    
  UINT32        PixelWidth;    
  UINT32        PixelHeight;    
  UINT16        Planes;             // Must be 1    
  UINT16        BitPerPixel;        // 1, 4, 8, or 24    
  UINT32        CompressionType;    
  UINT32        ImageSize;          // Compressed image size in bytes    
  UINT32        XPixelsPerMeter;    
  UINT32        YPixelsPerMeter;    
  UINT32        NumberOfColors;    
  UINT32        ImportantColors;
} BMP_IMAGE_HEADER; 
#pragma pack()

#pragma pack(1) 
typedef struct {   
	CHAR8   Type[2];   
	UINT32  Size;   
	UINT32  Reserved;   
	UINT32  Offset;   
	UINT32  CoreHeaderSize;   
	UINT32  Width;   
	UINT32  Height;   
	UINT16  Planes;   
	UINT16  BitCount; 
} BITMAP_FILE_HEADER; 
#pragma pack() 

//--------------------------------------------------------
// NCT668x Update Function Prototypes
//--------------------------------------------------------
VOID ReadBuf(UINT8 *pSrc, UINT32 Offset, UINT8 *pDst, UINT16 Length);
VOID ReadUSERSig(
	IN	UINT8 *EcBinBuffer,
	OUT	UINT8 *USERSig);
VOID ReadBACKUPSig(
	IN	UINT8 *EcBinBuffer,
	OUT UINT8 *BACKUPSig);
BOOLEAN EraseSig(UINT8 ucType);
BOOLEAN UpdateSig(UINT8 ucType, UINT8 *Buffer);
BOOLEAN EraseBlock(UINT32 dwStartAddr, UINT32 dwLen, BOOLEAN bCheck);
BOOLEAN Program(IN UINT8 *pEcBinBuffer, IN UINT32 dwStartAddr, IN UINT32 dwLen);
BOOLEAN Verify(IN UINT8 *pEcBinBuffer, IN UINT32 dwStartAddr, IN UINT32 dwLen);
BOOLEAN VerifyEcVersion(
    IN WBCHIP ChipType, 
    IN UINT8 *pEcBinBuffer);
BOOLEAN IsNeccessaryToUpdate(
    IN WBCHIP ChipType, 
    IN UINT8 *pEcBinBuffer);
BOOLEAN Unlock(WBCHIP ChipId);
BOOLEAN Lock(WBCHIP ChipId);

//--------------------------------------------------------
// SIO Function Prototypes
//--------------------------------------------------------
BOOLEAN CheckSIO(
	OUT	WBCHIP *pChip, 
	OUT	UINTN *pIndexReg, 
	OUT UINTN *pDataReg);

BOOLEAN HM_ReadByte(UINT8 Channel, UINT8 Page, UINT8 Index, UINT8 *Data);
BOOLEAN HM_WriteByte(UINT8 Channel, UINT8 Page, UINT8 Index, UINT8 Data);
BOOLEAN LPC_ReadByte(UINT16 uiAddr, UINT8 *Data);
BOOLEAN LPC_WriteByte(UINT16 uiAddr, UINT8 Data);


//--------------------------------------------------------
// ISP Function Prototypes
//--------------------------------------------------------
BOOLEAN InitISP(void);
BOOLEAN EnterIsp(void);
BOOLEAN EndIsp(UINT8 ispEndType);
BOOLEAN	GetFwInfo(WBCHIP Chip, struct FWINFO_T	*FwInfo);
BOOLEAN DisplayChipID(UINT8 *bpVID, UINT8 *bpDID1, UINT8 *bpDID2);
BOOLEAN Command_Exec(void);
BOOLEAN Command_Tx(BOOLEAN bWriteConfigFinish);
BOOLEAN Command_Tx(BOOLEAN bWriteConfigFinish);
BOOLEAN Command_Rx(void);
void SetConfigAddress(BOOLEAN nOdd);
BOOLEAN UpdateData(UINT16 uiAddr, UINT8 ucMask, UINT8 ucValue);
BOOLEAN CheckStatus(void);
BOOLEAN ReadStatusRegister(UINT8 *ucVal);
BOOLEAN WriteStatusRegister(UINT8 bStatus);
BOOLEAN Erase(UINT32 eraseUnit, UINT32 dwStartAddr);
BOOLEAN ReadBlock(UINT32 dwStartAddr, UINT8 *RdBuf, UINT16 uiRWLen);
BOOLEAN WriteBlock(UINT32 dwStartAddr, UINT8 *WrBuf, UINT16 uiRWLen);


//---------------------------------------------------------
// Externs
//---------------------------------------------------------
extern WBCHIP CHIP;

#ifdef __cplusplus
}
#endif

#endif
