@echo off

SET ORIGINAL_PATH=%cd%
SET ROMIMAGE_PATH=%cd%
SET MEU_TOOL_PATH=%2
SET AMI_CRB_OEMP_DIR=%3


if not "%1" == "" (
    SET ROMIMAGE_PATH=%ROMIMAGE_PATH%\%1
)

pushd %ORIGINAL_PATH%

cd %ROMIMAGE_PATH%

attrib /S /D -r

pushd %ROMIMAGE_PATH%

if not "%MEU_TOOL_PATH%" == "" (
    cd %ORIGINAL_PATH%\%MEU_TOOL_PATH%
    call ..\..\GenKey.bat
    fc /b .\ami_crb_pub_key.txt ..\Components\ami_crb_pub_key.txt > nul
    if errorlevel 1 (
      call ..\..\AutoGenManifest.bat
      if exist ..\..\ReSignISHC.bat (
          call ..\..\ReSignISHC.bat
      )
    )
    call ..\..\CleanMeu.bat    
)
popd

popd
