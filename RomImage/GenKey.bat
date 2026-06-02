
REM Variable initial
set CheckMeuError=0

if exist ..\..\..\Build\Token.h (
    FOR /F "usebackq tokens=2,3" %%G IN (..\..\..\Build\Token.h) DO (
        if "%%G" EQU "CHECK_MEU_ERROR" (
            Set CheckMeuError=%%H
        )
    )    
)

if exist ..\..\AmiCrbKeys\ami_crb_priv_key.pem (
    copy ..\..\AmiCrbKeys\ami_crb_priv_key.pem .
)

if exist ..\..\AmiCrbKeys\ami_crb_pub_key.pem (
    copy ..\..\AmiCrbKeys\ami_crb_pub_key.pem .
)

copy .\MeuXmlFiles\meu_config.xml
copy .\MeuXmlFiles\OEMKeyManifest.xml

meu.exe -keyhash ami_crb_pub_key -key ami_crb_pub_key.pem && (
    echo meu key hash successful
) || (
    echo meu key hash  failed, please check your KEY.
    if %CheckMeuError% EQU 1 (
        exit
    )
)
