/* versus_speex_bits.h -- the bit packing state of the Speex codec library */
#ifndef VERSUS_SPEEX_BITS_H
#define VERSUS_SPEEX_BITS_H

/* Bit packer state, speex_bits_init fills it. */
typedef struct SpeexBits {
    char *bytes;
    int nbBits;
    int bytePtr;
    int bitPtr;
    int owner;
    int overflow;
    int buf_size;
    int unk_1c;
    void *unk_20;
} SpeexBits;

void speex_bits_pack(SpeexBits *bits, int data, int nbBits);
unsigned int speex_bits_unpack_unsigned(SpeexBits *bits, int nbBits);
void speex_bits_advance(SpeexBits *bits, int n);

#endif
