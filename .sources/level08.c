#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include "reveal.h"

/* flag ^ password */
static const unsigned char flagenc[] = {
    0x00, 0x5f, 0x50, 0x14, 0x0f, 0x41, 0x44, 0x31, 0x6e, 0x1a, 0x1e, 0x00,
    0x2d, 0x06, 0x03, 0x11, 0x08, 0x57, 0x42, 0x2c, 0x16, 0x07, 0x52, 0x34,
    0x46, 0x5a, 0x04, 0x57, 0x01, 0x09
};

/*
 * Level 8 — "Feistel"
 * Teaching point: real crypto reversing. The password is encrypted with an
 * 8-round Feistel network and compared against embedded ciphertext. You cannot
 * derive the key character-by-character — you must recognise the structure and
 * run the rounds backwards (Feistel is invertible regardless of F).
 *
 *   round: (L,R) -> (R, L ^ F(R, k))
 *   F(x,k) = ((x << 4) ^ (x >> 5)) + (x ^ k)     (all uint32, wrapping)
 *
 * Password: f31st31_1nv3rt3d
 */

static const uint32_t RK[8] = {
    0x9e3779b9, 0x3c6ef372, 0xdaa66d2b, 0x78dde6e4,
    0x1715609d, 0xb54cda56, 0x5384540f, 0xf1bbcdc8
};

static const uint32_t CT[4] = {
    0x5e8c8d92, 0x9ddc826b, 0xc8c6c526, 0xab1bffd4
};

static uint32_t F(uint32_t x, uint32_t k) {
    return (((x << 4) ^ (x >> 5)) + (x ^ k));
}

static void encrypt_block(uint32_t *L, uint32_t *R) {
    uint32_t l = *L, r = *R;
    for (int i = 0; i < 8; i++) {
        uint32_t nl = r;
        uint32_t nr = l ^ F(r, RK[i]);
        l = nl;
        r = nr;
    }
    *L = l;
    *R = r;
}

int main(void) {
    char buf[128];

    printf("=== crackme level 08 : Feistel ===\n");
    printf("16 characters. I will encrypt them and compare.\n");
    printf("Password: ");
    fflush(stdout);

    if (!fgets(buf, sizeof(buf), stdin)) return 1;
    size_t n = strlen(buf);
    if (n > 0 && buf[n - 1] == '\n') buf[--n] = '\0';

    if (n != 16) {
        printf("\n[-] Wrong length.\n");
        return 1;
    }

    for (int b = 0; b < 2; b++) {
        uint32_t L, R;
        memcpy(&L, buf + b * 8 + 0, 4);
        memcpy(&R, buf + b * 8 + 4, 4);
        encrypt_block(&L, &R);
        if (L != CT[b * 2] || R != CT[b * 2 + 1]) {
            printf("\n[-] Ciphertext mismatch.\n");
            return 1;
        }
    }

    printf("\n[+] Plaintext recovered. Impressive.\n");
    reveal(flagenc, sizeof(flagenc), (const unsigned char *)buf, n);
    return 0;
}
