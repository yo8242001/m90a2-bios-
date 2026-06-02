#include <OfbdFuncInc.h>
#include <Protocol\EcSecureFlashProtocol.h>


//------------------------------------
// wait EC output buffer full
//------------------------------------
void wait_EC_OBF (void)
{
  	while (!(IoRead8(EC_STATUS_CMD_PORT) & OBF));
}

//------------------------------------
// wait EC input buffer empty
//------------------------------------
void wait_EC_IBE (void)
{
	while (IoRead8(EC_STATUS_CMD_PORT) & IBF);
}

void send_EC_cmd (UINT8 EcCmd)
{
  	//wait_EC_OBE();
  	wait_EC_IBE();
  	IoWrite8(EC_STATUS_CMD_PORT, EcCmd);
  	wait_EC_IBE();
}

//------------------------------------
// send EC data
//------------------------------------
void send_EC_data(UINT8 EcData)
{
  	//wait_EC_OBE();
  	wait_EC_IBE();
  	IoWrite8(EC_DATA_PORT, EcData);
	wait_EC_IBE();
}

unsigned char  Read_EC_data(void)
{
	wait_EC_OBF();
 	return(IoRead8(EC_DATA_PORT));
}

//------------------------------------
// wait KB output buffer full
//------------------------------------
void wait_KB_OBF (void)
{
  	while (!(IoRead8(KB_STATUS_CMD_PORT) & OBF));
}

void wait_KB_OBE (void)
{
  	while (IoRead8(KB_STATUS_CMD_PORT) & OBF)
    IoRead8(KB_DATA_PORT);
}

//------------------------------------
// wait KB input buffer empty
//------------------------------------
void wait_KB_IBE (void)
{
  	while (IoRead8(KB_STATUS_CMD_PORT) & IBF);
}


void send_KB_cmd (UINT8 KBCmd)
{
    wait_KB_OBE();
	wait_KB_IBE();
	IoWrite8(KB_STATUS_CMD_PORT, KBCmd);
  	wait_KB_IBE();
}

//------------------------------------
// send KB data
//------------------------------------
void send_KB_data(UINT8 KBData)
{
  	wait_KB_OBE();
  	wait_KB_IBE();
  	IoWrite8(KB_DATA_PORT, KBData);
  	wait_KB_IBE();
}

UINT8 Read_KB_data(void)
{
	wait_KB_OBF();
 	return(IoRead8(0x62));
}

void vEnterFollowMode(void)
{
	send_EC_cmd(0x01);
}

void vExitFollowMode(void)
{
	send_EC_cmd(0x05);
}

void vSendSPICommand(UINT8 cmd)
{
	send_EC_cmd(0x02);
	send_EC_cmd(cmd);
}

void vSendSPIByte(UINT8 index)
{
	send_EC_cmd(0x03);
	send_EC_cmd(index);
}

UINT8 BReadByteFromSPI(void)
{
	send_EC_cmd(0x04);
	return(Read_EC_data());
}

void vWaitSPIFree(void)
{
	vEnterFollowMode();
	vSendSPICommand(SPICmd_ReadStatus);
	while(1)
	{
		if((BReadByteFromSPI()&0x01)==0x00)
        {
            break;
	}
	}
	vExitFollowMode();
}

void vWaitWriteEnable(void)
{
	vEnterFollowMode();
	vSendSPICommand(SPICmd_ReadStatus);
	while(1)
	{
		if((BReadByteFromSPI()&0x03)==0x02)
        {
            break;
        } 
	}
}

void vSPIWriteDisable(void)
{
	vWaitSPIFree();
	vEnterFollowMode();
	vSendSPICommand(SPICmd_WRDI);

	vEnterFollowMode();
	vSendSPICommand(SPICmd_ReadStatus);
	while(1)
	{
		if((BReadByteFromSPI()&0x02)==0x00)
        {
            break;
        } 
	}	
	vExitFollowMode();
}

void vSPI_Flash_Read(unsigned char BA,unsigned char A1)
{
	unsigned short i;
	
	vSPIWriteDisable();
	
	vWaitSPIFree();
	vEnterFollowMode();
	vSendSPICommand(SPICmd_HighSpeedRead);
	vSendSPIByte(BA);
	vSendSPIByte(A1);
	vSendSPIByte(0);
	vSendSPIByte(0x00);		// fast read dummy byte

  for(i=0;i<256;i++)
  SPIFlashBuf[i]=BReadByteFromSPI();

	vWaitSPIFree();
}
