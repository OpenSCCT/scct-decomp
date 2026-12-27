// fourier.h -- the fast Fourier transform of the texture library
//
// The names "fft" and "NumberOfBitsNeeded" come from the library's own messages, as do the names
// of the arrays. The other names are invented.
#ifndef CAMPAIGN_LIB_NVDXT_FOURIER_H
#define CAMPAIGN_LIB_NVDXT_FOURIER_H

#define PI 3.14159265358979323846

void fft(unsigned int sampleCount, int bInverse, const float *realIn, const float *imagIn,
    float *realOut, float *imagOut);                                                // 0x658cf0
int IsPowerOfTwo(unsigned int number);                                              // 0x658ff0
unsigned int NumberOfBitsNeeded(unsigned int powerOfTwo);                           // 0x659010
unsigned int ReverseBits(unsigned int index, unsigned int bitCount);                // 0x659050
double GetFrequency(unsigned int sampleCount, unsigned int index);                  // 0x659070

#endif // CAMPAIGN_LIB_NVDXT_FOURIER_H
