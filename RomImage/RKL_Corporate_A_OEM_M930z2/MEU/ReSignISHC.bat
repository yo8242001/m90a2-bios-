REM --------------------------------------------------
REM Resign the ISH bin with privkey.pem
REM --------------------------------------------------
copy ..\Components\ISHC.bin .

if exist ..\..\AmiCrbKeys\ami_crb_priv_key.pem (
    copy ..\..\AmiCrbKeys\ami_crb_priv_key.pem .
)
copy .\MeuXmlFiles\meu_config.xml .
meu.exe -resign -f ISHC.bin -o SISHC.bin -key ami_crb_priv_key.pem && (
  echo Resign ISHC.bin successful
) || (
  echo Resign ISHC.bin failed, please check your KEY or ISH bin.
  exit
)

copy /y SISHC.bin ..\Components\ISHC.bin
del ami_crb_priv_key.pem
del meu_config.xml
del ISHC.bin
del SISHC.bin
del meu.log
del out\meu.log
rmdir out