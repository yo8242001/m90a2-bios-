set RELATIVE_BUILD_DIR=..\..\Build

for %%I in (%1) do (
    set FIT_FOLDER_NAME=%%~dpI
    set FIT_XML_FILE_NAME=%%~nxI
    set IFWI_FILE_NAME=%%~nI.bin
    set FIRMWARE_UPDATE_FILE_NAME=%%~nI_FWUpdate.bin
)

pushd %FIT_FOLDER_NAME%
if exist %RELATIVE_BUILD_DIR%\AmiCrbMeRoms\%IFWI_FILE_NAME% (
    echo Has same XML file name define in FIT_XML_FILES to stop GenBiosBinary.bat
    exit /b 1
) else (
    fit -o %RELATIVE_BUILD_DIR%\AmiCrbMeRoms\%IFWI_FILE_NAME% -ofwu %RELATIVE_BUILD_DIR%\AmiCrbMeRoms\%FIRMWARE_UPDATE_FILE_NAME% -f %FIT_XML_FILE_NAME% -b

    if exist fit.log del fit.log
    if exist %RELATIVE_BUILD_DIR%\AmiCrbMeRoms\Int RD /S /Q %RELATIVE_BUILD_DIR%\AmiCrbMeRoms\Int

    if exist PatchRom.bat (
        call PatchRom.bat %RELATIVE_BUILD_DIR%\AmiCrbMeRoms\%IFWI_FILE_NAME%
    )
)
popd
