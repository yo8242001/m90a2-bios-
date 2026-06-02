if NOT exist BpmPEM.key (
	keygen.exe BpmPEM.key BpmPEM_a.key 0x10001
	del BpmPEM_a.key
)

if NOT exist KmPEM.key (
	if exist ..\..\..\RomImage\AmiCrbKeys\ami_crb_priv_key.pem (
		copy ..\..\..\RomImage\AmiCrbKeys\ami_crb_priv_key.pem KmPEM.key
	) else (
		keygen.exe KmPEM.key KmPEM_a.key 0x10001
		del KmPEM_a.key
	)
)

cd ..

FitTools\CryptoCon.exe -w -u -k BootGuardKeys\BpmPEM.key -o BootGuardKeys\BpmModulus.key
FitTools\CryptoCon.exe -w -u -k BootGuardKeys\KmPEM.key -o BootGuardKeys\KmModulus.key

cd BootGuardKeys

