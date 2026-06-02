;***********************************************************************
;*                                                                     *
;*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
;*                                                                     *
;*      All rights reserved. Subject to AMI licensing agreement.       *
;*                                                                     *
;***********************************************************************
INCLUDE Token.equ

.686p
.model  small
.data
     db '_IBB'
     dw MKF_ECROT_BIOS_SVN
     dw MKF_IBB_REGION_BLOCKS
     dd MKF_IBB_REGION_OFFSET
     dd MKF_TheFirstSig_OFFSET
     db 'WBIO'
     dw MKF_ECROT_BIOS_SVN
     dw MKF_WBIO_REGION_BLOCKS
     dd MKF_WBIO_REGION_OFFSET
     dd MKF_TheSecondSig_OFFSET
end
