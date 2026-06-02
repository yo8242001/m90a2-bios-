Absolute Secure Interface
UEFI Firmware and Server Emulator

Copyright (C) 2016 - 2017, Absolute Software, Inc., All Rights Reserved.

DISCLAIMER
==========
This release note as well as the software described in it is furnished under
license and may only be used or copied in accordance with the terms of the
license. The information in this document is furnished for informational use
only, is subject to change without notice, and should not be construed as a
commitment by Absolute Software, Inc.

Absolute Software, Inc. assumes no responsibility or liability for any errors
or inaccuracies that may appear in this document or any software that may be
provided in association with this document.

Except as permitted by such license, no part of this document may be reproduced,
stored in a retrieval system, or transmitted in any form or by any means without
the express written consent of Absolute Software, Inc.

OVERVIEW
========
The Absolute Persistence Module is integrated by OEMs into the firmware of
their computing devices. When activated, this module provides healing
capabilities for the Absolute OS Agent, which delivers persistence to a wide
range of security applications, such as anti-theft, data protection, risk
management/response, and other endpoint security services extensively utilized
in the industry.

This distribution introduces the Absolute Secure Interface protocol for
communications between Server and OS Agents and the firmware module.  This
interface provides an authenticated and secure mechanism for end-to-end
communications across the Persistence ecosystem.

With this distribution, one will be able to:
  1.  Integrate the Absolute Persistence Module into EDK II based Platform
      firmware build files.
  2.  Build platform firmware ("BIOS") that incorporates the Absolute Secure
      Interface Persistence Module.
  3.  Simulate OS Agent and Server operations, such as Activation or
      Deactivation of Persistence, using Server.exe, the Absolute Server
      Emulator.
  4.  Optionally, configure and build the firmware component, AbtDxe.efi

Build Environment
=================
This distribution was developed and tested using Microsoft Visual Studio 2013.
Earlier versions of the compiler may not support required intrinsic operations.
The firmware source tree consists of the EDK II distribution with additional
components to build firmware for a specific platform.

Unpacking the Distribution Archive
==================================
This package is distributed as a ZIP archive and delivered securely via SFTP
or secure web portal.

When unpacked, the archive will produce one directory, AbsolutePkg, which
contains:

  1.  Documentation
        This directory contains information on integration of the Absolute
        firmware components into platform firmware ("BIOS").
  2.  Extras
        Sample files to be included in the Platform firmware build files to
        integrate the Secure Interface Persistence Module into the firmware.
  3.  Platforms
        This is where all platform-specific configurations reside, further
        differentiated by OEM name.  Initially, there is the Demo_Platform which
        is referenced in the documentation and can be used for experimentation.
        For example: AbsolutePkg/Platforms/Abt/Demo_Platform, where Abt
        is the "OEM Name" for Absolute Software, Inc.
  4.  Tools
        Tools, provided by Absolute for demonstration or other purposes, reside
        within this directory.  This includes the Absolute Server Emulator,
        Server.exe; a Windows application which can be used to simulate the
        end-to-end process of provisioning and controlling an endpoint device
        that incorporates Absolute Persistence Technology using the Secure
        Interface.

Source code recipients will see additional directories within AbsolutePkg.
These directories include:

  1.  AbtDxe
        Source code of the Absolute UEFI Secure Interface driver.
  2.  AbtSetup
        A sample driver providing a Setup page for Enabling or Disabling
        Persistence.  It also provides an example of creating and installing
        the ABT_CONFIGURATION_PROTOCOL.
  3.  Include
        C header files necessary to build AbtDxe.
  4.  Library
        Libraries used by AbtDxe.  AbtCryptoLib contains multiple instances
        providing different cryptographic schemes.

The sample build files and documentation assume that AbsolutePkg is placed in
the root of the firmware source tree.  Since everything is contained within
AbsolutePkg, no existing components will be disturbed.

Next Steps
==========
Once the distribution package has been unpacked into the firmware source tree,
document "AbsolutePkg/Documentation/SecureInterface/OEM Integration Guide.pdf"
may be referred for more in-depth information on integration of the
Persistence Module components into a platform's firmware.  There are also
instructions for using the Server Emulator tool, Server.exe, to exercise and
validate the Secure Interface firmware.

        # # #
