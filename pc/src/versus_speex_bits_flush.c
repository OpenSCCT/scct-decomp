/* versus_speex_bits_flush.c -- the part of the Speex 1.1.6 bit stream that drops what was read */
#include "versus_speex.h"

/* speex_bits_flush: moves the bytes not read yet to the front of the buffer. */
/* FAKEMATCH: the original is the static speex_bits_flush of versus_speex_bits.c, 0x276a60; a static
   function without relocations cannot be recorded, and __fastcall stands in for its convention. */
void __fastcall speex_bits_flush(SpeexBits *bits)
{
    int i;

    if (bits->bytePtr > 0) {
        for (i = bits->bytePtr; i < ((bits->nbBits + 7) >> 3); i++) {
            bits->bytes[i - bits->bytePtr] = bits->bytes[i];
        }
    }
    bits->nbBits -= bits->bytePtr << 3;
    bits->bytePtr = 0;
}
