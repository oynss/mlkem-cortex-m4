#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <inttypes.h>

#include "keccak.h"

static int passed = 0;
static int failed = 0;

static void check(const char *name, int condition)
{
    printf("[%s] %s\n", condition ? "PASS" : "FAIL", name);

    if (condition)
        passed++;
    else
        failed++;
}

/*************************************************
 * ROTL64 TESTS
 *************************************************/

static void test_rotl64(void)
{
    printf("\n--- ROTL64 ---\n");

    check("Rotation by 0",
          rotl64(0x123456789ABCDEF0ULL, 0)
          == 0x123456789ABCDEF0ULL);

    check("Rotation by 1",
          rotl64(1ULL, 1) == 2ULL);

    check("Rotation by 63",
          rotl64(1ULL, 63) == 0x8000000000000000ULL);

    check("Bit wrap-around",
          rotl64(0x8000000000000000ULL, 1) == 1ULL);

    check("Rotation by 32",
          rotl64(0x123456789ABCDEF0ULL, 32)
          == 0x9ABCDEF012345678ULL);
}

/*************************************************
 * THETA TESTS
 *************************************************/

static void test_theta(void)
{
    printf("\n--- THETA ---\n");

    uint64_t state[KECCAK_LANES] = {0};
    uint64_t expected[KECCAK_LANES] = {0};

    keccak_theta(state);

    check("Theta: zero state",
          memcmp(state, expected, sizeof(state)) == 0);

    state[0] = 1;

    expected[0] = 1;

    for (int y = 0; y < 5; y++)
    {
        expected[1 + 5 * y] = 1;
        expected[4 + 5 * y] = 2;
    }

    keccak_theta(state);

    check("Theta: single-bit diffusion",
          memcmp(state, expected, sizeof(state)) == 0);
}

/*************************************************
 * RHO TESTS
 *************************************************/

static void test_rho(void)
{
    printf("\n--- RHO ---\n");

    uint64_t state[KECCAK_LANES];

    for (int i = 0; i < KECCAK_LANES; i++)
        state[i] = 1;

    keccak_rho(state);

    check("Rho: lane 0", state[0] == 1ULL);

    check("Rho: lane 1", state[1] == 2ULL);

    check("Rho: lane 2",
          state[2] == 0x4000000000000000ULL);

    check("Rho: lane 3",
          state[3] == 0x0000000010000000ULL);

    check("Rho: lane 4",
          state[4] == 0x0000000008000000ULL);

    check("Rho: lane 24",
          state[24] == 0x0000000000004000ULL);
}

/*************************************************
 * PI TESTS
 *************************************************/

static void test_pi(void)
{
    printf("\n--- PI ---\n");

    uint64_t state[KECCAK_LANES];

    const uint64_t expected[KECCAK_LANES] =
    {
         0,  6, 12, 18, 24,
         3,  9, 10, 16, 22,
         1,  7, 13, 19, 20,
         4,  5, 11, 17, 23,
         2,  8, 14, 15, 21
    };

    for (int i = 0; i < KECCAK_LANES; i++)
        state[i] = i;

    keccak_pi(state);

    check("Pi: complete lane permutation",
          memcmp(state, expected, sizeof(state)) == 0);
}

/*************************************************
 * CHI TESTS
 *************************************************/

static void test_chi(void)
{
    printf("\n--- CHI ---\n");

    uint64_t state[KECCAK_LANES] = {0};

    uint64_t expected[KECCAK_LANES] = {0};

    keccak_chi(state);

    check("Chi: zero state",
          memcmp(state, expected, sizeof(state)) == 0);

    state[0] = 1;
    state[1] = 0;
    state[2] = 1;
    state[3] = 0;
    state[4] = 0;

    expected[0] = 0;
    expected[1] = 0;
    expected[2] = 1;
    expected[3] = 1;
    expected[4] = 0;

    keccak_chi(state);

    check("Chi: nonlinear row transformation",
          memcmp(state, expected, sizeof(state)) == 0);
}

/*************************************************
 * IOTA TESTS
 *************************************************/

static void test_iota(void)
{
    printf("\n--- IOTA ---\n");

    uint64_t state[KECCAK_LANES] = {0};

    keccak_iota(state, 0);

    check("Iota: round 0",
          state[0] == 0x0000000000000001ULL);

    memset(state, 0, sizeof(state));

    keccak_iota(state, 1);

    check("Iota: round 1",
          state[0] == 0x0000000000008082ULL);

    memset(state, 0, sizeof(state));

    keccak_iota(state, 23);

    check("Iota: round 23",
          state[0] == 0x8000000080008008ULL);

    int unchanged = 1;

    for (int i = 1; i < KECCAK_LANES; i++)
    {
        if (state[i] != 0)
            unchanged = 0;
    }

    check("Iota: other lanes unchanged", unchanged);
}

/*************************************************
 * COMPLETE KECCAK-F1600 TEST
 *************************************************/

static void test_keccak_f1600(void)
{
    printf("\n--- KECCAK-F1600 ---\n");

    uint64_t state[KECCAK_LANES] = {0};

    const uint64_t expected[KECCAK_LANES] =
    {
        0xF1258F7940E1DDE7ULL,
        0x84D5CCF933C0478AULL,
        0xD598261EA65AA9EEULL,
        0xBD1547306F80494DULL,
        0x8B284E056253D057ULL,

        0xFF97A42D7F8E6FD4ULL,
        0x90FEE5A0A44647C4ULL,
        0x8C5BDA0CD6192E76ULL,
        0xAD30A6F71B19059CULL,
        0x30935AB7D08FFC64ULL,

        0xEB5AA93F2317D635ULL,
        0xA9A6E6260D712103ULL,
        0x81A57C16DBCF555FULL,
        0x43B831CD0347C826ULL,
        0x01F22F1A11A5569FULL,

        0x05E5635A21D9AE61ULL,
        0x64BEFEF28CC970F2ULL,
        0x613670957BC46611ULL,
        0xB87C5A554FD00ECBULL,
        0x8C3EE88A1CCF32C8ULL,

        0x940C7922AE3A2614ULL,
        0x1841F924A2C509E4ULL,
        0x16F53526E70465C2ULL,
        0x75F644E97F30A13BULL,
        0xEAF1FF7B5CECA249ULL
    };

    keccak_f1600(state);

    int errors = 0;

    for (int i = 0; i < KECCAK_LANES; i++)
    {
        if (state[i] != expected[i])
        {
            printf("\nMismatch at lane %d\n", i);

            printf("Expected: %016" PRIx64 "\n",
                   expected[i]);

            printf("Received: %016" PRIx64 "\n",
                   state[i]);

            errors++;
        }
    }

    check("Keccak-f1600: zero-state reference vector",
          errors == 0);

    printf("Incorrect lanes: %d / 25\n", errors);
}

/*************************************************
 * MAIN
 *************************************************/

int main(void)
{
    printf("====================================\n");
    printf("     KECCAK-F1600 TEST SUITE\n");
    printf("          NIST FIPS 202\n");
    printf("====================================\n");

    test_rotl64();
    test_theta();
    test_rho();
    test_pi();
    test_chi();
    test_iota();
    test_keccak_f1600();

    printf("\n====================================\n");
    printf("TEST SUMMARY\n");
    printf("Passed : %d\n", passed);
    printf("Failed : %d\n", failed);
    printf("Total  : %d\n", passed + failed);
    printf("====================================\n");

    return failed == 0 ? 0 : 1;
}