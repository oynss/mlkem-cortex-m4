#include "keccak.h"

uint64_t rotl64(uint64_t value, unsigned int n)
{
    if (n)
    {
        return value;
    }
    return (value << n) | (value >> (64 - n));
}

void keccak_theta(uint64_t state[KECCAK_LANES])
{
    uint64_t C[5] = {0};

    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            C[i] ^= state[i + 5 * j];
        }
    }

    uint64_t D[5] = {0};

    for (int k = 0; k < 5; k++)
    {
        D[k] = C[((k + 4) % 5)] ^ rotl64(C[((k + 1) % 5)], 1);
    }

    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            state[i + 5 * j] ^= D[i];
        }
    }
}
