#include "securehash.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <openssl/sha.h>

int generate_salt(uint8_t *salt) {

    int fd = open("/dev/urandom", O_RDONLY);
    if (fd < 0) return -1;

    ssize_t r = read(fd, salt, SALT_SIZE);
    close(fd);

    return (r == SALT_SIZE) ? 0 : -1;
}

void derive_key(const char *password, const uint8_t *salt, uint8_t *out) {

    SHA256_CTX ctx;
    uint8_t buffer[SHA256_DIGEST_LENGTH];

    SHA256_Init(&ctx);
    SHA256_Update(&ctx, password, strlen(password));
    SHA256_Update(&ctx, salt, SALT_SIZE);
    SHA256_Final(buffer, &ctx);

    for (int i = 0; i < ITERATIONS; i++) {

        SHA256_Init(&ctx);
        SHA256_Update(&ctx, buffer, SHA256_DIGEST_LENGTH);
        SHA256_Update(&ctx, salt, SALT_SIZE);
        SHA256_Final(buffer, &ctx);
    }

    memcpy(out, buffer, HASH_SIZE);
}

void print_hex(const uint8_t *data, size_t len) {

    for (size_t i = 0; i < len; i++)
        printf("%02x", data[i]);

    printf("\n");
}

void secure_zero(void *ptr, size_t len) {

    volatile uint8_t *p = ptr;

    while (len--)
        *p++ = 0;
}