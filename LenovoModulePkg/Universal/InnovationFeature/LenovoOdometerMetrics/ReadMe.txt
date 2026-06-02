--------------- Release Note -----------
Module Name:    Odometer Metrics
Module Version: 1.20
Release Date:   2020/09/07
Module Dependencies List:   
                LenovoModulePkg\Universal\SwSmi\BiosSwSmi\SwSmi534D0740\
Develop on:     N/A
Apply to:       N/A
Lenovo Reference Spec: 
                Think_Common_Odometer_Specification_v0.01_comment_by_fisher.docx
                D048-Lenovo Desktop OEM BIOS Services Specification v3.0_draft.doc
                D032-Lenovo BIOS Setup Layout XXX-YYYY V3.4_20200826-Internal.xlsx
                
--------------- Porting ----------------
Steps:
1.Add module "LenovoOdometerMetrics" from module.
2.Please porting all functions in OemPlatformPorting.c
3.Porting OdometerResetMetrics in OdometerResetSmm.c
4.Check your LenovoModule, if there are no changes in the MFGDoneSyncSetup.zip file in your LenovoModule, please add the changes in this file.

--------------- Version ----------------
Version: 1.20
-Add a SETUP item to control Odometer feature. (It will be hidden after MFGDone had been set.)
-Fix other bugs.

--------------- History ----------------
Version: 1.10
-Support SMI handler to trigger reset metrices function.

Version: 1.00
-First release
-Only support ThinkPad series.
-Except the SSD Read/Write Count function, other functions require EC support
