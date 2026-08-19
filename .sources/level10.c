#define _GNU_SOURCE
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdint.h>
#include <sys/ptrace.h>
#include "reveal.h"

/* the valid key depends on the username, so the flag uses a fixed key */
static const unsigned char fkey[] = { 0x13, 0x37, 0xC0, 0xDE, 0xCA, 0xFE, 0xBA, 0xBE };
static const unsigned char flagenc[] = {
    0x75, 0x5b, 0xa1, 0xb9, 0xb1, 0x87, 0x8a, 0xcb, 0x4c, 0x40, 0xb2, 0xee,
    0xbe, 0xcd, 0xe5, 0x8a, 0x4c, 0x5c, 0xf3, 0xa7, 0xad, 0xcd, 0xd4, 0xe1,
    0x64, 0x04, 0xac, 0xbd, 0xfa, 0x93, 0x89, 0xe1, 0x7b, 0x07, 0xad, 0xed,
    0xb7
};

/*
 * Level 10 — "Hydra"
 * Final boss. Stripped, three independent stages, anti-debug poisoning, and a
 * bytecode VM. No single valid key exists: the key is a function of the
 * username, so nothing short of a working keygen will do.
 *
 *   Username: >= 4 chars
 *   Key:      AAAAAAAA-BBBBBBBB-CCCCCCCC   (uppercase hex, 3 x uint32)
 *
 *   H = mix(username)
 *   Stage 1:  A == H ^ 0x1337C0DE ^ taint_word
 *   Stage 2:  B == feistel4(A, H)
 *   Stage 3:  C == vm_run(A, B)
 */

/* ------------------------------------------------------------------ stage 0 */

static uint32_t mix(const char *s) {
    uint32_t h = 0x811C9DC5u;
    while (*s) {
        h ^= (unsigned char)*s++;
        h *= 0x01000193u;
    }
    h ^= h >> 13;
    h *= 0x5BD1E995u;
    h ^= h >> 15;
    return h;
}

/* ---------------------------------------------------------------- anti-debug */

static uint32_t taint_word(void) {
    uint32_t t = 0;

    FILE *f = fopen("/proc/self/status", "r");
    if (f) {
        char line[256];
        while (fgets(line, sizeof(line), f)) {
            if (strncmp(line, "TracerPid:", 10) == 0) {
                if (atoi(line + 10) != 0) t ^= 0xB16B00B5u;
                break;
            }
        }
        fclose(f);
    }

    if (ptrace(PTRACE_TRACEME, 0, 1, 0) == -1)
        t ^= 0x5EC0FFEEu;
    else
        ptrace(PTRACE_DETACH, 0, 1, 0);

    return t;
}

/* ------------------------------------------------------------------ stage 2 */

static uint32_t rf(uint32_t x, uint32_t k) {
    return ((x << 5) ^ (x >> 3)) + (x ^ k);
}

static uint32_t feistel4(uint32_t seed, uint32_t h) {
    uint32_t L = seed, R = h;
    static const uint32_t rk[4] = {
        0xCAFEBABEu, 0x8BADF00Du, 0xFEEDFACEu, 0xDEADC0DEu
    };
    for (int i = 0; i < 4; i++) {
        uint32_t nl = R;
        uint32_t nr = L ^ rf(R, rk[i]);
        L = nl;
        R = nr;
    }
    return L ^ R;
}

/* ------------------------------------------------------------------ stage 3 */

/* op, imm32(LE) */
static const unsigned char vmprog[] = {
    0x16, 0x00, 0x00, 0x00, 0x00,             /* MIXB                */
    0x11, 0xa5, 0xa5, 0xa5, 0xa5,             /* XOR 0xa5a5a5a5      */
    0x13, 0x93, 0x01, 0x00, 0x01,             /* MUL 0x01000193      */
    0x15, 0x0d, 0x00, 0x00, 0x00,             /* SHRXOR 13           */
    0x12, 0xef, 0xbe, 0xad, 0xde,             /* ADD 0xdeadbeef      */
    0x14, 0x07, 0x00, 0x00, 0x00,             /* ROL 7               */
    0x16, 0x00, 0x00, 0x00, 0x00,             /* MIXB                */
    0x13, 0x95, 0xe9, 0xd1, 0x5b,             /* MUL 0x5bd1e995      */
    0x15, 0x0f, 0x00, 0x00, 0x00,             /* SHRXOR 15           */
    0x11, 0xde, 0xc0, 0x37, 0x13,             /* XOR 0x1337c0de      */
    0xff, 0x00, 0x00, 0x00, 0x00              /* HALT                */
};

static uint32_t vm_run(uint32_t acc, uint32_t b) {
    const unsigned char *pc = vmprog;

    for (;;) {
        unsigned char op = pc[0];
        uint32_t imm;
        memcpy(&imm, pc + 1, 4);
        pc += 5;

        switch (op) {
        case 0x11: acc ^= imm; break;
        case 0x12: acc += imm; break;
        case 0x13: acc *= imm; break;
        case 0x14: {
            unsigned n = imm & 31u;
            if (n) acc = (acc << n) | (acc >> (32 - n));
            break;
        }
        case 0x15: acc ^= acc >> (imm & 31u); break;
        case 0x16: acc ^= b; break;
        case 0xFF: return acc;
        default:   return 0;
        }
    }
}

/* --------------------------------------------------------------------- main */

static void chomp(char *s) {
    size_t n = strlen(s);
    if (n > 0 && s[n - 1] == '\n') s[n - 1] = '\0';
}

static int hex32(const char *p, uint32_t *out) {
    uint32_t v = 0;
    for (int i = 0; i < 8; i++) {
        char c = p[i];
        int d;
        if (c >= '0' && c <= '9')      d = c - '0';
        else if (c >= 'A' && c <= 'F') d = c - 'A' + 10;
        else return 0;
        v = (v << 4) | (uint32_t)d;
    }
    *out = v;
    return 1;
}

int main(void) {
    char name[64], key[64];
    uint32_t A, B, C;

    printf("=== crackme level 10 : Hydra ===\n");
    printf("Cut off one head and two more take its place.\n\n");

    printf("Username: ");
    fflush(stdout);
    if (!fgets(name, sizeof(name), stdin)) return 1;
    chomp(name);

    printf("Key:      ");
    fflush(stdout);
    if (!fgets(key, sizeof(key), stdin)) return 1;
    chomp(key);

    if (strlen(name) < 4) {
        printf("\n[-] Username too short.\n");
        return 1;
    }
    if (strlen(key) != 26 || key[8] != '-' || key[17] != '-')
        goto denied;
    if (!hex32(key + 0, &A) || !hex32(key + 9, &B) || !hex32(key + 18, &C))
        goto denied;

    uint32_t H = mix(name);

    /* stage 1 — poisoned if we are being traced */
    if (A != (H ^ 0x1337C0DEu ^ taint_word()))
        goto denied;

    /* stage 2 */
    if (B != feistel4(A, H))
        goto denied;

    /* stage 3 */
    if (C != vm_run(A, B))
        goto denied;

    printf("\n[+] All three heads satisfied.\n");
    printf("[+] Licensed to: %s\n", name);
    reveal(flagenc, sizeof(flagenc), fkey, sizeof(fkey));
    return 0;

denied:
    printf("\n[-] Invalid license.\n");
    return 1;
}
