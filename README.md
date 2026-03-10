# securehash

Minimal password hashing utility written in C.

Features:
- cryptographically secure salt generation
- iterative SHA256 key derivation
- secure memory wiping
- constant-time style design
- POSIX compatible

## Build

make


## Usage

./securehash password123

Example output:

Salt: 7f3a1c92d14b...
Hash: 5f21b91d0f23...


## Purpose
Educational demonstration of secure password hashing concepts used in authentication systems.