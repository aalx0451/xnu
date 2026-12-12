#!/usr/bin/env python3
import bisect
import os
import re
import sys
from subprocess import PIPE, Popen

NM_FORMAT = r"([0-9a-f]+) ([UuAaTtDdBbCcSsIi]) (.*)"

nm_re = re.compile(NM_FORMAT)
addr_re = re.compile(r"(0x)?[0-9a-f]{6,16}")


def parse_nm_output(line):
    "returns (start, type, name)"
    m = nm_re.match(line)
    if m:
        start = int(m.group(1), 16)
        return (start, m.group(2), m.group(3))
    return None


def nm(file):
    with Popen(["nm", file], stdout=PIPE, text=True) as p:
        yield from p.stdout


class SymbolLookup:
    def __init__(self, file, min_width=16):
        self.min_width = min_width
        symbols = (parse_nm_output(line) for line in nm(file))
        self.symbols = sorted((s for s in symbols if s is not None), key=lambda x: x[0])
        self.addrs = [s[0] for s in self.symbols]

    def padded(self, text):
        return f"{text:>{self.min_width}}"

    def __call__(self, saddr):
        addr = int(saddr.group(0), 16)

        idx = bisect.bisect_left(self.addrs, addr)
        if idx < len(self.symbols) and self.symbols[idx][0] == addr:
            return self.padded(self.symbols[idx][2])

        last = self.symbols[idx - 1] if idx > 0 else (0, " ", "<start of file>")
        if last[2] == "_last_kernel_symbol":
            return saddr.group(0)
        return self.padded(f"<{last[2]}>+{addr - last[0]:x}")


def symbolify(objfile, input_stream, *args, **kwargs):
    replacer = SymbolLookup(objfile, *args, **kwargs)
    for line in input_stream:
        print(addr_re.sub(replacer, line), end="")


def usage():
    print(f"usage: {sys.argv[0]} [filename]")
    print("\tor specify a filename in your SYMBOLIFY_KERNEL environment variable")
    sys.exit(1)


if __name__ == "__main__":
    kernel_file = None

    if len(sys.argv) > 2:
        usage()

    if len(sys.argv) == 2:
        kernel_file = sys.argv[1]

    if kernel_file is None:
        kernel_file = os.environ.get("SYMBOLIFY_KERNEL")

    if kernel_file is None:
        usage()

    print(f"using kernel file '{kernel_file}'")

    symbolify(kernel_file, sys.stdin, min_width=40)
