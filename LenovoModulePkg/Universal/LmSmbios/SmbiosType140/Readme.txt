project should follow the format to set below variable !!!

SMBIOS type140 EC Info £º
1. L"ECBuildID", gLenovoGlobalVariableGuid, CHAR8*       // the EC Build ID ,ex: "G1HT01WW"
2. L"ECBuildDate", gLenovoGlobalVariableGuid, EFI_TIME // the EC Build Date, need store month, day, year


There is a sample:

    CHAR8           *ECBuildID = "G1HT01WW";
    EFI_TIME        ECBuildDate;

    VariableSize = Strlen(ECBuildID);
    Status = pRS->SetVariable( L"ECBuildID",  
                      &gLenovoGlobalVariableGuid,
                      EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                      VariableSize,
                      ECBuildID);
    LEM_DEBUG ((DEBUG_VERBOSE, "  SetVariable ECBuildID %r \n",Status));

    VariableSize = sizeof(EFI_TIME);
    ECBuildDate.Day = DEFAULT_DAY;
    ECBuildDate.Month = DEFAULT_MONTH;
    ECBuildDate.Year = DEFAULT_YEAR;
    Status = pRS->SetVariable( L"ECBuildDate",  
                      &gLenovoGlobalVariableGuid,
                      EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                      VariableSize,
                      &ECBuildDate);
    LEM_DEBUG ((DEBUG_VERBOSE, "  SetVariable ECBuildDate %r \n",Status));