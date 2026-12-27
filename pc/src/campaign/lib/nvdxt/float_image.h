// float_image.h -- images of floating-point channels that the mip map filters work on
//
// Every name is invented: the library keeps none.
#ifndef CAMPAIGN_LIB_NVDXT_FLOAT_IMAGE_H
#define CAMPAIGN_LIB_NVDXT_FLOAT_IMAGE_H

// The size of an image, and where its pixels lie.
class CImageGrid {
public:
    // Outside the image, the nearest pixel stands in.
    int GetIndex(int x, int y)                                                      // 0x650670
    {
        if (x < 0) {
            x = 0;
        }
        if (y < 0) {
            y = 0;
        }
        if (x >= Width) {
            x = Width - 1;
        }
        if (y >= Height) {
            y = Height - 1;
        }
        return y * Width + x;
    }
    // Outside the image, the pixels go on as in a mirror.
    int GetMirroredIndex(int x, int y)                                              // 0x6567a0
    {
        while (x < 0 || x > Width - 1) {
            if (x < 0) {
                x = -x;
            }
            if (x >= Width) {
                x = Width * 2 - x - 1;
            }
        }
        while (y < 0 || y > Height - 1) {
            if (y < 0) {
                y = -y;
            }
            if (y >= Height) {
                y = Height * 2 - y - 1;
            }
        }
        if (x < 0) {
            x = 0;
        }
        if (y < 0) {
            y = 0;
        }
        if (x >= Width) {
            x = Width - 1;
        }
        if (y >= Height) {
            y = Height - 1;
        }
        return y * Width + x;
    }

    int Width;
    int Height;
};

// The weights of a filter.
class CFilterWeights {
public:
    CFilterWeights(int count);                                                      // 0x655a80
    ~CFilterWeights();                                                              // 0x655ac0
    void Normalize();                                                               // 0x655ad0

    float *Weights;
    int Count;
};

// One channel of an image.
class CFloatChannel {
public:
    CFloatChannel(CImageGrid *grid, int width, int height);                         // 0x655b40
    ~CFloatChannel();                                                               // 0x655b80
    void HalveWithFourier(CFloatChannel *target);                                   // 0x655cf0
    void Halve(CFloatChannel *target, CFilterWeights *filter);                      // 0x6564d0
    void Clamp(float low, float high);                                              // 0x656820
    void Raise(double exponent);                                                    // 0x6568b0

    // Outside the channel, the pixels go on as in a mirror.
    float &GetMirrored(int x, int y)
    {
        int index = Grid->GetMirroredIndex(x, y);
        return Values[index];
    }

    float *Values;
    int Width;
    int Height;
    CImageGrid *Grid;
};

// An image of four channels.
class CFloatImage : public CImageGrid {
public:
    CFloatImage(int width, int height);                                             // 0x655b90
    ~CFloatImage();                                                                 // 0x655cb0
    void Halve(CFloatImage *target, CFilterWeights *filter);                        // 0x656920
    void HalveWithFourier(CFloatImage *target);                                     // 0x656960
    void Clamp(float low, float high);                                              // 0x6569a0
    void Raise(double exponent);                                                    // 0x6569e0
    CFloatImage *Copy();                                                            // 0x656a20

    int ChannelCount;
    CFloatChannel *Channels[4];
};

#endif // CAMPAIGN_LIB_NVDXT_FLOAT_IMAGE_H
