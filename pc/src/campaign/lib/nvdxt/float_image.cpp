// float_image.cpp -- images of floating-point channels that the mip map filters work on
//
// Every name is invented: the library keeps none.
#include <math.h>
#include <stddef.h>

#include "float_image.h"
#include "fourier.h"

// CFilterWeights::CFilterWeights makes a filter whose weights are zero.
CFilterWeights::CFilterWeights(int count)
{
    Count = count;
    Weights = new float[count];
    for (int i = 0; i < Count; i++) {
        Weights[i] = 0;
    }
}

// CFilterWeights::~CFilterWeights
CFilterWeights::~CFilterWeights()
{
    delete Weights;
}

// Makes the sum of the weights one. Invented name.
void CFilterWeights::Normalize()
{
    int i;
    float sum = 0;
    for (i = 0; i < Count; i++) {
        sum += Weights[i];
    }
    if (sum != 0) {
        float scale = 1.0f / sum;
        for (i = 0; i < Count; i++) {
            Weights[i] = scale * Weights[i];
        }
    }
}

// CFloatChannel::CFloatChannel
// FAKEMATCH: the loop does nothing. The bytes show only that something after the allocation still
// used the number of values, which the optimizer then took out.
CFloatChannel::CFloatChannel(CImageGrid *grid, int width, int height)
{
    Grid = grid;
    Width = width;
    Height = height;
    int size = width * height;
    Values = new float[size];
    for (int i = 0; i < size; i++) {
    }
}

// CFloatChannel::~CFloatChannel
CFloatChannel::~CFloatChannel()
{
    delete Values;
}

// CFloatImage::CFloatImage
CFloatImage::CFloatImage(int width, int height)
{
    Width = width;
    Height = height;
    Channels[0] = new CFloatChannel(this, Width, Height);
    Channels[1] = new CFloatChannel(this, Width, Height);
    Channels[2] = new CFloatChannel(this, Width, Height);
    Channels[3] = new CFloatChannel(this, Width, Height);
    ChannelCount = 4;
}

// CFloatImage::~CFloatImage
CFloatImage::~CFloatImage()
{
    for (int i = 0; i < ChannelCount; i++) {
        delete Channels[i];
    }
}

// Halves the channel. A Fourier transform takes out the frequencies that the smaller one cannot
// hold.
// Invented name.
void CFloatChannel::HalveWithFourier(CFloatChannel *target)
{
    int x;
    int y;
    CFloatChannel *real = new CFloatChannel(Grid, Width, Height);
    CFloatChannel *imag = new CFloatChannel(Grid, real->Width, real->Height);
    CFloatChannel *spectrumReal = new CFloatChannel(Grid, real->Width, real->Height);
    CFloatChannel *spectrumImag = new CFloatChannel(Grid, real->Width, real->Height);
    int size = real->Width;
    if (real->Height > size) {
        size = real->Height;
    }
    float *realIn = new float[size];
    float *realOut = new float[size];
    float *imagIn = new float[size];
    float *imagOut = new float[size];
    for (y = 0; y < Height; y++) {
        for (x = 0; x < Width; x++) {
            int index = real->Grid->GetIndex(x, y);
            realIn[x] = Values[index];
            imagIn[x] = 0;
        }
        fft(Width, 0, realIn, imagIn, realOut, imagOut);
        for (x = 0; x < Width; x++) {
            int index = real->Grid->GetIndex(x, y);
            real->Values[index] = realOut[x];
            imag->Values[index] = imagOut[x];
        }
    }
    for (x = 0; x < Width; x++) {
        for (y = 0; y < Height; y++) {
            int index = real->Grid->GetIndex(x, y);
            realIn[y] = real->Values[index];
            imagIn[y] = imag->Values[index];
        }
        fft(Height, 0, realIn, imagIn, realOut, imagOut);
        for (y = 0; y < Height; y++) {
            int index = spectrumReal->Grid->GetIndex(x, y);
            spectrumReal->Values[index] = realOut[y];
            spectrumImag->Values[index] = imagOut[y];
        }
    }
    int left = Width / 4;
    int top = Height / 4;
    int right = Width / 2 + Width / 4;
    int bottom = Height / 2 + Height / 4;
    for (y = 0; y < Height; y++) {
        for (x = 0; x < Width; x++) {
            int index = spectrumReal->Grid->GetIndex(x, y);
            if ((x >= left && x < right) || (y >= top && y < bottom)) {
                spectrumReal->Values[index] = 0;
                spectrumImag->Values[index] = 0;
            }
        }
    }
    for (x = 0; x < Width; x++) {
        for (y = 0; y < Height; y++) {
            int index = spectrumReal->Grid->GetIndex(x, y);
            realIn[y] = spectrumReal->Values[index];
            imagIn[y] = spectrumImag->Values[index];
        }
        fft(Height, 1, realIn, imagIn, realOut, imagOut);
        for (y = 0; y < Height; y++) {
            int index = real->Grid->GetIndex(x, y);
            real->Values[index] = realOut[y];
            imag->Values[index] = imagOut[y];
        }
    }
    for (y = 0; y < Height; y++) {
        for (x = 0; x < Width; x++) {
            int index = real->Grid->GetIndex(x, y);
            realIn[x] = real->Values[index];
            imagIn[x] = imag->Values[index];
        }
        fft(Width, 1, realIn, imagIn, realOut, imagOut);
        for (x = 0; x < Width; x++) {
            int index = real->Grid->GetIndex(x, y);
            real->Values[index] = realOut[x];
        }
    }
    delete realIn;
    delete imagIn;
    delete realOut;
    delete imagOut;
    for (y = 0; y < Height; y += 2) {
        for (x = 0; x < Width; x += 2) {
            int index = real->Grid->GetIndex(x, y);
            int place = target->Grid->GetIndex(x >> 1, y >> 1);
            target->Values[place] = real->Values[index];
        }
    }
    delete real;
    delete imag;
    delete spectrumReal;
    delete spectrumImag;
}

