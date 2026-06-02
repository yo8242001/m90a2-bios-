echo off
cls

REM Don't change below items
Set BiosGuardBatchConfig=BiosGuardBatchConfig.txt

REM Variable initial
Set BiosImageName=1AWHY.BIN
Set CRB_BOARD=0x11
Set BIOS_SVN=356352
Set BiosGuardMaxSectionSize=0x100000
Set BIOS_GUARD_SL2BIN=BIOSGuardSL2BIN_PV_4285.exe
Set BIOS_GUARD_PB=BIOSGuardPB_PV_4285.exe
Set BiosGuardPriKey=AmiChipsetModulePkg\BiosGuard\BiosGuardKeys\BiosGuardPrivate.key
Set PlatformID=TIGERLAKE
Set RecoveryImageSize=33685504
Set MeudBiosSize=8519680
Set MeAlignmentSize=4259840
Set EcFwBinAlignmentSize=327680
Set EcFwBinPath=AmiChipsetModulePkg\BiosGuard\BiosGuardEcFwUpdate\DummyEcFw.bin
Set UseFTU=true

echo.
echo ##### AMI build BiosGuard image #####
echo.

REM Change directory to project root
cd ..\..\

REM Check necessary files
if not exist %BiosImageName% (
	echo Error:%BiosImageName% doesn't exist.
	goto END
)

if not exist %BiosGuardPriKey% (
	echo Error:%BiosGuardPriKey% doesn't exist.
	goto END
)

if exist %BiosGuardBatchConfig% (
	echo %BiosGuardBatchConfig% exist. Override default setting.

	FOR /F "usebackq tokens=1,2" %%G IN (%BiosGuardBatchConfig%) DO (
		if "%%G" EQU "BiosImageName" (
			Set BiosImageName=%%H
		) else if "%%G" EQU "CRB_BOARD" (
			Set /a CRB_BOARD=%%H
		) else if "%%G" EQU "BIOS_SVN" (
			Set /a BIOS_SVN=%%H
		) else if "%%G" EQU "BiosGuardMaxSectionSize" (
			Set /a BiosGuardMaxSectionSize=%%H
		) else if "%%G" EQU "BIOS_GUARD_SL2BIN" (
			Set BIOS_GUARD_SL2BIN=%%H
		) else if "%%G" EQU "BIOS_GUARD_PB" (
			Set BIOS_GUARD_PB=%%H
		) else if "%%G" EQU "BiosGuardPriKey" (
			Set BiosGuardPriKey=%%H
		) else if "%%G" EQU "PlatformID" (
			Set PlatformID=%%H
		) else if "%%G" EQU "RecoveryImageSize" (
			Set /a RecoveryImageSize=%%H
		) else if "%%G" EQU "MeudBiosSize" (
			Set /a MeudBiosSize=%%H
		) else if "%%G" EQU "MeAlignmentSize" (
			Set /a MeAlignmentSize=%%H
		) else if "%%G" EQU "EcFwBinAlignmentSize" (
			Set /a EcFwBinAlignmentSize=%%H
		) else if "%%G" EQU "EcFwBinPath" (
			Set EcFwBinPath=%%H
		) else if "%%G" EQU "UseFTU" (
            Set UseFtu=%%H
		)
	)
) else if not exist %BiosGuardBatchConfig% (
	echo %BiosGuardBatchConfig% doesn't exist. Use default settings.
	echo If you want to override default settings, please copy AmiChipsetModulePkg\BiosGuard\%BiosGuardBatchConfig% to project root and modify it for your project.
)

REM Print variable value
echo.
echo ##### Variable settings begin #####
echo.
echo BiosImageName           = %BiosImageName%
echo CRB_BOARD               = %CRB_BOARD%
echo BIOS_SVN                = %BIOS_SVN%
echo BiosGuardMaxSectionSize = %BiosGuardMaxSectionSize%
echo BIOS_GUARD_SL2BIN       = %BIOS_GUARD_SL2BIN%
echo BIOS_GUARD_PB           = %BIOS_GUARD_PB%
echo BiosGuardPriKey         = %BiosGuardPriKey%
echo PlatformID              = %PlatformID%
echo RecoveryImageSize       = %RecoveryImageSize%
echo MeudBiosSize            = %MeudBiosSize%
echo MeAlignmentSize         = %MeAlignmentSize%
echo EcFwBinAlignmentSize    = %EcFwBinAlignmentSize%
echo EcFwBinPath             = %EcFwBinPath%
echo UseFtu                  = %UseFTU%
echo.
echo ##### Variable settings end #####
echo.

