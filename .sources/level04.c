#include <stdio.h>
#include <string.h>
#include "reveal.h"

/* the valid serial depends on the username, so the flag uses a fixed key */
static const unsigned char fkey[] = { 0xDE, 0xAD, 0xBE, 0xEF, 0x15, 0x05 };
static const unsigned char flagenc[] = {
    0xb8, 0xc1, 0xdf, 0x88, 0x6e, 0x77, 0xed, 0x9c, 0xd3, 0x9f, 0x24, 0x36,
    0xb3, 0x9e, 0xd0, 0x9b, 0x4a, 0x61, 0xee, 0xc3, 0xca, 0xb0, 0x24, 0x6b,
    0xa8, 0x9e, 0xcc, 0x9b, 0x68
};

/*
 * Level 4 — "Name & Serial"
 * Teaching point: the classic keygen. The hash is one-way, but you do not need
 * to invert it — you only need to reimplement it forward.
 *   h = 0x1505; for each c: h = (h*33) ^ c
 *   serial = "%08X" of (h ^ 0xDEADBEEF)
 * e.g. kali -> A2D89C85
 */

static unsigned int keyhash(const char *s) {
    unsigned int h = 0x1505u;
    while (*s) {
        h = (h * 33u) ^ (unsigned char)*s;
        s++;
    }
    return h;
}

static void chomp(char *s) {
    size_t n = strlen(s);
    if (n > 0 && s[n - 1] == '\n')
        s[n - 1] = '\0';
}

int main(void) {
    char name[64], serial[64], expect[16];

    printf("=== crackme level 04 : Registration ===\n");
    printf("Username: ");
    fflush(stdout);
    if (!fgets(name, sizeof(name), stdin)) return 1;
    chomp(name);

    printf("Serial:   ");
    fflush(stdout);
    if (!fgets(serial, sizeof(serial), stdin)) return 1;
    chomp(serial);

    if (strlen(name) < 4) {
        printf("\n[-] Username must be at least 4 characters.\n");
        return 1;
    }

    unsigned int h = keyhash(name) ^ 0xDEADBEEFu;
    snprintf(expect, sizeof(expect), "%08X", h);

    if (strcmp(serial, expect) == 0) {
        printf("\n[+] Registered to: %s\n", name);
        printf("[+] Thank you for supporting independent software!\n");
        reveal(flagenc, sizeof(flagenc), fkey, sizeof(fkey));
        return 0;
    }

    printf("\n[-] Invalid serial for that username.\n");
    return 1;
}
