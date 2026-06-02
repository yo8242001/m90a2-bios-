//***********************************************************************
//***********************************************************************
//**                                                                   **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.          **
//**                                                                   **
//**                       All Rights Reserved.                        **
//**                                                                   **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093         **
//**                                                                   **
//**                       Phone: (770)-246-8600                       **
//**                                                                   **
//***********************************************************************
//***********************************************************************

/** @file 
StdEc.c

This function is used to support flashing AMI EC firmware.

*/

//---------------------------------------------------------------------------
// Include Files
//---------------------------------------------------------------------------

#include <Efi.h>
#include <Token.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include "StdEc.h"
#include "../Ofbd.h"
//Lenovo_eModule_Files_Override Start
//AMI_EcsecureFlash_Mod  >>
#include <Library/IoLib.h>
//#include <Library\AmiCmosLib.h>
#include <OfbdFuncInc.h>
#include <Protocol\EcSecureFlashProtocol.h>


UINT8   AuthoValueInEc[EcAuthoValueSize];
LENOVO_EC_SECURE_FLASH_PROTOCOL *LenovoEcSecureFlashSmmProtocol = NULL;

#define AFU_TRANSMIT_DATA_SIZE  0x1000
#if defined EC_DIGITAL_SIGNATURE_SUPPORT && EC_DIGITAL_SIGNATURE_SUPPORT
#define TOTAL_TRANSMIT_TIMES    EC_SIGNED_FW_LENGTH / AFU_TRANSMIT_DATA_SIZE
#else
#define TOTAL_TRANSMIT_TIMES    EC_FW_LENGTH / AFU_TRANSMIT_DATA_SIZE
#endif

UINT32 countno = 0;
UINT8 *EcBinBuffer = NULL;
//AMI_EcsecureFlash_Mod  <<
//Lenovo_eModule_Files_Override End
UINT8	PMBase30 = 0 ;		//	(for Intel ICHx)

//Lenovo_eModule_Files_Override Start
EFI_STATUS UpdateEcFw(UINT8 *EcFwBin, CHAR8 **ErrorMessage);
//Lenovo_eModule_Files_Override End
/**
    ObFullRead

	Waits for Output Buffer Full and then reads the data port
		
    @param pOFBDHdr - Ofbd header.

    @return UINT8 - KBC Data port data
*/ 

UINT8 ObFullRead()
{
	for (;;) {
		if (IoRead8(EC_KBC_CMD_PORT) & EC_KBC_OBF) {
			return IoRead8(EC_KBC_DATA_PORT);
		}
	}
}

void IbFree()
{
	for (;;) {
		if (!(IoRead8(EC_KBC_CMD_PORT) & EC_KBC_IBF)) {
			break;
		}
	}
}

/**
    WriteKeyboardCommand

	Writes command to KBC.
		
    @param bCmd - Command to send to KBC.
*/             

void WriteKeyboardCommand(UINT8 bCmd)
{
	IbFree();
	IoWrite8(EC_KBC_CMD_PORT, bCmd);
	IbFree();
}

/**
    WriteKeyboardData

	Writes data to KBC.
		
    @param bData - Data to send to KBC.
*/      
           
void WriteKeyboardData(UINT8 bData)
{
	IbFree();
	IoWrite8(EC_KBC_DATA_PORT, bData);
	IbFree();
}

/**
    Ofbd (Send EC Command handle)

	Writes EC command to EC Firmware.
	
    @param bCmd - EC command.

    @return EFI_STATUS
    @retval EFI_SUCCESS Function executed successfully
*/ 

EFI_STATUS
OFBDECCommand(IN UINT8 bCmd)
{
    EFI_STATUS Status = EFI_SUCCESS;

    WriteKeyboardCommand(bCmd);
    if(ObFullRead() != EC_NO_ERROR_FM_ACK)
        Status = RETURN_ERR;

    return(Status);
}

/**
    Ofbd (EC data checksum handle)

	computes EC data checksum
	
    @param BuffPtr - data buffer.
    @param Size - data size.

    @retval UINT32 - data checksum
*/ 

