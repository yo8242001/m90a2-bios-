for %%i in (Input\*.map) do (
    echo %%i
    echo %%~ni
    echo Input\%%~ni.bin %%~ni.bin > BiosGuardName.txt
Tools\AutoCreateBiosGuard.exe --MeBiosMap -b Build\BiosMap.map -f Input\%%~ni.map -m Build\BuildBiosGuardMemapElink.h -o Build\MeBiosMap.map
call Tools\BuildPSL.exe --MeBios -m Build\MeBiosMap.map -w Build\BuildBiosGuard -b 356352 -s 0x100000 -n BiosGuardName.txt -o Build\BiosGuardHeader.ini -t1 BIOSGuardSL2BIN.exe -t2 BIOSGuardPB.exe
)
