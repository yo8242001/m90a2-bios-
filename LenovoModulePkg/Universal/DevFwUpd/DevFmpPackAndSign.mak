## @file
#  Package the driver and firmware and sign the package.
#
#  @copyright
#  Copyright(c) 1985-2019 American Megatrends Software(KunShan) Co.,Ltd.
#
#  The terminology AMI(KunShan) mean American Megatrends Software(KunShan)
#  Co.,Ltd. It will be used in following copyright statement.
#
#  <em>
#  The source code contained or described herein and all documents related to
#  the source code ("Material") are owned by AMI(KunShan) or its suppliers or
#  licensors. Title to the Material remains with AMI(KunShan) or its suppliers
#  and licensors. The Material may contain trade secrets and proprietary and
#  confidential information of AMI(KunShan) and its suppliers and licensors,
#  and is protected by worldwide copyright and trade secret laws and treaty
#  provisions. No part of the Material may be used, copied, reproduced,
#  modified, published, uploaded, posted, transmitted, distributed, or
#  disclosed in any way without AMI(KunShan)'s prior express written
#  permission.
#
#  No license under any patent, copyright, trade secret or other intellectual
#  property right is granted to or conferred upon you by disclosure or delivery
#  of the Materials, either expressly, by implication, inducement, estoppel or
#  otherwise. Any license under such intellectual property rights must be
#  express and approved by AMI(KunShan) in writing.
#
#  Unless otherwise agreed by AMI(KunShan) in writing, you may not remove or
#  alter this notice or any other notice embedded in Materials by AMI(KunShan)
#  or AMI(KunShan)'s suppliers or licensors in any way.
#  </em>
#
##

PkgFmpCapCommand = \
$(DevFwUpd) pkgfmpcap \
$(subst },}",$(subst {,"{,$(DevFwPkgInfo))) \
--saved $(BUILD_DIR)$(PATH_SLASH)UnsignedDevFmpPkgCap.bin

.PHONY : PkgFmpCap
Prepare : PkgFmpCap

PkgFmpCap :
ifeq ($(FMP_CAPSULE_HEADER_VERSION), 0)
$(error   Please modify the Token FMP_CAPSULE_HEADER_VERSION according to the EFI_FIRMWARE_MANAGEMENT_CAPSULE_IMAGE_HEADER_INIT_VERSION value defined in FmpCapsule.h!!!)
endif

ifneq ("$(shell $(PkgFmpCapCommand))", "Warning: No drivers or payloads, abort packing")
	$(PkgFmpCapCommand)
ifneq ($(wildcard $(FWpriv)),$(FWpriv))
	@$(CP) /b $(BUILD_DIR)$(PATH_SLASH)UnsignedDevFmpPkgCap.bin DevFmpPkgCap.bin
else
	$(CRYPTCON) -s -k $(FWpriv) -f $(BUILD_DIR)$(PATH_SLASH)UnsignedDevFmpPkgCap.bin -o $(BUILD_DIR)$(PATH_SLASH)DevFmpPkgCapSignature.bin
	@$(CP) /b $(BUILD_DIR)$(PATH_SLASH)UnsignedDevFmpPkgCap.bin+$(BUILD_DIR)$(PATH_SLASH)DevFmpPkgCapSignature.bin DevFmpPkgCap.bin
endif
endif