#include <stdio.h>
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
 * Password: ph03n1x_r1s3s_1n_r4m
 */

/* encrypted machine code: enc[i] = code[i] ^ ((0xA5 + i*17) & 0xff) */
static const unsigned char blob[] = {
    0x1c, 0x81, 0xc7, 0xd8, 0xe9, 0x40, 0x0b, 0x1c, 0x2d, 0x3e, 0x29, 0x4e,
    0x7e, 0x9d, 0x17, 0xa4, 0xb5, 0xc6, 0xd7, 0xe8, 0x9f, 0x6c, 0x35, 0x23,
    0x22, 0xca, 0x5f, 0x70, 0x81, 0x92, 0xa3, 0xd2, 0xa3, 0xf8, 0xe8, 0xe7,
    0x8d, 0x1a, 0x2b, 0x3c, 0x4d, 0x5e, 0x09, 0xe6, 0xbf, 0xad, 0xac, 0x40,
    0xd5, 0xe6, 0xf7, 0x08, 0x19, 0x4c, 0x5d, 0x62, 0x52, 0x71, 0xfb, 0x90,
    0xa1, 0xb2, 0xc3, 0xd4, 0xa4, 0x7f, 0xcf, 0x5c, 0x1b, 0x3e, 0x5c, 0xd5,
    0xbd, 0x71, 0x20, 0x62, 0x32, 0x22, 0xcc, 0xa0, 0xf4, 0xc6, 0x2f, 0x2c,
    0x2f, 0x3f, 0x48, 0x24, 0xfe, 0x4c, 0x9e, 0x33, 0x00, 0xd7, 0xab, 0x77,
    0xff, 0x02, 0x52, 0xe4, 0xf1, 0x5b, 0x6b, 0x7c, 0x8d, 0x5d, 0x17, 0xc0,
    0xd1, 0xe2, 0xf3, 0xc7
};

static const unsigned char tbl[20] = {
    0x47, 0x55, 0x75, 0x7e, 0x35, 0x7a, 0x31, 0x16, 0x2d, 0x66, 0x1e, 0x76,
    0x10, 0x30, 0x50, 0xed, 0xd8, 0xff, 0xa9, 0x04
};

/* flag ^ password */
static const unsigned char flagenc[] = {
    0x16, 0x04, 0x51, 0x54, 0x15, 0x52, 0x48, 0x3b, 0x41, 0x6e, 0x07, 0x5b,
    0x47, 0x2b, 0x6e, 0x5e, 0x31, 0x43, 0x4d, 0x32, 0x1c, 0x59, 0x46, 0x00,
    0x1d, 0x6e, 0x49, 0x31, 0x2d, 0x5c, 0x40, 0x5e, 0x43, 0x2d, 0x48, 0x13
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
