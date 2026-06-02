@echo off

setlocal enabledelayedexpansion

SET ORIGINAL_PATH=%cd%
SET ROMIMAGE_PATH=%cd%
SET PASSWORD=P@ssw0rd
SET OPENSSL_SIZE=3072

SET AMI_PRIV_KEY_NAME=ami_crb_priv_key.pem
SET AMI_PUB_KEY_NAME=ami_crb_pub_key.pem

if not "%1" == "" (
    SET ROMIMAGE_PATH=%ROMIMAGE_PATH%\%1
)

pushd %ORIGINAL_PATH%

cd %ROMIMAGE_PATH%

attrib /S /D -r

if exist AmiCrbKeys (
    echo AmiCrbKeys
) else (
    mkdir AmiCrbKeys
)

if not exist ..\AmiChipsetModulePkg\FIT\BootGuardKeys\KmPEM.key (
    if not exist AmiCrbKeys\%AMI_PRIV_KEY_NAME% (
        openssl\openssl.exe genrsa -passout pass:%PASSWORD% -out AmiCrbKeys\%AMI_PRIV_KEY_NAME% %OPENSSL_SIZE%
    ) else (
        call openssl\openssl.exe rsa -in AmiCrbKeys\%AMI_PRIV_KEY_NAME% -check
        if !ERRORLEVEL! NEQ 0 (
            echo Transfor key format from DER to PEM.
            openssl\openssl.exe rsa -inform der -in AmiCrbKeys\%AMI_PRIV_KEY_NAME% -outform pem -out AmiCrbKeys\%AMI_PRIV_KEY_NAME%
        ) 
    )
) else (
    copy ..\AmiChipsetModulePkg\FIT\BootGuardKeys\KmPEM.key AmiCrbKeys\%AMI_PRIV_KEY_NAME%
    call openssl\openssl.exe rsa -in AmiCrbKeys\%AMI_PRIV_KEY_NAME% -check
    echo !ERRORLEVEL!
    if !ERRORLEVEL! NEQ 0 (
        echo Transfor key format from DER to PEM.
        openssl\openssl.exe rsa -inform der -in AmiCrbKeys\%AMI_PRIV_KEY_NAME% -outform pem -out AmiCrbKeys\%AMI_PRIV_KEY_NAME%
    )        
)
openssl\openssl.exe rsa -in AmiCrbKeys\%AMI_PRIV_KEY_NAME% -pubout -out AmiCrbKeys\%AMI_PUB_KEY_NAME%

popd
