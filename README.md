**LibDES** is a lightweight, modular, and optimized implementation of the Data Encryption Standard (DES) algorithm in C. It is designed with a focus on cryptographic primitives, bitwise efficiency, and clean architecture.

Unlike naive implementations that rely on large, slow lookup tables for bit permutations, LibDES utilizes **bitwise arithmetic** and **Delta Swaps** to perform permutations (such as the Initial Permutation and P-Box) efficiently in fewer cycles.
## Features

* **Optimized Permutations:** Uses "Delta Swap" and bit-masking techniques for efficient bit-shuffling (IP, PC1, PC2) without the overhead of massive pre-computed lookup tables.

* **Modular Architecture:** Clean separation between key scheduling, round functions, and core DES logic.

* **Zero Dynamic Memory:** No `malloc` or `free` usage; strictly stack-based and safe for embedded systems.

* **64-bit Interface:** Operates directly on `uint64_t` blocks for maximum throughput on modern architectures.

* **Standard Compliant:** Validated against NBS Special Publication 500-20 test vectors.

* **Standard Compliant:** Validated against NBS Special Publication 500-20 test vectors.
## Project Structure

```text
├── include/
│   ├── des/
│   ├── des.h # Main public API
│   ├── des_utils.h # Bitwise utility functions
│   └── ... # Internal module headers
│
├── src/
│   ├── des.c # Core encryption/decryption logic
│   ├── des_key_schedule.c # Subkey generation (PC1, PC2)
│   ├── des_ip.c # Initial Permutation logic
│   └── des_utils.c # Delta swap & bit shift implementations
│
├── examples/
│   └── basic_encrypt.c # Usage example
│
├── tests/
│   ├── test_vectors/ # NBS SP 500-20 Test Vectors
│   ├── test_output.txt
│   └── unit_test.c # Test runner
│
├── libdes.a # Compiled static library
└── Makefile # Build automation
```
## 🛠️ Build Instructions

### Prerequisites
* GCC (GNU Compiler Collection)
* Make
### Compiling the Library
To compile the static library `libdes.a`:
```bash
make all
```

### Running Tests
To build and run the unit test suite:
```bash
make test
```

### Cleaning Build Artifacts
To remove object files and binaries:
```bash
make clean
```

## Usage
LibDES exposes a simple API through `include/des/des.h`.
### Basic Example
Here is how to encrypt a 64-bit block using a 64-bit key.

```c

#include <stdio.h>

#include <stdint.h>

#include "des/des.h"

  

int main() {

// 1. Define Key and Data (64-bit hex format)

uint64_t key = 0x034AF45623446734;

uint64_t block = 0x0AFA6385EF748292;

  

// 2. Initialize Context

des_ctx ctx;

des_init(key, &ctx);

  

// 3. Encrypt

uint64_t cipher = des_encrypt(block, &ctx);

printf("Ciphertext: %016llX\n", cipher);

  

// 4. Decrypt

uint64_t recovered = des_decrypt(cipher, &ctx);

printf("Recovered: %016llX\n", recovered);

  

return 0;

}
```

## Verification & Testing
This library is validated against standard test vectors for the **Electronic Code Book (ECB)** mode of operation.

**Source:**
> *Validating the Correctness of Hardware Implementations of the NBS Data Encryption Standard*

> NBS Special Publication 500-20, 1980.

The test suite (`tests/unit_test.c`) reads these vectors to ensure the implementation is mathematically correct and compliant with the original DES specification.

Github repo for test vectors. [Link](https://github.com/ircmaxell/quality-checker/blob/master/tmp/gh_18/PHP-PasswordLib-master/test/Data/Vectors/des.test-vectors)
## Technical Details
### The Delta Swap Technique
One of the core optimizations in this library is the use of **Delta Swaps** for permutations like the Initial Permutation (IP). Instead of moving bits individually, which is slow, we swap bits `x` and `y` if their values differ.

```c

// Example logic from src/des_utils.c

void delta_swap(uint32_t *l, uint32_t *r, int shift, uint32_t mask) {

// Efficiently swaps bits between Left and Right halves

uint32_t t = ((*l >> shift) ^ *r) & mask;

*r ^= t;

*l ^= (t << shift);

}
```

## License
This project is open-source. Please refer to the LICENSE file for details.