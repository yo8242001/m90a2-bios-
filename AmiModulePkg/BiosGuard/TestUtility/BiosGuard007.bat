echo off
cls

Set /a file_Number=0
Set PRIVATE_KEY_FILENAME=..\BiosGuardKeys\BiosGuardPrivate.key
Set CUTROM=..\Tools\CutRom.exe
Set BIOS_GUARD_CRYPTCON=..\Tools\BiosGuardCryptoCon.exe
Set /a SIGNATURE_SIZE=256

if exist filelist.txt (
	del filelist.txt
)

forfiles /p . /m *.bin /c "cmd /c echo @file @fsize >> filelist.txt"

if not exist filelist.txt (
	goto Exit
)

FOR /F "usebackq tokens=1,2" %%G IN ("filelist.txt") DO (
	set BiosGuardImage=%%~G
	Set BiosGuardImageSize=%%H
	goto Next
)
goto exit

:Next
echo BiosGuardImage=%BiosGuardImage%
echo BiosGuardImageSize=%BiosGuardImageSize%

Set /a SIGN_LENGTH=%BiosGuardImageSize%-%SIGNATURE_SIZE%

PatchBiosGuardRom.exe %BiosGuardImage%

%CUTROM% %BiosGuardImage% Temp.bin 0 %SIGN_LENGTH%
%BIOS_GUARD_CRYPTCON% -s -k %PRIVATE_KEY_FILENAME% -f Temp.bin -o signature.bin
del %BiosGuardImage%
copy /b Temp.bin+signature.bin %BiosGuardImage%
del Temp.bin
del signature.bin

:Next_loop
Set /a file_Number+=1
FOR /F "skip=%file_Number% usebackq tokens=1,2" %%G IN ("filelist.txt") DO (
	set BiosGuardImage=%%~G
	Set BiosGuardImageSize=%%H
	goto Next
)

:Exit
if exist filelist.txt (
	del filelist.txt
)