UINT32
OFBDECCheckSum(IN UINT8 *BuffPtr, IN UINT32 Size)
{
    UINT32 CheckSum = 0;
    UINT32 i = 0;

    for (i = 0; i < Size / sizeof (UINT32); i++)
        CheckSum += *(UINT32*)(BuffPtr + i * sizeof (UINT32));

    return (~CheckSum);
}

/**
	USB Keyboard Mouse Disable function.
	
    @param ECStructPtr - Ofbd Type Code 54 Structure Header.
    @param ReturnErr - error value returns

    @return EFI_STATUS
    @retval EFI_SUCCESS Function executed successfully
*/ 

EFI_STATUS
USBKeyboardMouseDisable(
    IN OFBD_TC_54_STD_EC_STRUCT *ECStructPtr,
    OUT UINT8   *ReturnErr)
{
    EFI_STATUS Status = EFI_SUCCESS;

    if(ECStructPtr->dbFlaSts & OFBD_TC_STD_EC_START)
    {
        *ReturnErr = 0;
        // Disable Legacy USB SMI	
        //for example (for Intel ICHx)
	    //PMBase30 = IoRead8 (PM_BASE_ADDRESS + 0x30) ;
	    //IoWrite8 ( (PM_BASE_ADDRESS + 0x30), (PMBase30 & ~8));
    }

    return(Status);
}

/**
	USB Keyboard Mouse Enable function.
	
    @param ECStructPtr - Ofbd Type Code 54 Structure Header.
    @param ReturnErr - error value returns

    @return EFI_STATUS
    @retval EFI_SUCCESS Function executed successfully
*/ 

EFI_STATUS
USBKeyboardMouseEnable(
    IN OFBD_TC_54_STD_EC_STRUCT *ECStructPtr,
    IN UINT8 *ReturnErr)
{
    EFI_STATUS Status = EFI_SUCCESS;

    if((ECStructPtr->dbFlaSts & OFBD_TC_STD_EC_END) | (*ReturnErr != 0))
    {
        // Restore Legacy USB SMI	
        //for example (for Intel ICHx)
	    //IoWrite8 ( (PM_BASE_ADDRESS + 0x30), PMBase30 ) ;
    }

    return(Status);
}

/**
    Ofbd (Standard EC firmware Start function handle)

	for EC firmware entry flash mode and start transmit data
	
    @param ECStructPtr - Ofbd Type Code 54 Structure Header.
    
    @return EFI_STATUS
    @retval EFI_SUCCESS Function executed successfully
*/ 

EFI_STATUS
OFBDStdECStart(
    IN OUT OFBD_TC_54_STD_EC_STRUCT *ECStructPtr)
{
    EFI_STATUS Status = EFI_SUCCESS;
//Lenovo_eModule_Files_Override Start
/*
    UINT16 ChipID = 0;
    VOID *pOFBDTblEnd = (VOID *)((UINT8 *)ECStructPtr + sizeof(OFBD_TC_54_STD_EC_STRUCT) + sizeof(OFBD_END));

    WriteKeyboardCommand(EC_CMD_DISABLE_KBD); //0xAD

    //Identify Chip ID
    WriteKeyboardCommand(EC_CMD_GET_CHIPID);    //0xA3
    ChipID = ObFullRead() << 8;                 //Chip ID HiByte
    ChipID |= ObFullRead();                     //save Chip ID LowByte
    if(*(UINT16 *)pOFBDTblEnd != ChipID)        
    {
        ECStructPtr->dwRetSts |= OFBD_RS_EC_CHIPID; 
        WriteKeyboardCommand(EC_CMD_ENABLE_KBD);   //0xAE
        return(RETURN_ERR);
    }

    WriteKeyboardCommand(EC_CMD_ENABLE_KBD);   //0xAE

    //Entry Flash Mode			0xDF
    if(OFBDECCommand(EC_CMD_ENTRY_FLASHMODE) != EFI_SUCCESS)
    {
        ECStructPtr->dwRetSts |= OFBD_RS_EC_ENTRY;    
        return(RETURN_ERR);
    }

    //Erase Flash Memory			0x01
    if(OFBDECCommand(EC_CMD_ERASE_MEMORY) != EFI_SUCCESS)
    {
        ECStructPtr->dwRetSts |= OFBD_RS_EC_ERASE;      
        WriteKeyboardCommand(EC_CMD_EXIT_FLASHMODE);    //0xFE  
        return(RETURN_ERR);
    }

    //Initial Programming Mode			0x02
    if(OFBDECCommand(EC_CMD_INITIAL_PM) != EFI_SUCCESS)
    {
        ECStructPtr->dwRetSts |= OFBD_RS_EC_INIT;       
        WriteKeyboardCommand(EC_CMD_EXIT_FLASHMODE);    //0xFE  
        return(RETURN_ERR);
    }
*/
//Lenovo_eModule_Files_Override End
       
    ECStructPtr->dwRetSts |= OFBD_RS_EC_OK;              

    return(Status);
}

