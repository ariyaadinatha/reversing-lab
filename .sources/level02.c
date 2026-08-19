#include <stdio.h>
#include <string.h>
#include "reveal.h"

/*
 * Level 2 — "Whisper"
 * Teaching point: strings(1) is defeated by the most trivial obfuscation.
 * The secret exists in .rodata, but XORed. Find the blob and the key, or
 * observe the decoded buffer at runtime.
 * Password: x0r_1s_n0t_crypt0
 */

static const unsigned char blob[] = {
    0x22, 0x6a, 0x28, 0x05, 0x6b, 0x29, 0x05, 0x34, 0x6a,
    0x2e, 0x05, 0x39, 0x28, 0x23, 0x2a, 0x2e, 0x6a
};

/* flag ^ password */
static const unsigned char flagenc[] = {
    0x1e, 0x5c, 0x13, 0x38, 0x4a, 0x00, 0x2b, 0x1c, 0x01, 0x1a, 0x38, 0x10,
    0x2d, 0x1a, 0x44, 0x1a, 0x44, 0x27, 0x43, 0x41, 0x6c, 0x6e, 0x1e, 0x6c,
    0x13
};

#define BLOB_LEN (sizeof(blob))
#define XOR_KEY  0x5A

int main(void) {
    char buf[128];
    char secret[BLOB_LEN + 1];
    size_t i;

    printf("=== crackme level 02 : Whisper ===\n");
    printf("I no longer keep my secrets in the open.\n");
    printf("Enter the password: ");
    fflush(stdout);

    if (!fgets(buf, sizeof(buf), stdin)) {
        printf("\nno input, goodbye.\n");
        return 1;
    }

    size_t n = strlen(buf);
    if (n > 0 && buf[n - 1] == '\n')
        buf[n - 1] = '\0';

    /* decode the secret into a stack buffer */
    for (i = 0; i < BLOB_LEN; i++)
        secret[i] = (char)(blob[i] ^ XOR_KEY);
    secret[BLOB_LEN] = '\0';

    if (strcmp(buf, secret) == 0) {
        printf("\n[+] Access granted!\n");
        reveal(flagenc, sizeof(flagenc), (const unsigned char *)buf, strlen(buf));
        /* scrub, for good manners */
        memset(secret, 0, sizeof(secret));
        return 0;
    }

    memset(secret, 0, sizeof(secret));
    printf("\n[-] Access denied.\n");
    return 1;
}
