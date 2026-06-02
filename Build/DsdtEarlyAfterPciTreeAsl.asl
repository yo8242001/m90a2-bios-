#undef WAKP
#undef INTEL_DSDT_BEFORE_PCITREE
#define INTEL_DSDT_EARLY_AFTER_PCITREE

Scope(\_SB.PC00)
{
    include("Intel/ClientOneSiliconPkg/IpBlock/HostBridge/AcpiTables/HostBus.asl")
    include("Intel/RocketLakeBoardPkg/Wrapper/AcpiTablesWrap/AcpiAslWrap/NbSx.asl")
}

include("Intel/RocketLakeBoardPkg/Acpi/AcpiTables/Dsdt/Dsdt.asl")