//Lenovo_eModule_Files_Override Start
/**
    Procedure:   SmmVerifyRsa2048Sha256Signature
    Description:  
    
    @param[in]UINT8                    *pSignature,
    @param[in]UINT8                    *pPublicKey,
    @param[in]UINT8                    *Payload,
    @param[in]UINTN                    PayloadSize
    
    @retval   EFI_STATUS

**/
//AMI_EcsecureFlash_Mod  >>
#if EC_DIGITAL_SIGNATURE_SUPPORT && EC_DIGITAL_SIGNATURE_SUPPORT == 1
#include  <AmiCertificate.h>
#include  <Protocol\Hash.h>
#include  <Protocol\AmiDigitalSignature.h>
EFI_STATUS
SmmVerifyRsa2048Sha256Signature (
    IN UINT8                    *pSignature,
    IN UINT8                    *pPublicKey,
    IN UINT8                    *Payload,
    IN UINTN                    PayloadSize
)
{
    EFI_STATUS              Status;
    CRYPT_HANDLE            HashHndl;
    CRYPT_HANDLE            PubKeyHndl;
    CRYPT_HANDLE            PRKeyHndl;
    UINT32                  Flags;
    UINT8                   *Addr;
    UINTN                   Size;
    UINTN                   num_elem;
    UINT8                   HashResult[SHA256_DIGEST_SIZE];
    AMI_DIGITAL_SIGNATURE_PROTOCOL      *pAmiSig = NULL;
    EFI_GUID                            PRKeyGuid = PR_KEY_GUID;
    
    Status = pSmst->SmmLocateProtocol(    
                &gAmiSmmDigitalSignatureProtocolGuid, NULL, &pAmiSig
                );
    if (EFI_ERROR(Status)) {
        DEBUG((DEBUG_INFO,"AMOS StdEC 1111  SmmLocateProtocol SmmVerifyRsa2048Sha256Signature   !!error!!!\n"));
        return Status;
    }
    
    // calculate hash
    num_elem = 1;
    Addr = Payload;
    Size = PayloadSize;
    Status = pAmiSig->Hash(pAmiSig, &gEfiHashAlgorithmSha256Guid, 
                num_elem, (const UINT8**)&Addr,  (const UINTN*)&Size, HashResult );
    if (EFI_ERROR(Status)) {
        DEBUG((DEBUG_INFO,"AMOS StdEC 2222  Hash SmmVerifyRsa2048Sha256Signature   !!error!!!\n"));
        return Status;
    }
    
    HashHndl.AlgGuid = gEfiHashAlgorithmSha256Guid;
    HashHndl.BlobSize =  SHA256_DIGEST_SIZE;
    HashHndl.Blob = HashResult;
    
    // verify EC public key with platform root key
    PRKeyHndl.AlgGuid = gEfiCertRsa2048Guid;
    PRKeyHndl.BlobSize =  DEFAULT_RSA_KEY_MODULUS_LEN; 
    PRKeyHndl.Blob = pPublicKey;

    Status = pAmiSig->VerifyKey(pAmiSig, &PRKeyGuid, &PRKeyHndl);
    if (EFI_ERROR(Status)) {
        DEBUG((DEBUG_INFO,"AMOS StdEC 3333  VerifyKey SmmVerifyRsa2048Sha256Signature   !!error!!!\n"));
        return Status;
    }
    
    PubKeyHndl.AlgGuid = gEfiCertRsa2048Guid;
    PubKeyHndl.BlobSize =  DEFAULT_RSA_KEY_MODULUS_LEN; 
    PubKeyHndl.Blob = pPublicKey;
    Flags = EFI_CRYPT_RSASSA_PKCS1V15;
    Status = pAmiSig->Pkcs1Verify(pAmiSig, &PubKeyHndl, &HashHndl, pSignature, DEFAULT_RSA_SIG_LEN, Flags);
    
    return Status;
}
#endif
 
