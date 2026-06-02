//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

#ifndef _AMI_FMP_SUPPORT_LIB_H_
#define _AMI_FMP_SUPPORT_LIB_H_

/**
    This function check capsule hob is FMP ESRT firmware update capsule.
    
    @param VOID
    
    @retval TRUE  - capsule hob is FMP ESRT firmware update capsule
    @retval FALSE - capsule hob is not FMP ESRT firmware update capsule
**/
BOOLEAN
CheckFmpCapsuleHobExist(
    VOID
    );

/**
    This function check capsule hob is FMP CallerId ESRT firmware update capsule.
    
    @param VOID
    
    @retval TRUE  - capsule hob is FMP ESRT firmware update capsule
    @retval FALSE - capsule hob is not FMP ESRT firmware update capsule
**/
BOOLEAN
CheckFmpCallerIdCapsuleHobExist(
    VOID
    );

#endif
