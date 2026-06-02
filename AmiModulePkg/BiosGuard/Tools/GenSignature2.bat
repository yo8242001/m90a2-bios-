set INPUT_SIG_FILE=%1
set OUTPUT_SIG_FILE=%2
set ROMLAYOUT_FILE=%3

REM ********************************************************************************* 
REM Create RSASSA-PKCS#1v1.5 Signature out.sig of file.bin
REM ********************************************************************************* 

SET /A ARGS_COUNT=0    
FOR %%A in (%*) DO SET /A ARGS_COUNT+=1    
ECHO %ARGS_COUNT%

IF %ARGS_COUNT% == 3 goto SIGN2
IF %ARGS_COUNT% == 2 goto SIGN1

:SIGN1
ECHO 'old way'
AmiModulePkg\BiosGuard\Tools\BiosGuardCryptoCon.exe -s -k AmiModulePkg\BiosGuard\BiosGuardKeys\BiosGuardPrivate.key -f %INPUT_SIG_FILE% -o %OUTPUT_SIG_FILE%

goto END

:SIGN2
ECHO 'New way'
AmiModulePkg\BiosGuard\Tools\BiosGuardCryptoCon.exe -r %ROMLAYOUT_FILE% -c AmiModulePkg\BiosGuard\BiosGuardKeys\BiosGuardPrivate.key -k AmiModulePkg\BiosGuard\BiosGuardKeys\BiosGuardPrivate.key -l 4096 -f %INPUT_SIG_FILE% -o TempTest2.bin
REM AmiModulePkg\BiosGuard\Tools\BiosGuardCryptoCon.exe -c AmiModulePkg\BiosGuard\BiosGuardKeys\BiosGuardPrivate.key -k AmiModulePkg\BiosGuard\BiosGuardKeys\BiosGuardPrivate.key -l 4096 -f TempTest.bin -o TempTest2.bin
Split.exe -f TempTest2.bin -s 4096 -o %OUTPUT_SIG_FILE%
REM del TempTest.bin
del TempTest2.bin
del TempTest2.bin2

:END
