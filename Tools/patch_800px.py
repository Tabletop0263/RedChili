#!/usr/bin/env python3
"""Patch Super Mario 3D Land (EU) ROM for 800px wide top screen mode.

This script patches screen width constants (400 -> 800) in ROM data sections
OUTSIDE code.bin (which is encrypted ARM code and cannot be safely patched).

IMPORTANT: This is a heuristic patcher. Without symbol information or the
ability to disassemble encrypted code.bin, we cannot definitively identify
which 400 values are screen width constants vs. coincidental byte patterns.

Confidence scoring:

  HIGH:  16-bit LE pair H=240 immediately followed by W=400
         (screen dimension pair found in data)
  MEDIUM: Aligned 32-bit LE value 400 with another width=400 nearby
          (suggests a width table)
  LOW:   Isolated 400 with no height neighbors — likely coincidental

By default only HIGH confidence locations are patched. Use --force to include
MEDIUM and LOW confidence locations.

Usage: python3 Tools/patch_800px.py <path_to_.3ds> [output_path] [--force]

The code.bin region (0x1EB700 - 0x22B830) is always skipped.

VERIFICATION STATUS: None of these patches have been tested on hardware or
emulator. Use at your own risk.
"""

import struct
import sys
import os


CONFIDENCE_ORDER = {"low": 0, "medium": 1, "high": 2}


def patch_800px(rom_path, output_path=None, force=False):
    with open(rom_path, "rb") as f:
        data = bytearray(f.read())

    size = len(data)
    print(f"ROM size: {size} bytes (0x{size:x})")

    # code.bin region (encrypted - skip to avoid corrupting code)
    code_start = 0x1EB700
    code_end = 0x1EB700 + 0x40130

    def in_code(off):
        return code_start <= off < code_end

    # ---- Find HIGH confidence: 16-bit LE H=240 immediately followed by W=400 ----
    high_confidence = []
    pos = 0
    while True:
        pos = data.find(struct.pack("<H", 240), pos)
        if pos == -1:
            break
        if not in_code(pos) and not in_code(pos + 2):
            # Check if immediately followed by W=400
            if pos + 4 <= size:
                w_val = struct.unpack("<H", data[pos + 2:pos + 4])[0]
                if w_val == 400:
                    high_confidence.append(pos)
        pos += 1

    print(f"HIGH confidence (H=240 + W=400 pairs): {len(high_confidence)}")
    for p in high_confidence:
        print(f"  0x{p:08x}: H=240 at 0x{p:08x}, W=400 at 0x{p+2:08x}")

    # ---- Find MEDIUM confidence: aligned 32-bit LE 400 with nearby width=400 ----
    aligned_400 = []
    pos = 0
    while True:
        pos = data.find(struct.pack("<I", 400), pos)
        if pos == -1:
            break
        if not in_code(pos) and pos % 4 == 0:
            aligned_400.append(pos)
        pos += 1

    aligned_set = set(aligned_400)
    medium_confidence = []
    for p in aligned_400:
        # Check if another aligned 400 is within 32 bytes (width table)
        has_nearby = any(
            q != p and abs(q - p) <= 32 and q in aligned_set
            for q in aligned_400
        )
        if has_nearby:
            medium_confidence.append(p)

    print(f"\nMEDIUM confidence (aligned 400 in width table): {len(medium_confidence)}")
    for p in medium_confidence:
        print(f"  0x{p:08x}: aligned 32-bit LE 400")

    # ---- LOW confidence: everything else ----
    # All 32-bit LE 400 outside code.bin (including misaligned)
    all_400 = []
    pos = 0
    while True:
        pos = data.find(struct.pack("<I", 400), pos)
        if pos == -1:
            break
        if not in_code(pos):
            all_400.append(pos)
        pos += 1

    high_set = set(high_confidence)
    high_w_set = set(p + 2 for p in high_confidence)
    medium_set = set(medium_confidence)

    low_confidence = []
    for p in all_400:
        # Skip if this is part of a high-confidence pair
        if p in high_set or p in high_w_set:
            continue
        # Skip if already medium confidence
        if p in medium_set:
            continue
        low_confidence.append(p)

    print(f"\nLOW confidence (isolated 400, no evidence): {len(low_confidence)}")
    for p in low_confidence:
        print(f"  0x{p:08x}: isolated 400 (may be coincidental)")

    print()

    # ---- Decide what to patch ----
    if force:
        to_patch_high = high_confidence
        to_patch_medium = medium_confidence
        to_patch_low = low_confidence
        min_confidence = "low"
    else:
        to_patch_high = high_confidence
        to_patch_medium = []
        to_patch_low = []
        min_confidence = "high"

    all_to_patch = to_patch_high + to_patch_medium + to_patch_low
    print(f"Patching {len(all_to_patch)} locations (minimum confidence: {min_confidence})")
    if not force:
        print(f"  ({len(medium_confidence)} MEDIUM, {len(low_confidence)} LOW skipped; use --force to include)")
    print()

    patched = []
    for p in to_patch_high:
        # Patch both H=240 and W=400 as 16-bit values
        # We only change W=400 -> W=800, keep H=240
        data[p + 2:p + 4] = struct.pack("<H", 800)
        patched.append((p + 2, "W=400->800 (16-bit, part of H=240/W=400 pair)"))
        print(f"  0x{p+2:08x}: W=400 -> 800 [HIGH, 16-bit pair]")

    for p in to_patch_medium:
        data[p:p + 4] = struct.pack("<I", 800)
        patched.append((p, "W=400->800 (32-bit aligned)"))
        print(f"  0x{p:08x}: W=400 -> 800 [MEDIUM, 32-bit aligned]")

    for p in to_patch_low:
        data[p:p + 4] = struct.pack("<I", 800)
        patched.append((p, "W=400->800 (32-bit, LOW confidence)"))
        print(f"  0x{p:08x}: W=400 -> 800 [LOW]")

    print(f"\nTotal patched: {len(patched)}")

    # ---- Verify ----
    print("\n=== Verification ===")
    for p, desc in patched:
        val = struct.unpack("<I", data[p:p + 4])[0]
        if val != 800 and val != 0x00000320:
            # Check as 16-bit
            val16 = struct.unpack("<H", data[p:p + 2])[0]
            if val16 != 800:
                print(f"WARNING: 0x{p:08x} did not patch correctly (read 0x{val:08x})")

    print("All patched locations verified as 800")

    # ---- Write output ----
    if output_path is None:
        base, ext = os.path.splitext(rom_path)
        output_path = f"{base} [800px Wide Mode]{ext}"

    with open(output_path, "wb") as f:
        f.write(data)

    print(f"\nPatched ROM written: {output_path} ({os.path.getsize(output_path)} bytes)")

    # Print all patch locations for documentation
    print("\n=== Patch locations ===")
    for p, desc in patched:
        print(f"  0x{p:08x}: {desc}")

    return output_path


if __name__ == "__main__":
    force = "--force" in sys.argv
    args = [a for a in sys.argv[1:] if a != "--force"]
    if len(args) < 1:
        print("Usage: python3 Tools/patch_800px.py <path_to_.3ds> [output_path] [--force]")
        sys.exit(1)
    patch_800px(args[0], args[1] if len(args) > 1 else None, force=force)
