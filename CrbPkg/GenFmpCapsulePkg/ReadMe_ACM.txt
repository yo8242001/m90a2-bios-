How to generate ACM FMP binary

1. Build the BIOS and copy the file into CrbPkg\GenFmpCapsulePkg.
   - Please copy Build\ACM.BIN to CrbPkg\GenFmpCapsulePkg.
2. Run CrbPkg\GenFmpCapsulePkg\GenFmpCapsuleKey\GenKey.bat to generate the keys. (This step can be skipped if the keys have been generated)
3. Run the GenCapsuleAcm.bat to generate ACM FMP binary, usage: GenCapsuleAcm.bat [FMP Payload] [ACM Build Version] [Output Path]
   [Example]
       GenCapsuleAcm.bat ACM.BIN 010E02 ACM
4. Update the PcdFmpDevicePkcs7CertBufferXdr according to the TestRoot.cer.gFmpDevicePkgTokenSpaceGuid.PcdFmpDevicePkcs7CertBufferXdr.inc (this file will be generated in the step2)
   in the CRB.sdl. (This step can be skipped if the keys have been generated)
5. Rebuild the BIOS. (This step can be skipped if PcdFmpDevicePkcs7CertBufferXdr has no change)