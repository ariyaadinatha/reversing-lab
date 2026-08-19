#!/usr/bin/env python3
"""Build level09.c: compile the payload, extract its machine code, XOR-encrypt
it, and emit a C file that decrypts it into RWX memory at runtime."""
import subprocess, tempfile, os, sys

HERE = os.path.dirname(os.path.abspath(__file__))
PW = b"ph03n1x_r1s3s_1n_r4m"
assert len(PW) == 20

# 1. compile the payload to a relocation-free object
tmp = tempfile.mkdtemp()
obj = os.path.join(tmp, "p9.o")
bin_ = os.path.join(tmp, "p9.bin")
subprocess.run(["gcc", "-O1", "-c", "-fno-pic", "-fno-stack-protector",
                "-fomit-frame-pointer", "-fno-asynchronous-unwind-tables",
                "-ffreestanding", "-o", obj,
                os.path.join(HERE, "level09_payload.c")], check=True)

relocs = subprocess.run(["objdump", "-r", obj], capture_output=True, text=True).stdout
if "OFFSET" in relocs:
    sys.exit("FATAL: payload has relocations, it will not survive relocation:\n" + relocs)

subprocess.run(["objcopy", "-O", "binary", "--only-section=.text", obj, bin_], check=True)
code = open(bin_, "rb").read()
assert len(code) > 0

# 2. encrypt with a positional keystream
def ks(i): return (0xA5 + i * 17) & 0xFF
enc = bytes(code[i] ^ ks(i) for i in range(len(code)))

# 3. the comparison table stays in plain .rodata — the *algorithm* is the secret
tbl = bytes((((PW[i] ^ ((0x37 + i * 5) & 0xFF)) & 0xFF) + ((i * i) & 0x1F)) & 0xFF
            for i in range(len(PW)))

FLAG = b"flag{c0d3_th4t_0n1y_l1v3s_1n_m3m0ry}"
flagenc = bytes(FLAG[i] ^ PW[i % len(PW)] for i in range(len(FLAG)))

def arr(data, per=12):
    return "\n".join("    " + ", ".join(f"0x{b:02x}" for b in data[i:i + per]) +
                     ("," if i + per < len(data) else "")
                     for i in range(0, len(data), per))

src = r'''#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <sys/mman.h>
#include "reveal.h"

/*
 * Level 9 — "Phoenix"
 * Teaching point: the real checker DOES NOT EXIST in the file as code. It is an
 * encrypted blob. At runtime it is decrypted into RWX memory and called through
 * a function pointer. Disassembling the binary shows you the loader and nothing
 * else. You must either decrypt the blob statically (the keystream is right
 * there in the loader) or dump the page after decryption.
 *
 * The comparison table is deliberately left in plain .rodata: the secret here
 * is the TRANSFORM, not the target values.
 *
 * Hidden payload:  v = (s[i] ^ (0x37 + i*5)) + ((i*i) & 0x1f);  v == tbl[i]
 * Password: __PW__
 */

/* encrypted machine code: enc[i] = code[i] ^ ((0xA5 + i*17) & 0xff) */
static const unsigned char blob[] = {
__ENC__
};

static const unsigned char tbl[20] = {
__TBL__
};

/* flag ^ password */
static const unsigned char flagenc[] = {
__FLG__
};

typedef int (*checker_fn)(const unsigned char *, const unsigned char *);

int main(void) {
    char buf[128];

    printf("=== crackme level 09 : Phoenix ===\n");
    printf("You will not find my logic in my file.\n");
    printf("Password: ");
    fflush(stdout);

    if (!fgets(buf, sizeof(buf), stdin)) return 1;
    size_t n = strlen(buf);
    if (n > 0 && buf[n - 1] == '\n') buf[--n] = '\0';

    if (n != sizeof(tbl)) {
        printf("\n[-] Rejected.\n");
        return 1;
    }

    /* allocate a writable+executable page and rebuild the checker there */
    size_t pagesz = 4096;
    void *mem = mmap(NULL, pagesz, PROT_READ | PROT_WRITE,
                     MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (mem == MAP_FAILED) {
        printf("\n[!] mmap failed\n");
        return 2;
    }

    unsigned char *p = (unsigned char *)mem;
    for (size_t i = 0; i < sizeof(blob); i++)
        p[i] = (unsigned char)(blob[i] ^ (unsigned char)(0xA5 + i * 17));

    if (mprotect(mem, pagesz, PROT_READ | PROT_EXEC) != 0) {
        printf("\n[!] mprotect failed\n");
        return 2;
    }

    checker_fn check = (checker_fn)mem;
    int ok = check((const unsigned char *)buf, tbl);

    /* burn the evidence */
    mprotect(mem, pagesz, PROT_READ | PROT_WRITE);
    memset(mem, 0, sizeof(blob));
    munmap(mem, pagesz);

    if (ok) {
        printf("\n[+] Risen from the ashes.\n");
        reveal(flagenc, sizeof(flagenc), (const unsigned char *)buf, n);
        return 0;
    }

    printf("\n[-] Rejected.\n");
    return 1;
}
'''
src = (src.replace("__ENC__", arr(enc))
          .replace("__TBL__", arr(tbl))
          .replace("__FLG__", arr(flagenc))
          .replace("__PW__", PW.decode()))

out = os.path.join(HERE, "level09.c")
open(out, "w").write(src)
print(f"wrote {out}: {len(code)} bytes of payload code, {len(tbl)}-byte table")
