//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************


/** @file 
EsrtConfigPreserve.c

Responsible for preserving setup configuration in ESRT flash update

*/

//************************************************************************
//					Include Section
//************************************************************************
#include "Token.h"


/**
Returns ENABLE_FV_BCP_SUPPORT token value

@param void

@retval BOOLEAN

**/

BOOLEAN FVDataAccessType ()
{
#ifdef ENABLE_FV_BCP_SUPPORT
    return ENABLE_FV_BCP_SUPPORT;
#else
	return 0;
#endif  
    
}

/**
Returns FLASHDATA_SIZE_BCP token value

@param void

@retval BOOLEAN

**/

UINTN FVFlashDataSize ()
{
#ifdef FLASHDATA_SIZE_BCP
    return FLASHDATA_SIZE_BCP;
#else
	return 0;
#endif 
    
}

/**
Returns FLASH_BLOCK_SIZE token value

@param void

@retval BOOLEAN

**/

UINTN FVFlashBlockSize ()
{
#ifdef FLASH_BLOCK_SIZE
    return FLASH_BLOCK_SIZE;
#else
	return 0;
#endif 

}

/**
Returns FV_BCP_OFFSET token value

@param void

@retval BOOLEAN

**/

UINTN FVBCPVolumeOffset ()
{
#ifdef FV_BCP_OFFSET
    return FV_BCP_OFFSET;
#else
	return 0;
#endif 

}

/**
Returns FV_BCP_SIZE token value

@param void

@retval BOOLEAN

**/

UINTN FVBCPVolumeSize ()
{
#ifdef FV_BCP_SIZE
    return FV_BCP_SIZE;
#else
	return 0;
#endif 

}


