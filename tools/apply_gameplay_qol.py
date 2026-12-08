#!/usr/bin/env python3
"""Bind optional gameplay choices to the original compiled continuations."""
import argparse
from pathlib import Path
import re

MARKER = "/*MMX-GAMEPLAY-QOL*/"
REQUIRED = {0x00c723, 0x00c93c, 0x018775, 0x0195f2}
DECL = "extern uint32 MmxGameplayQolApplyOpcode(CpuState *, uint32);"


def apply(source):
    lines = [line for line in source.splitlines(keepends=True) if MARKER not in line]
    output, found = [], set()
    pc, mode = 0, ""
    for line in lines:
        label = re.match(r"\s*L_[0-9A-F]{4}_(M\dX\d):", line)
        if label:
            mode = label[1]
        block = re.search(r"cpu_trace_block\(cpu, 0x([0-9a-fA-F]+)\)", line)
        if block:
            pc = int(block[1], 16) & 0x7fffff
        if pc == 0x018775 and re.search(r"uint16 _v\d+ = 0x178;", line):
            output.append(f"    {MARKER} {{ {DECL} if (MmxGameplayQolApplyOpcode(cpu,0x818777)) goto L_8789_M0X1; }}\n")
            found.add(pc)
        if 0x0195ec <= pc <= 0x0195f2 and re.search(
                r"uint8 _v\d+ = cpu_read8\(cpu, 0x00, \(uint16\)\(cpu->D \+ 0x0002\)\);", line):
            output.append(f"    {MARKER} {{ {DECL} if (MmxGameplayQolApplyOpcode(cpu,0x8195f2)) goto L_9650_M1X1; }}\n")
            found.add(0x0195f2)
        output.append(line)
        if "cpu->coprocessor_master_cycles = cpu->master_cycles;" in line:
            target = {0x00c723: (0x80c723, "C767"),
                      0x00c93c: (0x80c93f, "C94E")}.get(pc)
            if target:
                opcode, destination = target
                output.append(f"    {MARKER} {{ {DECL} if (MmxGameplayQolApplyOpcode(cpu,0x{opcode:06x})) goto L_{destination}_{mode}; }}\n")
                found.add(pc)
    return "".join(output), found


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--gen-dir", type=Path, required=True)
    args = parser.parse_args()
    found = set()
    for path in args.gen_dir.glob("bank*_v2.c"):
        source = path.read_text(encoding="utf-8")
        updated, sites = apply(source)
        found |= sites
        if updated != source:
            path.write_text(updated, encoding="utf-8", newline="\n")
    if REQUIRED - found:
        parser.exit(1, f"Missing compiled gameplay QoL owners: {sorted(REQUIRED-found)}\n")
    print("MMX gameplay QoL: tank, Escape, wall-jump and ground-jump owners bound")


if __name__ == "__main__":
    main()
