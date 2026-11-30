#!/usr/bin/env python3
"""Patch Super Mario 3D Land (EU) ROM for 800px wide top screen mode.

This script patches screen width constants (400 -> 800) in ROM data sections
OUTSIDE code.bin (which is encrypted ARM code and cannot be safely patched).

IMPORTANT: This is a heuristic patcher. It scans for 32-bit LE values of 400
and patches them based on a confidence score derived from surrounding context:

  HIGH confidence: value surrounded by height values (240/480) on either side
  MEDIUM confidence: value is part of a cluster (multiple 400s within 16 bytes)
                     suggesting a width table
  LOW confidence:  isolated 400 with no height neighbors — may be coincidental

By default only MEDIUM+ confidence locations are patched. Use --force to patch
all locations including LOW confidence ones.

Usage: python3 Tools/patch_800px.py <path_to_.3ds> [output_path] [--force]

The code.bin region (0x1EB700 - 0x22B830) is always skipped.
"""

import struct
import sys
import os


# Confidence thresholds: "high", "medium", "low"
CONFIDENCE_ORDER = {"low": 0, "medium": 1, "high": 2}


def score_location(data, pos, size):
    """Score a 32-bit LE 400 location by surrounding context evidence.

    Returns (score: int, label: str, evidence: list[str]).
    """
    evidence = []

    # Check bytes before for height values (240=0xF0, 480=0x1E0)
    if pos >= 4:
        before_val = struct.unpack("<I", data[pos - 4:pos])[0]
        if before_val in (240, 480):
            evidence.append(f"height_before=0x{before_val:x}")

    # Check bytes after for height values
    if pos + 8 <= size:
        after_val = struct.unpack("<I", data[pos + 4:pos + 8])[0]
        if after_val in (240, 480):
            evidence.append(f"height_after=0x{after_val:x}")

    score = len(evidence)
    if score >= 2:
        label = "high"
    elif score == 1:
        label = "medium"
    else:
        label = "low"

    return score, label, evidence


def find_cluster(data, pos, locations_set, radius=16):
    """Check if this 400 is part of a cluster of nearby 400 values."""
    for offset in range(-radius, radius + 1, 4):
        if offset == 0:
            continue
        check_off = pos + offset
        if check_off in locations_set:
            return True
    return False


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

    # ---- Find all 32-bit LE 400 values outside code.bin ----
    pat32 = struct.pack("<I", 400)
    all_locations = []
    pos = 0
    while True:
        pos = data.find(pat32, pos)
        if pos == -1:
            break
        if not in_code(pos):
            all_locations.append(pos)
        pos += 1

    locations_set = set(all_locations)
    print(f"Found {len(all_locations)} 32-bit LE 400 values outside code.bin")
    print()

    # ---- Score each location ----
    scored = []
    for p in all_locations:
        score, label, evidence = score_location(data, p, size)
        # Also check clustering for medium boost
        if label == "low" and find_cluster(data, p, locations_set):
            label = "medium"
            evidence.append("cluster_with_400")
        scored.append((p, label, evidence))

    # Print all locations with scores
    print("=== Location confidence scores ===")
    high = [s for s in scored if s[1] == "high"]
    medium = [s for s in scored if s[1] == "medium"]
    low = [s for s in scored if s[1] == "low"]

    print(f"  HIGH confidence: {len(high)}")
    for p, label, evidence in high:
        print(f"    0x{p:08x}: {', '.join(evidence)}")

    print(f"  MEDIUM confidence: {len(medium)}")
    for p, label, evidence in medium:
        print(f"    0x{p:08x}: {', '.join(evidence)}")

    print(f"  LOW confidence: {len(low)}")
    for p, label, evidence in low:
        print(f"    0x{p:08x}: {', '.join(evidence) if evidence else 'none'}")

    print()

    # ---- Decide what to patch ----
    min_confidence = "medium" if not force else "low"
    min_score = CONFIDENCE_ORDER[min_confidence]

    to_patch = [(p, label, ev) for p, label, ev in scored
                if CONFIDENCE_ORDER[label] >= min_score]

    print(f"Patching {len(to_patch)} locations (minimum confidence: {min_confidence})")
    if not force:
        print(f"  ({len(low)} LOW-confidence locations skipped; use --force to include them)")
    print()

    for p, label, evidence in to_patch:
        data[p:p + 4] = struct.pack("<I", 800)
        print(f"  0x{p:08x}: 400 -> 800 [{label}]")

    print(f"\nTotal patched: {len(to_patch)}")

    # ---- Verify: no remaining patched-confidence 400s ----
    remaining = 0
    for p, label, evidence in scored:
        if CONFIDENCE_ORDER[label] >= min_score:
            val = struct.unpack("<I", data[p:p + 4])[0]
            if val == 400:
                remaining += 1
                print(f"WARNING: 0x{p:08x} still 400 after patch")

    if remaining == 0:
        print("Verified: all targeted locations now read 800")

    # ---- Write output ----
    if output_path is None:
        base, ext = os.path.splitext(rom_path)
        output_path = f"{base} [800px Wide Mode]{ext}"

    with open(output_path, "wb") as f:
        f.write(data)

    print(f"\nPatched ROM written: {output_path} ({os.path.getsize(output_path)} bytes)")

    # Print all patch locations for documentation
    print("\n=== Patch locations ===")
    for p, label, evidence in to_patch:
        print(f"  0x{p:08x} [{label}]")

    return output_path


if __name__ == "__main__":
    force = "--force" in sys.argv
    args = [a for a in sys.argv[1:] if a != "--force"]
    if len(args) < 1:
        print("Usage: python3 Tools/patch_800px.py <path_to_.3ds> [output_path] [--force]")
        sys.exit(1)
    patch_800px(args[0], args[1] if len(args) > 1 else None, force=force)
