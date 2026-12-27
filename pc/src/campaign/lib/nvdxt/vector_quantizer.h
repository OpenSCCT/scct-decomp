// vector_quantizer.h -- finds a small set of colors for an image with a tree of buckets
//
// The names "insert", "find_candidates", "merge" and "buckets" come from the library's own
// messages. The other names are invented.
#ifndef CAMPAIGN_LIB_NVDXT_VECTOR_QUANTIZER_H
#define CAMPAIGN_LIB_NVDXT_VECTOR_QUANTIZER_H

// A block of the image, and how many blocks it stands for.
struct QuantizerVector {
    int Weight;
    int Error;
    short *Numbers;
};

enum QuantizerNodeKind {
    QUANTIZER_BUCKET,
    QUANTIZER_BRANCH
};

// A bucket holds vectors with their limits. A branch splits the vectors at a number.
struct QuantizerNode {
    int Kind;
    union {
        int Count;
        int Axis;
    };
    union {
        short *High;
        int Threshold;
    };
    union {
        short *Low;
        QuantizerNode *Lower;
    };
    union {
        QuantizerVector **Vectors;
        QuantizerNode *Upper;
    };
};

// The two vectors of a bucket that lie closest together.
struct MergeCandidate {
    QuantizerNode *Bucket;
    int Error;
    int First;
    int Second;
};

class CVectorQuantizer {
public:
    int Quantize(int width, int height, unsigned char *pixels, int rowSize, int blockWidth,
        int blockHeight, int channels, int vectorLimit, int pixelSize, int unused);  // 0x657d40
    QuantizerNode *Build();                                                         // 0x657e10
    QuantizerNode *Insert(QuantizerNode *node, int weight, int error,
        short *numbers);                                                            // 0x6580c0
    QuantizerNode *NewNode(int kind);                                               // 0x658230
    QuantizerVector *NewVector(int weight, int error, const short *numbers);        // 0x6582d0
    int FindVector(QuantizerNode *bucket, const short *numbers);                    // 0x658340
    QuantizerNode *Split(QuantizerNode *bucket);                                    // 0x6583a0
    void AddVector(QuantizerNode *bucket, int weight, int error, short *numbers);   // 0x658570
    void FindLimits(QuantizerNode *bucket);                                         // 0x6585d0
    void ExtendLimits(short *high, short *low, const short *numbers);               // 0x658660
    QuantizerNode *Reduce(QuantizerNode *node);                                     // 0x6586b0
    QuantizerNode *Prune(QuantizerNode *node);                                      // 0x658780
    void FreeNode(QuantizerNode *node);                                             // 0x658860
    void FreeVector(QuantizerVector *vector);                                       // 0x658930
    MergeCandidate *FindCandidates(QuantizerNode *node, MergeCandidate *candidate); // 0x658960
    int FindClosest(QuantizerNode *bucket, int *first, int *second);                // 0x658a00
    int GetError(const QuantizerVector *first, const QuantizerVector *second);      // 0x658a90
    void Merge(MergeCandidate *candidate);                                          // 0x658b10
    QuantizerNode *Finish(QuantizerNode *node);                                     // 0x658be0
    QuantizerNode *StoreCodes(QuantizerNode *node);                                 // 0x658bf0

    unsigned char unk_0[0x28];
    int Codes[16][4];
    unsigned char unk_128[0x13c - 0x128];
    int RowSize;
    unsigned char *Pixels;
    int CodeCount;
    int Dimension;                  // numbers in a vector
    int BlockHeight;
    int BlockWidth;
    int VectorLimit;
    int Channels;
    int BucketCount;
    int VectorCount;
    int Width;
    int Height;
    int BlockCount;
    int PixelSize;
    char bInsideOnly;               // leaves out the values 0 and 255
};

void QuantizerError(const char *message, const char *file, int line);               // 0x657d20
int CompareCandidates(const void *first, const void *second);                       // 0x658af0

#endif // CAMPAIGN_LIB_NVDXT_VECTOR_QUANTIZER_H
