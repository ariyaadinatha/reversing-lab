#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "reveal.h"

/* many serials are valid, so the flag is keyed on the rule constants instead */
static const unsigned char fkey[] = { 0x11, 0x07, 0x27, 0x10 };
static const unsigned char flagenc[] = {
    0x77, 0x6b, 0x46, 0x77, 0x6a, 0x69, 0x17, 0x4f, 0x7a, 0x34, 0x5e, 0x4f,
    0x62, 0x73, 0x17, 0x62, 0x22, 0x63, 0x78, 0x20, 0x7f, 0x6b, 0x5e, 0x4f,
    0x63, 0x72, 0x16, 0x23, 0x62, 0x7a
};

/*
 * Level 3 — "The Accountant"
 * Teaching point: no stored secret at all. The key is defined by constraints,
 * so you cannot "find" it — you must derive a generator.
 * Format: AAAA-BBBB-CCCC (all decimal digits)
 *   digitsum(A) == 17
 *   B == (A * 7) % 10000
 *   C == (A + B) % 10000
 * Many valid serials exist. e.g. 0089-0623-0712
 */

static int group(const char *p, int *out) {
    int v = 0;
    for (int i = 0; i < 4; i++) {
        if (!isdigit((unsigned char)p[i]))
            return 0;
        v = v * 10 + (p[i] - '0');
    }
    *out = v;
    return 1;
}

static int digitsum(int v) {
    int s = 0;
    for (int i = 0; i < 4; i++) {
        s += v % 10;
        v /= 10;
    }
    return s;
}

int main(void) {
    char buf[128];
    int a, b, c;

    printf("=== crackme level 03 : The Accountant ===\n");
    printf("Serial format: AAAA-BBBB-CCCC\n");
    printf("Enter your serial: ");
    fflush(stdout);

    if (!fgets(buf, sizeof(buf), stdin)) {
        printf("\nno input, goodbye.\n");
        return 1;
    }

    size_t n = strlen(buf);
    if (n > 0 && buf[n - 1] == '\n')
        buf[n - 1] = '\0';

    if (strlen(buf) != 14)          goto denied;
    if (buf[4] != '-' || buf[9] != '-') goto denied;

    if (!group(buf + 0,  &a)) goto denied;
    if (!group(buf + 5,  &b)) goto denied;
    if (!group(buf + 10, &c)) goto denied;

    if (digitsum(a) != 17)        goto denied;
    if (b != (a * 7) % 10000)     goto denied;
    if (c != (a + b) % 10000)     goto denied;

    printf("\n[+] Serial accepted. Thank you for your purchase.\n");
    reveal(flagenc, sizeof(flagenc), fkey, sizeof(fkey));
    return 0;

denied:
    printf("\n[-] Invalid serial.\n");
    return 1;
}
