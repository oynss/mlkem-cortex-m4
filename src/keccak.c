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

void keccak_xor_byte(uint64_t state[KECCAK_LANES],
                     uint8_t byte, 
                     unsigned int index)
{
    unsigned int lane = index / 8;
    unsigned int shift = (index % 8) * 8;
    state[lane] ^= (uint64_t)byte << shift;
}

uint8_t keccak_get_byte(const uint64_t state[KECCAK_LANES],
                     unsigned int index)
{
    unsigned int lane = index / 8;
    unsigned int shift = (index % 8) * 8;

    return (uint8_t)((state[lane] >> shift) & 0xFF);
}

void keccak_absorb(uint64_t state[KECCAK_LANES],
                   const uint8_t *input,
                   size_t input_len,
                   unsigned int rate,
                   uint8_t suffix)
{
    memset(state, 0, KECCAK_LANES * sizeof(uint64_t));

    while(input_len >= rate)
    {
        for (unsigned int i = 0; i < rate; i++)
        {
            keccak_xor_byte(state, input[i], i);
        }

        keccak_f1600(state);

        input += rate;
        input_len -= rate;
    }

    for (unsigned int i = 0; i < input_len; i++)
    {
        keccak_xor_byte(state, input[i], i);
    }

    keccak_xor_byte(state, suffix, (unsigned int)input_len);
    keccak_xor_byte(state, 0x80, rate - 1);

    keccak_f1600(state);
}

void keccak_squeeze(uint64_t state[KECCAK_LANES],
                    uint8_t *output,
                    size_t output_len,
                    unsigned int rate)
{
    while (output_len > 0)
    {
        size_t block_size = (output_len < rate) ? output_len : rate;

        for (unsigned int i = 0; i < block_size; i++)
        {
            output[i] = keccak_get_byte(state, i);
        }

        output += block_size;

        output_len -= block_size;

        if(output_len > 0)
        {
            keccak_f1600(state);
        }
    }
}                    

void sha3_256(uint8_t output[SHA3_256_OUTPUT_SIZE],
              const uint8_t *input,
              size_t input_len)
{
    uint64_t state[KECCAK_LANES];

    keccak_absorb(state, input, input_len, SHA3_256_RATE, SHA3_SUFFIX);

    keccak_squeeze(state, output, SHA3_256_OUTPUT_SIZE, SHA3_256_RATE);
}

void sha3_512(uint8_t output[SHA3_512_OUTPUT_SIZE],
              const uint8_t *input,
              size_t input_len)
{
    uint64_t state[KECCAK_LANES];

    keccak_absorb(state, input, input_len,
                  SHA3_512_RATE, SHA3_SUFFIX);

    keccak_squeeze(state, output,
                   SHA3_512_OUTPUT_SIZE, SHA3_512_RATE);
}

void shake128(uint8_t *output,
              size_t output_len,
              const uint8_t *input,
              size_t input_len)
{
    uint64_t state[KECCAK_LANES];

    keccak_absorb(state, input, input_len,
                  SHAKE128_RATE, SHAKE_SUFFIX);

    keccak_squeeze(state, output,
                   output_len, SHAKE128_RATE);
}

void shake256(uint8_t *output,
              size_t output_len,
              const uint8_t *input,
              size_t input_len)
{
    uint64_t state[KECCAK_LANES];

    keccak_absorb(state, input, input_len,
                  SHAKE256_RATE, SHAKE_SUFFIX);

    keccak_squeeze(state, output,
                   output_len, SHAKE256_RATE);
}