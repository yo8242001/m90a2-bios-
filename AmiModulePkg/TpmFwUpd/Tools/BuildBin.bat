::REM %1: Version, %2: Version String, %3: Lowest support version, %4: TPM Vender UEFI FMP Driver
::REM %5: TPM Vender FMP update Binary, %6: Private Key, %7: Public Key
::REM %8: AMI TPM FMP Update UEFI Driver
::REM Output FMP UEFI Update Bin:"FmpAuthImg.bin", ESRT Capsule File:"EsrtFmpAuthImg.bin"
EzPkgUpdImg.exe -pkgFmpHdr -FuImgFwVer %1 -FuImgFwVerStr %2 -FuLowUpdVer %3 -OutPkgFile FuHdrPl.bin
EzPkgUpdImg.exe -pkgFmpPlImg -OutPkgFile FmplImg.bin -BinFmpDrv %4 -BinFmpData %5 -BinFmpPlHdr FuHdrPl.bin
CryptoCon.exe -s -k %6 -f FmPlImg.bin -o FmpAuthSign.bin
EzPkgUpdImg.exe -pkgAuthImg -OutPkgFile FmpAuthImg.bin -BinFmpPlImg FmplImg.bin -BinPubKey %7 -BinSign FmpAuthSign.bin
EzPkgUpdImg.exe -pkgFmpPlImg -OutPkgFile FmplImg.bin -BinFmpDrv %8 -BinFmpData FmpAuthImg.bin -BinFmpPlHdr FuHdrPl.bin
CryptoCon.exe -s -k %6 -f FmPlImg.bin -o FmpAuthSign.bin
EzPkgUpdImg.exe -pkgAuthImg -OutPkgFile EsrtFmpAuthImg.bin -BinFmpPlImg FmplImg.bin -BinPubKey %7 -BinSign FmpAuthSign.bin