// Filters the channel into one of half the width and height. Invented name.
void CFloatChannel::Halve(CFloatChannel *target, CFilterWeights *filter)
{
    int x;
    int y;
    int i;
    CFloatChannel *half = new CFloatChannel(Grid, Width, Height);
    int offset = 1 - filter->Count / 2;
    for (y = 0; y < Height; y++) {
        for (x = 0; x < Width; x += 2) {
            int index = half->Grid->GetIndex(x >> 1, y);
            float sum = 0;
            for (i = 0; i < filter->Count; i++) {
                sum += filter->Weights[i] * GetMirrored(x + offset + i, y);
            }
            half->Values[index] = sum;
        }
    }
    for (x = 0; x < Width >> 1; x++) {
        for (y = 0; y < Height; y += 2) {
            int index = target->Grid->GetIndex(x, y >> 1);
            float sum = 0;
            for (i = 0; i < filter->Count; i++) {
                sum += filter->Weights[i] * half->GetMirrored(x, y + offset + i);
            }
            target->Values[index] = sum;
        }
    }
    delete half;
}

// Brings every value between two limits. Invented name.
void CFloatChannel::Clamp(float low, float high)
{
    for (int y = 0; y < Height; y++) {
        for (int x = 0; x < Width; x++) {
            float *place = &Values[Grid->GetIndex(x, y)];
            float value = *place;
            if (value < low) {
                value = low;
            }
            if (value > high) {
                value = high;
            }
            *place = value;
        }
    }
}

// Raises every value to a power. Invented name.
void CFloatChannel::Raise(double exponent)
{
    for (int y = 0; y < Height; y++) {
        for (int x = 0; x < Width; x++) {
            int index = Grid->GetIndex(x, y);
            Values[index] = (float)pow((double)Values[index], exponent);
        }
    }
}

// Filters every channel into an image of half the size. Invented name.
void CFloatImage::Halve(CFloatImage *target, CFilterWeights *filter)
{
    for (int i = 0; i < ChannelCount; i++) {
        Channels[i]->Halve(target->Channels[i], filter);
    }
}

// Halves every channel with a Fourier transform. Invented name.
void CFloatImage::HalveWithFourier(CFloatImage *target)
{
    for (int i = 0; i < ChannelCount; i++) {
        Channels[i]->HalveWithFourier(target->Channels[i]);
    }
}

// Brings the values of every channel between two limits. Invented name.
void CFloatImage::Clamp(float low, float high)
{
    for (int i = 0; i < ChannelCount; i++) {
        Channels[i]->Clamp(low, high);
    }
}

// Raises the values of every channel to a power. Invented name.
void CFloatImage::Raise(double exponent)
{
    for (int i = 0; i < ChannelCount; i++) {
        Channels[i]->Raise(exponent);
    }
}

// Makes a copy of the image. Invented name.
CFloatImage *CFloatImage::Copy()
{
    CFloatImage *copy = new CFloatImage(Width, Height);
    int count = Width * Height;
    for (int i = 0; i < count; i++) {
        copy->Channels[0]->Values[i] = Channels[0]->Values[i];
        copy->Channels[1]->Values[i] = Channels[1]->Values[i];
        copy->Channels[2]->Values[i] = Channels[2]->Values[i];
        copy->Channels[3]->Values[i] = Channels[3]->Values[i];
    }
    return copy;
}
