//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
#include <Library\LnvSmbiosLib.h>

/**
    Procedure:   LnvGetStructureLength
    
    Description: Returns the length of the structure pointed by BufferStart in bytes
                   
    @param[in]UINT8    *BufferStart
    
    @retval UINT16
    
**/
UINT16
LnvGetStructureLength(
    IN UINT8    *BufferStart
)
{
    UINT8       *BufferEnd = BufferStart;

    BufferEnd += ((LNV_SMBIOS_STRUCTURE*)BufferStart)->Length;

    while (*(UINT16*)BufferEnd != 0) {
        BufferEnd++;
    }

    return (UINT16)(BufferEnd + 2 - BufferStart);   // +2 for double zero terminator
}

/**
    Procedure:   LnvGetStringOffset
    
    Description: Returns the string offset for StringNumber from BufferStart
                   
    @param[in]UINT8    *BufferStart
    @param[in]UINT8    StringNumber          // 1-based
    
    @retval UINT16
    
**/
UINT16
LnvGetStringOffset(
    IN UINT8    *BufferStart,
    IN UINT8    StringNumber          // 1-based
)
{
    UINT8       *BufferEnd = BufferStart;

    while (--StringNumber) {
        while(*BufferEnd != 0) {
            BufferEnd++;
        }
        BufferEnd++;
    }
    return (UINT16)(BufferEnd - BufferStart);
}

/**
    Procedure:   LnvFindString
    
    Description: Returns pointer to the string number in structure BufferPtr
                   
    @param[in][out]UINT8   **BufferPtr,
    @param[in]UINT8   StringNumber          // 1-based
    
    @retval BOOLEAN
    
**/
BOOLEAN
LnvFindString(
    IN OUT UINT8    **BufferPtr,
    IN     UINT8    StringNumber          // 1-based
)
{
    UINT8       *StructurePtr;
    UINT8       *StructureEnd;

    StructurePtr = *BufferPtr;
    StructureEnd = StructurePtr + LnvGetStructureLength(StructurePtr);
    StructurePtr += ((LNV_SMBIOS_STRUCTURE*)StructurePtr)->Length;
    StructurePtr += LnvGetStringOffset(StructurePtr, StringNumber);
    if (StructurePtr >= StructureEnd) {
        return FALSE;
    }
    else {
        *BufferPtr = StructurePtr;
        return TRUE;
    }
}

/**
    Procedure:   LnvFindStructureType
    
    Description: Find SMBIOS structure type . 
                   
    @param[in]UINT8    **Buffer
    @param[in]UINT8   **StructureFoundPtr
    @param[in]UINT8   SearchType
    @param[in]UINT8   Instance
    
    @retval BOOLEAN
    
**/
BOOLEAN
LnvFindStructureType(
  IN OUT    UINT8     **Buffer,
  IN OUT    UINT8     **StructureFoundPtr,
  IN        UINT8     SearchType,
  IN        UINT8     Instance        // 1-based
)
{
    UINT8     *BufferPtr = *Buffer;
    BOOLEAN   FindStatus = FALSE;

    *StructureFoundPtr = NULL;
    while (((LNV_SMBIOS_STRUCTURE*)BufferPtr)->Type != 127) {
        if (((LNV_SMBIOS_STRUCTURE*)BufferPtr)->Type == SearchType) {
            // If this instance, set the find status flag and update the Buffer pointer
            if (--Instance == 0) {
                FindStatus = TRUE;
                *StructureFoundPtr = BufferPtr;
                *Buffer = BufferPtr + LnvGetStructureLength(BufferPtr);
                break;
            }
        }
        BufferPtr += LnvGetStructureLength(BufferPtr);
    }

    return FindStatus;
}
