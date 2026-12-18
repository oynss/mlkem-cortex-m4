#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "keccak.h"

static int passed = 0;
static int failed = 0;

static void check_hash(const char *name,
                       const uint8_t *output,
                       size_t len,
                       const char *expected)
{
    char hex[801];

    for (size_t i = 0; i < len; i++)
    {
        snprintf(hex + 2 * i, 3, "%02x",
                 (unsigned int)output[i]);
    }

    hex[2 * len] = '\0';

    if (strcmp(hex, expected) == 0)
    {
        printf("[PASS] %s\n", name);
        passed++;
    }
    else
    {
        printf("[FAIL] %s\n", name);
        printf("Expected: %s\n", expected);
        printf("Received: %s\n", hex);
        failed++;
    }
}

int main(void)
{
    uint8_t output[64];

    const uint8_t *empty = (const uint8_t *)"";
    const uint8_t *abc = (const uint8_t *)"abc";

    printf("====================================\n");
    printf("       SHA3 / SHAKE TEST SUITE\n");
    printf("====================================\n");

    /* SHA3-256 */

    sha3_256(output, empty, 0);

    check_hash("SHA3-256: empty message", output, 32,
        "a7ffc6f8bf1ed76651c14756a061d662"
        "f580ff4de43b49fa82d80a4b80f8434a");

    sha3_256(output, abc, 3);

    check_hash("SHA3-256: abc", output, 32,
        "3a985da74fe225b2045c172d6bd390bd"
        "855f086e3e9d525b46bfe24511431532");

    /* SHA3-512 */

    sha3_512(output, empty, 0);

    check_hash("SHA3-512: empty message", output, 64,
        "a69f73cca23a9ac5c8b567dc185a756e"
        "97c982164fe25859e0d1dcc1475c80a6"
        "15b2123af1f5f94c11e3e9402c3ac558"
        "f500199d95b6d3e301758586281dcd26");

    sha3_512(output, abc, 3);

    check_hash("SHA3-512: abc", output, 64,
        "b751850b1a57168a5693cd924b6b096e"
        "08f621827444f70d884f5d0240d2712e"
        "10e116e9192af3c91a7ec57647e39340"
        "57340b4cf408d5a56592f8274eec53f0");

    /* SHAKE128 */

    shake128(output, 32, empty, 0);

    check_hash("SHAKE128: empty message", output, 32,
        "7f9c2ba4e88f827d616045507605853e"
        "d73b8093f6efbc88eb1a6eacfa66ef26");

    shake128(output, 32, abc, 3);

    check_hash("SHAKE128: abc", output, 32,
        "5881092dd818bf5cf8a3ddb793fbcba7"
        "4097d5c526a6d35f97b83351940f2cc8");

    /* SHAKE256 */

    shake256(output, 32, empty, 0);

    check_hash("SHAKE256: empty message", output, 32,
        "46b9dd2b0ba88d13233b3feb743eeb24"
        "3fcd52ea62b81b82b50c27646ed5762f");

    shake256(output, 32, abc, 3);

    check_hash("SHAKE256: abc", output, 32,
        "483366601360a8771c6863080cc4114d"
        "8db44530f8f1e1ee4f94ea37e78b5739");

    printf("\n====================================\n");
    printf("TEST SUMMARY\n");
    printf("Passed : %d\n", passed);
    printf("Failed : %d\n", failed);
    printf("Total  : %d\n", passed + failed);
    printf("====================================\n");

    return failed == 0 ? 0 : 1;
}