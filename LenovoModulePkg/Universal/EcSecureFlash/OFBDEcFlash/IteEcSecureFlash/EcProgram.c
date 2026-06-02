#include <Efi.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <token.h>
#include "AmiCspLib.h"
#include "build\OfbdFuncInc.h"
#include <Protocol\EcSecureFlashProtocol.h>


#define UPDATE_SIZE		    0x02

unsigned short gGP23_Addr;//DataIn
unsigned short gGP50_Addr;//DataOut
unsigned short gGP22_Addr;//Clock

unsigned char SPICmd[4],SPIData[256],SPIFlashBuf[256];

UINT8 SPIDeviceID[4];
UINT8 Old_SSTDeviceID;
UINT8 Old_DeviceID;
UINT16 counter;
UINT16 counter2;
UINT8 *str1 = NULL,*str2 = NULL;

//extern void decode(unsigned int baddr,unsigned char val);
//extern void Embedded_Controller_Set_Ram_Byte(int addr, int data);
//extern int Embedded_Controller_Get_Ram_Byte(int addr);

//extern void vSPI_Flash_Read(unsigned char BA,unsigned char A1);
//extern void send_KB_cmd (unsigned char KBCmd);
//extern unsigned char  Read_EC_data(void);
//------------------------------------------------------------------------------------------------

CHAR8   *ErrorMessages[] = {
        "Error: ITE EC Is Not Found !",
};

void delay(UINTN dCount)	//ms
{
  CountTime(dCount*1000, PM_BASE_ADDRESS);
}

void SIOWrite(unsigned char Index, unsigned char Data)
{
  IoWrite8(CONFIG_INDEX,Index);
  IoWrite8(CONFIG_DATA,Data);	
}

unsigned char SIORead(unsigned char Index)
{
  IoWrite8(CONFIG_INDEX,Index);
  return IoRead8(CONFIG_DATA);
}

void SwitchTheECCodeFetching(unsigned char Mode)//Mode0:Disable ; Mode1:Enable
{
  unsigned char Data;

  SioConfigMode(TRUE);

  Data=SIORead(0x2c);
  if(Mode==0) Data=Data&0xf7;
  if(Mode==1) Data=Data|0x08;
  SIOWrite(0x2c,Data);
  
  SioConfigMode(FALSE);
}

void CENControl(unsigned char Mode)//Mode0:Low ; Mode1:High
{
  unsigned char Data;

  SioConfigMode(TRUE);

  Data=SIORead(0x2a);
  if(Mode==1) Data=Data&0xdf;
  if(Mode==0) Data=Data|0x20;
  SIOWrite(0x2a,Data);

  SioConfigMode(FALSE);
}

void SCIDisable(void)
{
  unsigned char Data;

  //GP15
  //LDN 0x07
  SIOWrite(0x07,0x07);
  //GPIO
  Data=SIORead(0xc0);
  Data=Data|0x20;
  SIOWrite(0xc0,Data);
  //Set GP Out/In
  Data=SIORead(0xc8);
  Data=Data&0xdf;
  SIOWrite(0xc8,Data);
  //GPIO Select
  Data=SIORead(0x25);
  Data=Data|0x20;
  SIOWrite(0x25,Data);

  //GP16
  //LDN 0x07
  SIOWrite(0x07,0x07);
  //GPIO
  Data=SIORead(0xc0);
  Data=Data|0x40;
  SIOWrite(0xc0,Data);
  //Set GP Out/In
  Data=SIORead(0xc8);
  Data=Data&0xbf;
  SIOWrite(0xc8,Data);
  //GPIO Select
  Data=SIORead(0x25);
  Data=Data|0x40;
  SIOWrite(0x25,Data);

  //GP41
  //LDN 0x07
  SIOWrite(0x07,0x07);
  //GPIO
  Data=SIORead(0xc3);
  Data=Data|0x02;
  SIOWrite(0xc3,Data);
  //Set GP Out/In
  Data=SIORead(0xcb);
  Data=Data&0xfd;
  SIOWrite(0xcb,Data);
  //GPIO Select
  Data=SIORead(0x28);
  Data=Data|0x02;
  SIOWrite(0x28,Data);
}

