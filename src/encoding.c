#include <stdint.h>
#include <string.h>

#include "params.h"
#include "poly.h"
#include <encoding.h>

void byte_encode(uint8_t *output, const poly *input, int d)
{
    for (int i = 0; i < MLKEM_N; i++)
    {
        uint16_t value = input->coeffs[i];

        for (int j = 0; j < d; j++)
        {
            uint8_t bit = (value >> j) & 1;

            int p = i * d + j;

            output[p/8] |= bit << (p % 8);
        }
    }
}

void byte_decode(poly *output, const uint8_t *input, int d)
{
    for (int i = 0; i < MLKEM_N; i++)
    {
        uint16_t value = 0;

        for (int j = 0; j < d; j++)
        {
            int p = i * d + j;

            uint8_t bit = (input[p / 8] >> (p % 8)) & 1;

            value |= (uint16_t)bit << j;

        }

        output->coeffs[i] = (d == 12) ? mod_q(value) : (int16_t)value;
    }
}
