/* versus_speex_bits_position.c -- the length and the read position of a Speex 1.1.6 bit stream */
#include "versus_speex.h"

/* speex_bits_rewind: reads from the start again. */
void speex_bits_rewind(SpeexBits *bits)
{
    bits->bytePtr = 0;
    bits->bitPtr = 0;
    bits->overflow = 0;
}

/* speex_bits_nbytes: the number of bytes the stream fills. */
int speex_bits_nbytes(SpeexBits *bits)
{
    return (bits->nbBits + 7) >> 3;
}