void InitDataInPin(unsigned char Mode)//Mode0:In ; Mode1:Out ; Mode2:Func
{
  unsigned char Data;
  unsigned short Address=0;

  SioConfigMode(TRUE);

  //LDN 0x07
  SIOWrite(0x07,0x07);
  //GPIO
  Data=SIORead(0xc1);
  Data=Data|0x08;
  SIOWrite(0xc1,Data);
  //Set GP Out/In
  Data=SIORead(0xc9);
  if(Mode==0) Data=Data&0xf7;
  if(Mode==1) Data=Data|0x08;
  SIOWrite(0xc9,Data);
  //GPIO Select
  Data=SIORead(0x26);
  Data=Data|0x08;
  if(Mode==2) Data=Data&0xf7;
  SIOWrite(0x26,Data);
  
  //Get GPIO Base Address
  Data=SIORead(0x62);
  Address=Data*256;
  Data=SIORead(0x63);
  Address=Address+Data;
  gGP23_Addr=Address;

  SioConfigMode(FALSE);
}

void DataInContrl(unsigned char Mode)//Mode0:Low ; Mode1:High
{
  unsigned char Data;

  Data=IoRead8(gGP23_Addr+1);
  if(Mode==0) Data=Data&0xf7;
  if(Mode==1) Data=Data|0x08;
  IoWrite8(gGP23_Addr+1,Data);
}

unsigned char DataInRead(void)
{
  unsigned char Data;

  Data=IoRead8(gGP23_Addr+1);
  Data=Data>>3;
  Data=Data&0x01;

  return Data;
}

void InitDataOutPin(unsigned char Mode)//Mode0:In ; Mode1:Out ; Mode2:Func
{
  unsigned char Data;
  unsigned short Address=0;

  SioConfigMode(TRUE);

  //LDN 0x07
  SIOWrite(0x07,0x07);
  //GPIO
  Data=SIORead(0xc4);
  Data=Data|0x01;
  SIOWrite(0xc4,Data);
  //Set GP Out/In
  Data=SIORead(0xcc);
  if(Mode==0) Data=Data&0xfe;
  if(Mode==1) Data=Data|0x01;
  SIOWrite(0xcc,Data);
  //GPIO Select
  Data=SIORead(0x29);
  Data=Data|0x01;
  if(Mode==2) Data=Data&0xfe;
  SIOWrite(0x29,Data);
  
  //Get GPIO Base Address
  Data=SIORead(0x62);
  Address=Data*256;
  Data=SIORead(0x63);
  Address=Address+Data;
  gGP50_Addr=Address;

  SioConfigMode(FALSE);
}

void DataOutContrl(unsigned char Mode)//Mode0:Low ; Mode1:High
{
  unsigned char Data;

  Data=IoRead8(gGP50_Addr+4);
  if(Mode==0) Data=Data&0xfe;
  if(Mode==1) Data=Data|0x01;
  IoWrite8(gGP50_Addr+4,Data);
}

unsigned char DataOutRead(void)
{
  unsigned char Data;

  Data=IoRead8(gGP50_Addr+4);
  Data=Data&0x01;

  return Data;
}
//
void InitClockPin(unsigned char Mode)//Mode0:In ; Mode1:Out ; Mode2:Func
{
  unsigned char Data;
  unsigned short Address=0;

  SioConfigMode(TRUE);

  //LDN 0x07
  SIOWrite(0x07,0x07);
  //GPIO
  Data=SIORead(0xc1);
  Data=Data|0x04;
  SIOWrite(0xc1,Data);
  //Set GP Out/In
  Data=SIORead(0xc9);
  if(Mode==0) Data=Data&0xfb;
  if(Mode==1) Data=Data|0x04;
  SIOWrite(0xc9,Data);
  //GPIO Select
  Data=SIORead(0x26);
  Data=Data|0x04;
  if(Mode==2) Data=Data&0xfb;
  SIOWrite(0x26,Data);
  
  //Get GPIO Base Address
  Data=SIORead(0x62);
  Address=Data*256;
  Data=SIORead(0x63);
  Address=Address+Data;
  gGP22_Addr=Address;

  SioConfigMode(FALSE);
}

void Clocktrl(unsigned char Mode)//Mode0:Low ; Mode1:High
{
  unsigned char Data;

  Data=IoRead8(gGP22_Addr+1);
  if(Mode==0) Data=Data&0xfb;
  if(Mode==1) Data=Data|0x04;
  IoWrite8(gGP22_Addr+1,Data);
}

