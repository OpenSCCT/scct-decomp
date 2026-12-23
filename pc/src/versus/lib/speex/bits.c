/* bits.c -- the bit packer of the Speex 1.1.6 speech codec */

#include "speex.h"

/* The room a stream gets when it owns its buffer. */
#define MAX_BYTES_PER_FRAME 2000

/* speex_bits_init: gives a stream a buffer of its own. */
void speex_bits_init(SpeexBits *bits)
{
    int i;

    bits->bytes = (char *)speex_alloc(MAX_BYTES_PER_FRAME);
    bits->buf_size = MAX_BYTES_PER_FRAME;
    for (i = 0; i < bits->buf_size; i++) {
        bits->bytes[i] = 0;
    }
    bits->nbBits = 0;
    bits->bytePtr = 0;
    bits->bitPtr = 0;
    bits->owner = 1;
    bits->overflow = 0;
}

/* speex_bits_init_buffer: puts a stream over the caller's buffer. */
void speex_bits_init_buffer(SpeexBits *bits, void *buff, int buf_size)
{
    int i;

    bits->bytes = (char *)buff;
    bits->buf_size = buf_size;
    for (i = 0; i < buf_size; i++) {
        bits->bytes[i] = 0;
    }
    bits->nbBits = 0;
    bits->bytePtr = 0;
    bits->bitPtr = 0;
    bits->owner = 0;
    bits->overflow = 0;
}

/* speex_bits_destroy: frees the buffer of a stream that owns it. */
void speex_bits_destroy(SpeexBits *bits)
{
    if (bits->owner) {
        speex_free(bits->bytes);
    }
}

/* speex_bits_reset: empties the stream, whose buffer stays. */
void speex_bits_reset(SpeexBits *bits)
{
    int i;

    for (i = 0; i < bits->buf_size; i++) {
        bits->bytes[i] = 0;
    }
    bits->nbBits = 0;
    bits->bytePtr = 0;
    bits->bitPtr = 0;
    bits->overflow = 0;
}

/* speex_bits_read_from: loads a received packet. */
void speex_bits_read_from(SpeexBits *bits, char *bytes, int len)
{
    int i;

    if (len > bits->buf_size) {
        speex_warning_int("Packet if larger than allocated buffer: ", len);
        if (bits->owner) {
            char *tmp = (char *)speex_realloc(bits->bytes, len);

            if (tmp) {
                bits->buf_size = len;
                bits->bytes = tmp;
            } else {
                len = bits->buf_size;
                speex_warning("Could not resize input buffer: truncating input");
            }
        } else {
            speex_warning("Do not own input buffer: truncating input");
            len = bits->buf_size;
        }
    }
    for (i = 0; i < len; i++) {
        bits->bytes[i] = bytes[i];
    }
    bits->nbBits = len << 3;
    bits->bytePtr = 0;
    bits->bitPtr = 0;
    bits->overflow = 0;
}

/* speex_bits_flush: moves the bytes not read yet to the front of the buffer. */
static void speex_bits_flush(SpeexBits *bits)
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

/* speex_bits_read_whole_bytes: adds whole bytes behind what the stream already holds. */
void speex_bits_read_whole_bytes(SpeexBits *bits, char *bytes, int len)
{
    int i;
    int pos;

    if (((bits->nbBits + 7) >> 3) + len > bits->buf_size) {
        if (bits->owner) {
            char *tmp = (char *)speex_realloc(bits->bytes, (bits->nbBits >> 3) + len + 1);

            if (tmp) {
                bits->buf_size = (bits->nbBits >> 3) + len + 1;
                bits->bytes = tmp;
            } else {
                len = bits->buf_size - (bits->nbBits >> 3) - 1;
                speex_warning("Could not resize input buffer: truncating input");
            }
        } else {
            speex_warning("Do not own input buffer: truncating input");
            len = bits->buf_size;
        }
    }
    speex_bits_flush(bits);
    pos = bits->nbBits >> 3;
    for (i = 0; i < len; i++) {
        bits->bytes[pos + i] = bytes[i];
    }
    bits->nbBits += len << 3;
}

/* speex_bits_write: copies the packet out, closed by a terminator the stream does not keep. */
int speex_bits_write(SpeexBits *bits, char *bytes, int max_len)
{
    int i;
    int bitPtr;
    int bytePtr;
    int nbBits;

    bitPtr = bits->bitPtr;
    bytePtr = bits->bytePtr;
    nbBits = bits->nbBits;
    speex_bits_insert_terminator(bits);
    bits->bitPtr = bitPtr;
    bits->bytePtr = bytePtr;
    bits->nbBits = nbBits;
    if (max_len > ((bits->nbBits + 7) >> 3)) {
        max_len = (bits->nbBits + 7) >> 3;
    }
    for (i = 0; i < max_len; i++) {
        bytes[i] = bits->bytes[i];
    }
    return max_len;
}

