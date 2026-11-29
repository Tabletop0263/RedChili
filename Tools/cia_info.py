#!/usr/bin/env python3
"""Analyze a Super Mario 3D Land EU .cia file header.

A CIA (CTR Importable Archive) is an *encrypted* container.  This script only
parses the clear-text header fields so you can sanity-check the container.
It does NOT decrypt anything - decryption requires the title key, common key
and movable.sed.

Usage:
    python3 Tools/cia_info.py "super mario 3d land EU.cia"
"""
import struct
import sys
import os


def u32(b, off):
    return struct.unpack_from("<I", b, off)[0]


def main():
    if len(sys.argv) != 2:
        print("Usage: %s <file.cia>" % sys.argv[0])
        return 1

    path = sys.argv[1]
    if not os.path.exists(path):
        print("File not found: %s" % path)
        return 1

    size = os.path.getsize(path)
    with open(path, "rb") as f:
        hdr = f.read(0x2c)  # 44 bytes

    if len(hdr) < 0x2c:
        print("File too small to be a CIA")
        return 1

    vals = struct.unpack("<11I", hdr)
    (cert_size, ticket_size, tmd_size, meta_size, content_size,
     cert_off, ticket_off, tmd_off, meta_off, content_off,
     header_size) = vals

    print("File size : %d (0x%x)" % (size, size))
    print("Header fields (little-endian u32):")
    print("  cert_size   = 0x%08x (%d)" % (cert_size, cert_size))
    print("  ticket_size = 0x%08x (%d)" % (ticket_size, ticket_size))
    print("  tmd_size    = 0x%08x (%d)" % (tmd_size, tmd_size))
    print("  meta_size   = 0x%08x (%d)" % (meta_size, meta_size))
    print("  content_size= 0x%08x (%d)" % (content_size, content_size))
    print("  cert_off    = 0x%08x" % cert_off)
    print("  ticket_off  = 0x%08x" % ticket_off)
    print("  tmd_off     = 0x%08x" % tmd_off)
    print("  meta_off    = 0x%08x" % meta_off)
    print("  content_off = 0x%08x" % content_off)
    print("  header_size = 0x%08x" % header_size)
    print()

    # Try to parse TMD content count if tmd looks sane
    try:
        with open(path, "rb") as f:
            if tmd_off and tmd_off + tmd_size <= size:
                f.seek(tmd_off)
                tmd = f.read(tmd_size)
                content_count = struct.unpack_from(">H", tmd, 0x1de)[0]
                title_id = tmd[0x18c:0x194]
                print("TMD title_id   : %s" % title_id.hex())
                print("TMD content_count: %d" % content_count)
                print("Content entries:")
                for i in range(content_count):
                    off = 0x1e4 + i * 0x24
                    if off + 0x24 > len(tmd):
                        break
                    cid = u16(tmd, off)
                    index = u16(tmd, off + 2)
                    ctype = u16(tmd, off + 4)
                    csize = u32(tmd, off + 6)
                    print("  [%d] id=0x%04x index=%d type=0x%04x size=0x%08x (%d bytes)"
                          % (i, cid, index, ctype, csize, csize))
            else:
                print("TMD region not within file bounds (header variant).")
    except Exception as e:  # noqa
        print("Could not parse TMD: %s" % e)

    print()
    print("=" * 60)
    print("IMPORTANT - a CIA is ENCRYPTED.  To continue the decomp you need the")
    print("decrypted code.bin (the game's ARM code segment), not the raw CIA.")
    print()
    print("Steps to obtain code.bin:")
    print("  1. Decrypt the CIA -> .cci (needs title key + common key + movable.sed).")
    print("     Tools: 3ds-toolkit, ctrtool, GodMode9, or")
    print("     https://github.com/matiffeder/3DS-stuff")
    print("  2. From the decrypted .cci, extract ExeFS/code.bin (the NCCH code segment).")
    print("  3. Place it at the project root as `code.bin`.")
    print()
    print("Then build & compare:")
    print("  export ARMCC_PATH=/path/to/ARM/Compiler/5.06/update/bin")
    print("  python3 Tools/build.py")
    print("  python3 Tools/check.py")
    print("  python3 Tools/progress.py")
    print()
    print("ARMCC (ARM Compiler 5.06) is Windows-only - run it under Wine, or on a")
    print("Windows machine.  DEVKITARM (arm-none-eabi-readelf) is needed by check.py.")


def u16(b, off):
    return struct.unpack_from("<H", b, off)[0]


if __name__ == "__main__":
    sys.exit(main())
