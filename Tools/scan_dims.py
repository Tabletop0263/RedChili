import struct

d = open('Super Mario 3D Land (Europe) (En,Fr,De,Es,It,Nl,Pt,Ru) (Rev 2).3ds', 'rb').read()
cs = 0x1EB700
ce = cs + 0x40130

def ic(o):
    return cs <= o < ce

for w in [320, 480, 800]:
    c = 0
    p = 0
    while True:
        p = d.find(struct.pack('<H', w), p)
        if p < 0:
            break
        if not ic(p):
            print(f'W={w}: 0x{p:08x}')
            c += 1
        p += 1
    print(f'Total W={w}: {c}')

print()
print('=== Search for H=480 (0x01E0) ===')
c = 0
p = 0
while True:
    p = d.find(struct.pack('<H', 480), p)
    if p < 0:
        break
    if not ic(p):
        print(f'H=480: 0x{p:08x}')
        c += 1
    p += 1
print(f'Total H=480: {c}')

print()
print('=== Search for H=240 pairs with W=800 nearby ===')
c = 0
p = 0
while True:
    p = d.find(struct.pack('<H', 240), p)
    if p < 0:
        break
    if not ic(p):
        # Check if followed by W=800
        if p + 4 <= len(d):
            w_val = struct.unpack('<H', d[p+2:p+4])[0]
            if w_val == 800:
                print(f'H=240 followed by W=800 at 0x{p:08x}')
                c += 1
    p += 1
print(f'Total H=240/W=800 pairs: {c}')