if exist BiosMap.map (
	echo BiosMap.map exist. Override Build\BiosMap.map.
	echo If you don't want to override BiosMap.map, please remove BiosMap.map from project root folder.
	if not exist Build (
		mkdir Build
	)
	copy /y BiosMap.map Build\BiosMap.map
)

if not exist Build\BiosMap.map (
	echo Error:Build\BiosMap.map doesn't exist.
	echo If you don't know what is BiosMap.map, please re-build your project.
	echo And then copy it to project root folder. 
	goto END
)

echo.
pause

REM 
copy /y %BiosImageName% Build\FITc_BIOS.rom

REM Prepare Build\BiosGuardVariable.txt
echo PlatformID %PlatformID% > Build\BiosGuardVariable.txt
echo RecoveryImageSize %RecoveryImageSize% >> Build\BiosGuardVariable.txt
echo BiosGuardPriKey %BiosGuardPriKey% >> Build\BiosGuardVariable.txt
echo MeudBiosSize %MeudBiosSize% >> Build\BiosGuardVariable.txt
echo MeAlignmentSize %MeAlignmentSize% >> Build\BiosGuardVariable.txt
echo EcFwBinAlignmentSize %EcFwBinAlignmentSize% >> Build\BiosGuardVariable.txt
echo EcFwBinPath %EcFwBinPath% >> Build\BiosGuardVariable.txt
echo UseFTU %UseFtu% >> Build\BiosGuardVariable.txt

REM Generate full bios image
if %CRB_BOARD% equ 1 ( 

	call RomImage\BatchFiles\Pre-Production\Consumer_CNL_RVP_U_B.bat
	copy /y Build\AmiCrbMeRoms\CNL_RVP_U_B_Cons.map Build\AmiCrbMeRoms\BiosGuardMe.map
	echo Build\AmiCrbMeRoms\CNL_RVP_U_B_Cons.bin CNL_RVP_U_B_Cons.bin > Build\BiosGuardName.txt
    call AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL\BuildPSL.bat Build\AmiCrbMeRoms\BiosGuardMe.map Build\BiosMap.map AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL %BIOS_SVN% %BiosGuardMaxSectionSize% Build\BiosGuardName.txt Build\BiosGuardHeader.ini %BIOS_GUARD_SL2BIN% %BIOS_GUARD_PB%
	del Build\BiosGuardName.txt
	del Build\AmiCrbMeRoms\BiosGuardMe.map
	
	call RomImage\BatchFiles\Production\Consumer_CNL_RVP_U_B.bat
	copy /y Build\AmiCrbMeRoms\CNL_RVP_U_B_Cons_Prod.map Build\AmiCrbMeRoms\BiosGuardMe.map
	echo Build\AmiCrbMeRoms\CNL_RVP_U_B_Cons_Prod.bin CNL_RVP_U_B_Cons_Prod.bin > Build\BiosGuardName.txt
    call AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL\BuildPSL.bat Build\AmiCrbMeRoms\BiosGuardMe.map Build\BiosMap.map AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL %BIOS_SVN% %BiosGuardMaxSectionSize% Build\BiosGuardName.txt Build\BiosGuardHeader.ini %BIOS_GUARD_SL2BIN% %BIOS_GUARD_PB%
	del Build\BiosGuardName.txt
	del Build\AmiCrbMeRoms\BiosGuardMe.map
	
	goto AfterGenFullBiosImage
)

