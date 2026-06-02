meu.exe -f OEMKeyManifest.xml -o AmiCrbOEMP.bin -u1 . -key ami_crb_priv_key.pem -w out

copy /y ami_crb_pub_key.bin ..\Components\
copy /y ami_crb_pub_key.txt ..\Components\
copy /y AmiCrbOEMP.bin ..\Components\
del AmiCrbOEMP.bin
del out\meu.log
rmdir out
