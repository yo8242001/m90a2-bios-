//*****************************************************************************
//*****************************************************************************
//**                                                                         **
//**  (C)Copyright 1985-2019, American Megatrends Software(KunShan) Co.,Ltd  **
//**                                                                         **
//**                           All Rights Reserved.                          **
//**                                                                         **
//**  Room 2101, Building 1, No. 198, Changjiang Middle Road, Kunshan City,  **
//**                          Jiangsu, China 215301                          **
//**                                                                         **
//**                         Phone (86)-512-57360204                         **
//**                                                                         **
//*****************************************************************************

/** @file
  Instances for CapsuleUpdateLib password feature.

  This library override the AmiCapsuleUpdateLib and implement the feature
  customized for LENOVO.

  @copyright
  Copyright(c) 1985-2019 American Megatrends Software(KunShan) Co.,Ltd.

  The terminology AMI(KunShan) mean American Megatrends Software(KunShan)
  Co.,Ltd. It will be used in following copyright statement.

  <em>
  The source code contained or described herein and all documents related to
  the source code ("Material") are owned by AMI(KunShan) or its suppliers or
  licensors. Title to the Material remains with AMI(KunShan) or its suppliers
  and licensors. The Material may contain trade secrets and proprietary and
  confidential information of AMI(KunShan) and its suppliers and licensors,
  and is protected by worldwide copyright and trade secret laws and treaty
  provisions. No part of the Material may be used, copied, reproduced, modified,
  published, uploaded, posted, transmitted, distributed, or disclosed in any way
  without AMI(KunShan)'s prior express written permission.

  No license under any patent, copyright, trade secret or other intellectual
  property right is granted to or conferred upon you by disclosure or delivery
  of the Materials, either expressly, by implication, inducement, estoppel or
  otherwise. Any license under such intellectual property rights must be
  express and approved by AMI(KunShan) in writing.

  Unless otherwise agreed by AMI(KunShan) in writing, you may not remove or
  alter this notice or any other notice embedded in Materials by AMI(KunShan)
  or AMI(KunShan)'s suppliers or licensors in any way.
  </em>

**/

#include <Token.h>
#include <Capsule.h>
#include <AmiFwCapsuleGuids.h>
#include <LnvFwCapsuleGuids.h>
#include <Library/BaseMemoryLib.h>
#include <Library/HobLib.h>

#ifndef BDS_FW_UPDATE_CAPSULE_LOAD
#define BDS_FW_UPDATE_CAPSULE_LOAD 0
#endif

/**
  Refer AmiIsFwUpdateCapsule, it will check if the capsule is in support
  list for LENOVO.

  The caller should verify the input and the routine always trust the input.

  @retval TRUE if the capsule is in support list.
  @retval FALSE otherwise
**/
BOOLEAN LnvIsFwUpdateCapsule (
    IN EFI_CAPSULE_HEADER *Capsule
)
{
    UINT32 i;

    for (i = 0; i < LnvFwCapsuleGuidCountInList-1 ; i++) {
        if (CompareGuid (&Capsule->CapsuleGuid, LnvFwCapsuleGuidList + i))
        return TRUE;
    }

    return FALSE ;
}

/**
  Check if the specific GUID for device can be found in the list

  @param[in] DevGuid The GUID waiting for checking in the list.

  @retval FALSE when empty function or can't found the specific GUID.
  @retval TRUE  when the specific GUID is found in the list.
**/
BOOLEAN
LnvDevListFound (
    IN  EFI_GUID    *DevGuid
)
{
    UINT32 i ;

    for ( i = 0; i < LnvFwCapsuleGuidCountInList-1 ; i++ )
    {
        if ( CompareGuid(DevGuid, LnvFwCapsuleGuidList + i) )
        {
            LnvFwCapsuleToFreeze[i] = 1 ;
            return TRUE ;
        }
    }

    return FALSE ;
}