/**
    Procedure:   AuthoValueInBiosMatchWithEc
    Description:  
    
    @param[in] 
    
    @retval   BOOLEAN

**/
BOOLEAN
AuthoValueInBiosMatchWithEc()
{
    //NEED OEM+ODM Porting!!!
    //"OEM need to update them according to different platform."
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[FL] AuthoValueInBiosMatchWithEc\n"));
    
#if defined ECCMD_OpenProtectedSession
    EcSecureWriteCommand(ECCMD_OpenProtectedSession);
#endif
    EcSecureWriteData(LenovoEcSecureFlashSmmProtocol->AuthoValue[0]);
    EcSecureWriteData(LenovoEcSecureFlashSmmProtocol->AuthoValue[1]);
    
    AuthoValueInEc[2] = EcSecureObFullRead();
    AuthoValueInEc[3] = EcSecureObFullRead();
    LEM_DEBUG (( DEBUG_VERBOSE, "InBIOS BYTE3:%02x,BYTE4:%02x;InEc BYTE3:%02x,BYTE4:%02x\n",LenovoEcSecureFlashSmmProtocol->AuthoValue[2],LenovoEcSecureFlashSmmProtocol->AuthoValue[3],AuthoValueInEc[2],AuthoValueInEc[3]));
    if((AuthoValueInEc[2] == LenovoEcSecureFlashSmmProtocol->AuthoValue[2]) && (AuthoValueInEc[3] == LenovoEcSecureFlashSmmProtocol->AuthoValue[3])){
        LEM_DEBUG (( DEBUG_VERBOSE, "AuthoValue in BiosSmm and EC Match\n"));
        return TRUE;
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE, "AuthoValue in BiosSmm and EC not Match\n"));
   // return TRUE;
    return FALSE;
}
//AMI_EcsecureFlash_Mod  <<
//Lenovo_eModule_Files_Override End

