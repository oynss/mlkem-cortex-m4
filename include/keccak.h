#ifndef KECCAK_H
#define KECCAK_H

#include <stdint.h>
#include <stddef.h>

#define KECCAK_LANES            25
#define KECCAK_LANES_BITS       64
#define KECCAK_ROUNDS           24
#define KECCAK_DIM              5

#define SHA3_256_RATE           136u
#define SHA3_256_OUTPUT_SIZE    32u
#define SHA3_SUFFIX             0x06u

#define SHA3_512_RATE           72u
#define SHA3_512_OUTPUT_SIZE    64u

#define SHAKE128_RATE    168u
#define SHAKE_SUFFIX     0x1Fu

#define SHAKE256_RATE    136u



uint64_t rotl64(uint64_t value, unsigned int n);

void keccak_theta(uint64_t state[KECCAK_LANES]);
void keccak_rho(uint64_t state[KECCAK_LANES]);
void keccak_pi(uint64_t state[KECCAK_LANES]);
void keccak_chi(uint64_t state[KECCAK_LANES]);
void keccak_iota(uint64_t state[KECCAK_LANES], uint8_t round);

void keccak_f1600(uint64_t state[KECCAK_LANES]);

void keccak_xor_byte(uint64_t state[KECCAK_LANES],
                     uint8_t byte, 
                     unsigned int index);
uint8_t keccak_get_byte(const uint64_t state[KECCAK_LANES],
                     unsigned int index);
void keccak_absorb(uint64_t state[KECCAK_LANES],
                   const uint8_t *input,
                   size_t input_len,
                   unsigned int rate,
                   uint8_t suffix);
void keccak_squeeze(uint64_t state[KECCAK_LANES],
                    uint8_t *output,
                    size_t output_len,
                    unsigned int rate);


void sha3_256(uint8_t output[SHA3_256_OUTPUT_SIZE],
              const uint8_t *input,
              size_t intput_len);
void sha3_512(uint8_t output[SHA3_512_OUTPUT_SIZE],
              const uint8_t *input,
              size_t input_len);
void shake128(uint8_t *output,
              size_t output_len,
              const uint8_t *input,
              size_t input_len);

void shake256(uint8_t *output,
              size_t output_len,
              const uint8_t *input,
              size_t input_len);              
#endif