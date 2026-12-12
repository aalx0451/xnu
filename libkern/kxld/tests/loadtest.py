#!/usr/bin/env python3
##
# Copyright (c) 2009 Apple Inc. All rights reserved.
#
# @APPLE_OSREFERENCE_LICENSE_HEADER_START@
# 
# This file contains Original Code and/or Modifications of Original Code
# as defined in and that are subject to the Apple Public Source License
# Version 2.0 (the 'License'). You may not use this file except in
# compliance with the License. The rights granted to you under the License
# may not be used to create, or enable the creation or redistribution of,
# unlawful or unlicensed copies of an Apple operating system, or to
# circumvent, violate, or enable the circumvention or violation of, any
# terms of an Apple operating system software license agreement.
# 
# Please obtain a copy of the License at
# http://www.opensource.apple.com/apsl/ and read it before using this file.
# 
# The Original Code and all software distributed under the License are
# distributed on an 'AS IS' basis, WITHOUT WARRANTY OF ANY KIND, EITHER
# EXPRESS OR IMPLIED, AND APPLE HEREBY DISCLAIMS ALL SUCH WARRANTIES,
# INCLUDING WITHOUT LIMITATION, ANY WARRANTIES OF MERCHANTABILITY,
# FITNESS FOR A PARTICULAR PURPOSE, QUIET ENJOYMENT OR NON-INFRINGEMENT.
# Please see the License for the specific language governing rights and
# limitations under the License.
# 
# @APPLE_OSREFERENCE_LICENSE_HEADER_END@
##

import subprocess
import sys


def get_kexts() -> list[str]:
    cmd = [
        "/usr/sbin/kextfind",
        "(",
        "-l",
        "-and",
        "-x",
        "-and",
        "-arch",
        "i386",
        ")",
    ]
    try:
        result = subprocess.run(
            cmd,
            capture_output=True,
            text=True,
            check=True,
        )
        return [line.strip() for line in result.stdout.splitlines() if line.strip()]
    except (subprocess.CalledProcessError, OSError) as e:
        print(f"Failed to find kexts: {e}", file=sys.stderr)
        sys.exit(1)


def load_kext(kext: str) -> None:
    print(f"Processing {kext}")
    stdin_payload = "0x1000\n" * 20
    cmd = ["/sbin/kextload", kext]

    try:
        proc = subprocess.run(
            cmd,
            input=stdin_payload,
            capture_output=True,
            text=True,
        )
        if proc.returncode < 0:
            print(
                f"*** kextload of {kext} was terminated by signal {-proc.returncode}",
                file=sys.stderr,
            )
        elif proc.returncode > 0:
            print(
                f"*** kextload of {kext} failed with return code {proc.returncode}",
                file=sys.stderr,
            )
    except OSError as e:
        print(f"Execution failed: {e}", file=sys.stderr)
        sys.exit(1)


def main() -> None:
    kexts = get_kexts()
    for kext in kexts:
        load_kext(kext)


if __name__ == "__main__":
    main()