/**
    Ofbd (Standard EC firmware Flash function handle)

	for EC firmware to transmit data during flash mode
	
    @param ECStructPtr - Ofbd Type Code 54 Structure Header.
    
    @return EFI_STATUS
    @retval EFI_SUCCESS Function executed successfully
*/ 
//Lenovo_eModule_Files_Override Mod Start
EFI_STATUS
OFBDStdECFlash(IN OFBD_TC_54_STD_EC_STRUCT *ECStructPtr, IN OUT OFBD_HDR *pOFBDHdr)
//Lenovo_eModule_Files_Override Mod End
{
    EFI_STATUS Status = EFI_SUCCESS;
    UINT32 CheckSum = 0;
    UINT8 ByteCheckSum = 0;
    VOID *pOFBDTblEnd = (VOID *)((UINT8 *)ECStructPtr + sizeof(OFBD_TC_54_STD_EC_STRUCT) + sizeof(OFBD_END));
    UINT8 *DataPtr = (UINT8 *)(*(UINT64 *)((UINT8 *)pOFBDTblEnd - sizeof(OFBD_END)));
    UINT32 i, j;
//Lenovo_eModule_Files_Override Start
/*

    //calc Check Sum
    CheckSum = OFBDECCheckSum(DataPtr, ECStructPtr->ddSize);
    if(ECStructPtr->ddChkSum != CheckSum)
    {
        ECStructPtr->dwRetSts |= OFBD_RS_EC_CHKSUM;
        return(RETURN_ERR);
    }

    for(i=0; i < ECStructPtr->ddSize; i += 0x80)
    {
        //Start Flash Data Transmit
        if(OFBDECCommand(EC_CMD_START_TRANS) != EFI_SUCCESS)
        {
             ECStructPtr->dwRetSts |= OFBD_RS_EC_START;       
             WriteKeyboardCommand(EC_CMD_EXIT_FLASHMODE);    //0xFE  
             return(RETURN_ERR);
        }
        ByteCheckSum = 0;
        for(j = 0; j < 0x80; j++)
        {
             WriteKeyboardData(*(DataPtr + i + j));
             ByteCheckSum += *(DataPtr + i + j);   
        }
        if(ObFullRead() == ByteCheckSum)
        {
             //Write Flash Data	        0x04
             if(OFBDECCommand(EC_CMD_WRITE_DATA) != EFI_SUCCESS)
             {
                 ECStructPtr->dwRetSts |= OFBD_RS_EC_WRITE;       
                 WriteKeyboardCommand(EC_CMD_EXIT_FLASHMODE);    //0xFE  
                 return(RETURN_ERR);
             }
       }
       else
       {
             i -= 0x80;
       }
    }
    ECStructPtr->dwRetSts |= OFBD_RS_EC_OK;             
*/
//Lenovo_eModule_Files_Override End
//Lenovo_eModule_Files_Override Start
    CHAR8   *ErrorMessage = NULL;
    UINT8 *gOFBDTblEnd = (UINT8 *)((UINT8 *)pOFBDHdr + (pOFBDHdr->OFBD_Size));;
    
    
    ECStructPtr->dwRetSts |= OFBD_RS_EC_OK;
    i = 0;j = 0;    //in case complier error
    if(EcBinBuffer == NULL){
        Status = pSmst->SmmAllocatePool(
                    EfiRuntimeServicesData,
#if defined EC_DIGITAL_SIGNATURE_SUPPORT && EC_DIGITAL_SIGNATURE_SUPPORT
                    EC_SIGNED_FW_LENGTH,
#else
                    EC_FW_LENGTH,
#endif
                    (VOID**)&EcBinBuffer
                 );
        if(EFI_ERROR(Status) || EcBinBuffer == NULL)
        {
            char *ErrorEcCommand = "Error: EC AllocatePool failed";
            Strcpy((char *)gOFBDTblEnd, ErrorEcCommand);

            pOFBDHdr->OFBD_RS |= OFBD_RS_ERR_OUT + OFBD_RS_DIS_OEMSTR;
            return Status;
        }
#if defined EC_DIGITAL_SIGNATURE_SUPPORT && EC_DIGITAL_SIGNATURE_SUPPORT
        MemSet(EcBinBuffer, EC_SIGNED_FW_LENGTH, 0);
#else
        MemSet(EcBinBuffer, EC_FW_LENGTH, 0);
#endif
    }
    if(countno < TOTAL_TRANSMIT_TIMES)
    {
        MemCpy((EcBinBuffer + AFU_TRANSMIT_DATA_SIZE * countno), DataPtr, AFU_TRANSMIT_DATA_SIZE);
        countno++;
    }
    if(countno == TOTAL_TRANSMIT_TIMES){
        countno = TOTAL_TRANSMIT_TIMES + 100;
        
        if(!AuthoValueInBiosMatchWithEc()){
            char *ErrorEcCommand = "Error: EC Command - Open Protected Session failed";
            
            if(EcBinBuffer) pSmst->SmmFreePool(EcBinBuffer);
            EcSecureWriteCommand(ECCMD_CloseProtectedSession);
            
            Strcpy((char *)gOFBDTblEnd, ErrorEcCommand);
            pOFBDHdr->OFBD_RS |= OFBD_RS_ERR_OUT + OFBD_RS_DIS_OEMSTR;
            countno = 0;    //countno should be cleared after update
            return(RETURN_ERR);
        }
        
#if EC_DIGITAL_SIGNATURE_SUPPORT && EC_DIGITAL_SIGNATURE_SUPPORT == 1
        Status = SmmVerifyRsa2048Sha256Signature(
                EcBinBuffer + EC_FW_LENGTH,                                // Signature
                EcBinBuffer + EC_FW_LENGTH+DEFAULT_RSA_KEY_MODULUS_LEN,    // Public Key
                EcBinBuffer, EC_FW_LENGTH);                              // EC bin, EC bin size
DEBUG((DEBUG_INFO,"AMOS StdEC 0000  digital signature  !!error!!!\n"));
        if (EFI_ERROR(Status)){
            
            char *ErrorEcCommand = "Error: EC Digital Signature failed";
            if(EcBinBuffer) pSmst->SmmFreePool(EcBinBuffer);

            Strcpy((char *)gOFBDTblEnd, ErrorEcCommand);
            
            pOFBDHdr->OFBD_RS |= OFBD_RS_ERR_OUT + OFBD_RS_DIS_OEMSTR;
            countno = 0;    //countno should be cleared after update
            return(RETURN_ERR);
        }
#endif
        
#if ITEEcSecureFlash_SUPPORT || EcUpdateLibForNct668x_SUPPORT
        //Status = UpdateEcFw(EcBinBuffer);
        Status = UpdateEcFw(EcBinBuffer, &ErrorMessage);
        if (EFI_ERROR(Status)){
            Strcpy((char *)gOFBDTblEnd, ErrorMessage);
            
            pOFBDHdr->OFBD_RS |= OFBD_RS_ERR_OUT + OFBD_RS_DIS_OEMSTR;
        }
        
        EcSecureWriteCommand(ECCMD_CloseProtectedSession);
        if(EcBinBuffer) pSmst->SmmFreePool(EcBinBuffer);
        countno = 0;
        EcBinBuffer = NULL;
#endif
    }

//Lenovo_eModule_Files_Override End
    return(Status);
}

