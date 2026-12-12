#include <stdint.h>
#include "params.h"
#include "poly.h"

int16_t mod_q(int32_t x)
{
    int32_t y = x % MLKEM_Q;
    if (y < 0)
    {
        y += MLKEM_Q;
    }
    return (int16_t)y;
}

void poly_add(poly *result, const poly *a, const poly *b)
{
    for (int i = 0; i < MLKEM_N; i++)
    {
        result->coeffs[i] = mod_q(a->coeffs[i] + b->coeffs[i]);
    }

}

void poly_sub(poly *result, const poly *a, const poly *b)
{
    for (int i = 0; i < MLKEM_N; i++)
    {
        result->coeffs[i] = mod_q(a->coeffs[i] - b->coeffs[i]);
    }
}

void poly_mul(poly *result, const poly *a, const poly *b)
{
    for (int i = 0; i < MLKEM_N; i++)
    {
        result->coeffs[i] = 0;
    }

    for (int i = 0; i < MLKEM_N; i++)
    {
        for (int j = 0; j < MLKEM_N; j++)
        {
            int32_t product = (int32_t)a->coeffs[i] * b->coeffs[j];

            int index = i + j;

            if (index < MLKEM_N)
            {
                result->coeffs[index] = mod_q((int32_t)result->coeffs[index] + product);
            }
            else
            {
                result->coeffs[index - MLKEM_N] = mod_q((int32_t)result->coeffs[index - MLKEM_N] - product);
            }
        }
    }
}

