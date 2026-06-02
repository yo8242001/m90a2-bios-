//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2012, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************

//*************************************************************************
// $Header: $
//
// $Revision: $
//
// $Date: $
//*************************************************************************
//<AMI_FHDR_START>
//----------------------------------------------------------------------------
//
// Name:        
//
// Description: 
//
//----------------------------------------------------------------------------
//<AMI_FHDR_END>

#ifndef __OEM_PROTOCOL_H__
#define __OEM_PROTOCOL_H__
#ifdef __cplusplus
extern "C" {
#endif

#define OEM_PEI_FLASH_PPI_GUID	  { 0xecde847a, 0xfb4b, 0x4004, 0xab, 0x1c, 0xc8, 0xe0, 0xd7, 0x7a, 0x74, 0x18 }
#define OEM_DXE_FLASH_PROTOCOL_GUID   { 0x5e3607db, 0xeb71, 0x4927, 0xb1, 0x46, 0x5f, 0x48, 0x07, 0x78, 0x59, 0x44 }
#define OEM_SMM_FLASH_PROTOCOL_GUID   { 0x63799209, 0x51d7, 0x4050, 0x9c, 0xd7, 0x7e, 0x8c, 0x98, 0x0c, 0xc4, 0xcc }

#define OEM_DATA_HEADER_GUID          { 0xCB58E941, 0xB535, 0x462A, 0xB6, 0x0A, 0x4C, 0xE4, 0x99, 0x73, 0xD0, 0x1B }
#define OEM_DATA_HEADER_SIGNATURE           SIGNATURE_32 ('O', 'E', 'M', 'R')
//
// Header
//

#pragma pack(1)

typedef struct _OEM_DATA_HEADER OEM_DATA_HEADER;

typedef struct _OEM_DATA_HEADER {
    UINT8              Reserved[4];
    UINT8              ZeroVector[12];      
    EFI_GUID           Guid;  
    UINT32             Signature;
    UINT32             Size;
    UINT16             Revision;
    UINT32             CheckSum;
    UINT8              Reserved2[2];
    UINT8              FirstInit[32]; 
};

#pragma pack()




//
// PEI Service
//
typedef struct _OEM_PEI_FLASH_PPI OEM_PEI_FLASH_PPI;

typedef EFI_STATUS (EFIAPI *OEM_PEI_FLASH_READ) ( 
   IN   UINT8                *Dest,
   IN   UINTN                Src,
   IN   UINTN                Length
);

typedef EFI_STATUS (EFIAPI *OEM_PEI_FLASH_PROGRAM) (      
   IN   UINTN   Dest,
   IN   UINT8   *Src,
   IN   UINTN   Length
);

typedef EFI_STATUS (EFIAPI *OEM_PEI_FLASH_ERASE) (  
   IN   UINTN   Dest,
   IN   UINTN   Length
);

typedef struct _OEM_PEI_FLASH_PPI {
    OEM_PEI_FLASH_READ              OemPeiFlashRead;      
    OEM_PEI_FLASH_PROGRAM           OemPeiFlashProgram;   
    OEM_PEI_FLASH_ERASE             OemPeiFlashErase;
};

//
// DXE Service
//

typedef struct _OEM_DXE_FLASH_PROTOCOL OEM_DXE_FLASH_PROTOCOL;

typedef EFI_STATUS (EFIAPI *OEM_DXE_FLASH_READ) (      
   IN   UINT8   *Dest,
   IN   UINTN   Src,
   IN   UINTN   Length
);

typedef EFI_STATUS (EFIAPI *OEM_DXE_FLASH_PROGRAM) (      
   IN   UINTN   Dest,
   IN   UINT8   *Src,
   IN   UINTN   Length
);

typedef EFI_STATUS (EFIAPI *OEM_DXE_FLASH_ERASE) (      
   IN   UINTN   Dest,
   IN   UINTN   Length
);

typedef struct _OEM_DXE_FLASH_PROTOCOL {      
OEM_DXE_FLASH_READ              OemDxeFlashRead;      
OEM_DXE_FLASH_PROGRAM           OemDxeFlashProgram;   
OEM_DXE_FLASH_ERASE             OemDxeFlashErase;
};

//
// SMM Service
//

typedef struct _OEM_SMM_FLASH_PROTOCOL OEM_SMM_FLASH_PROTOCOL;

typedef UINT32 (EFIAPI *OEM_SMM_FLASH_GET_SIZE) (
);

typedef UINT32 (EFIAPI *OEM_SMM_FLASH_GET_ERASE_SIZE) (      
);

typedef EFI_STATUS (EFIAPI *OEM_SMM_FLASH_GET_NAME) (      
    OUT  CHAR8   *String
);

typedef EFI_STATUS (EFIAPI *OEM_SMM_FLASH_READ) (      
   IN   UINT8   *Dest,
   IN   UINTN   Src,
   IN   UINTN   Length
);


typedef EFI_STATUS (EFIAPI *OEM_SMM_FLASH_PROGRAM) (      
   IN   UINTN   Dest,
   IN   UINT8   *Src,
   IN   UINTN   Length
);

typedef EFI_STATUS (EFIAPI *OEM_SMM_FLASH_ERASE) (      
   IN   UINTN   Dest,
   IN   UINTN   Length
);

typedef struct _OEM_SMM_FLASH_PROTOCOL {
OEM_SMM_FLASH_GET_SIZE			OemSmmFlashGetSize;
OEM_SMM_FLASH_GET_ERASE_SIZE    OemSmmFlashGetEraseSize;      
OEM_SMM_FLASH_GET_NAME			OemSmmFlashGetName;      
OEM_SMM_FLASH_READ				OemSmmFlashRead;      
OEM_SMM_FLASH_PROGRAM			OemSmmFlashProgram;   
OEM_SMM_FLASH_ERASE				OemSmmFlashErase;
};
/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif

//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2012, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
