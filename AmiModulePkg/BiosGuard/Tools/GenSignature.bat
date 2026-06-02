set INPUT_SIG_FILE=%1
set OUTPUT_SIG_FILE=%2
REM ********************************************************************************* 
REM  Create PFAT Update pkg Certificate header
REM ********************************************************************************* 
AmiModulePkg\BiosGuard\Tools\BiosGuardCryptoCon.exe -z -k AmiModulePkg\BiosGuard\BiosGuardKeys\BiosGuardPrivate.key -f %INPUT_SIG_FILE% -o %OUTPUT_SIG_FILE% -s

