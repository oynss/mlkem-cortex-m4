#ifndef POLY_H
#define POLY_H

#include <stdint.h>
#include "params.h"

typedef struct {
    int16_t coeffs[MLKEM_N];
} poly;

int16_t mod_q(int32_t x);

void poly_add(poly *result, const poly *q, const poly *b);
void poly_sub(poly *result, const poly *a, const poly *b);
void poly_mul(poly *result, const poly *a, const poly *b);

#endif