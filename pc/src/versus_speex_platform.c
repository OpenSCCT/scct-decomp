/* versus_speex_platform.c -- byte order, memory and output for the Speex 1.1.6 codec */
#include <stdio.h>
#include <stdlib.h>
#include "versus_speex.h"

/* le_int: a number read in little-endian order, which is the processor's own. */
unsigned int le_int(unsigned int i)
{
    return i;
}

/* be_short: a number read in big-endian order. */
unsigned short be_short(unsigned short s)
{
    unsigned short ret = s << 8;

    ret += s >> 8;
    return ret;
}

/* le_short: a number read in little-endian order. */
unsigned short le_short(unsigned short s)
{
    return s;
}

/* speex_alloc: memory filled with zeros. */
void *speex_alloc(int size)
{
    return calloc(size, 1);
}

/* _speex_putc: writes one character. */
void _speex_putc(int ch, void *file)
{
    fputc(ch, (FILE *)file);
}