unsigned char ClockRead(void)
{
  unsigned char Data;

  Data=IoRead8(gGP22_Addr+1);
  Data=Data>>2;
  Data=Data&0x01;

  return Data;
}
//---------------------------------------------------------------------------
void SPIWait(unsigned int Times)
{
    //_nop_();
    unsigned int i;
    for(i=0; i<Times; i++)
    IoWrite8(0xeb, 0xeb);
}
//--------------------------------------------------------------------

void SPIInit(void)
{
  CENControl(1);
  InitClockPin(1);
  Clocktrl(1);
  InitDataOutPin(1);
  DataOutContrl(1);
  InitDataInPin(1);
  DataInContrl(1);

	InitDataOutPin(0);
}
//--------------------------------------------------------------------

void SPIStart()
{
	Clocktrl(0); //Mode0

	DataInContrl(0);
	CENControl(0);
}
//--------------------------------------------------------------------

void SPIStop()
{
	CENControl(1);

	//Clocktrl(0); //Mode0
}

//--------------------------------------------------------------------

unsigned char SPISendByte(unsigned char ByteData)
{
	unsigned char i;
	
	for (i = 0; i < 8; i++)
	{
		DataInContrl(ByteData >>7);
		Clocktrl(1);
		Clocktrl(0);
		ByteData <<= 1;
	}
	DataInContrl(0);

	// ALWAYS return TRUE
	return 1;
}

void SPISend( unsigned char *buf, unsigned int Length )
{
  unsigned int i;

  for ( i = 0; i < Length; i++ )
  {
	  SPISendByte(*buf);
	  buf++;
  }
}
//--------------------------------------------------------------------

unsigned char  SPIReceiveByte()
{
	unsigned char  i;
	unsigned char  ByteData = 0;

	for (i = 0; i < 8; i++)
	{
		ByteData <<= 1;
		if(DataOutRead()!=0)
		{
		  ByteData |= 0x01;
		}
		Clocktrl(1);
		Clocktrl(0);
	}
		
	return ByteData;
}

void SPIReceive( unsigned char *buf, unsigned int Length )
{
  unsigned int i;

  for ( i = 0; i < Length; i++ )
  {
	  *buf = SPIReceiveByte();
	  buf++;
  }
}
//---------------------------------------------------------------------------

void SPI_Flash_ReadID(void)
{
  //Read JEDEC ID
  SPIStart();
  SPICmd[0] = 0x9f;
  SPISend( SPICmd, 1 );
  SPIReceive( SPIData, 3 );
  SPIStop();

  LEM_DEBUG (( DEBUG_VERBOSE, "FlashID: %x %x %x\n",SPIData[0],SPIData[1],SPIData[2]));
}
//---------------------------------------------------------------------------

void SPI_Flash_Read(unsigned char BA,unsigned char A1)
{
  //Fast Read 256 Bytes
  SPIStart();
  SPICmd[0] = 0x0B;
  SPICmd[1] = BA;
  SPICmd[2] = A1;
  SPICmd[3] = 0;
  SPISend( SPICmd, 4 );
  SPIReceive( SPIData, 1 ); //dummy
  SPIReceive( SPIData, 256 );
  SPIStop(); 

	memcpy(SPIFlashBuf,SPIData,256);
}
//---------------------------------------------------------------------------

void SPI_Flash_ChipErase(void)
{
  unsigned int i=0;

  //Check Ready
  while ( 1 )
  {
    SPIStart();
    SPICmd[0] = 0x05;
    SPISend( SPICmd, 1 );
    SPIReceive( SPIData, 1 );
    SPIStop();
	  if ( (SPIData[0] & 0x01) == 0x00 )	 break;
  }

  //Set Write Enable
  SPIStart();
  SPICmd[0] = 0x06;
  SPISend( SPICmd, 1 );
  SPIStop();

  //Check Ready & Write Enable
  while ( 1 )
  {
	  SPIStart();
	  SPICmd[0] = 0x05;
	  SPISend( SPICmd, 1 );
	  SPIReceive( SPIData, 1 );
	  SPIStop(); 
	  if ( (SPIData[0] & 0x03) == 0x02 )	 break;
  }

  //ChipErase
  SPIStart();
  SPICmd[0] = 0xc7;
  SPISend( SPICmd, 1 );
  SPIStop();

  //Check Ready
  while ( 1 )
  {
    SPIStart();
	  SPICmd[0] = 0x05;
	  SPISend( SPICmd, 1 );
	  SPIReceive( SPIData, 1 );
    SPIStop();
	  if ( (SPIData[0] & 0x01) == 0x00 )	 break;
	  
	  if(i++%128==0){
 		delay(1);//delay(100);
 		LEM_DEBUG (( DEBUG_VERBOSE, "."));
	  }
  }

  //Set Write Disable
  SPIStart();
  SPICmd[0] = 0x04;
  SPISend( SPICmd, 1 );
  SPIStop(); 

  //Check Ready & Write Disable
  while ( 1 )
  {
	  SPIStart();
	  SPICmd[0] = 0x05;
	  SPISend( SPICmd, 1 );
	  SPIReceive( SPIData, 1 );
	  SPIStop();
	  if ( (SPIData[0] & 0x03) == 0x00 )	 break;
  }
}
//---------------------------------------------------------------------------

