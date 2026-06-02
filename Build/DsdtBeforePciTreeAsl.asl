#define INTEL_DSDT_BEFORE_PCITREE

include("Intel/RocketLakeBoardPkg/Acpi/AcpiTables/Dsdt/Dsdt.asl")
include("Intel/ClientOneSiliconPkg/SystemAgent/AcpiTables/SaSsdt/SaNvs.asl")
include("Intel/RocketLakeBoardPkg/Acpi/AcpiTables/Dsdt/PlatformNvs.asl")
include("AmiModulePkg/ACPI/AMLUPD.ASL")

#define WAKP AM00
