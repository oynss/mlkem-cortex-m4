#ifndef ENCODING_H
#define ENCODING_H

#include <stdint.h>
#include "poly.h"

void byte_encode(uint8_t *output, const poly *input, int d);

void byte_decode(poly *output, const uint8_t *input, int d);

#endif