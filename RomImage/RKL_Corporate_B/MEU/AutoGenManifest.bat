if exist ..\..\AmiCrbKeys\ami_crb_priv_key.pem (
    copy ..\..\AmiCrbKeys\ami_crb_priv_key.pem .
)
if exist ..\..\AmiCrbKeys\ami_crb_pub_key.pem (
    copy ..\..\AmiCrbKeys\ami_crb_pub_key.pem .
)
copy .\MeuXmlFiles\meu_config.xml
copy .\MeuXmlFiles\OEMKeyManifest.xml
meu.exe -keyhash ami_crb_pub_key -key ami_crb_pub_key.pem
meu.exe -f OEMKeyManifest.xml -o AmiCrbOEMP.bin -u1 . -key ami_crb_priv_key.pem -w out

copy /y ami_crb_pub_key.bin ..\Components\
copy /y ami_crb_pub_key.txt ..\Components\
copy /y AmiCrbOEMP.bin ..\Components\
del ami_crb_*
del AmiCrbOEMP.bin
del meu_config.xml
del OEMKeyManifest.xml