if %CRB_BOARD% equ 2 ( 

	call RomImage\BatchFiles\Pre-Production\Consumer_CNL_RVP_Y_B.bat
	copy /y Build\AmiCrbMeRoms\CNL_RVP_Y_B_Cons.map Build\AmiCrbMeRoms\BiosGuardMe.map
	echo Build\AmiCrbMeRoms\CNL_RVP_Y_B_Cons.bin CNL_RVP_Y_B_Cons.bin > Build\BiosGuardName.txt
    call AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL\BuildPSL.bat Build\AmiCrbMeRoms\BiosGuardMe.map Build\BiosMap.map AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL %BIOS_SVN% %BiosGuardMaxSectionSize% Build\BiosGuardName.txt Build\BiosGuardHeader.ini %BIOS_GUARD_SL2BIN% %BIOS_GUARD_PB%
	del Build\BiosGuardName.txt
	del Build\AmiCrbMeRoms\BiosGuardMe.map
	
	call RomImage\BatchFiles\Production\Consumer_CNL_RVP_Y_B.bat
	copy /y Build\AmiCrbMeRoms\CNL_RVP_Y_B_Cons_Prod.map Build\AmiCrbMeRoms\BiosGuardMe.map
	echo Build\AmiCrbMeRoms\CNL_RVP_Y_B_Cons_Prod.bin CNL_RVP_Y_B_Cons_Prod.bin > Build\BiosGuardName.txt
    call AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL\BuildPSL.bat Build\AmiCrbMeRoms\BiosGuardMe.map Build\BiosMap.map AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL %BIOS_SVN% %BiosGuardMaxSectionSize% Build\BiosGuardName.txt Build\BiosGuardHeader.ini %BIOS_GUARD_SL2BIN% %BIOS_GUARD_PB%
	del Build\BiosGuardName.txt
	del Build\AmiCrbMeRoms\BiosGuardMe.map
	
    goto AfterGenFullBiosImage
)
if %CRB_BOARD% equ 3 ( 
	
	call RomImage\BatchFiles\Pre-Production\Consumer_CFL_RVP_U_B.bat
	copy /y Build\AmiCrbMeRoms\CFL_RVP_U_B_Cons.map Build\AmiCrbMeRoms\BiosGuardMe.map
	echo Build\AmiCrbMeRoms\CFL_RVP_U_B_Cons.bin CFL_RVP_U_B_Cons.bin > Build\BiosGuardName.txt
    call AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL\BuildPSL.bat Build\AmiCrbMeRoms\BiosGuardMe.map Build\BiosMap.map AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL %BIOS_SVN% %BiosGuardMaxSectionSize% Build\BiosGuardName.txt Build\BiosGuardHeader.ini %BIOS_GUARD_SL2BIN% %BIOS_GUARD_PB%
	del Build\BiosGuardName.txt
	del Build\AmiCrbMeRoms\BiosGuardMe.map
	
	call RomImage\BatchFiles\Production\Consumer_CFL_RVP_U_B.bat
	copy /y Build\AmiCrbMeRoms\CFL_RVP_U_B_Cons_Prod.map Build\AmiCrbMeRoms\BiosGuardMe.map
	echo Build\AmiCrbMeRoms\CFL_RVP_U_B_Cons_Prod.bin CFL_RVP_U_B_Cons_Prod.bin > Build\BiosGuardName.txt
    call AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL\BuildPSL.bat Build\AmiCrbMeRoms\BiosGuardMe.map Build\BiosMap.map AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL %BIOS_SVN% %BiosGuardMaxSectionSize% Build\BiosGuardName.txt Build\BiosGuardHeader.ini %BIOS_GUARD_SL2BIN% %BIOS_GUARD_PB%
	del Build\BiosGuardName.txt
	del Build\AmiCrbMeRoms\BiosGuardMe.map
	
	goto AfterGenFullBiosImage
)
if %CRB_BOARD% equ 4 ( 

	call RomImage\BatchFiles\Pre-Production\Consumer_CFL_RVP_S_B.bat
	copy /y Build\AmiCrbMeRoms\CFL_RVP_S_B_Cons.map Build\AmiCrbMeRoms\BiosGuardMe.map
	echo Build\AmiCrbMeRoms\CFL_RVP_S_B_Cons.bin CFL_RVP_S_B_Cons.bin > Build\BiosGuardName.txt
    call AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL\BuildPSL.bat Build\AmiCrbMeRoms\BiosGuardMe.map Build\BiosMap.map AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL %BIOS_SVN% %BiosGuardMaxSectionSize% Build\BiosGuardName.txt Build\BiosGuardHeader.ini %BIOS_GUARD_SL2BIN% %BIOS_GUARD_PB%
	del Build\BiosGuardName.txt
	del Build\AmiCrbMeRoms\BiosGuardMe.map
	
	call RomImage\BatchFiles\Pre-Production\Corporate_CFL_RVP_S_B.bat
	copy /y Build\AmiCrbMeRoms\CFL_RVP_S_B_Corp.map Build\AmiCrbMeRoms\BiosGuardMe.map
	echo Build\AmiCrbMeRoms\CFL_RVP_S_B_Corp.bin CFL_RVP_S_B_Corp.bin > Build\BiosGuardName.txt
    call AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL\BuildPSL.bat Build\AmiCrbMeRoms\BiosGuardMe.map Build\BiosMap.map AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL %BIOS_SVN% %BiosGuardMaxSectionSize% Build\BiosGuardName.txt Build\BiosGuardHeader.ini %BIOS_GUARD_SL2BIN% %BIOS_GUARD_PB%
	del Build\BiosGuardName.txt
	del Build\AmiCrbMeRoms\BiosGuardMe.map
	
	call RomImage\BatchFiles\Production\Consumer_CFL_RVP_S_B.bat
	copy /y Build\AmiCrbMeRoms\CFL_RVP_S_B_Cons_Prod.map Build\AmiCrbMeRoms\BiosGuardMe.map
	echo Build\AmiCrbMeRoms\CFL_RVP_S_B_Cons_Prod.bin CFL_RVP_S_B_Cons_Prod.bin > Build\BiosGuardName.txt
    call AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL\BuildPSL.bat Build\AmiCrbMeRoms\BiosGuardMe.map Build\BiosMap.map AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL %BIOS_SVN% %BiosGuardMaxSectionSize% Build\BiosGuardName.txt Build\BiosGuardHeader.ini %BIOS_GUARD_SL2BIN% %BIOS_GUARD_PB%
	del Build\BiosGuardName.txt
	del Build\AmiCrbMeRoms\BiosGuardMe.map
	
	call RomImage\BatchFiles\Production\Corporate_CFL_RVP_S_B.bat
	copy /y Build\AmiCrbMeRoms\CFL_RVP_S_B_Corp_Prod.map Build\AmiCrbMeRoms\BiosGuardMe.map
	echo Build\AmiCrbMeRoms\CFL_RVP_S_B_Corp_Prod.bin CFL_RVP_S_B_Corp_Prod.bin > Build\BiosGuardName.txt
    call AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL\BuildPSL.bat Build\AmiCrbMeRoms\BiosGuardMe.map Build\BiosMap.map AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL %BIOS_SVN% %BiosGuardMaxSectionSize% Build\BiosGuardName.txt Build\BiosGuardHeader.ini %BIOS_GUARD_SL2BIN% %BIOS_GUARD_PB%
	del Build\BiosGuardName.txt
	del Build\AmiCrbMeRoms\BiosGuardMe.map
	
	goto AfterGenFullBiosImage
)
if %CRB_BOARD% equ 5 ( 

	call RomImage\BatchFiles\Pre-Production\Consumer_CFL_RVP_H_B.bat
	copy /y Build\AmiCrbMeRoms\CFL_RVP_H_B_Cons.map Build\AmiCrbMeRoms\BiosGuardMe.map
	echo Build\AmiCrbMeRoms\CFL_RVP_H_B_Cons.bin CFL_RVP_H_B_Cons.bin > Build\BiosGuardName.txt
    call AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL\BuildPSL.bat Build\AmiCrbMeRoms\BiosGuardMe.map Build\BiosMap.map AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL %BIOS_SVN% %BiosGuardMaxSectionSize% Build\BiosGuardName.txt Build\BiosGuardHeader.ini %BIOS_GUARD_SL2BIN% %BIOS_GUARD_PB%
	del Build\BiosGuardName.txt
	del Build\AmiCrbMeRoms\BiosGuardMe.map
	
	call RomImage\BatchFiles\Pre-Production\Corporate_CFL_RVP_H_B.bat
	copy /y Build\AmiCrbMeRoms\CFL_RVP_H_B_Corp.map Build\AmiCrbMeRoms\BiosGuardMe.map
	echo Build\AmiCrbMeRoms\CFL_RVP_H_B_Corp.bin CFL_RVP_H_B_Corp.bin > Build\BiosGuardName.txt
    call AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL\BuildPSL.bat Build\AmiCrbMeRoms\BiosGuardMe.map Build\BiosMap.map AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL %BIOS_SVN% %BiosGuardMaxSectionSize% Build\BiosGuardName.txt Build\BiosGuardHeader.ini %BIOS_GUARD_SL2BIN% %BIOS_GUARD_PB%
	del Build\BiosGuardName.txt
	del Build\AmiCrbMeRoms\BiosGuardMe.map
	
	call RomImage\BatchFiles\Production\Consumer_CFL_RVP_H_B.bat
	copy /y Build\AmiCrbMeRoms\CFL_RVP_H_B_Cons_Prod.map Build\AmiCrbMeRoms\BiosGuardMe.map
	echo Build\AmiCrbMeRoms\CFL_RVP_H_B_Cons_Prod.bin CFL_RVP_H_B_Cons_Prod.bin > Build\BiosGuardName.txt
    call AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL\BuildPSL.bat Build\AmiCrbMeRoms\BiosGuardMe.map Build\BiosMap.map AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL %BIOS_SVN% %BiosGuardMaxSectionSize% Build\BiosGuardName.txt Build\BiosGuardHeader.ini %BIOS_GUARD_SL2BIN% %BIOS_GUARD_PB%
	del Build\BiosGuardName.txt
	del Build\AmiCrbMeRoms\BiosGuardMe.map
	
	call RomImage\BatchFiles\Production\Corporate_CFL_RVP_H_B.bat
	copy /y Build\AmiCrbMeRoms\CFL_RVP_H_B_Corp_Prod.map Build\AmiCrbMeRoms\BiosGuardMe.map
	echo Build\AmiCrbMeRoms\CFL_RVP_H_B_Corp_Prod.bin CFL_RVP_H_B_Corp_Prod.bin > Build\BiosGuardName.txt
    call AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL\BuildPSL.bat Build\AmiCrbMeRoms\BiosGuardMe.map Build\BiosMap.map AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL %BIOS_SVN% %BiosGuardMaxSectionSize% Build\BiosGuardName.txt Build\BiosGuardHeader.ini %BIOS_GUARD_SL2BIN% %BIOS_GUARD_PB%
	del Build\BiosGuardName.txt
	del Build\AmiCrbMeRoms\BiosGuardMe.map
	
	goto AfterGenFullBiosImage
)
if %CRB_BOARD% equ 6 ( 
    
    call RomImage\BatchFiles\Pre-Production\Consumer_WHL_RVP_U_B.bat
    copy /y Build\AmiCrbMeRoms\WHL_RVP_U_B_Cons.map Build\AmiCrbMeRoms\BiosGuardMe.map
    echo Build\AmiCrbMeRoms\WHL_RVP_U_B_Cons.bin WHL_RVP_U_B_Cons.bin > Build\BiosGuardName.txt
    call AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL\BuildPSL.bat Build\AmiCrbMeRoms\BiosGuardMe.map Build\BiosMap.map AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL %BIOS_SVN% %BiosGuardMaxSectionSize% Build\BiosGuardName.txt Build\BiosGuardHeader.ini %BIOS_GUARD_SL2BIN% %BIOS_GUARD_PB%
    del Build\BiosGuardName.txt
    del Build\AmiCrbMeRoms\BiosGuardMe.map
    
    call RomImage\BatchFiles\Pre-Production\Corporate_WHL_RVP_U_B.bat
    copy /y Build\AmiCrbMeRoms\WHL_RVP_U_B_Corp.map Build\AmiCrbMeRoms\BiosGuardMe.map
    echo Build\AmiCrbMeRoms\WHL_RVP_U_B_Corp.bin WHL_RVP_U_B_Corp.bin > Build\BiosGuardName.txt
    call AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL\BuildPSL.bat Build\AmiCrbMeRoms\BiosGuardMe.map Build\BiosMap.map AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL %BIOS_SVN% %BiosGuardMaxSectionSize% Build\BiosGuardName.txt Build\BiosGuardHeader.ini %BIOS_GUARD_SL2BIN% %BIOS_GUARD_PB%
    del Build\BiosGuardName.txt
    del Build\AmiCrbMeRoms\BiosGuardMe.map
    
    call RomImage\BatchFiles\Production\Consumer_WHL_RVP_U_B.bat
    copy /y Build\AmiCrbMeRoms\WHL_RVP_U_B_Cons_Prod.map Build\AmiCrbMeRoms\BiosGuardMe.map
    echo Build\AmiCrbMeRoms\WHL_RVP_U_B_Cons_Prod.bin WHL_RVP_U_B_Cons_Prod.bin > Build\BiosGuardName.txt
    call AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL\BuildPSL.bat Build\AmiCrbMeRoms\BiosGuardMe.map Build\BiosMap.map AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL %BIOS_SVN% %BiosGuardMaxSectionSize% Build\BiosGuardName.txt Build\BiosGuardHeader.ini %BIOS_GUARD_SL2BIN% %BIOS_GUARD_PB%
    del Build\BiosGuardName.txt
    del Build\AmiCrbMeRoms\BiosGuardMe.map
    
    call RomImage\BatchFiles\Production\Corporate_WHL_RVP_U_B.bat
    copy /y Build\AmiCrbMeRoms\WHL_RVP_U_B_Corp_Prod.map Build\AmiCrbMeRoms\BiosGuardMe.map
    echo Build\AmiCrbMeRoms\WHL_RVP_U_B_Corp_Prod.bin WHL_RVP_U_B_Corp_Prod.bin > Build\BiosGuardName.txt
    call AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL\BuildPSL.bat Build\AmiCrbMeRoms\BiosGuardMe.map Build\BiosMap.map AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL %BIOS_SVN% %BiosGuardMaxSectionSize% Build\BiosGuardName.txt Build\BiosGuardHeader.ini %BIOS_GUARD_SL2BIN% %BIOS_GUARD_PB%
    del Build\BiosGuardName.txt
    del Build\AmiCrbMeRoms\BiosGuardMe.map
    
    goto AfterGenFullBiosImage
)
if %CRB_BOARD% equ 7 ( 
    
    call RomImage\BatchFiles\Pre-Production\Consumer_WHL_RVP_U_B.bat
    copy /y Build\AmiCrbMeRoms\WHL_RVP_U_B_Cons.map Build\AmiCrbMeRoms\BiosGuardMe.map
    echo Build\AmiCrbMeRoms\WHL_RVP_U_B_Cons.bin WHL_RVP_U_B_Cons.bin > Build\BiosGuardName.txt
    call AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL\BuildPSL.bat Build\AmiCrbMeRoms\BiosGuardMe.map Build\BiosMap.map AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL %BIOS_SVN% %BiosGuardMaxSectionSize% Build\BiosGuardName.txt Build\BiosGuardHeader.ini %BIOS_GUARD_SL2BIN% %BIOS_GUARD_PB%
    del Build\BiosGuardName.txt
    del Build\AmiCrbMeRoms\BiosGuardMe.map
    
    call RomImage\BatchFiles\Pre-Production\Corporate_WHL_RVP_U_B.bat
    copy /y Build\AmiCrbMeRoms\WHL_RVP_U_B_Corp.map Build\AmiCrbMeRoms\BiosGuardMe.map
    echo Build\AmiCrbMeRoms\WHL_RVP_U_B_Corp.bin WHL_RVP_U_B_Corp.bin > Build\BiosGuardName.txt
    call AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL\BuildPSL.bat Build\AmiCrbMeRoms\BiosGuardMe.map Build\BiosMap.map AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL %BIOS_SVN% %BiosGuardMaxSectionSize% Build\BiosGuardName.txt Build\BiosGuardHeader.ini %BIOS_GUARD_SL2BIN% %BIOS_GUARD_PB%
    del Build\BiosGuardName.txt
    del Build\AmiCrbMeRoms\BiosGuardMe.map
    
    call RomImage\BatchFiles\Production\Consumer_WHL_RVP_U_B.bat
    copy /y Build\AmiCrbMeRoms\WHL_RVP_U_B_Cons_Prod.map Build\AmiCrbMeRoms\BiosGuardMe.map
    echo Build\AmiCrbMeRoms\WHL_RVP_U_B_Cons_Prod.bin WHL_RVP_U_B_Cons_Prod.bin > Build\BiosGuardName.txt
    call AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL\BuildPSL.bat Build\AmiCrbMeRoms\BiosGuardMe.map Build\BiosMap.map AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL %BIOS_SVN% %BiosGuardMaxSectionSize% Build\BiosGuardName.txt Build\BiosGuardHeader.ini %BIOS_GUARD_SL2BIN% %BIOS_GUARD_PB%
    del Build\BiosGuardName.txt
    del Build\AmiCrbMeRoms\BiosGuardMe.map
    
    call RomImage\BatchFiles\Production\Corporate_WHL_RVP_U_B.bat
    copy /y Build\AmiCrbMeRoms\WHL_RVP_U_B_Corp_Prod.map Build\AmiCrbMeRoms\BiosGuardMe.map
    echo Build\AmiCrbMeRoms\WHL_RVP_U_B_Corp_Prod.bin WHL_RVP_U_B_Corp_Prod.bin > Build\BiosGuardName.txt
    call AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL\BuildPSL.bat Build\AmiCrbMeRoms\BiosGuardMe.map Build\BiosMap.map AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL %BIOS_SVN% %BiosGuardMaxSectionSize% Build\BiosGuardName.txt Build\BiosGuardHeader.ini %BIOS_GUARD_SL2BIN% %BIOS_GUARD_PB%
    del Build\BiosGuardName.txt
    del Build\AmiCrbMeRoms\BiosGuardMe.map
    
    goto AfterGenFullBiosImage
)

