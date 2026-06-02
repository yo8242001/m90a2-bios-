echo PlatformID ROCKETLAKE > Build\BiosGuardVariable.txt 
 echo RecoveryImageSize 33685504 >> Build\BiosGuardVariable.txt 
 echo BiosGuardPriKey AmiModulePkg\BiosGuard\BiosGuardKeys\BiosGuardPrivate.key >> Build\BiosGuardVariable.txt 
 echo UseFTU true >> Build\BiosGuardVariable.txt 
 echo MeudBiosSize 16908288 >> Build\BiosGuardVariable.txt 
 echo GenSignatureSupport  >> Build\BiosGuardVariable.txt 
 echo GenSignatureSupport2  >> Build\BiosGuardVariable.txt 
 echo MeAlignmentSize 11599872 >> Build\BiosGuardVariable.txt 
 echo MEFW_CAPSULE Build\AmiCrbMeRoms\AutoMeud\MEFWSIGN.CAP >> Build\BiosGuardVariable.txt 
 echo BiosGuard_Cryptocon_Location AmiModulePkg\BiosGuard\Tools\BiosGuardCryptoCon >> Build\BiosGuardVariable.txt 
 echo ShaFullImageSupport 2 >> Build\BiosGuardVariable.txt 
 echo FixedOldSHA256HASH 1 >> Build\BiosGuardVariable.txt 
 echo ChasmFalls_Extra_File  >> Build\BiosGuardVariable.txt 
 echo BGUpdateSequenceFile AmiChipsetModulePkg\BiosGuard\BGRuntimerOrder.txt >> Build\BiosGuardVariable.txt 
 echo BiosGuard_Verbose_Log 0 >> Build\BiosGuardVariable.txt 
 echo MultiprocessBuildSupport 0 >> Build\BiosGuardVariable.txt 
 echo ProcessMpNumber 4 >> Build\BiosGuardVariable.txt 

