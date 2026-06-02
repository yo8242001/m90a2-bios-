@ECHO OFF

cls

cd ..\..\..\

echo.
echo ##### Boot Guard Resign Start #####
echo.

Set ResignTool=AmiChipsetModulePkg\FIT\FitTools\BpmKmGen.exe
Set ResignBios=Build\FITc_BIOS.rom
Set FitToolsPath=AmiChipsetModulePkg\FIT\FitTools
Set BpmKey=AmiChipsetModulePkg\FIT\BootGuardKeys\BpmPEM.key
Set KmKey=AmiChipsetModulePkg\FIT\BootGuardKeys\KmPEM.key
Set FvAmKey=AmiChipsetModulePkg\FIT\BootGuardKeys\BpmPEM.key

%ResignTool% -RESIGN %ResignBios% %FitToolsPath% %BpmKey% %KmKey% %FvAmKey%

echo.
echo ##### Boot Guard Resign End #####
echo.

cd AmiChipsetModulePkg\FIT\FitTools