if %CRB_BOARD% equ 8 ( 

    call RomImage\BatchFiles\Pre-Production\Consumer_CFL_RVP_S82_B.bat
    copy /y Build\AmiCrbMeRoms\CFL_RVP_S82_B_Cons.map Build\AmiCrbMeRoms\BiosGuardMe.map
    echo Build\AmiCrbMeRoms\CFL_RVP_S82_B_Cons.bin CFL_RVP_S82_B_Cons.bin > Build\BiosGuardName.txt
    call AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL\BuildPSL.bat Build\AmiCrbMeRoms\BiosGuardMe.map Build\BiosMap.map AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL %BIOS_SVN% %BiosGuardMaxSectionSize% Build\BiosGuardName.txt Build\BiosGuardHeader.ini %BIOS_GUARD_SL2BIN% %BIOS_GUARD_PB%
    del Build\BiosGuardName.txt
    del Build\AmiCrbMeRoms\BiosGuardMe.map
    
    call RomImage\BatchFiles\Pre-Production\Corporate_CFL_RVP_S82_B.bat
    copy /y Build\AmiCrbMeRoms\CFL_RVP_S82_B_Corp.map Build\AmiCrbMeRoms\BiosGuardMe.map
    echo Build\AmiCrbMeRoms\CFL_RVP_S82_B_Corp.bin CFL_RVP_S82_B_Corp.bin > Build\BiosGuardName.txt
    call AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL\BuildPSL.bat Build\AmiCrbMeRoms\BiosGuardMe.map Build\BiosMap.map AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL %BIOS_SVN% %BiosGuardMaxSectionSize% Build\BiosGuardName.txt Build\BiosGuardHeader.ini %BIOS_GUARD_SL2BIN% %BIOS_GUARD_PB%
    del Build\BiosGuardName.txt
    del Build\AmiCrbMeRoms\BiosGuardMe.map
    
    call RomImage\BatchFiles\Production\Consumer_CFL_RVP_S82_B.bat
    copy /y Build\AmiCrbMeRoms\CFL_RVP_S82_B_Cons_Prod.map Build\AmiCrbMeRoms\BiosGuardMe.map
    echo Build\AmiCrbMeRoms\CFL_RVP_S82_B_Cons_Prod.bin CFL_RVP_S82_B_Cons_Prod.bin > Build\BiosGuardName.txt
    call AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL\BuildPSL.bat Build\AmiCrbMeRoms\BiosGuardMe.map Build\BiosMap.map AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL %BIOS_SVN% %BiosGuardMaxSectionSize% Build\BiosGuardName.txt Build\BiosGuardHeader.ini %BIOS_GUARD_SL2BIN% %BIOS_GUARD_PB%
    del Build\BiosGuardName.txt
    del Build\AmiCrbMeRoms\BiosGuardMe.map
    
    call RomImage\BatchFiles\Production\Corporate_CFL_RVP_S82_B.bat
    copy /y Build\AmiCrbMeRoms\CFL_RVP_S82_B_Corp_Prod.map Build\AmiCrbMeRoms\BiosGuardMe.map
    echo Build\AmiCrbMeRoms\CFL_RVP_S82_B_Corp_Prod.bin CFL_RVP_S82_B_Corp_Prod.bin > Build\BiosGuardName.txt
    call AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL\BuildPSL.bat Build\AmiCrbMeRoms\BiosGuardMe.map Build\BiosMap.map AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL %BIOS_SVN% %BiosGuardMaxSectionSize% Build\BiosGuardName.txt Build\BiosGuardHeader.ini %BIOS_GUARD_SL2BIN% %BIOS_GUARD_PB%
    del Build\BiosGuardName.txt
    del Build\AmiCrbMeRoms\BiosGuardMe.map
    
    goto AfterGenFullBiosImage
)

