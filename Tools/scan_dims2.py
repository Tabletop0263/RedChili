import struct

d = open('Super Mario 3D Land (Europe) (En,Fr,De,Es,It,Nl,Pt,Ru) (Rev 2).3ds', 'rb').read()
cs = 0x1EB700
ce = cs + 0x40130

def ic(o):
    return cs <= o < ce

def count_16(val):
    c = 0
    p = 0
    while True:
        p = d.find(struct.pack('<H', val), p)
        if p < 0:
            break
        if not ic(p):
            c += 1
        p += 1
    return c

def count_16_with_next(val, next_val):
    c = 0
    p = 0
    while True:
        p = d.find(struct.pack('<H', val), p)
        if p < 0:
            break
        if not ic(p) and p + 4 <= len(d):
            nxt = struct.unpack('<H', d[p+2:p+4])[0]
            if nxt == next_val:
                c += 1
        p += 1
    return c

print("=== 16-bit value counts (outside code.bin) ===")
for val in [240, 320, 400, 480, 800]:
    print(f"  val={val}: {count_16(val)} occurrences")

print()
print("=== 16-bit pairs: val immediately followed by next_val ===")
for first, second in [(240, 400), (400, 240), (240, 320), (320, 240), (240, 480), (480, 240), (240, 800), (800, 240)]:
    c = count_16_with_next(first, second)
    print(f"  H/W={first} -> H/W={second}: {c} occurrences")

print()
print("=== Pairs with H/W=240 on either side of another value ===")
for mid in [400, 320, 480, 800]:
    # H=240 before mid
    c_before = count_16_with_next(240, mid)
    # mid before H=240
    c_after = count_16_with_next(mid, 240)
    print(f"  H=240 -> W/H={mid}: {c_before}")
    print(f"  W/H={mid} -> H=240: {c_after}")

print()
print("=== Detailed: H=240 followed by W=400 (locations) ===")
p = 0
while True:
    p = d.find(struct.pack('<HH', 240, 400), p)
    if p < 0:
        break
    if not ic(p):
        print(f"  0x{p:08x}: H=240, W=400")
    p += 1

print()
print("=== Detailed: W=400 followed by H=240 (locations) ===")
p = 0
while True:
    p = d.find(struct.pack('<HH', 400, 240), p)
    if p < 0:
        break
    if not ic(p):
        print(f"  0x{p:08x}: W=400, H=240")
    p += 1

print()
print("=== Detailed: H=240 followed by W=800 (locations) ===")
p = 0
while True:
    p = d.find(struct.pack('<HH', 240, 800), p)
    if p < 0:
        break
    if not ic(p):
        print(f"  0x{p:08x}: H=240, W=800")
    p += 1

print()
print("=== Detailed: W=800 followed by H=240 (locations) ===")
p = 0
while True:
    p = d.find(struct.pack('<HH', 800, 240), p)
    if p < 0:
        break
    if not ic(p):
        print(f"  0x{p:08x}: W=800, H=240")
    p += 1