/**
    Ofbd (Standard EC firmware exit flash mode function handle)

	for EC firmware leave flash mode and finished transmit data
	
    @param ECStructPtr - Ofbd Type Code 54 Structure Header.
    @param pOFBDHdr - Ofbd header.
    
    @return EFI_STATUS
    @retval EFI_SUCCESS Function executed successfully
*/ 

EFI_STATUS
OFBDStdECEnd(
    IN OUT OFBD_TC_54_STD_EC_STRUCT *ECStructPtr, 
    IN OUT OFBD_HDR *pOFBDHdr)
{
    EFI_STATUS Status = EFI_SUCCESS;

//Lenovo_eModule_Files_Override Start
/*
    //Exit Programming Mode				0x05
    if(OFBDECCommand(EC_CMD_EXIT_PM) != EFI_SUCCESS)
    {
        ECStructPtr->dwRetSts |= OFBD_RS_EC_EXIT;      
        WriteKeyboardCommand(EC_CMD_EXIT_FLASHMODE);    //0xFE  
        return(RETURN_ERR);
    }

    if(pOFBDHdr->OFBD_OS & OFBD_OS_DOS)         
        WriteKeyboardCommand(EC_CMD_RESTART);    //0xFF
    else
        WriteKeyboardCommand(EC_CMD_EXIT_FLASHMODE);    //0xFE
*/     
//Lenovo_eModule_Files_Override End
        
    ECStructPtr->dwRetSts |= OFBD_RS_EC_OK;              

    return(Status);
}

/**
    Ofbd (Standard EC Flash handle)

	Embedded Controller flash protocol is for Flash Utility to flash Embedded Controller.
	
	@param ECStructPtr - Ofbd Type Code 54 Structure Header.
    @param pOFBDHdr - Ofbd header.

    @return EFI_STATUS
    @retval EFI_SUCCESS Function executed successfully
*/ 

EFI_STATUS
OFBDStdECFlashHandle(
    IN OUT OFBD_TC_54_STD_EC_STRUCT *ECStructPtr, 
    IN OUT OFBD_HDR *pOFBDHdr)
{
    EFI_STATUS Status = EFI_SUCCESS;
    UINT8   ReturnErr = 0;

    USBKeyboardMouseDisable(ECStructPtr, &ReturnErr); 

    if(ECStructPtr->dbFlaSts & OFBD_TC_STD_EC_START) 
    {   
        //Entry flash mode
        ReturnErr = (UINT8)OFBDStdECStart(ECStructPtr);
    }
    else if(ECStructPtr->dbFlaSts & OFBD_TC_STD_EC_FLASH)                       
    {
//AMI_EcsecureFlash_Mod  <<
        ReturnErr = (UINT8)OFBDStdECFlash(ECStructPtr, pOFBDHdr);    //Lenovo_eModule_Files_Override Mod
//AMI_EcsecureFlash_Mod  <<
    }
    else if(ECStructPtr->dbFlaSts & OFBD_TC_STD_EC_END)         
    {
        //Leave flash mode
        ReturnErr = (UINT8)OFBDStdECEnd(ECStructPtr, pOFBDHdr);
    }
//Lenovo_eModule_Files_Override Start
    else if(ECStructPtr->dbFlaSts & OFBD_TC_ECX_SIZE)
    {
        // AFU accepts size in KB 
#if defined EC_DIGITAL_SIGNATURE_SUPPORT && EC_DIGITAL_SIGNATURE_SUPPORT
        ECStructPtr->ddSize = EC_SIGNED_FW_LENGTH / 1024; 
#else
        ECStructPtr->ddSize = EC_FW_LENGTH / 1024; 
#endif
        ECStructPtr->dwRetSts |= OFBD_RS_EC_OK;
    }
//Lenovo_eModule_Files_Override End
    else
    {
        Status = RETURN_ERR;
    }
    
    USBKeyboardMouseEnable(ECStructPtr, &ReturnErr);

    return(Status);
}

