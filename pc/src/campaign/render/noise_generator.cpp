// noise_generator.cpp -- the small generator of random numbers of the fog pass
//
// 0x3c0420 draws the fog with it. The class and its members have invented names.
#include "../core/app_strings.h"

class FNoiseGenerator {
public:
    FNoiseGenerator(INT Seed);
    void SetSeed(INT Seed);
    FLOAT GetFraction();

private:
    union {
        INT   Bits;
        FLOAT Value;
    };
};

// FNoiseGenerator::SetSeed (0x3c03b0): starts the sequence that belongs to a number
void FNoiseGenerator::SetSeed(INT Seed)
{
    Bits = (Seed ^ 0x93be75) * 0x2632bf27;
}

// FNoiseGenerator::GetFraction (0x3c03d0): the next number, from 0 up to 1. The bits become the fraction of a number
// between 1 and 2.
FLOAT FNoiseGenerator::GetFraction()
{
    Bits = (((Bits ^ 0xffdd97c9) * 0x201) & 0x7fffff) | 0x3f800000;
    return Value - 1.f;
}

// FNoiseGenerator::FNoiseGenerator (0x3c0400): a generator with its first number
FNoiseGenerator::FNoiseGenerator(INT Seed)
{
    SetSeed(Seed);
}
