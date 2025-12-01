#include "bitio.h"
#include <stdlib.h>

static unsigned char bit_buffer = 0;
static int bits_in_buffer = 0;

void write_bit(FILE* out, unsigned char bit) {
    bit_buffer = (bit_buffer << 1) | (bit & 1);
    bits_in_buffer++;
    if (bits_in_buffer == 8) {
        fputc(bit_buffer, out);
        bits_in_buffer = 0;
        bit_buffer = 0;
    }
}

void flush_bits(FILE* out) {
    if (bits_in_buffer > 0) {
        bit_buffer <<= (8 - bits_in_buffer);
        fputc(bit_buffer, out);
    }
    bits_in_buffer = 0;
    bit_buffer = 0;
}

BitReader* create_bit_reader(FILE* file) {
    BitReader* br = (BitReader*)malloc(sizeof(BitReader));
    br->file = file;
    br->buffer = 0;
    br->bits_read = 8; // чтобы прочитать первый байт
    return br;
}

int read_bit(BitReader* br) {
    if (br->bits_read == 8) {
        int c = fgetc(br->file);
        if (c == EOF) return -1;
        br->buffer = (unsigned char)c;
        br->bits_read = 0;
    }
    int bit = (br->buffer >> (7 - br->bits_read)) & 1;
    br->bits_read++;
    return bit;
}

void destroy_bit_reader(BitReader* br) {
    free(br);
}