// vector_quantizer.cpp -- finds a small set of colors for an image with a tree of buckets
//
// The library names this file vqinit.cpp. The names of the functions are invented unless a message
// of the library gives them.
#include <stdlib.h>
#include <string.h>

#include "vector_quantizer.h"

extern "C" __declspec(dllimport) int __stdcall MessageBoxA(void *window, const char *text,
    const char *caption, unsigned int type);

#define QUANTIZER_FILE "C:\\DevRel\\NVSDK\\Direct3D\\src\\tools\\PhotoShop\\dds\\vqinit.cpp"

// Shows a message and ends the program. Invented name.
void QuantizerError(const char *message, const char *file, int line)
{
    MessageBoxA(NULL, message, NULL, 0);
    exit(1);
}

// Finds the codes of an image and returns how many there are. Invented name.
int CVectorQuantizer::Quantize(int width, int height, unsigned char *pixels, int rowSize,
    int blockWidth, int blockHeight, int channels, int vectorLimit, int pixelSize, int unused)
{
    Pixels = pixels;
    Width = width;
    Height = height;
    BlockWidth = blockWidth;
    BlockHeight = blockHeight;
    Channels = channels;
    RowSize = rowSize;
    PixelSize = pixelSize;
    CodeCount = 0;
    bInsideOnly = 0;
    VectorLimit = vectorLimit;
    QuantizerNode *root = Build();
    root = Reduce(root);
    root = Finish(root);
    if (CodeCount == 1) {
        for (int i = 0; i < Channels; i++) {
            Codes[1][i] = Codes[0][i];
        }
    }
    FreeNode(root);
    return CodeCount;
}

// Puts every block of the image into the tree. Invented name.
QuantizerNode *CVectorQuantizer::Build()
{
    int i;
    QuantizerNode *root = NULL;
    BucketCount = 0;
    VectorCount = 0;
    int rows = Height / BlockHeight;
    BlockCount = Width / BlockWidth * rows;
    int blockSize = BlockWidth * Channels;
    Dimension = BlockHeight * blockSize;
    int lineSize = Width * Channels;
    int limit = lineSize - lineSize % blockSize;
    short *numbers = new short[Dimension];
    unsigned char **lines = new unsigned char *[BlockHeight];
    for (i = 0; i < BlockHeight; i++) {
        lines[i] = new unsigned char[lineSize];
    }
    while (rows--) {
        for (i = 0; i < BlockHeight; i++, Pixels += RowSize) {
            if (PixelSize == 1) {
                memcpy(lines[i], Pixels, lineSize);
            } else {
                unsigned char *target = lines[i];
                unsigned char *source = Pixels;
                for (int x = 0; x < Width; x++) {
                    unsigned char *channel = source;
                    for (int c = 0; c < Channels; c++) {
                        *target++ = *channel++;
                    }
                    source += PixelSize;
                }
            }
        }
        for (int x = 0; x < limit; x += blockSize) {
            short *number = numbers;
            for (i = 0; i < BlockHeight; i++) {
                unsigned char *source = lines[i] + x;
                for (int w = BlockWidth; w; w--) {
                    for (int c = Channels; c; c--) {
                        *number++ = *source++;
                    }
                }
            }
            if (PixelSize > 1 && BlockHeight == 1 && BlockWidth == 1 && Channels == 1
                && bInsideOnly) {
                if (numbers[0] > 0 && numbers[0] < 255) {
                    root = Insert(root, 1, 0, numbers);
                }
            } else {
                root = Insert(root, 1, 0, numbers);
            }
        }
    }
    for (i = 0; i < BlockHeight; i++) {
        delete lines[i];
    }
    delete lines;
    delete numbers;
    return root;
}