/* speex_bits_write_whole_bytes: copies the complete bytes out and keeps the rest. */
int speex_bits_write_whole_bytes(SpeexBits *bits, char *bytes, int max_len)
{
    int i;
    int max_nbytes = max_len;

    if (max_nbytes > (bits->nbBits >> 3)) {
        max_nbytes = bits->nbBits >> 3;
    }
    for (i = 0; i < max_nbytes; i++) {
        bytes[i] = bits->bytes[i];
    }
    if (bits->bitPtr > 0) {
        bits->bytes[0] = bits->bytes[max_nbytes];
    } else {
        bits->bytes[0] = 0;
    }
    for (i = 1; i < (bits->nbBits >> 3) + 1; i++) {
        bits->bytes[i] = 0;
    }
    bits->bytePtr = 0;
    bits->nbBits &= 7;
    return max_nbytes;
}

/* speex_bits_pack: writes the low bits of a value, the highest first. */
void speex_bits_pack(SpeexBits *bits, int data, int nbBits)
{
    int i;
    unsigned int d = data;

    if (bits->bytePtr + ((nbBits + bits->bitPtr) >> 3) >= bits->buf_size) {
        speex_warning("Buffer too small to pack bits");
        if (bits->owner) {
            char *tmp = (char *)speex_realloc(bits->bytes, ((bits->buf_size + 5) * 3) >> 1);

            if (tmp) {
                for (i = bits->buf_size; i < (((bits->buf_size + 5) * 3) >> 1); i++) {
                    tmp[i] = 0;
                }
                bits->buf_size = ((bits->buf_size + 5) * 3) >> 1;
                bits->bytes = tmp;
            } else {
                speex_warning("Could not resize input buffer: not packing");
                return;
            }
        } else {
            speex_warning("Do not own input buffer: not packing");
            return;
        }
    }
    while (nbBits) {
        int bit;

        bit = (d >> (nbBits - 1)) & 1;
        bits->bytes[bits->bytePtr] |= bit << (7 - bits->bitPtr);
        bits->bitPtr++;
        if (bits->bitPtr == 8) {
            bits->bitPtr = 0;
            bits->bytePtr++;
        }
        bits->nbBits++;
        nbBits--;
    }
}

/* speex_bits_unpack_signed: reads a value whose first bit is its sign. */
int speex_bits_unpack_signed(SpeexBits *bits, int nbBits)
{
    unsigned int d = speex_bits_unpack_unsigned(bits, nbBits);

    if (d >> (nbBits - 1)) {
        d |= -1 << nbBits;
    }
    return d;
}

/* speex_bits_unpack_unsigned: reads the next bits. */
unsigned int speex_bits_unpack_unsigned(SpeexBits *bits, int nbBits)
{
    unsigned int d = 0;

    if ((bits->bytePtr << 3) + bits->bitPtr + nbBits > bits->nbBits) {
        bits->overflow = 1;
    }
    if (bits->overflow) {
        return 0;
    }
    while (nbBits) {
        d <<= 1;
        d |= (bits->bytes[bits->bytePtr] >> (7 - bits->bitPtr)) & 1;
        bits->bitPtr++;
        if (bits->bitPtr == 8) {
            bits->bitPtr = 0;
            bits->bytePtr++;
        }
        nbBits--;
    }
    return d;
}

/* speex_bits_peek_unsigned: looks at the next bits without passing them. */
unsigned int speex_bits_peek_unsigned(SpeexBits *bits, int nbBits)
{
    unsigned int d = 0;
    int bitPtr;
    int bytePtr;
    char *bytes;

    if ((bits->bytePtr << 3) + bits->bitPtr + nbBits > bits->nbBits) {
        bits->overflow = 1;
    }
    if (bits->overflow) {
        return 0;
    }
    bitPtr = bits->bitPtr;
    bytePtr = bits->bytePtr;
    bytes = bits->bytes;
    while (nbBits) {
        d <<= 1;
        d |= (bytes[bytePtr] >> (7 - bitPtr)) & 1;
        bitPtr++;
        if (bitPtr == 8) {
            bitPtr = 0;
            bytePtr++;
        }
        nbBits--;
    }
    return d;
}

/* speex_bits_peek: looks at the next bit without passing it. */
int speex_bits_peek(SpeexBits *bits)
{
    if ((bits->bytePtr << 3) + bits->bitPtr + 1 > bits->nbBits) {
        bits->overflow = 1;
    }
    if (bits->overflow) {
        return 0;
    }
    return (bits->bytes[bits->bytePtr] >> (7 - bits->bitPtr)) & 1;
}

/* speex_bits_advance: passes over bits. */
void speex_bits_advance(SpeexBits *bits, int n)
{
    if ((bits->bytePtr << 3) + bits->bitPtr + n > bits->nbBits || bits->overflow) {
        bits->overflow = 1;
        return;
    }
    bits->bytePtr += (bits->bitPtr + n) >> 3;
    bits->bitPtr = (bits->bitPtr + n) & 7;
}

/* speex_bits_remaining: the number of bits not read yet, or -1 after reading past the end. */
int speex_bits_remaining(SpeexBits *bits)
{
    if (bits->overflow) {
        return -1;
    }
    return bits->nbBits - (bits->bytePtr << 3) - bits->bitPtr;
}

/* speex_bits_insert_terminator: closes the last byte with a zero and ones. */
void speex_bits_insert_terminator(SpeexBits *bits)
{
    if (bits->bitPtr < 7) {
        speex_bits_pack(bits, 0, 1);
    }
    while (bits->bitPtr < 7) {
        speex_bits_pack(bits, 1, 1);
    }
}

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
