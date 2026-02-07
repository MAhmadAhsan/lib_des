#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdbool.h>
#include "../include/des/des.h"

typedef struct
{
    uint64_t key;
    uint64_t block;
    uint64_t expected_cipher;
} TestCase;

int parse_line(FILE *fp, TestCase *tc)
{
    char key_str[32], plain_str[32], cipher_str[32];
    char buffer[256];

    while (1)
    {
        if (fscanf(fp, "%s", buffer) != 1)
            return 0;

        if (buffer[0] == '#')
        {
            fgets(buffer, sizeof(buffer), fp);
            continue;
        }

        strcpy(key_str, buffer);
        if (fscanf(fp, "%s %s", plain_str, cipher_str) != 2)
            return 0;

        tc->key = strtoull(key_str, NULL, 16);
        tc->block = strtoull(plain_str, NULL, 16);
        tc->expected_cipher = strtoull(cipher_str, NULL, 16);

        return 1;
    }
}

uint64_t actual_cipher(TestCase tc)
{
    des_ctx context;
    des_init(tc.key, &context);
    return des_encrypt(tc.block, &context);
}

uint64_t actual_block(TestCase tc)
{
    des_ctx context;
    des_init(tc.key, &context);
    return des_decrypt(tc.expected_cipher, &context);
}

void run_encryption_test_vector(const char *filename)
{
    FILE *fp = fopen(filename, "r");
    if (!fp)
    {
        printf("[ERROR] Could not open file: %s\n", filename);
        return;
    }

    TestCase tc;
    int passed = 0;
    int total = 0;
    int failed = 0;

    while (parse_line(fp, &tc))
    {
        total++;

        if (actual_cipher(tc) == tc.expected_cipher)
        {
            passed++;
        }
        else
        {
            failed++;
            if (failed <= 5)
            {
                printf("[FAIL] Test #%d\n", total);
                printf("  Key:      0x%016" PRIx64 "\n", (long unsigned int)tc.key);
                printf("  Plain:    0x%016" PRIx64 "\n", (long unsigned int)tc.block);
                printf("  Expected: 0x%016" PRIx64 "\n", (long unsigned int)tc.expected_cipher);
                printf("  Actual:   0x%016" PRIx64 "\n", (long unsigned int)actual_cipher);
                printf("\n");
            }
        }
    }

    fclose(fp);

    printf("RESULTS: %d / %d Passed\n", passed, total);

    (failed > 0) ? printf("STATUS: FAILED (%d errors)\n", failed) : printf("STATUS: PASSED\n");

    printf("\n");
}

void run_decryption_test_vector(const char *filename)
{
    FILE *fp = fopen(filename, "r");
    if (!fp)
    {
        printf("[ERROR] Could not open file: %s\n", filename);
        return;
    }

    TestCase tc;
    int passed = 0;
    int total = 0;
    int failed = 0;

    while (parse_line(fp, &tc))
    {
        total++;

        if (actual_block(tc) == tc.block)
        {
            passed++;
        }
        else
        {
            failed++;
            if (failed <= 5)
            {
                printf("[FAIL] Test #%d\n", total);
                printf("  Key:      0x%016" PRIx64 "\n", (long unsigned int)tc.key);
                printf("  Cipher:    0x%016" PRIx64 "\n", (long unsigned int)tc.expected_cipher);
                printf("  Expected: 0x%016" PRIx64 "\n", (long unsigned int)tc.block);
                printf("  Actual:   0x%016" PRIx64 "\n", (long unsigned int)actual_block);
                printf("\n");
            }
        }
    }

    fclose(fp);

    printf("RESULTS: %d / %d Passed\n", passed, total);

    (failed > 0) ? printf("STATUS: FAILED (%d errors)\n", failed) : printf("STATUS: PASSED\n");

    printf("\n");
}

int main()
{
    char *test_vector_file_names[5] = {
        "tests/test_vectors/initial_permutation_and_expansion_test.txt",
        "tests/test_vectors/inverse_permutation_and_expansion_test.txt",
        "tests/test_vectors/key_permutation_tests.txt",
        "tests/test_vectors/data_permutation_test.txt",
        "tests/test_vectors/S_Box_test.txt",
    };

    printf("Test cases for encryption\n\n");
    for (int i = 0; i < 5; i++)
    {
        printf("[Running test vector] %s\n", test_vector_file_names[i]);
        run_encryption_test_vector(test_vector_file_names[i]);
    }
    printf("\n\n\n");
    printf("Test cases for decryption\n\n");
    for (int i = 0; i < 5; i++)
    {
        printf("[Running test vectors] %s\n", test_vector_file_names[i]);
        run_decryption_test_vector(test_vector_file_names[i]);
    }

    return 0;
}