void SPI_Flash_PageWrite(unsigned char BA, unsigned char A1)
{
    //Set Write Enable
    SPIStart();
    SPICmd[0] = 0x06;
    SPISend( SPICmd, 1 );
    SPIStop();

    //Check Ready & Write Enable
    while ( 1 )
    {
	    SPIStart();
	    SPICmd[0] = 0x05;
	    SPISend( SPICmd, 1 );
	    SPIReceive( SPIData, 1 );
	    SPIStop();

	    if ( (SPIData[0] & 0x03) == 0x02 )	 break;
    }

    //Page Program
    memcpy(SPIData,SPIFlashBuf,256);
    SPIStart();
    SPICmd[0] = 02;
    SPICmd[1] = BA;
    SPICmd[2] = A1;
    SPICmd[3] = 0;
    SPISend( SPICmd, 4 );
    SPISend( SPIData, 256 );
    SPIStop();

    //Check Ready
    while ( 1 )
    {
	    SPIStart();
	    SPICmd[0] = 0x05;
	    SPISend( SPICmd, 1 );
	    SPIReceive( SPIData, 1 );
	    SPIStop();

	    if ( (SPIData[0] & 0x01) == 0x00 )	 break;
    }

    //Set Write Disable
    SPIStart();
    SPICmd[0] = 0x04;
    SPISend( SPICmd, 1 );
    SPIStop();
  
    //Check Ready & Write Disable
    while ( 1 )
    {
	    SPIStart();
	    SPICmd[0] = 0x05;
	    SPISend( SPICmd, 1 );
	    SPIReceive( SPIData, 1 );
	    SPIStop();

	    if ( (SPIData[0] & 0x03) == 0x00 )	 break;
    }
}

/////////////
void vSPIWriteEnable(void)
{
	vWaitSPIFree();

	vEnterFollowMode();
	vSendSPICommand(SPICmd_WREN);

	if(SPIDeviceID[0]==SSTID)
	{
		vEnterFollowMode();
		vSendSPICommand(SPICmd_EWSR);
	}

	vEnterFollowMode();
	vSendSPICommand(SPICmd_ReadStatus);
	while(1)
	{
		if((BReadByteFromSPI()&0x03)==0x02)
		{
			break;
		} 
	}	
	vExitFollowMode();
}

void vSPIBlockErase04KByte(UINT8 addr2,UINT8 addr1,UINT8 addr0)
{
	vSPIWriteEnable();
	vEnterFollowMode();
	vSendSPICommand(SPICmd_04KByteSE);
	vSendSPIByte(addr2);
	vSendSPIByte(addr1);
	vSendSPIByte(addr0);
	vExitFollowMode();
	vWaitSPIFree();
}

void vSPIBlockErase56KByte(UINT8 addr2,UINT8 addr1,UINT8 addr0)
{
    UINT8 i;

	for(i=0;i<14;i++) {
		vSPIBlockErase04KByte(addr2,addr1+(i<<4),addr0);
	}

	LEM_DEBUG (( DEBUG_VERBOSE, "\n\r          Eraseing...      : \n"));
	for(counter=0x00;counter<22;counter++)
	{
	    LEM_DEBUG (( DEBUG_VERBOSE, "%c ",0xDB));
	}
	LEM_DEBUG (( DEBUG_VERBOSE, " -- Erase OK. \n"));
	
}

