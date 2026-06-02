pushd %~dp0
@echo off

if exist ..\Build\AmiCrbMeRoms (
    RD /Q /S ..\Build\AmiCrbMeRoms\
)

::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
::    If you need to build TraceHub, set Debugmode=1          ::
::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
set Debugmode=0
set BUILD_NON_PRODUCTION=0

::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
::    If your Key changed please do GenAmiCrbKey.bat first    ::
::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
:: call GenAmiCrbKey.bat

::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
::          Consumer/Corporate RKL Pre-Production       ::
::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
if %BUILD_NON_PRODUCTION% EQU 1 (

call GenBiosBinary.bat RKL_Consumer_A\RKL_Consumer_A.xml
if %Debugmode% EQU 1 (
call GenBiosBinary.bat RKL_Consumer_A\RKL_Consumer_A_TraceHub.xml
)
call GenBiosBinary.bat RKL_Consumer_A\RKL_Consumer_OC_A.xml

call GenBiosBinary.bat RKL_Corporate_A\RKL_Corporate_A.xml
if %Debugmode% EQU 1 (
call GenBiosBinary.bat RKL_Corporate_A\RKL_Corporate_A_TraceHub.xml
)
call GenBiosBinary.bat RKL_Corporate_A\RKL_Corporate_OC_A.xml
call GenBiosBinary.bat RKL_Corporate_A\RKL_Corporate_WS_A.xml
call GenBiosBinary.bat RKL_Corporate_A\RKL_Corporate_AMTServer_A.xml

)
::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
::          Consumer/Corporate RKL Production       ::
::::::::::::::::::::::::::::::::::::::::::::::::::::::::::
call GenBiosBinary.bat RKL_Consumer_B\RKL_Consumer_B.xml
if %Debugmode% EQU 1 (
call GenBiosBinary.bat RKL_Consumer_B\RKL_Consumer_B_TraceHub.xml
)
call GenBiosBinary.bat RKL_Consumer_B\RKL_Consumer_OC_B.xml

call GenBiosBinary.bat RKL_Corporate_B\RKL_Corporate_B.xml
if %Debugmode% EQU 1 (
call GenBiosBinary.bat RKL_Corporate_B\RKL_Corporate_B_TraceHub.xml
)
call GenBiosBinary.bat RKL_Corporate_B\RKL_Corporate_OC_B.xml
call GenBiosBinary.bat RKL_Corporate_B\RKL_Corporate_WS_B.xml

call GenBiosBinary.bat RKL_Corporate_A_OEM_M90a2\RKL_Corporate_A_OEM_M90a2.xml
call GenBiosBinary.bat RKL_Consumer_A_OEM_M838z2\RKL_Consumer_A_OEM_M838z2.xml
call GenBiosBinary.bat RKL_Corporate_A_OEM_M930z2\RKL_Consumer_A_OEM_M930z2.xml

call CleanUp.bat
popd
