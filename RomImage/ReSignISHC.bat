REM --------------------------------------------------
REM Resign the ISH bin with privkey.pem
REM --------------------------------------------------

REM Variable initial
set CheckMeuError=0

if exist ..\..\..\Build\Token.h (
    FOR /F "usebackq tokens=2,3" %%G IN (..\..\..\Build\Token.h) DO (
        if "%%G" EQU "CHECK_MEU_ERROR" (
            Set CheckMeuError=%%H
        )
    )    
)

copy ..\Components\ISHC.bin .

meu.exe -resign -f ISHC.bin -o SISHC.bin -key ami_crb_priv_key.pem && (
    echo Resign ISHC.bin successful
) || (
    echo Resign ISHC.bin failed, please check your KEY or ISH bin.
    if %CheckMeuError% EQU 1 (
        exit
    )
)

copy /y SISHC.bin ..\Components\ISHC.bin
del ISHC.bin
del SISHC.bin
