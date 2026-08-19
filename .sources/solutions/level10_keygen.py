#!/usr/bin/env python3
"""Level 10 keygen — reference solution."""
import sys

M = 0xFFFFFFFF

def mix(name: str) -> int:
    h = 0x811C9DC5
    for c in name.encode():
        h = ((h ^ c) * 0x01000193) & M
    h ^= h >> 13
    h = (h * 0x5BD1E995) & M
    h ^= h >> 15
    return h

def rf(x, k):
    return ((((x << 5) & M) ^ (x >> 3)) + (x ^ k)) & M

def feistel4(seed, h):
    L, R = seed, h
    for k in (0xCAFEBABE, 0x8BADF00D, 0xFEEDFACE, 0xDEADC0DE):
        L, R = R, (L ^ rf(R, k)) & M
    return L ^ R

def rol(v, n):
    n &= 31
    return v if n == 0 else ((v << n) | (v >> (32 - n))) & M

def vm_run(acc, b):
    acc ^= b                        # MIXB
    acc ^= 0xA5A5A5A5               # XOR
    acc = (acc * 0x01000193) & M    # MUL
    acc ^= acc >> 13                # SHRXOR
    acc = (acc + 0xDEADBEEF) & M    # ADD
    acc = rol(acc, 7)               # ROL
    acc ^= b                        # MIXB
    acc = (acc * 0x5BD1E995) & M    # MUL
    acc ^= acc >> 15                # SHRXOR
    acc ^= 0x1337C0DE               # XOR
    return acc

def keygen(name: str) -> str:
    h = mix(name)
    a = h ^ 0x1337C0DE
    b = feistel4(a, h)
    c = vm_run(a, b)
    return f"{a:08X}-{b:08X}-{c:08X}"

if __name__ == "__main__":
    names = sys.argv[1:] or ["kali", "ariya", "reverser"]
    for n in names:
        print(f"{n:12s} {keygen(n)}")
