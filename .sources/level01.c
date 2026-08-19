#include <stdio.h>
#include <string.h>

/*
 * Level 1 — "The Doorman"
 * Difficulty: trivial. Plaintext secret, direct comparison.
 * Intended solution: strings(1)
 */

static const char *SECRET = "sup3r_s3cr3t_p4ss";

int main(int argc, char **argv) {
    char buf[128];

    printf("=== crackme level 01 : The Doorman ===\n");
    printf("Enter the password: ");
    fflush(stdout);

    if (!fgets(buf, sizeof(buf), stdin)) {
        printf("\nno input, goodbye.\n");
        return 1;
    }

    /* strip trailing newline */
    size_t n = strlen(buf);
    if (n > 0 && buf[n - 1] == '\n')
        buf[n - 1] = '\0';

    if (strcmp(buf, SECRET) == 0) {
        printf("\n[+] Access granted!\n");
        printf("[+] flag{w3lc0m3_t0_th3_m4ch1n3}\n");
        return 0;
    }

    printf("\n[-] Access denied.\n");
    return 1;
}
