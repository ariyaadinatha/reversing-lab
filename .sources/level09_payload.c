/*
 * Level 9 payload — this function never exists in the shipped binary as
 * executable code. It is compiled, extracted, XOR-encrypted, and embedded as
 * a data blob. level09.c decrypts it into RWX memory at runtime and calls it.
 *
 * MUST be fully self-contained: no globals, no library calls, no string
 * literals, no switch jump tables. Everything arrives via parameters so the
 * emitted code needs zero relocations and is position-independent by accident.
 */

int payload_check(const unsigned char *s, const unsigned char *tbl)
{
    for (int i = 0; i < 20; i++) {
        unsigned char v = (unsigned char)(s[i] ^ (unsigned char)(0x37 + i * 5));
        v = (unsigned char)(v + (unsigned char)((i * i) & 0x1f));
        if (v != tbl[i])
            return 0;
    }
    return 1;
}
