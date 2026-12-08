#!/usr/bin/env python3
"""Bind the two optional firing controls to the compiled mapped-input reads."""
import argparse
from pathlib import Path
import re

MARKER = "/*MMX-FIRE-CONTROLS*/"
HELD = {0x01984a, 0x019859, 0x01988a}


def apply(source):
    lines = [line for line in source.splitlines(keepends=True) if MARKER not in line]
    output, held_sites, shot_sites = [], set(), set()
    pc = 0
    for index, line in enumerate(lines):
        block = re.search(r"cpu_trace_block\(cpu, 0x([0-9a-fA-F]+)\)", line)
        if block:
            pc = int(block[1], 16) & 0x7fffff
        output.append(line)
        read = re.search(r"uint8 (_v\d+) = cpu_read8\(cpu, 0x00, \(uint16\)\(cpu->D \+ 0x00(3[7b])\)\);", line)
        if not read:
            continue
        following = "".join(lines[index + 1:index + 15])
        mask = re.search(r"uint8 _v\d+ = 0x([0-9a-f]+);", following)
        held = pc in HELD and read[2] == "37"
        shot = 0x0182ee <= pc < 0x019000 and read[2] == "3b"
        if (held or shot) and mask and int(mask[1], 16) == 64 and "_bt =" in following:
            output.append(f"    {MARKER} {{ extern unsigned MmxFireControlsShotRead(CpuState *, unsigned, bool); {read[1]}=(uint8)MmxFireControlsShotRead(cpu,{read[1]},{str(held).lower()}); }}\n")
            (held_sites if held else shot_sites).add(pc)
    return "".join(output), held_sites, shot_sites


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--gen-dir", type=Path, required=True)
    args = parser.parse_args()
    held_sites, shot_sites = set(), set()
    for path in args.gen_dir.glob("bank*_v2.c"):
        source = path.read_text(encoding="utf-8")
        updated, held, shot = apply(source)
        held_sites |= held
        shot_sites |= shot
        if updated != source:
            path.write_text(updated, encoding="utf-8", newline="\n")
    if held_sites != HELD or len(shot_sites) != 12:
        parser.exit(1, f"Missing compiled firing owners: held={sorted(held_sites)}, Shot={sorted(shot_sites)}\n")
    print("MMX firing controls: three held-input and twelve Shot readers bound")


if __name__ == "__main__":
    main()