UINT8 vSPIVerifyErase56KByte(UINT8 addr2,UINT8 addr1,UINT8 addr0)
{
	vSPIWriteDisable();
	
	vWaitSPIFree();
	vEnterFollowMode();
	vSendSPICommand(SPICmd_HighSpeedRead);
	vSendSPIByte(addr2);
	vSendSPIByte(addr1);
	vSendSPIByte(addr0);
	vSendSPIByte(0x00);		// fast read dummy byte


	LEM_DEBUG (( DEBUG_VERBOSE, "\n\r          Erase Verify...  : \n"));

	for(counter=0x0000;counter<0xE000;counter++) {
		if(BReadByteFromSPI()!=0xFF) {
					vWaitSPIFree();
					LEM_DEBUG (( DEBUG_VERBOSE, " --Erase Verify Fail. \n")); 
					return(0);
		}		
	}

	for(counter=0x00;counter<22;counter++)
	{
	    LEM_DEBUG (( DEBUG_VERBOSE, "%c ",0xDB));
	}

	vWaitSPIFree();

	LEM_DEBUG (( DEBUG_VERBOSE, " -- Verify OK. ")); 
	return(1);
}

void ByteProgramNByte(UINT8 addr2,UINT8 addr1,UINT8 addr0,UINT8 buffer[],UINT16 length)
{
	UINT16 page_count= length >> 8;

	LEM_DEBUG (( DEBUG_VERBOSE, "\n\r          Programing...    : \n"));

	for(counter2=0x0000;counter2<page_count;counter2 ++) {
		vSPIWriteEnable();
		vEnterFollowMode();
		vSendSPICommand(SPICmd_BYTEProgram);
		vSendSPIByte(addr2);
		vSendSPIByte(addr1+counter2);
		vSendSPIByte(addr0);
		for(counter=0x0000;counter<0x100;counter++) {
			vSendSPIByte(buffer[counter+(counter2<<8)]);
		}	
		vWaitSPIFree();
	}
	
	vSPIWriteDisable();
	
	for(counter=0x00;counter<22;counter++)
	{
	    LEM_DEBUG (( DEBUG_VERBOSE, "%c ",0xDB));
	}	
	LEM_DEBUG (( DEBUG_VERBOSE, " -- Programing OK. \n")); 
}

UINT8 vSPIVerify56KByte(UINT8 addr2,UINT8 addr1,UINT8 addr0)
{
	//UINT8 counter2;
	//UINT16 counter;
	//UINT8 temp;

	vSPIWriteDisable();
	
	vWaitSPIFree();
	vEnterFollowMode();
	vSendSPICommand(SPICmd_HighSpeedRead);
	vSendSPIByte(addr2);
	vSendSPIByte(addr1);
	vSendSPIByte(addr0);
	vSendSPIByte(0x00);		// fast read dummy byte


	LEM_DEBUG (( DEBUG_VERBOSE, "\n\r          Verify...        : \n"));

	for(counter=0x0000;counter<0xE000;counter++) {
		if(str2[counter]!=BReadByteFromSPI()) {
					vWaitSPIFree();
					LEM_DEBUG (( DEBUG_VERBOSE, " -- Verify Fail. \n")); 
					return(0);
		}
	}
	
	vWaitSPIFree();

	for(counter=0x00;counter<22;counter++)
	{
	    LEM_DEBUG (( DEBUG_VERBOSE, "%c ",0xDB));
	}

	LEM_DEBUG (( DEBUG_VERBOSE, " -- Verify OK. \n")); 
	return(1);
}

void vReadSPIDeviceID_CmdAB(void)
{
    UINT8 index;
	vWaitSPIFree();
	
	vEnterFollowMode();
	vSendSPICommand(SPICmd_RDID);
	vSendSPIByte(0x00);
	vSendSPIByte(0x00);
	vSendSPIByte(0x00);
	for(index=0x00;index<4;index++)
	{
		SPIDeviceID[index]=BReadByteFromSPI();
	}
	if(SPIDeviceID[0]==SSTID)
	{
		Old_SSTDeviceID = 1;
		Old_DeviceID = 0;
	}
	else
	{
		Old_SSTDeviceID = 0;
		Old_DeviceID = 1;
	}
	vExitFollowMode();
}

void vReadSPIDeviceID(void)
{
    UINT8 index;
	
	SPIDeviceID[0]=0x00;
	vWaitSPIFree();
	vEnterFollowMode();
	vSendSPICommand(SPICmd_DeviceID);
	for(index=0x00;index<4;index++)
	{
		SPIDeviceID[index]=BReadByteFromSPI();
	}
	if(SPIDeviceID[0]==0x00)
	{
		vReadSPIDeviceID_CmdAB();
	}

	vExitFollowMode();
}

