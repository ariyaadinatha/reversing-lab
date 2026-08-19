#ifndef REVEAL_H
#define REVEAL_H
#include <stdio.h>
#include <stddef.h>

/*
 * Prints an XOR-obfuscated string using key material the caller must already
 * possess. Two reasons this exists:
 *   1. `strings binary | grep flag` no longer wins the level for free.
 *   2. Where the key material is the password itself, patching the comparison
 *      gets you the "access granted" banner but a garbled flag — so only real
 *      key recovery produces a readable answer.
 */
static void reveal(const unsigned char *enc, size_t n,
                   const unsigned char *key, size_t klen) {
    fputs("[+] ", stdout);
    for (size_t i = 0; i < n; i++)
        putchar(enc[i] ^ key[i % klen]);
    putchar('\n');
}
#endif
