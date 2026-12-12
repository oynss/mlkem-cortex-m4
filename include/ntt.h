#ifndef NTT_H
#define NTT_H

#include <stdint.h>
#include "poly.h"
#include "params.h"


int16_t mod_pow(int16_t base, uint16_t exponent);

uint8_t bit_reverse7(uint8_t x);

void butterfly(int16_t *a, int16_t *b, int16_t zeta);

void inv_butterfly(int16_t *a, int16_t *b, int16_t zeta);

void poly_ntt(poly *result, const poly *input);

void poly_invntt(poly *result, const poly *input);

void base_case_multiply(int16_t *c0, int16_t *c1,
                        int16_t a0, int16_t a1,
                        int16_t b0, int16_t b1,
                        int16_t gamma
                        );
void poly_multiply_ntts(poly *result, const poly*a, const poly *b);


#endif