EFI_STATUS UpdateEcFw(UINT8 *EcFwBin, CHAR8 **ErrorMessage)
{
	EFI_STATUS	Status = EFI_SUCCESS;
  	UINT8	*EcFwBinTemp = EcFwBin;

	UINT16 	checksum = 0;
	UINTN	i = 0;

	LEM_DEBUG (( DEBUG_VERBOSE, "UpdateEcFw start... \n"));

	send_EC_cmd(0xDC);
	if(Read_EC_data()!=0x33){
	    *ErrorMessage = ErrorMessages[0];
		return EFI_DEVICE_ERROR;//return 3;
	}
	
	Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, 0x1000, &str1); // 4KB
//	Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, 0xE000, &str2); // 62KB

	//Read 56KB MainCode from 64KB ec bin
	str2 = EcFwBin + 0x2000;

	//Calculate Main Code checksum
	for(i=0;i<0xE000;i++) {
		checksum +=str2[i];
	}

	LEM_DEBUG (( DEBUG_VERBOSE, "DeviceID s \n"));
//	vReadSPIDeviceID();
	LEM_DEBUG (( DEBUG_VERBOSE, "DeviceID e \n"));

	//@@Step 1: Erase Part B & Set 1st byte=0x01
	LEM_DEBUG (( DEBUG_VERBOSE, "\n\rStep1   : Erase Part B and Set 1st Byte=0x01 \n"));
	vSPIBlockErase04KByte(0x01,0x00,0x00);
	str1[0]=0x01;
	for(i=1;i<256;i++) {
		str1[i]=0xFF;
	}

	ByteProgramNByte(0x01,0x00,0x00,str1,0x100);
					
	//@@Step 2: Flash Part A
	// - erase
	LEM_DEBUG (( DEBUG_VERBOSE, "\n\rStep2   : Flash Part A \n"));
	vSPIBlockErase56KByte(0x00,0x20,0x00);
	// - verify erase
	vSPIVerifyErase56KByte(0x00,0x20,0x00);
	// - program
	ByteProgramNByte(0x00,0x20,0x00,str2,0xE000);			
	// - verify program
	vSPIVerify56KByte(0x00,0x20,0x00);
	LEM_DEBUG (( DEBUG_VERBOSE, ".........OK \n"));
					
	//@@Step 3: Erase Part C & Set 1st word = checksum
	LEM_DEBUG (( DEBUG_VERBOSE, "\n\rStep3   : Erase Part C & Set 1st word = checksum \n"));
	vSPIBlockErase04KByte(0x01,0x10,0x00);
	str1[0]=(checksum >> 8) & 0xFF;
	str1[1]=(checksum) & 0xFF;
	//fseek(fi,RSA_EN_TXT_BASE,SEEK_SET);
	//fread(&str1[0x100],1,RSA_EN_TXT_SIZE,fi);					
	ByteProgramNByte(0x01,0x10,0x00,str1,0x200);
	LEM_DEBUG (( DEBUG_VERBOSE, ".........OK\n"));
					
	//@@Step 4: Flash Part D
	// - erase
	LEM_DEBUG (( DEBUG_VERBOSE, "\n\rStep4   : Flash Part D \n"));
	vSPIBlockErase56KByte(0x01,0x20,0x00);
	// - verify erase
	vSPIVerifyErase56KByte(0x01,0x20,0x00);
	// - program
	ByteProgramNByte(0x01,0x20,0x00,str2,0xE000);			
	// - verify program
	vSPIVerify56KByte(0x01,0x20,0x00);
	LEM_DEBUG (( DEBUG_VERBOSE, ".........OK \n"));

	//@@Step 5: Erase Part B & Set 1st byte=0x00
	LEM_DEBUG (( DEBUG_VERBOSE, "\n\rStep5   : Erase Part B and Set 1st Byte=0x00 \n"));
	vSPIBlockErase04KByte(0x01,0x00,0x00);
	str1[0]=0x00;
	for(i=1;i<256;i++) {
		str1[i]=0xFF;
	}					
	ByteProgramNByte(0x01,0x00,0x00,str1,0x100);
	LEM_DEBUG (( DEBUG_VERBOSE, ".........OK \n"));
					
	if(str1) pSmst->SmmFreePool(str1);
	if(str2) pSmst->SmmFreePool(str2);

	send_EC_cmd(0xFE);		// Watch dog reset EC
	send_EC_cmd(0xFC);		// return to dos

	send_KB_cmd(0xAE);

    return EFI_SUCCESS;
}
