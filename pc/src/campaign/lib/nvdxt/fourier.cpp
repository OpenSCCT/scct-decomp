// fourier.cpp -- the fast Fourier transform of the texture library
//
// The names of the functions are invented unless a message of the library gives them.
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include "fourier.h"

// Ends the program with a message when an array is missing. Invented name.
static void CheckPointer(const void *pointer, const char *name)
{
    if (!pointer) {
        fprintf(stderr, "Error in fft_float():  %s == NULL\n", name);
        exit(1);
    }
}

// Transforms complex numbers between time and frequency. The messages say "fft" and "fft_float".
void fft(unsigned int sampleCount, int bInverse, const float *realIn, const float *imagIn,
    float *realOut, float *imagOut)
{
    unsigned int i;
    double fullTurn = 2.0 * PI;
    if (!IsPowerOfTwo(sampleCount)) {
        fprintf(stderr, "Error in fft():  NumSamples=%u is not power of two\n", sampleCount);
        exit(1);
    }
    if (bInverse) {
        fullTurn = -fullTurn;
    }
    CheckPointer(realIn, "RealIn");
    CheckPointer(realOut, "RealOut");
    CheckPointer(imagOut, "ImagOut");
    unsigned int bitCount = NumberOfBitsNeeded(sampleCount);
    for (i = 0; i < sampleCount; i++) {
        unsigned int j = ReverseBits(i, bitCount);
        realOut[j] = realIn[i];
        imagOut[j] = imagIn == NULL ? 0.0 : imagIn[i];
    }
    unsigned int halfSize = 1;
    for (unsigned int blockSize = 2; blockSize <= sampleCount; blockSize <<= 1) {
        double angle = fullTurn / (double)blockSize;
        double sin2 = sin(-2 * angle);
        double sin1 = sin(-angle);
        double cos2 = cos(-2 * angle);
        double cos1 = cos(-angle);
        double factor = 2 * cos1;
        double reals[3];
        double imags[3];
        for (i = 0; i < sampleCount; i += blockSize) {
            reals[2] = cos2;
            reals[1] = cos1;
            imags[2] = sin2;
            imags[1] = sin1;
            unsigned int j = i;
            for (unsigned int n = 0; n < halfSize; j++, n++) {
                reals[0] = factor * reals[1] - reals[2];
                reals[2] = reals[1];
                reals[1] = reals[0];
                imags[0] = factor * imags[1] - imags[2];
                imags[2] = imags[1];
                imags[1] = imags[0];
                unsigned int k = j + halfSize;
                double real = reals[0] * realOut[k] - imags[0] * imagOut[k];
                double imag = reals[0] * imagOut[k] + imags[0] * realOut[k];
                realOut[k] = realOut[j] - real;
                imagOut[k] = imagOut[j] - imag;
                realOut[j] += real;
                imagOut[j] += imag;
            }
        }
        halfSize = blockSize;
    }
    if (bInverse) {
        double count = (double)sampleCount;
        for (i = 0; i < sampleCount; i++) {
            realOut[i] /= count;
            imagOut[i] /= count;
        }
    }
}

// Says whether a number is a power of two from 2 on. Invented name.
int IsPowerOfTwo(unsigned int number)
{
    if (number < 2) {
        return 0;
    }
    if (number & (number - 1)) {
        return 0;
    }
    return 1;
}

// Counts the bits below the one that is set. The name is the library's own.
unsigned int NumberOfBitsNeeded(unsigned int powerOfTwo)
{
    if (powerOfTwo < 2) {
        fprintf(stderr, ">>> Error in fftmisc.c: argument %d to NumberOfBitsNeeded is too small.\n",
            powerOfTwo);
        exit(1);
    }
    for (unsigned int i = 0;; i++) {
        if (powerOfTwo & (1 << i)) {
            return i;
        }
    }
}

// Turns the order of the low bits of an index around. Invented name.
unsigned int ReverseBits(unsigned int index, unsigned int bitCount)
{
    unsigned int reversed = 0;
    for (unsigned int i = 0; i < bitCount; i++) {
        reversed = (reversed << 1) | (index & 1);
        index >>= 1;
    }
    return reversed;
}

// The frequency that an output of the transform stands for. Invented name.
double GetFrequency(unsigned int sampleCount, unsigned int index)
{
    if (index >= sampleCount) {
        return 0.0;
    }
    if (index <= sampleCount / 2) {
        return (double)index / (double)sampleCount;
    }
    return -(double)(sampleCount - index) / (double)sampleCount;
}
