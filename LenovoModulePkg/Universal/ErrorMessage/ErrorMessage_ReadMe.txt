
Error Message ;Q & A

1> LibReportStatusCode(EFI_ERROR_CODE, 0xFFFFFF00 + 29, 0, NULL, NULL);
bit 29 是 common error ,
比如  出现SATA device configuration changed
bit 35 作用于event log ,并不作用于 post error

总结:
如果出现SATA device configuration changed 的post error ，需要记录在 bit 29 ，这样才会被evtlot.exe tool 识别

2>