// Puts a vector into the tree below a node and returns the node that takes its place.
QuantizerNode *CVectorQuantizer::Insert(QuantizerNode *node, int weight, int error, short *numbers)
{
    if (!node) {
        QuantizerNode *bucket = NewNode(QUANTIZER_BUCKET);
        bucket->Count = 1;
        bucket->Vectors[0] = NewVector(weight, error, numbers);
        memcpy(bucket->High, numbers, Dimension * sizeof(short));
        memcpy(bucket->Low, numbers, Dimension * sizeof(short));
        return bucket;
    }
    if (node->Kind == QUANTIZER_BUCKET) {
        int index = FindVector(node, numbers);
        if (index >= 0) {
            node->Vectors[index]->Weight += weight;
            node->Vectors[index]->Error += error;
            return node;
        }
        if (node->Count < 8) {
            AddVector(node, weight, error, numbers);
            return node;
        }
        node = Insert(Split(node), weight, error, numbers);
        return node;
    }
    if (node->Kind == QUANTIZER_BRANCH) {
        if (numbers[node->Axis] > node->Threshold) {
            node->Upper = Insert(node->Upper, weight, error, numbers);
        } else {
            node->Lower = Insert(node->Lower, weight, error, numbers);
        }
        return node;
    }
    QuantizerError("Error in insert\n", QUANTIZER_FILE, 178);
    return node;
}

// Makes an empty bucket or branch. The message says "newnode".
QuantizerNode *CVectorQuantizer::NewNode(int kind)
{
    QuantizerNode *node = new QuantizerNode;
    node->Kind = kind;
    switch (kind) {
    case QUANTIZER_BUCKET:
        node->Count = 0;
        node->High = new short[Dimension];
        node->Low = new short[Dimension];
        node->Vectors = new QuantizerVector *[8];
        BucketCount++;
        break;
    case QUANTIZER_BRANCH:
        node->Axis = -1;
        node->Lower = NULL;
        node->Upper = NULL;
        break;
    default:
        QuantizerError("Error newnode\n", QUANTIZER_FILE, 204);
        break;
    }
    return node;
}

// Finds a vector with the same numbers in a bucket, or returns -1. Invented name.
int CVectorQuantizer::FindVector(QuantizerNode *bucket, const short *numbers)
{
    for (int i = 0; i < bucket->Count; i++) {
        int j;
        for (j = 0; j < Dimension; j++) {
            if (bucket->Vectors[i]->Numbers[j] != numbers[j]) {
                break;
            }
        }
        if (j == Dimension) {
            return i;
        }
    }
    return -1;
}

// Turns a full bucket into a branch with two buckets, or joins vectors that are all the same.
// Invented name.
QuantizerNode *CVectorQuantizer::Split(QuantizerNode *bucket)
{
    int i;
    int axis = 0;
    int range = bucket->High[0] - bucket->Low[0];
    for (i = 1; i < Dimension; i++) {
        int other = bucket->High[i] - bucket->Low[i];
        if (other > range) {
            axis = i;
            range = other;
        }
    }
    if (range == 0) {
        for (i = 1; i < bucket->Count; i++) {
            bucket->Vectors[0]->Weight += bucket->Vectors[i]->Weight;
            bucket->Vectors[0]->Error += bucket->Vectors[i]->Error;
            FreeVector(bucket->Vectors[i]);
        }
        bucket->Count = 1;
        return bucket;
    }
    int threshold = (bucket->High[axis] + bucket->Low[axis]) / 2;
    QuantizerNode *branch = NewNode(QUANTIZER_BRANCH);
    branch->Axis = axis;
    branch->Threshold = threshold;
    branch->Lower = NewNode(QUANTIZER_BUCKET);
    branch->Upper = NewNode(QUANTIZER_BUCKET);
    int upperCount = 0;
    int lowerCount = 0;
    for (i = 0; i < bucket->Count; i++) {
        QuantizerVector *vector = bucket->Vectors[i];
        if (vector->Numbers[axis] > threshold) {
            branch->Upper->Vectors[upperCount++] = NewVector(vector->Weight, vector->Error,
                vector->Numbers);
        } else {
            branch->Lower->Vectors[lowerCount++] = NewVector(vector->Weight, vector->Error,
                vector->Numbers);
        }
    }
    branch->Lower->Count = lowerCount;
    branch->Upper->Count = upperCount;
    FindLimits(branch->Lower);
    FindLimits(branch->Upper);
    FreeNode(bucket);
    return branch;
}

