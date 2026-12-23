/* sndreal.c -- fixed-point numbers. */

/* The operands are signed 16.16 values. The fast path discards eight
   fractional bits from each before forming the low 32 bits of the product. */
long __stdcall SND_fn_rMulRealRealQuickSnd(long left, long right)
{
    return (unsigned long)(left >> 8) * (unsigned long)(right >> 8);
}

typedef long SoundReal;

SoundReal __stdcall SND_fn_rAbsRealSnd(SoundReal value)
{
    return value < 0 ? (SoundReal)(0ul - (unsigned long)value) : value;
}

void __stdcall SND_fn_vSndRealTwinToSndReal(long twin, SoundReal *first, SoundReal *second)
{
    if (first)
        *first = (twin >> 8) & ~255L;
    if (second)
        *second = (long)((unsigned long)twin << 16) >> 8;
}

long __stdcall SND_fn_rtSndRealToSndRealTwin(SoundReal first, SoundReal second)
{
    return (((unsigned long)first << 8) & 0xffff0000ul) | ((unsigned long)(second >> 8) & 0xffff);
}

static unsigned long magnitude(SoundReal value)
{
    return value < 0 ? 0ul - (unsigned long)value : (unsigned long)value;
}

SoundReal __stdcall SND_fn_rDivRealRealQuickSnd(SoundReal numerator, SoundReal denominator)
{
    if ((SoundReal)magnitude(numerator) < 0x8000)
        return (long)((unsigned long)numerator << 16) / denominator;
    if ((SoundReal)magnitude(numerator) < 0x800000)
        return (long)((unsigned long)numerator << 8) / (denominator >> 8);
    if ((SoundReal)magnitude(denominator) > 0x8000)
        return (unsigned long)(numerator / (denominator >> 8)) << 8;
    return (unsigned long)(numerator / denominator) << 16;
}
