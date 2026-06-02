Windows uEFI Firmware Update Solution On Aptio V Platform

//first confirms that tokens below are set if you'll test Windows firmware update function

TOKEN
    Name  = "REFLASH_INTERACTIVE"
    Value  = "0"
    TokenType = Boolean
    TargetH = Yes
End

TOKEN
    Name  = "OVERRIDE_OsUpdateCapsuleWrap"
    Value  = "0"
    Help  = "set to 1 if OEM wants to override the OsUpdateCapsuleWrap function from Board module."
    TokenType = Boolean
    TargetH = Yes
End

TOKEN
    Name  = "SUPPORT_ESRT"
    Value  = "1"
    Help  = "Enable to support ESRT"
    TokenType = Boolean
    TargetH = Yes
    Token = "CORE_COMBINED_VERSION" ">=" "0x4028e"
End