#include <stdint.h>
#include "params.h"
#include "compress.h"
#include "poly.h"


uint16_t compress_d(uint16_t x, int d)
{
    uint16_t result = ((1 << d) * x + MLKEM_Q/2) / MLKEM_Q;
    result = result % (1 << d);
    return (uint16_t)result;
}

uint16_t decompress_d(uint16_t y, int d)
{
    uint32_t result = (uint32_t)MLKEM_Q * y + (1U << (d - 1));
    return (uint16_t)(result >> d);
}