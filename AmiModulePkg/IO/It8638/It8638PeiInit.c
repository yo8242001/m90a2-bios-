//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
/** @file It8638PeiInit.c
  Porting for PEI phase.Just for necessary devices porting.
**/

//----------------------------------------------------------------------
// Include Files
//----------------------------------------------------------------------
#include <Token.h>
#include <AmiPeiLib.h>
#include <Library/AmiSioPeiLib.h>
#include <It8638InitLib.h>

/**
  This function provide PEI phase SIO initialization

  @param  FileHandle     Handle of the file being invoked.
  @param  PeiServices   Describes the list of possible PEI Services.

  @retval  EFI_SUCESS       The entry point of IT8638PeiInit executes successfully.
  @retval  Others           Some error occurs during the execution of this function. 
**/
EFI_STATUS It8638PeiInitEntryPoint(
    IN       EFI_PEI_FILE_HANDLE  FileHandle,
    IN CONST EFI_PEI_SERVICES     **PeiServices
)
{
    UINT8                   Index;
    UINT8                   TableSize;
    EFI_STATUS              Status = EFI_SUCCESS;
    IO_DECODE_DATA          *It8638PeiDecodeTable;
    SIO_DEVICE_INIT_DATA    *It8638PeiInitTable;

    /**
     *  Get the IO Decode Table and call AmiSioLibSetLpcDeviceDecoding to decode it.
     */
    GetSioDecodeData(&It8638PeiDecodeTable, &TableSize, SioPeiInit);

    for(Index = 0; Index < TableSize; Index++) {
        
#if IO_DECODE_RANGE_TABLE_SUPPORT    
        if(IsIoDecodeRangeSupport(It8638PeiDecodeTable[Index])) {
            Status = CheckIoDecodeRange(It8638PeiDecodeTable[Index]);            
            if(EFI_ERROR(Status)) {
                if(Status == EFI_OUT_OF_RESOURCES || Status == EFI_INVALID_PARAMETER)
                    continue;
                return Status;
            }            
        }
        else 
#endif
        {
            AmiSioLibSetLpcDeviceDecoding(NULL, It8638PeiDecodeTable[Index].BaseAdd, It8638PeiDecodeTable[Index].UID, It8638PeiDecodeTable[Index].Type);
        }
    }
    
    /**
     *  Get the Initialization Table and call ProgramRtRegisterTable to program the registers.
     */
    GetSioInitData(&It8638PeiInitTable, &TableSize, SioPeiInit);
    ProgramRtRegisterTable(0, It8638PeiInitTable, TableSize);

    return EFI_SUCCESS;    
}