/**
  Check if it is need to freeze the device.
**/
BOOLEAN
LnvDevToFreeze (
    IN  EFI_GUID    *DevGuid
)
{
    UINT32 i ;

    for ( i = 0; i < LnvFwCapsuleGuidCountInList-1 ; i++ )
    {
        if ( CompareGuid(DevGuid, LnvFwCapsuleGuidList + i) &&
                (LnvFwCapsuleToFreeze[i] == 0) )
            return TRUE ;
    }

    return FALSE ;
}

/**
  Return the next device GUID in the device list. if the input is NULL_GUID,
  then first GUID will be return. you must use the GUID returned by the
  routine.

  @param[in, out] NextDevGuid Pointer to the location in which the next device
                    GUID will be stored.

  @retval EFI_SUCCESS the function execute successfully and found the GUID.
  @retval EFI_OUT_OF_RESOURCES the function have not been implement or out of
            device list.
**/
EFI_STATUS
LnvNextDevInList (
    IN OUT  EFI_GUID    *NextDevGuid
)
{
    UINT32 i ;

    for ( i = 0; i < LnvFwCapsuleGuidCountInList-1 ; i++ )
    {
        if ( IsZeroGuid(NextDevGuid) )
        {
            CopyGuid ( NextDevGuid , LnvFwCapsuleGuidList ) ;
            return EFI_SUCCESS ;
        }
        if ( CompareGuid(NextDevGuid, LnvFwCapsuleGuidList + i) &&
                (i+1 < LnvFwCapsuleGuidCountInList-1) )
        {
            CopyGuid ( NextDevGuid , LnvFwCapsuleGuidList + i + 1 ) ;
            return EFI_SUCCESS ;
        }
    }

    return EFI_OUT_OF_RESOURCES ;
}

#ifndef EFIX64
/**
  Indicate whether it is present for system firmware.

  Recovery fail beep is only for system firmware in current design from
  LENOVO. other firmware like EC, TPM haven't defined the behavior.

  The interface for below scenario:
  1. No system firmware in capsule, this interface should return FALSE and
  skip report RECOVERY_FAILED.
  2. Detect system firmware in capsule, this interface should return TRUE,
  and @b Recovery @e routine should check and return correspondingly.

  Use sample logical as @b FindFwCapsuleHob @e routine to implement the
  interface.

  The routine is designed for DxeIpl, please don't use it in other place.

  @retval TRUE Detect BIOS capsule.
  @retval FALSE No detect BIOS capsule or no HOB.
**/
BOOLEAN
BiosCapsuleDetected (
    VOID
)
{
    VOID                    *HobStart ;
    EFI_HOB_UEFI_CAPSULE    *Hob ;
    EFI_CAPSULE_HEADER      *Capsule ;
    EFI_GUID                BiosCapsuleGuid = OEM_ESRT_FIRMWARE_GUID ;

    HobStart = GetHobList () ;
    if ( HobStart == NULL )
        return FALSE ;

    do
    {
        Hob = (EFI_HOB_UEFI_CAPSULE*) GetNextHob ( EFI_HOB_TYPE_UEFI_CAPSULE ,
                                                   HobStart ) ;
        if ( Hob != NULL )
        {
            Capsule = (EFI_CAPSULE_HEADER*)(VOID*) (UINTN)Hob->BaseAddress ;
            if ( CompareGuid(&Capsule->CapsuleGuid , &BiosCapsuleGuid) )
                return TRUE ;
            Hob = GET_NEXT_HOB ( Hob ) ;
        }
        HobStart = Hob ;
    } while ( HobStart != NULL ) ;

    return FALSE ;
}
#endif

//*****************************************************************************
//*****************************************************************************
//**                                                                         **
//**  (C)Copyright 1985-2019, American Megatrends Software(KunShan) Co.,Ltd  **
//**                                                                         **
//**                           All Rights Reserved.                          **
//**                                                                         **
//**  Room 2101, Building 1, No. 198, Changjiang Middle Road, Kunshan City,  **
//**                          Jiangsu, China 215301                          **
//**                                                                         **
//**                         Phone (86)-512-57360204                         **
//**                                                                         **
//*****************************************************************************
