#include "keccak.h"
#include "string.h"

static const uint64_t ROUND_CONSTANTS[24] =
{
    0x0000000000000001ULL,
    0x0000000000008082ULL,
    0x800000000000808AULL,
    0x8000000080008000ULL,
    0x000000000000808BULL,
    0x0000000080000001ULL,
    0x8000000080008081ULL,
    0x8000000000008009ULL,
    0x000000000000008AULL,
    0x0000000000000088ULL,
    0x0000000080008009ULL,
    0x000000008000000AULL,
    0x000000008000808BULL,
    0x800000000000008BULL,
    0x8000000000008089ULL,
    0x8000000000008003ULL,
    0x8000000000008002ULL,
    0x8000000000000080ULL,
    0x000000000000800AULL,
    0x800000008000000AULL,
    0x8000000080008081ULL,
    0x8000000000008080ULL,
    0x0000000080000001ULL,
    0x8000000080008008ULL
};

uint64_t rotl64(uint64_t value, unsigned int n)
{
    if (n == 0)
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

void keccak_rho(uint64_t state[KECCAK_LANES])
{
    static const uint8_t RHO_OFFSET[KECCAK_LANES] =
    {
         0,  1, 62, 28, 27,
        36, 44,  6, 55, 20,
         3, 10, 43, 25, 39,
        41, 45, 15, 21,  8,
        18,  2, 61, 56, 14
    };

    for (int i = 0; i < KECCAK_LANES; i++)
    {
        state[i] = rotl64(state[i], RHO_OFFSET[i]);
    }
}

void keccak_pi(uint64_t state[KECCAK_LANES])
{
    uint64_t B[KECCAK_LANES];
    int x,y;
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            x = j;
            y = (2 * i + 3 * j) % 5;
            B[x + 5 * y] = state[i + 5 * j];
        }
    }
    memcpy(state, B, sizeof(B));
}

void keccak_chi(uint64_t state[KECCAK_LANES])
{
    uint64_t row[5];

    for (int j = 0; j < 5; j++)
    {
        for (int i = 0; i < 5; i++)
        {
            row[i] = state[i + 5 * j];
        }
        for (int i = 0; i < 5; i++)
        {
            state[i + 5 * j] = row[i] ^ (~row[(i + 1) % 5] & row[(i + 2) % 5]);
        }
    } 
}

void keccak_iota(uint64_t state[KECCAK_LANES], uint8_t round)
{
    state[0] ^= ROUND_CONSTANTS[round];
}

void keccak_f1600(uint64_t state[KECCAK_LANES])
{
    for (int k = 0; k < 24; k++)
    {
        keccak_theta(state);
        keccak_rho(state);
        keccak_pi(state);
        keccak_chi(state);
        keccak_iota(state, k);
    }
}