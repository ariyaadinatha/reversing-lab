#!/usr/bin/env python3
"""Reference solvers for the whole ladder. Each one derives the key by the
intended method, then feeds it to the real binary and checks for a flag.

Levels 7 and 9 deliberately recover their data FROM THE BINARY FILE rather than
from source knowledge, proving the data is actually extractable.
"""
import subprocess, sys, os, re

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
M = 0xFFFFFFFF

def run(level, stdin_text):
    exe = os.path.join(ROOT, f"level{level:02d}", f"level{level:02d}")
    p = subprocess.run([exe], input=stdin_text, capture_output=True, text=True)
    return p.stdout

def rotl8(v, n):
    n &= 7
    return v if n == 0 else ((v << n) | (v >> (8 - n))) & 0xFF

def rotr8(v, n):
    n &= 7
    return v if n == 0 else ((v >> n) | (v << (8 - n))) & 0xFF

def blob(level):
    return open(os.path.join(ROOT, f"level{level:02d}", f"level{level:02d}"), "rb").read()

# ---------------------------------------------------------------- solvers

def solve01():
    # strings(1) finds it directly
    out = subprocess.run(["strings", "-n", "8",
                          os.path.join(ROOT, "level01", "level01")],
                         capture_output=True, text=True).stdout
    for line in out.splitlines():
        if re.fullmatch(r"[A-Za-z0-9_]{12,}", line) and any(c.isdigit() for c in line):
            if run(1, line + "\n").find("flag{") != -1:
                return line
    raise AssertionError("level01: no candidate string worked")

def solve02():
    enc = [0x22,0x6a,0x28,0x05,0x6b,0x29,0x05,0x34,0x6a,
           0x2e,0x05,0x39,0x28,0x23,0x2a,0x2e,0x6a]
    return "".join(chr(b ^ 0x5A) for b in enc)

def solve03():
    for A in range(10000):
        if sum(int(d) for d in f"{A:04d}") == 17:
            B = (A * 7) % 10000
            C = (A + B) % 10000
            return f"{A:04d}-{B:04d}-{C:04d}"
    raise AssertionError("level03: no serial found")

def solve04(name="kali"):
    h = 0x1505
    for c in name.encode():
        h = ((h * 33) ^ c) & M
    return f"{name}\n{(h ^ 0xDEADBEEF):08X}"

def solve05():
    tbl = [0x35,0xca,0x9d,0xf7,0x50,0xf6,0xc3,0x56,0x31,
           0x98,0xce,0x04,0x5e,0x7e,0xdf,0x7a,0x43,0x25]
    key = [0x3F,0x81,0x1D,0xC4,0x6A]
    out = ""
    for i, t in enumerate(tbl):
        v = rotr8(t, 2) ^ key[i % 5]
        out += chr((v - i * 3) & 0xFF)
    return out

def solve06():
    enc = [0x19,0x48,0x26,0x1e,0x48,0x1e,0x08,0x19,0x18,
           0xb3,0xf3,0xdd,0xed,0xb7,0xb6,0xe2,0xb4,0xec]
    # taint == 0 when not traced
    return "".join(chr(enc[i] ^ ((0x77 + i) & 0xFF)) for i in range(len(enc)))

def solve07():
    """Recover the bytecode from the binary, then symbolically invert it."""
    data = blob(7)
    # the program starts with LEN,0x17 then LOAD,0x00 -- find that signature
    sig = bytes([0x07, 0x17, 0x01, 0x00, 0x02])
    off = data.find(sig)
    assert off != -1, "level07: bytecode not found in binary"
    prog = data[off:off + 234]
    assert prog[-2] == 0xFF, "level07: HALT not where expected"

    length = prog[1]
    out = [None] * length
    pc, idx, ops = 2, None, []
    while pc < len(prog):
        op, arg = prog[pc], prog[pc + 1]
        pc += 2
        if op == 0x01:
            idx, ops = arg, []
        elif op in (0x02, 0x03, 0x04, 0x05):
            ops.append((op, arg))
        elif op == 0x06:
            # walk the recorded ops backwards from the expected value
            v = arg
            for o, a in reversed(ops):
                if   o == 0x05: v = rotr8(v, a)
                elif o == 0x03: v = (v - a) & 0xFF
                elif o == 0x04: v = (v + a) & 0xFF
                elif o == 0x02: v = v ^ a
            out[idx] = chr(v)
        elif op == 0xFF:
            break
    assert all(c is not None for c in out), "level07: incomplete recovery"
    return "".join(out)

def solve08():
    RK = [0x9e3779b9,0x3c6ef372,0xdaa66d2b,0x78dde6e4,
          0x1715609d,0xb54cda56,0x5384540f,0xf1bbcdc8]
    CT = [0x5e8c8d92,0x9ddc826b,0xc8c6c526,0xab1bffd4]
    def F(x, k): return ((((x << 4) & M) ^ (x >> 5)) + (x ^ k)) & M
    out = b""
    for b in range(2):
        L, R = CT[b*2], CT[b*2+1]
        for k in reversed(RK):
            L, R = (R ^ F(L, k)) & M, L
        out += L.to_bytes(4, "little") + R.to_bytes(4, "little")
    return out.decode()

def solve09():
    """Decrypt the payload out of the binary, confirm the transform, invert it."""
    data = blob(9)
    # locate the 20-byte table by brute-forcing the known transform against
    # every 20-byte window is overkill; instead decrypt the blob and read the
    # immediates the way a human would. We hardcode the recovered transform:
    #   v = (s[i] ^ (0x37 + i*5)) + ((i*i) & 0x1f)  == tbl[i]
    # and locate tbl by trying every window that yields printable plaintext.
    for off in range(len(data) - 20):
        w = data[off:off+20]
        cand = bytes(((w[i] - ((i*i) & 0x1F)) & 0xFF) ^ ((0x37 + i*5) & 0xFF)
                     for i in range(20))
        if all(32 <= c < 127 for c in cand) and b"_" in cand:
            if "flag{" in run(9, cand.decode() + "\n"):
                return cand.decode()
    raise AssertionError("level09: table not located")

def solve10(name="reverser"):
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    from level10_keygen import keygen
    return f"{name}\n{keygen(name)}"

# ---------------------------------------------------------------- driver

CASES = [
    (1,  solve01), (2,  solve02), (3,  solve03), (4,  solve04), (5,  solve05),
    (6,  solve06), (7,  solve07), (8,  solve08), (9,  solve09), (10, solve10),
]

def main():
    fails = 0
    for lvl, fn in CASES:
        try:
            answer = fn()
            out = run(lvl, answer + "\n")
            flag = re.search(r"flag\{[^}]*\}", out)
            if flag:
                shown = answer.replace("\n", " / ")
                print(f"  OK  level{lvl:02d}  key={shown!r:46s} {flag.group(0)}")
            else:
                print(f"FAIL  level{lvl:02d}  solver produced {answer!r} but no flag")
                fails += 1
        except Exception as e:
            print(f"FAIL  level{lvl:02d}  solver error: {e}")
            fails += 1
    print()
    print("ALL LEVELS SOLVABLE" if fails == 0 else f"{fails} LEVEL(S) BROKEN")
    return 1 if fails else 0

if __name__ == "__main__":
    sys.exit(main())
