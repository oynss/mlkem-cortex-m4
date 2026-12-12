#include <stdint.h>
#include "params.h"
#include "poly.h"
#include "ntt.h"

int16_t mod_pow(int16_t base, uint16_t exponent)
{
    int32_t result = 1;
    int32_t b = mod_q(base);

    while (exponent > 0)
    {
        if (exponent & 1)
        {
            result = (result * b) % MLKEM_Q;
        }

        b = (b * b) % MLKEM_Q;
        exponent >>= 1;
    }

    return (int16_t)result;
}

uint8_t bit_reverse7(uint8_t x)
{
    uint8_t y = 0;

    for (int i = 0; i < 7; i++)
    {
        y |= (x & 1) << (6 - i);
        x >>= 1;
    }

    return y;
}

void butterfly(int16_t *a, int16_t *b, int16_t zeta)
{
    int32_t t = (int32_t)zeta * (*b);

    int32_t new_a = (int32_t)(*a) + t;
    int32_t new_b = (int32_t)(*a) - t;

    *a = mod_q(new_a);
    *b = mod_q(new_b);
}

void inv_butterfly(int16_t *a, int16_t *b, int16_t zeta)
{
    int32_t old_a = *a;
    int32_t old_b = *b;

    *a = mod_q(old_a + old_b);
    *b = mod_q((int32_t)zeta * (old_b - old_a));
}

void poly_ntt(poly *result, const poly *input)
{
    for (int j = 0; j < MLKEM_N; j++)
    {
        result->coeffs[j] = input->coeffs[j];
    }
    int i = 1;

    for(int len = 128; len >=2; len /= 2)
    {
        for (int start = 0; start < MLKEM_N; start += 2 * len)
        {
            int16_t zeta = mod_pow(17, bit_reverse7((uint8_t)i));
            
            for (int j = start; j < start + len; j++)
            {
                butterfly(&result->coeffs[j], &result->coeffs[j + len], zeta);
            }
            i++;
        }
    }
}

void poly_invntt(poly *result, const poly *input)
{
    for (int j = 0; j < MLKEM_N; j++){
        result->coeffs[j] = input->coeffs[j];
    }
    int i = 127;

    for(int len = 2; len <= 128; len *= 2)
    {
        for (int start = 0; start < MLKEM_N; start += 2 * len)
        {
            int16_t zeta = mod_pow(17, bit_reverse7((uint8_t)i));

            for (int j = start; j < start + len; j++)
            {
                inv_butterfly(&result->coeffs[j], &result->coeffs[j + len], zeta);
            }
            i--;
        }
    }
    for (int j = 0; j < MLKEM_N; j++)
    {
        result->coeffs[j] = mod_q((int32_t)result->coeffs[j] * 3303);
    }
}

void base_case_multiply(int16_t *c0, int16_t *c1,
                        int16_t a0, int16_t a1,
                        int16_t b0, int16_t b1,
                        int16_t gamma
                        )
{
    int32_t t = mod_q((int32_t)a1 * b1);

    *c0 = mod_q((int32_t)a0 * b0 + gamma * t);

    *c1 = mod_q((int32_t)a0 * b1 + (int32_t)a1 * b0);
}                        

void poly_multiply_ntts(poly *result, const poly*a, const poly *b)
{
    for (int i = 0; i < MLKEM_N/2; i++){
        int16_t zeta = mod_pow(17, 2 * bit_reverse7(i) + 1);

        int index0 = 2*i;
        int index1 = 2*i + 1;

        base_case_multiply(&result->coeffs[index0], &result->coeffs[index1], 
                           a->coeffs[index0], a->coeffs[index1], 
                           b->coeffs[index0], b->coeffs[index1],
                           zeta
                          );

        
    }
}
