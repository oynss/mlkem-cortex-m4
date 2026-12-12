#include <stdio.h>
#include <stdint.h>
#include "params.h"
#include "compress.h"

static int tests_passed = 0;
static int tests_failed = 0;


/* Test result helper */
static void check(const char *name, int condition)
{
    if (condition)
    {
        printf("[PASS] %s\n", name);
        tests_passed++;
    }
    else
    {
        printf("[FAIL] %s\n", name);
        tests_failed++;
    }
}


/* Calculate the distance between two values modulo q */
static int modular_distance(int x, int y)
{
    int diff = x - y;

    if (diff < 0)
        diff = -diff;

    if (diff > MLKEM_Q / 2)
        diff = MLKEM_Q - diff;

    return diff;
}


/* Test all possible coefficients for a given d */
static void test_compression(int d)
{
    uint32_t scale = 1U << d;

    int max_error = 0;

    int compression_valid = 1;
    int decompression_valid = 1;
    int error_valid = 1;
    int consistency_valid = 1;

    char name[100];

    /*
     * Theoretical maximum integer error:
     *
     * floor(q / (2 * scale) + 1/2)
     */
    int error_bound = (MLKEM_Q + scale) / (2 * scale);

    printf("\n--- Testing d = %d ---\n", d);

    /* Test every possible original coefficient */
    for (int x = 0; x < MLKEM_Q; x++)
    {
        uint16_t y = compress_d((uint16_t)x, d);
        uint16_t recovered = decompress_d(y, d);

        /* Verify compressed output range */
        if (y >= scale)
            compression_valid = 0;

        /* Verify decompressed output range */
        if (recovered >= MLKEM_Q)
        {
            decompression_valid = 0;
            continue;
        }

        /* Calculate reconstruction error */
        int error = modular_distance(x, recovered);

        if (error > max_error)
            max_error = error;

        if (error > error_bound)
            error_valid = 0;
    }

    /* Test every possible compressed coefficient */
    for (uint32_t y = 0; y < scale; y++)
    {
        uint16_t x = decompress_d((uint16_t)y, d);

        if (x >= MLKEM_Q)
            decompression_valid = 0;

        uint16_t recovered = compress_d(x, d);

        if (recovered != y)
            consistency_valid = 0;
    }

    snprintf(name, sizeof(name),
             "Compression output range (d=%d)", d);
    check(name, compression_valid);

    snprintf(name, sizeof(name),
             "Decompression output range (d=%d)", d);
    check(name, decompression_valid);

    snprintf(name, sizeof(name),
             "Reconstruction error bound (d=%d)", d);
    check(name, error_valid);

    snprintf(name, sizeof(name),
             "Compress(Decompress(y)) == y (d=%d)", d);
    check(name, consistency_valid);

    printf("Maximum measured error : %d\n", max_error);
    printf("Theoretical error bound: %d\n", error_bound);
}


int main(void)
{
    printf("====================================\n");
    printf("   ML-KEM COMPRESSION TESTS\n");
    printf("====================================\n");

    printf("\n--- Known compression values ---\n");

    check("Compress(0, 4) == 0",
          compress_d(0, 4) == 0);

    check("Compress(1000, 4) == 5",
          compress_d(1000, 4) == 5);

    check("Compress(2000, 4) == 10",
          compress_d(2000, 4) == 10);

    check("Compress(3328, 4) == 0",
          compress_d(3328, 4) == 0);

    check("Compress(1665, 1) == 1",
          compress_d(1665, 1) == 1);

    check("Compress(1000, 10) == 308",
          compress_d(1000, 10) == 308);

    check("Compress(3328, 10) == 0",
          compress_d(3328, 10) == 0);


    printf("\n--- Known decompression values ---\n");

    check("Decompress(0, 4) == 0",
          decompress_d(0, 4) == 0);

    check("Decompress(5, 4) == 1040",
          decompress_d(5, 4) == 1040);

    check("Decompress(10, 4) == 2081",
          decompress_d(10, 4) == 2081);

    check("Decompress(1, 1) == 1665",
          decompress_d(1, 1) == 1665);

    check("Decompress(308, 10) == 1001",
          decompress_d(308, 10) == 1001);


    printf("\n--- Exhaustive tests ---\n");

    for (int d = 1; d <= 11; d++)
    {
        test_compression(d);
    }


    printf("\n====================================\n");
    printf("           TEST SUMMARY\n");
    printf("====================================\n");

    printf("Passed: %d\n", tests_passed);
    printf("Failed: %d\n", tests_failed);

    printf("====================================\n");

    return tests_failed == 0 ? 0 : 1;
}