@echo ---- FwCapsule: build extended rom map 'RomLayoutEx.bin':
FWBuild Build\RocketLake\RELEASE_VS2015\FV\AMIROM.fd /s /m Build\RomLayoutEx.bin

@echo ----MOD_FWCAPSULE_HDR_FFS: update 'AMIROM.fd' with extended rom map 'RomLayoutEx.bin':
AmiCryptoPkg\Utils\CryptoCon -m -r Build\RomLayoutEx.bin -c Keys\FW\priKey -k Keys\FW\priKey -f Build\RocketLake\RELEASE_VS2015\FV\AMIROM.fd -o Build\RocketLake\RELEASE_VS2015\FV\AMIROM.fd

@echo ---- Create signed BIOS image 'IMAGEM3L.cap':
AmiCryptoPkg\Utils\CryptoCon -c Keys\FW\priKey -k Keys\FW\priKey -y -n -f Build\RocketLake\RELEASE_VS2015\FV\AMIROM.fd -o IMAGEM3L.cap

@echo ---- Verify BIOS signature:
AmiCryptoPkg\Utils\CryptoCon -v2 -n -f IMAGEM3L.cap