// Finds the highest and lowest numbers of a bucket. Invented name.
void CVectorQuantizer::FindLimits(QuantizerNode *bucket)
{
    if (bucket->Count > 0) {
        memcpy(bucket->High, bucket->Vectors[0]->Numbers, Dimension * sizeof(short));
        memcpy(bucket->Low, bucket->Vectors[0]->Numbers, Dimension * sizeof(short));
        for (int i = 1; i < bucket->Count; i++) {
            ExtendLimits(bucket->High, bucket->Low, bucket->Vectors[i]->Numbers);
        }
    }
}

// Moves the limits so that a vector lies between them. Invented name.
void CVectorQuantizer::ExtendLimits(short *high, short *low, const short *numbers)
{
    for (int i = 0; i < Dimension; i++) {
        if (numbers[i] > high[i]) {
            high[i] = numbers[i];
        } else if (numbers[i] < low[i]) {
            low[i] = numbers[i];
        }
    }
}

// Joins vectors until no more than the limit are left. Invented name.
QuantizerNode *CVectorQuantizer::Reduce(QuantizerNode *node)
{
    while (VectorCount > VectorLimit) {
        node = Prune(node);
        MergeCandidate *candidates = new MergeCandidate[BucketCount];
        int count = FindCandidates(node, candidates) - candidates;
        qsort(candidates, count, sizeof(MergeCandidate), CompareCandidates);
        int excess = VectorCount - VectorLimit;
        int merges = count / 2;
        if (excess < merges) {
            merges = excess;
        }
        if (merges == 0) {
            merges = 1;
        }
        for (int i = 0; i < merges; i++) {
            Merge(&candidates[i]);
        }
        delete candidates;
    }
    return node;
}

// Moves the vectors of small buckets to their neighbors. Invented name.
QuantizerNode *CVectorQuantizer::Prune(QuantizerNode *node)
{
    if (node->Kind == QUANTIZER_BRANCH) {
        int i;
        QuantizerNode *lower = node->Lower;
        QuantizerNode *upper = node->Upper;
        if (lower->Kind == QUANTIZER_BUCKET && lower->Count < 4) {
            for (i = 0; i < lower->Count; i++) {
                upper = Insert(upper, lower->Vectors[i]->Weight, lower->Vectors[i]->Error,
                    lower->Vectors[i]->Numbers);
            }
            node->Upper = NULL;
            FreeNode(node);
            return upper;
        }
        if (upper->Kind == QUANTIZER_BUCKET && upper->Count < 4) {
            for (i = 0; i < upper->Count; i++) {
                lower = Insert(lower, upper->Vectors[i]->Weight, upper->Vectors[i]->Error,
                    upper->Vectors[i]->Numbers);
            }
            node->Lower = NULL;
            FreeNode(node);
            return lower;
        }
        node->Lower = Prune(lower);
        node->Upper = Prune(upper);
    }
    return node;
}

// Deletes a node with everything below it.
void CVectorQuantizer::FreeNode(QuantizerNode *node)
{
    if (!node) {
        return;
    }
    switch (node->Kind) {
    case QUANTIZER_BUCKET: {
        for (int i = 0; i < node->Count; i++) {
            FreeVector(node->Vectors[i]);
        }
        delete node->Vectors;
        delete node->High;
        delete node->Low;
        delete node;
        BucketCount--;
        if (BucketCount < 0) {
            QuantizerError("negative n_buckets\n", QUANTIZER_FILE, 434);
        }
        break;
    }
    case QUANTIZER_BRANCH:
        FreeNode(node->Lower);
        FreeNode(node->Upper);
        delete node;
        break;
    default:
        QuantizerError("Free Node", QUANTIZER_FILE, 445);
        break;
    }
}