if %CRB_BOARD% equ 9 ( 

    call RomImage\BatchFiles\Pre-Production\Consumer_CFL_RVP_H82_B.bat
    copy /y Build\AmiCrbMeRoms\CFL_RVP_H82_B_Cons.map Build\AmiCrbMeRoms\BiosGuardMe.map
    echo Build\AmiCrbMeRoms\CFL_RVP_H82_B_Cons.bin CFL_RVP_H82_B_Cons.bin > Build\BiosGuardName.txt
    call AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL\BuildPSL.bat Build\AmiCrbMeRoms\BiosGuardMe.map Build\BiosMap.map AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL %BIOS_SVN% %BiosGuardMaxSectionSize% Build\BiosGuardName.txt Build\BiosGuardHeader.ini %BIOS_GUARD_SL2BIN% %BIOS_GUARD_PB%
    del Build\BiosGuardName.txt
    del Build\AmiCrbMeRoms\BiosGuardMe.map
    
    call RomImage\BatchFiles\Pre-Production\Corporate_CFL_RVP_H82_B.bat
    copy /y Build\AmiCrbMeRoms\CFL_RVP_H82_B_Corp.map Build\AmiCrbMeRoms\BiosGuardMe.map
    echo Build\AmiCrbMeRoms\CFL_RVP_H82_B_Corp.bin CFL_RVP_H82_B_Corp.bin > Build\BiosGuardName.txt
    call AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL\BuildPSL.bat Build\AmiCrbMeRoms\BiosGuardMe.map Build\BiosMap.map AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL %BIOS_SVN% %BiosGuardMaxSectionSize% Build\BiosGuardName.txt Build\BiosGuardHeader.ini %BIOS_GUARD_SL2BIN% %BIOS_GUARD_PB%
    del Build\BiosGuardName.txt
    del Build\AmiCrbMeRoms\BiosGuardMe.map
    
    call RomImage\BatchFiles\Production\Consumer_CFL_RVP_H82_B.bat
    copy /y Build\AmiCrbMeRoms\CFL_RVP_H82_B_Cons_Prod.map Build\AmiCrbMeRoms\BiosGuardMe.map
    echo Build\AmiCrbMeRoms\CFL_RVP_H82_B_Cons_Prod.bin CFL_RVP_H82_B_Cons_Prod.bin > Build\BiosGuardName.txt
    call AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL\BuildPSL.bat Build\AmiCrbMeRoms\BiosGuardMe.map Build\BiosMap.map AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL %BIOS_SVN% %BiosGuardMaxSectionSize% Build\BiosGuardName.txt Build\BiosGuardHeader.ini %BIOS_GUARD_SL2BIN% %BIOS_GUARD_PB%
    del Build\BiosGuardName.txt
    del Build\AmiCrbMeRoms\BiosGuardMe.map
    
    call RomImage\BatchFiles\Production\Corporate_CFL_RVP_H82_B.bat
    copy /y Build\AmiCrbMeRoms\CFL_RVP_H82_B_Corp_Prod.map Build\AmiCrbMeRoms\BiosGuardMe.map
    echo Build\AmiCrbMeRoms\CFL_RVP_H82_B_Corp_Prod.bin CFL_RVP_H82_B_Corp_Prod.bin > Build\BiosGuardName.txt
    call AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL\BuildPSL.bat Build\AmiCrbMeRoms\BiosGuardMe.map Build\BiosMap.map AmiChipsetModulePkg\BiosGuard\BiosGuardPubKeysAndBuildPSL %BIOS_SVN% %BiosGuardMaxSectionSize% Build\BiosGuardName.txt Build\BiosGuardHeader.ini %BIOS_GUARD_SL2BIN% %BIOS_GUARD_PB%
    del Build\BiosGuardName.txt
    del Build\AmiCrbMeRoms\BiosGuardMe.map
    
    goto AfterGenFullBiosImage
)

cd ..\..\
echo Error:Bad CRB_BOARD number(%CRB_BOARD%)
goto END
:AfterGenFullBiosImage


:END
cd AmiChipsetModulePkg\BiosGuard