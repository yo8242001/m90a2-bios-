if NOT exist BpmPEM.key (
	..\FitTools\openssl.exe genrsa -out BpmPEM.key 3072
)

if NOT exist KmPEM.key (
	if exist ..\..\..\RomImage\AmiCrbKeys\ami_crb_priv_key.pem (
		copy ..\..\..\RomImage\AmiCrbKeys\ami_crb_priv_key.pem KmPEM.key
	) else (
		..\FitTools\openssl.exe genrsa -out KmPEM.key 3072
	)
)

cd ..

FitTools\CryptoCon.exe -w -u -k BootGuardKeys\BpmPEM.key -o BootGuardKeys\BpmModulus.key
FitTools\CryptoCon.exe -w -u -k BootGuardKeys\KmPEM.key -o BootGuardKeys\KmModulus.key

cd BootGuardKeys