// Deletes a vector. Invented name.
void CVectorQuantizer::FreeVector(QuantizerVector *vector)
{
    delete vector->Numbers;
    delete vector;
    VectorCount--;
}

// Lists the closest two vectors of every bucket below a node. Returns the end of the list.
MergeCandidate *CVectorQuantizer::FindCandidates(QuantizerNode *node, MergeCandidate *candidate)
{
    if (!node) {
        QuantizerError("find_candidates\n", QUANTIZER_FILE, 462);
    }
    switch (node->Kind) {
    case QUANTIZER_BUCKET:
        if (node->Count > 1) {
            candidate->Bucket = node;
            candidate->Error = FindClosest(node, &candidate->First, &candidate->Second);
            candidate++;
        }
        break;
    case QUANTIZER_BRANCH:
        candidate = FindCandidates(node->Lower, candidate);
        candidate = FindCandidates(node->Upper, candidate);
        break;
    default:
        QuantizerError("find_cand\n", QUANTIZER_FILE, 480);
        break;
    }
    return candidate;
}

// Finds the two vectors of a bucket that lie closest together. Invented name.
int CVectorQuantizer::FindClosest(QuantizerNode *bucket, int *first, int *second)
{
    QuantizerVector **vectors = bucket->Vectors;
    int count = bucket->Count;
    int best = 0x7fffffff;
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            int error = GetError(vectors[i], vectors[j]);
            if (error < best) {
                best = error;
                *first = i;
                *second = j;
            }
        }
    }
    return best;
}

// The error that joining two vectors makes. Invented name.
int CVectorQuantizer::GetError(const QuantizerVector *first, const QuantizerVector *second)
{
    int sum = 0;
    for (int i = 0; i < Dimension; i++) {
        int difference = first->Numbers[i] - second->Numbers[i];
        sum += difference * difference;
    }
    return first->Weight * second->Weight * sum / (first->Weight + second->Weight);
}

// Orders candidates by their error, for qsort. Invented name.
int CompareCandidates(const void *first, const void *second)
{
    return ((const MergeCandidate *)first)->Error - ((const MergeCandidate *)second)->Error;
}

// Joins the two vectors of a candidate. The message says "merge".
void CVectorQuantizer::Merge(MergeCandidate *candidate)
{
    if (candidate->Second <= candidate->First) {
        QuantizerError("Error in merge: candidates out of order.\n", QUANTIZER_FILE, 539);
    }
    QuantizerVector *first = candidate->Bucket->Vectors[candidate->First];
    QuantizerVector *second = candidate->Bucket->Vectors[candidate->Second];
    int weight = first->Weight + second->Weight;
    int i;
    for (i = 0; i < Dimension; i++) {
        first->Numbers[i] = (first->Numbers[i] * first->Weight
            + second->Numbers[i] * second->Weight) / weight;
    }
    first->Weight = weight;
    first->Error = candidate->Error;
    FreeVector(second);
    candidate->Bucket->Count--;
    for (i = candidate->Second; i < candidate->Bucket->Count; i++) {
        candidate->Bucket->Vectors[i] = candidate->Bucket->Vectors[i + 1];
    }
}

// Writes the vectors that are left as codes. Invented name.
QuantizerNode *CVectorQuantizer::Finish(QuantizerNode *node)
{
    return StoreCodes(node);
}

// Writes the vectors of every bucket below a node as codes. Invented name.
QuantizerNode *CVectorQuantizer::StoreCodes(QuantizerNode *node)
{
    if (!node) {
        return NULL;
    }
    if (node->Kind == QUANTIZER_BRANCH) {
        StoreCodes(node->Lower);
        StoreCodes(node->Upper);
    } else {
    for (int i = 0; i < node->Count; i++) {
        QuantizerVector *vector = node->Vectors[i];
        for (int j = 0; j < Dimension; j++) {
            Codes[CodeCount][j] = vector->Numbers[j];
        }
        CodeCount++;
    }
    }
    return node;
}