//Lenovo_eModule_Files_Override Start
 
/**
    Procedure:   EcSecureFlashInit
    Description:  
    
    @param[in] 
    
    @retval  EFI_STATUS

**/
EFI_STATUS
EcSecureFlashInit()
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    
    
    Status = pSmst->SmmLocateProtocol(&gLenovoEcSecureFlashSmmProtocolGuid, NULL, &LenovoEcSecureFlashSmmProtocol);
    if(EFI_ERROR(Status)) return Status;
    if(LenovoEcSecureFlashSmmProtocol == NULL) return EFI_NOT_READY;
    
    return EFI_SUCCESS;
}
//Lenovo_eModule_Files_Override End

/**
   	This function is Ofbd Standard EC Flash function entry point

	@param Buffer - Ofbd header.
  	@param pOFBDDataHandled - handle value returns
  	
	@retval	0xFF means Function executed successfully
	@retval	0xFE means Function error occured
*/ 
VOID StdECEntry (
    IN VOID             *Buffer,
    IN OUT UINT8        *pOFBDDataHandled )
{
    OFBD_HDR *pOFBDHdr;
    OFBD_EXT_HDR *pOFBDExtHdr; 
    VOID *pOFBDTblEnd;
    OFBD_TC_54_STD_EC_STRUCT *ECStructPtr;    

    if(*pOFBDDataHandled == 0)
    {
        pOFBDHdr = (OFBD_HDR *)Buffer;
        pOFBDExtHdr = (OFBD_EXT_HDR *)((UINT8 *)Buffer + sizeof(OFBD_HDR));
        ECStructPtr = (OFBD_TC_54_STD_EC_STRUCT *)((UINT8 *)pOFBDExtHdr + sizeof(OFBD_EXT_HDR)); 
        pOFBDTblEnd = (VOID *)((UINT8 *)Buffer + gOFBD_Size);    
        
        //LEM_DEBUG (( DEBUG_VERBOSE, "pOFBDHdr address is:%x ------\n",pOFBDHdr));
        //LEM_DEBUG (( DEBUG_VERBOSE, "pOFBDTblEnd address is:%x ------\n",*(UINT64 *)((UINT8 *)pOFBDTblEnd -sizeof(OFBD_END))));
        
        if(pOFBDHdr->OFBD_FS & OFBD_FS_EC)
        {   
            //Check Type Code ID
            if(pOFBDExtHdr->TypeCodeID == OFBD_EXT_TC_EC)
            {  
                //IoWrite32(0x300, *(UINT32 *)((UINT8 *)pOFBDTblEnd -4)); //debug
//Lenovo_eModule_Files_Override Start
                if(EFI_ERROR(EcSecureFlashInit())){
                    *pOFBDDataHandled = 0xFF;
                    return;
                }
//Lenovo_eModule_Files_Override End
                if(OFBDStdECFlashHandle(ECStructPtr, pOFBDHdr) == EFI_SUCCESS)
                {
                    //Standard EC Flash Handled
                    *pOFBDDataHandled = 0xFF;      
                    return;
                }
                else
                {
                    //Not Standard EC Flash Data
                    *pOFBDDataHandled = 0;          
                    return;
                }
            } 
            else
            {
                 //Error occured
                *pOFBDDataHandled = 0xFE;          
                return;
            }
        }  
    }

    return;
}

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
