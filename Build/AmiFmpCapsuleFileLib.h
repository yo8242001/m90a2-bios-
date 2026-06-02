//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

#ifndef _AMI_FMP_CAPSULE_FILE_LIB_H_
#define _AMI_FMP_CAPSULE_FILE_LIB_H_

/**
    Write Capsule image file to disk
    
    @param[in] Image                  Pointers to Capsule image file.
    @param[in] CapsuleImageSize       Capsule image file size.
    
    @retval EFI_SUCCESS               Wrote the file successfully.
    @retval Others                    Failed to write the file.

**/
EFI_STATUS
FmpSaveCapsuleToDisk (
    IN  UINT8               *Image,
    IN  UINTN               CapsuleImageSize
    );

/**
    Delete Capsule image file from disk
    
    @param[in]                        None
    
    @retval EFI_SUCCESS               Delete the file successfully.
    @retval Others                    Failed to delete the file.

**/
EFI_STATUS
FmpDeleteCapsuleFromDisk (
    VOID
    );

/**
    Read Capsule image file from disk
    
    @param[out] Buffer                Address of the buffer to which file is read.
    @param[out] BufferSize            The size of Buffer.
    
    @retval EFI_SUCCESS               Read the file successfully.
    @retval Others                    Failed to read the file.

**/
EFI_STATUS
FmpReadCapsuleFromDisk (
    OUT VOID       **Buffer,
    OUT UINTN      *BufferSize
    );
//EIP602032 [Lenovo][USI][M90a2] M.2 drive doesn't list in system summary under setup page >>++
/**
  Save current ME FMP Capsule as ME recovery capsule.

  @param[in] PayloadImage       Pointer to ME FMP payload image (FMP image header is stripped off).
  @param[in] PayloadImageSize   The size of PayloadImage.

  @retval  EFI_SUCCESS    Successfully backed up necessary files on external storage.
  @retval  Others         Failed to back up necessary files.

**/
EFI_STATUS
AmiSaveMeRecoveryCapsule (
  IN VOID                         *PayloadImage,
  IN UINTN                        PayloadImageSize
  );

/**
  Search for ME recovery capsule on storage.

  @retval  EFI_SUCCESS    Successfully read recovery capsule.
  @retval  Others         Failed to read recovery capsules.

**/
EFI_STATUS
AmiIsMeRecoveryCapsuleExistOnStorage (
  OUT VOID       **Buffer,
  OUT UINTN      *BufferSize
  );

/**
  Replace MeRecovCap with MeRecovCapNew upon successful capsule update.


  @retval  EFI_SUCCESS    Successfully old recovery capsule with new recovery capsule.
  @retval  Others         Failed to sync old/new recovery capsules.

**/
EFI_STATUS
AmiSyncMeRecoveryCapsules (
  VOID
  );
//EIP602032 [Lenovo][USI][M90a2] M.2 drive doesn't list in system summary under setup page <<++

#endif
