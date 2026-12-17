#ifndef KECCAK_H
#define KECCAK_H

#include <stdint.h>

#define KECCAK_LANES        25
#define KECCAK_LANES_BITS   64
#define KECCAK_ROUNDS       24
#define KECCAK_DIM          5

uint64_t rotl64(uint64_t value, unsigned int n);

void keccak_theta(uint64_t state[KECCAK_LANES]);
void keccak_rho(uint64_t state[KECCAK_LANES]);
void keccak_pi(uint64_t state[KECCAK_LANES]);
void keccak_chi(uint64_t state[KECCAK_LANES]);
void keccak_iota(uint64_t state[KECCAK_LANES], uint8_t round);

void keccak_f1600(uint64_t state[KECCAK_LANES]);

#endif