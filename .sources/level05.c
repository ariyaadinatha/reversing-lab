#include <stdio.h>
#include <string.h>
#include "reveal.h"

/*
 * Level 5 — "Rotor"
 * Teaching point: stripped binary + a genuinely invertible per-character
 * transform. You must locate main without symbols, then run the maths backwards.
 *   tbl[i] = rotl8( ((in[i] + i*3) & 0xff) ^ key[i%5], 2 )
 * Password: r0t0rs_sp1n_f4st!!
 */

static const unsigned char key[5] = { 0x3F, 0x81, 0x1D, 0xC4, 0x6A };

static const unsigned char tbl[18] = {
    0x35, 0xca, 0x9d, 0xf7, 0x50, 0xf6, 0xc3, 0x56, 0x31,
    0x98, 0xce, 0x04, 0x5e, 0x7e, 0xdf, 0x7a, 0x43, 0x25
};

/* flag ^ password */
static const unsigned char flagenc[] = {
    0x14, 0x5c, 0x15, 0x57, 0x09, 0x00, 0x2f, 0x42, 0x1e, 0x5f, 0x5f, 0x31,
    0x01, 0x6b, 0x11, 0x40, 0x42, 0x4a, 0x05, 0x04, 0x06, 0x54, 0x01, 0x2c,
    0x28, 0x43, 0x02, 0x5a, 0x1d, 0x22
};

static unsigned char rotl8(unsigned char v, int n) {
    return (unsigned char)((v << n) | (v >> (8 - n)));
}

int main(void) {
    char buf[128];

    printf("=== crackme level 05 : Rotor ===\n");
    printf("No symbols. No mercy.\n");
    printf("Key: ");
    fflush(stdout);

    if (!fgets(buf, sizeof(buf), stdin)) return 1;
    size_t n = strlen(buf);
    if (n > 0 && buf[n - 1] == '\n') buf[--n] = '\0';

    if (n != sizeof(tbl))
        goto denied;

    for (size_t i = 0; i < sizeof(tbl); i++) {
        unsigned char v = (unsigned char)((unsigned char)buf[i] + (unsigned char)(i * 3));
        v ^= key[i % 5];
        v = rotl8(v, 2);
        if (v != tbl[i])
            goto denied;
    }

    printf("\n[+] The rotor aligns.\n");
    reveal(flagenc, sizeof(flagenc), (const unsigned char *)buf, n);
    return 0;

denied:
    printf("\n[-] The rotor jams.\n");
    return 1;
}
