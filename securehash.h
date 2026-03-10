#ifndef SECUREHASH_H
#define SECUREHASH_H

#include <stdint.h>
#include <stddef.h>

#define SALT_SIZE 16
#define HASH_SIZE 32
#define ITERATIONS 100000

int generate_salt(uint8_t *salt);
void derive_key(const char *password, const uint8_t *salt, uint8_t *out);
void print_hex(const uint8_t *data, size_t len);
void secure_zero(void *ptr, size_t len);

#endif