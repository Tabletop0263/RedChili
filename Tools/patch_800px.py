#!/usr/bin/env python3
"""Patch Super Mario 3D Land (EU) ROM for 800px wide top screen mode.

This script patches all 32-bit little-endian screen width constants (400 -> 800)
in the ROM data sections outside of code.bin (which is encrypted and cannot be
safely patched).

Usage: python3 Tools/patch_800px.py <path_to_.3ds> [output_path]

The code.bin region (0x1EB700 - 0x22B830) is skipped since it contains encrypted
ARM code where 0x0190 byte patterns are coincidental instruction encodings, not
data constants.
"""

import struct
import sys
import os


def patch_800px(rom_path, output_path=None):
    with open(rom_path, "rb") as f:
        data = bytearray(f.read())

    size = len(data)
    print(f"ROM size: {size} bytes (0x{size:x})")

    # code.bin region (encrypted - skip to avoid corrupting code)
    code_start = 0x1EB700
    code_end = 0x1EB700 + 0x40130

    def in_code(off):
        return code_start <= off < code_end

    # ---- Patch 32-bit LE 400 values ----
    pat32 = struct.pack("<I", 400)
    patched_32 = []
    pos = 0
    while True:
        pos = data.find(pat32, pos)
        if pos == -1:
            break
        if not in_code(pos):
            data[pos:pos + 4] = struct.pack("<I", 800)
            patched_32.append(pos)
        pos += 1

    print(f"Patched {len(patched_32)} 32-bit LE width values (400 -> 800)")

    # ---- Verify: no remaining 32-bit 400s outside code.bin ----
    remaining_32 = 0
    pos = 0
    while True:
        pos = data.find(pat32, pos)
        if pos == -1:
            break
        if not in_code(pos):
            remaining_32 += 1
        pos += 1

    if remaining_32 > 0:
        print(f"WARNING: {remaining_32} 32-bit 400 values remain outside code.bin")
        pos = 0
        while True:
            pos = data.find(pat32, pos)
            if pos == -1:
                break
            if not in_code(pos):
                print(f"  0x{pos:08x}")
            pos += 1
    else:
        print("Verified: no remaining 32-bit LE 400 values outside code.bin")

    # ---- Write output ----
    if output_path is None:
        base, ext = os.path.splitext(rom_path)
        output_path = f"{base} [800px Wide Mode]{ext}"

    with open(output_path, "wb") as f:
        f.write(data)

    print(f"\nPatched ROM written: {output_path} ({os.path.getsize(output_path)} bytes)")

    # Print all patch locations for documentation
    print("\n=== Patch locations ===")
    for p in patched_32:
        print(f"  0x{p:08x}")

    return output_path


if __name__ == "__main__":
    if len(sys.argv) < 2:
        print("Usage: python3 Tools/patch_800px.py <path_to_.3ds> [output_path]")
        sys.exit(1)
    patch_800px(sys.argv[1], sys.argv[2] if len(sys.argv) > 2 else None)
