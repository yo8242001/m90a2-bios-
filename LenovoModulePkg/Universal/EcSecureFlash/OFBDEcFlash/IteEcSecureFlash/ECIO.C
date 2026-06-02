#include <Token.h>
#include "build\OfbdFuncInc.h"
#include <Protocol\EcSecureFlashProtocol.h>


#define	PCI_ADR_REG			0xCF8
#define	PCI_DATA_REG		0xCFC

typedef struct
{
	unsigned char bus, dev, fn;
} pci_t;

/*****************************************************************************
*****************************************************************************/
int pci_read_config_byte(pci_t *pci, unsigned reg,
		unsigned char *val)
{
	IoWrite32(PCI_ADR_REG,
		0x80000000 | /* "enable configuration space mapping" */
		((unsigned long)pci->bus << 16) |	/* b23-b16=bus */
		((unsigned)pci->dev << 11) |		/* b15-b11=dev */
		((unsigned)pci->fn << 8) |		/* b10-b8 =fn  */
		(reg & ~3));				/* b7 -b2 =reg */
	*val = IoRead8(PCI_DATA_REG + (reg & 3));// xxx - is this legit?
	return 0;
}
/*****************************************************************************
*****************************************************************************/
int pci_write_config_byte(pci_t *pci, unsigned reg,
		unsigned val)
{
	IoWrite32(PCI_ADR_REG, 0x80000000 |
		((unsigned long)pci->bus << 16) |
		((unsigned)pci->dev << 11) |
		((unsigned)pci->fn << 8) | (reg & ~3));
	IoWrite8(PCI_DATA_REG + (reg & 3), val);
	return 0;
}
/*****************************************************************************/
int pci_write_config_dword(pci_t *pci, unsigned reg,
		unsigned long val)
{
	IoWrite32(PCI_ADR_REG, 0x80000000 |
		((unsigned long)pci->bus << 16) |
		((unsigned)pci->dev << 11) |
		((unsigned)pci->fn << 8) | (reg & ~3));
	IoWrite32(PCI_DATA_REG + 0, val);
	return 0;
}

void decode(unsigned int baddr,unsigned char val)
{
	//baddr => decode address
	//val   => 1: decode 0:Undecode		
	
	unsigned char gen_baddr;

	pci_t pci = {0, 31, 0};
	
	if(val) {
	    //find available GEN DEC register
	    for(gen_baddr=0x84; gen_baddr<=0x90; gen_baddr+=4) {
	                        pci_read_config_byte(&pci, gen_baddr, &val);
	                        if((val & 0x01) == 0x00)
	                            break;
	                    }//end for
	        //          printf("gen_baddr: %x\n", gen_baddr);
	                    pci_write_config_dword(&pci, gen_baddr, 0x00040001 | baddr); 
	} else {
	    //find GEN DEC register that had decoded 68/6C ports
	    for(gen_baddr=0x84; gen_baddr<=0x8c; gen_baddr+=4) {
	        pci_read_config_byte(&pci, gen_baddr, &val);
	        if(val == (baddr | 0x01)) break;
	    }//end for
	    pci_write_config_dword(&pci, gen_baddr, 0x00000000);    
	}//end if 
}

//---------------------------------------------------------------------------
void LPC_Write_Byte( int index, int data )
{
    IoWrite8(CONFIG_INDEX, index);
    IoWrite8(CONFIG_DATA, data);
}
//========================================================================
int LPC_Read_Byte( int index )
{
    IoWrite8(CONFIG_INDEX, index);
    return IoRead8(CONFIG_DATA);
}
//---------------------------------------------------------------------------
void DedicatedIO_I2EC_Write_Byte( int index, int data )
{
    IoWrite8(DedicatedIO_Port+index, data);
}
//========================================================================
int DedicatedIO_I2EC_Read_Byte( int index )
{
    return IoRead8(DedicatedIO_Port+index);
}
//========================================================================
void Embedded_Controller_Set_Ram_Byte(int addr, int data)
{
//	int temp_data;
	int addr_high_byte, addr_low_byte;

	addr_high_byte=(addr>>8)&0xff;
	addr_low_byte=addr&0xff;

  if(DedicatedIO_Port==0)
  {
	        LPC_Write_Byte(0x2E, 0x11);
        	LPC_Write_Byte(0x2F, addr_high_byte);

	        LPC_Write_Byte(0x2E, 0x10);
	        LPC_Write_Byte(0x2F, addr_low_byte);

	        LPC_Write_Byte(0x2E, 0x12);
	        LPC_Write_Byte(0x2F, data);
  }else{
	        DedicatedIO_I2EC_Write_Byte(1, addr_high_byte);
	        DedicatedIO_I2EC_Write_Byte(2, addr_low_byte);
	        DedicatedIO_I2EC_Write_Byte(3, data); 	
  }
}

//========================================================================
int Embedded_Controller_Get_Ram_Byte(int addr)
{
//	int temp_data;
	int addr_high_byte, addr_low_byte;

	addr_high_byte=(addr>>8)&0xff;
	addr_low_byte=addr&0xff;

  if(DedicatedIO_Port==0)
  {
	        LPC_Write_Byte(0x2E, 0x11);
	        LPC_Write_Byte(0x2F, addr_high_byte);
	
	        LPC_Write_Byte(0x2E, 0x10);
	        LPC_Write_Byte(0x2F, addr_low_byte);

	        LPC_Write_Byte(0x2E, 0x12);
	        return LPC_Read_Byte(0x2F);
  }else{
	        DedicatedIO_I2EC_Write_Byte(1, addr_high_byte);
	        DedicatedIO_I2EC_Write_Byte(2, addr_low_byte);
	        return DedicatedIO_I2EC_Read_Byte(3); 
  }

}
