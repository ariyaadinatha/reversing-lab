#define _GNU_SOURCE
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ptrace.h>
#include <stdint.h>
#include "reveal.h"

/* flag ^ password */
static const unsigned char flagenc[] = {
    0x08, 0x5c, 0x3e, 0x03, 0x48, 0x13, 0x00, 0x56, 0x54, 0x47, 0x2d, 0x37,
    0x5a, 0x5d, 0x57, 0x17, 0x6c, 0x15, 0x1b, 0x01, 0x6c, 0x10, 0x6c, 0x0f,
    0x44, 0x09, 0x03, 0x4e
};

/*
 * Level 6 — "Paranoid"
 * Teaching point: anti-debug that does NOT announce itself. Instead of exiting
 * with "debugger detected", detection silently poisons the key schedule, so the
 * correct password stops working under a debugger. The naive workflow
 * (break on the compare, read the expected buffer) yields garbage.
 *
 * Three detections, each contributing to `taint`:
 *   1. /proc/self/status TracerPid != 0
 *   2. ptrace(PTRACE_TRACEME) fails (already traced)
 *   3. rdtsc delta too large (single-stepping)
 *
 * enc[i] = pw[i] ^ ((0x77 + i) & 0xff)   -- correct only when taint == 0
 * Password: n0_d3bugg3r_n33d3d
 */

static const unsigned char enc[18] = {
    0x19, 0x48, 0x26, 0x1e, 0x48, 0x1e, 0x08, 0x19, 0x18,
    0xb3, 0xf3, 0xdd, 0xed, 0xb7, 0xb6, 0xe2, 0xb4, 0xec
};

static unsigned char check_tracerpid(void) {
    FILE *f = fopen("/proc/self/status", "r");
    char line[256];
    unsigned char t = 0;
    if (!f) return 0;
    while (fgets(line, sizeof(line), f)) {
        if (strncmp(line, "TracerPid:", 10) == 0) {
            if (atoi(line + 10) != 0)
                t = 0x1F;
            break;
        }
    }
    fclose(f);
    return t;
}

static unsigned char check_traceme(void) {
    /* If a debugger already has us, this fails. */
    if (ptrace(PTRACE_TRACEME, 0, 1, 0) == -1)
        return 0x2B;
    /* Not traced: we just attached to ourselves. Detach so we stay debuggable
     * for the honest run. */
    ptrace(PTRACE_DETACH, 0, 1, 0);
    return 0;
}

static inline uint64_t rdtsc(void) {
    unsigned int lo, hi;
    __asm__ __volatile__("rdtsc" : "=a"(lo), "=d"(hi));
    return ((uint64_t)hi << 32) | lo;
}

static unsigned char check_timing(void) {
    uint64_t t0 = rdtsc();
    volatile int junk = 0;
    for (int i = 0; i < 200; i++)
        junk += i;
    uint64_t t1 = rdtsc();
    (void)junk;
    /* A few thousand cycles is normal. Single-stepping costs millions. */
    return ((t1 - t0) > 4000000ULL) ? 0x43 : 0;
}

int main(void) {
    char buf[128];
    unsigned char taint = 0;

    printf("=== crackme level 06 : Paranoid ===\n");
    printf("I do not like being watched.\n");
    printf("Password: ");
    fflush(stdout);

    if (!fgets(buf, sizeof(buf), stdin)) return 1;
    size_t n = strlen(buf);
    if (n > 0 && buf[n - 1] == '\n') buf[--n] = '\0';

    taint ^= check_tracerpid();
    taint ^= check_traceme();
    taint ^= check_timing();

    if (n != sizeof(enc))
        goto denied;

    unsigned char keybase = (unsigned char)(0x77 + taint);
    for (size_t i = 0; i < sizeof(enc); i++) {
        unsigned char want = (unsigned char)(enc[i] ^ ((keybase + i) & 0xFF));
        if ((unsigned char)buf[i] != want)
            goto denied;
    }

    printf("\n[+] Nobody is watching. Good.\n");
    reveal(flagenc, sizeof(flagenc), (const unsigned char *)buf, n);
    return 0;

denied:
    printf("\n[-] Wrong.\n");
    return 1;
}
