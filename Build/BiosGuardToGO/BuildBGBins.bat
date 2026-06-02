REM Please modify that Build\BGFile1.map, proivde the input files.
REM then run this bat files.
REM .
Tools\BuildBiosGuardBin.exe -m Build\BGFile1.map -w Build\BuildBiosGuard -b 356352 -s 0x100000 -o Build\BiosGuardHeader.ini -t1 BIOSGuardSL2BIN.exe -t2 BIOSGuardPB.exe
