How to generate MCU FMP binary

1. Build the BIOS and copy the file into CrbPkg\GenFmpCapsulePkg.
   - Please copy M0190660_000000XX.pdb to CrbPkg\GenFmpCapsulePkg.
2. Run CrbPkg\GenFmpCapsulePkg\GenFmpCapsuleKey\GenKey.bat to generate the keys. (This step can be skipped if the keys have been generated)
3. Run the GenCapsuleMcu.bat to generate MCU FMP binary, usage: GenCapsuleMcu.bat [FMP Payload] [MCU Build Version] [Output Path]
   [Example]
       GenCapsuleMcu.bat M0190660_00000006.pdb 6 MCU
4. Update the PcdFmpDevicePkcs7CertBufferXdr according to the TestRoot.cer.gFmpDevicePkgTokenSpaceGuid.PcdFmpDevicePkcs7CertBufferXdr.inc (this file will be generated in the step2)
   in the CRB.sdl. (This step can be skipped if the keys have been generated)
5. Rebuild the BIOS. (This step can be skipped if PcdFmpDevicePkcs7CertBufferXdr has no change)