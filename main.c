#include <stdio.h>
#include <string.h>
#include "securehash.h"

int main(int argc, char *argv[]) {

    if (argc != 2) {
        printf("Usage: securehash <password>\n");
        return 1;
    }

    const char *password = argv[1];

    uint8_t salt[SALT_SIZE];
    uint8_t hash[HASH_SIZE];

    if (generate_salt(salt) != 0) {
        fprintf(stderr, "Salt generation failed\n");
        return 1;
    }

    derive_key(password, salt, hash);

    printf("Salt: ");
    print_hex(salt, SALT_SIZE);

    printf("Hash: ");
    print_hex(hash, HASH_SIZE);

    secure_zero(hash, HASH_SIZE);

    return 0;
}
