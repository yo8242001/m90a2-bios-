#*************************************************************************
#*************************************************************************
#**                                                                     **
#**        (C)Copyright 1985-2011, American Megatrends, Inc.            **
#**                                                                     **
#**                       All Rights Reserved.                          **
#**                                                                     **
#**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
#**                                                                     **
#**                       Phone: (770)-246-8600                         **
#**                                                                     **
#*************************************************************************
#*************************************************************************

#<AMI_FHDR_START>
#-----------------------------------------------------------------------
#
# Name:         RomImage.mak
#
# Description:
#
#-----------------------------------------------------------------------
#<AMI_FHDR_END>

End : OEM_BUILD_ME

Prepare : DelAmiCrbMeRoms

DelAmiCrbMeRoms:
    ifeq ($(OEM_ME_ROM_IMAGE_BUILD_SUPPORT), 1)
		if exist AmiCrbMeRoms rd /S /Q AmiCrbMeRoms
    endif 
    ifneq ($(wildcard $(BIOS_GUARD_PRIKEY)),$(BIOS_GUARD_PRIKEY)) 
        BiosGuard_SUPPORT := 0
    endif

ifeq ($(BiosGuard_SUPPORT), 1)
ifeq ($(USE_FIT_ME_FILE), 1)
OEM_BUILD_ME: ExecuteFit ReGenMeudCap GenBiosGuardImage
else
OEM_BUILD_ME: ExecuteFit GenBiosGuardImage
endif
else
ifeq ($(USE_FIT_ME_FILE), 1)
OEM_BUILD_ME: ExecuteFit ReGenMeudCap
else
OEM_BUILD_ME: ExecuteFit
endif
endif


ExecuteFit:
    ifeq ($(wildcard $(FWpriv)), $(FWpriv))
	    @$(ECHO) ROM IMAGE: Start to Build OEM ME Module....
	    $(ECHO) $(FITC_BUILD_RULES)>$(FITC_BUILD_BATCH)
	    $(FITC_BUILD_BATCH)
    else
	    @$(ECHO) ROM IMAGE: Start to Build OEM ME Module....
	    $(ECHO) $(FITC_BUILD_RULES_UNSIGNED)>$(FITC_BUILD_BATCH)
	    $(FITC_BUILD_BATCH)
    endif
ifeq ($(BiosGuard_SUPPORT), 1)
#EIP498456 [USI][Lenovo-AIO][M90a] [Workshop] BiosGuard.003 "BIOS Guard update" question >>++
GenBiosGuardImage:
	@$(ECHO) ROM IMAGE: Start to Build BIOS Guard ....
	$(CP) AmiCrbMeRoms\$(Oem_NAME).map $(FITC_ME_MAP)
ifeq ($(BiosGuard_PYTHON_TOOLS_SUPPORT), 1)
	python $(BIOS_GUARD_PREPARE_PATH)$(PATH_SLASH)AutoCreateBiosGuard.py --MeBiosMap -b $(BUILD_BIOS_MAP) -f $(FITC_ME_MAP) -m Build$(PATH_SLASH)BuildBiosGuardMemapElink.h -o $(BUILD_MEBIOS_MAP)
else
	$(CALL) $(BIOS_GUARD_PREPARE_PATH)$(PATH_SLASH)AutoCreateBiosGuard.exe --MeBiosMap -b $(BUILD_BIOS_MAP) -f $(FITC_ME_MAP) -m Build$(PATH_SLASH)BuildBiosGuardMemapElink.h -o $(BUILD_MEBIOS_MAP)
endif		
#EIP498456 [USI][Lenovo-AIO][M90a] [Workshop] BiosGuard.003 "BIOS Guard update" question <<++
	$(ECHO) AmiCrbMeRoms\$(Oem_NAME).bin $(Oem_NAME).bin > $(BIOS_GUARD_NAME)
	call $(BUILD_BIOS_GUARD_PSL)
	$(RM) $(FITC_ME_MAP)
endif

#*************************************************************************
#*************************************************************************
#**                                                                     **
#**        (C)Copyright 1985-2011, American Megatrends, Inc.            **
#**                                                                     **
#**                       All Rights Reserved.                          **
#**                                                                     **
#**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
#**                                                                     **
#**                       Phone: (770)-246-8600                         **
#**                                                                     **
#*************************************************************************
#*************************************************************************

